# 07_drb_rlc_delay.md — Implement Real DRB.RlcSduDelayDl.UEID Metric
# Replaces the hardcoded DRB.RlcSduDelayDl_Fake = 0.000000 placeholder

> **Context:** NS-O-RAN-FlexRIC reports KPM metrics to xapp_kpm_moni.c via E2 interface.
> This file gives step-by-step instructions for implementing the real RLC SDU delay metric.
> Use with: `GEMINI.md` + `@05_ns3_file_map.md` + `@code_context/ns3_channel_files.md`

---

## Goal

Replace `DRB.RlcSduDelayDl_Fake` (hardcoded 0.000000) with the real
`DRB.RlcSduDelayDl.UEID` — average downlink RLC SDU delay per UE in milliseconds.

**Definition:** Time between when a PDCP PDU enters the RLC buffer and when it is
transmitted to the MAC layer, averaged per UE per reporting interval.

---

## Files to Modify

| File | Change |
|------|--------|
| `contrib/nr/model/nr-rlc-um.h` | Add member variables + TraceSource declaration |
| `contrib/nr/model/nr-rlc-um.cc` | Add timestamp tag at arrival + delay accumulation at departure |
| `kpm-stats-calculator.cc` or `oran-e2-agent.cc` | Connect trace callback + replace fake value |
| `flexric/examples/xApp/c/monitor/xapp_kpm_moni.c` | Filter `_Fake` metrics from display |

**Find exact file locations:**
```bash
grep -rn "DRB.RlcSduDelayDl_Fake" .
grep -rn "RlcSduDelay" .
```

---

## Step 1 — Create a Timestamp Tag (ns-3 Packet Tag)

Add to `nr-rlc-um.h` (or a shared utility header):

```cpp
#include "ns3/tag.h"
#include "ns3/nstime.h"

class RlcSduArrivalTag : public ns3::Tag {
public:
    static ns3::TypeId GetTypeId() {
        static ns3::TypeId tid = ns3::TypeId("RlcSduArrivalTag")
            .SetParent<ns3::Tag>()
            .AddConstructor<RlcSduArrivalTag>();
        return tid;
    }
    ns3::TypeId GetInstanceTypeId() const override { return GetTypeId(); }

    void SetTimestamp(ns3::Time t) { m_timestamp = t; }
    ns3::Time GetTimestamp() const { return m_timestamp; }

    uint32_t GetSerializedSize() const override { return 8; }
    void Serialize(ns3::TagBuffer i) const override {
        i.WriteDouble(m_timestamp.GetDouble());
    }
    void Deserialize(ns3::TagBuffer i) override {
        m_timestamp = ns3::Time::FromDouble(i.ReadDouble(), ns3::Time::NS);
    }
    void Print(std::ostream& os) const override {
        os << "ArrivalTime=" << m_timestamp.GetMilliSeconds() << "ms";
    }

private:
    ns3::Time m_timestamp;
};
```

---

## Step 2 — Stamp Each Arriving SDU

In `nr-rlc-um.cc`, find `DoTransmitPdcpPdu()` and add the tag at the point of arrival:

```cpp
void NrRlcUm::DoTransmitPdcpPdu(Ptr<Packet> p) {
    // ADD: stamp arrival time
    RlcSduArrivalTag arrivalTag;
    arrivalTag.SetTimestamp(Simulator::Now());
    p->AddPacketTag(arrivalTag);

    // ... rest of existing queuing logic unchanged ...
}
```

---

## Step 3 — Measure Delay on Departure

Add member variables to `nr-rlc-um.h`:

```cpp
double   m_totalRlcDelayMs = 0.0;
uint32_t m_rlcSduCount     = 0;
```

In `DoNotifyTxOpportunity()` (or `MacTxPdu()` / `TransmitPdu()`), after dequeuing:

```cpp
void NrRlcUm::DoNotifyTxOpportunity(/* ... */) {
    // ... existing dequeue logic ...

    // ADD: measure and accumulate delay
    RlcSduArrivalTag arrivalTag;
    if (packet->RemovePacketTag(arrivalTag)) {
        double delayMs = (Simulator::Now() - arrivalTag.GetTimestamp())
                         .GetMilliSeconds();
        m_totalRlcDelayMs += delayMs;
        m_rlcSduCount++;
    }
}
```

---

## Step 4 — Expose via TraceSource

In `nr-rlc-um.h`, add:

```cpp
#include "ns3/traced-callback.h"

// Arguments: RNTI, LCID, average_delay_ms
ns3::TracedCallback<uint16_t, uint8_t, double> m_rlcSduDelayTrace;
```

Register in `GetTypeId()` in `nr-rlc-um.cc`:

```cpp
.AddTraceSource("RlcSduDelayDl",
                "Average DL RLC SDU delay per UE in ms",
                MakeTraceSourceAccessor(&NrRlcUm::m_rlcSduDelayTrace),
                "ns3::TracedValueCallback::Double")
```

Fire at each reporting interval (or when E2 Agent polls):

```cpp
double avgDelayMs = (m_rlcSduCount > 0)
                    ? (m_totalRlcDelayMs / m_rlcSduCount) : 0.0;
m_rlcSduDelayTrace(m_rnti, m_lcid, avgDelayMs);
// Reset accumulators
m_totalRlcDelayMs = 0.0;
m_rlcSduCount     = 0;
```

---

## Step 5 — Connect Trace to E2 Agent

In `kpm-stats-calculator.cc` or `oran-e2-agent.cc`:

```cpp
std::map<uint16_t, double> g_rlcDelayPerUe;

void OnRlcSduDelayDl(uint16_t rnti, uint8_t lcid, double delayMs) {
    g_rlcDelayPerUe[rnti] = delayMs;
}

// Connect for each UE/bearer:
rlcUmInstance->TraceConnectWithoutContext(
    "RlcSduDelayDl",
    MakeCallback(&OnRlcSduDelayDl)
);
```

---

## Step 6 — Replace Fake Value

Find where the fake metric is set (look for `DRB.RlcSduDelayDl_Fake` or `meas_value = 0.0`):

```cpp
// BEFORE (fake):
meas_value  = 0.0;
metric_name = "DRB.RlcSduDelayDl_Fake";

// AFTER (real):
meas_value  = g_rlcDelayPerUe.count(rnti) ? g_rlcDelayPerUe[rnti] : 0.0;
metric_name = "DRB.RlcSduDelayDl.UEID";
```

---

## Step 7 — Filter Fake Metrics from xApp (Optional)

In `xapp_kpm_moni.c`, add guard at top of `log_int_value()` and `log_real_value()`:

```c
static void log_real_value(byte_array_t name, ...) {
    char* param = (char*)name.buf;
    if (strstr(param, "_Fake") != NULL) return;  // skip placeholder metrics
    // ... rest unchanged ...
}
```

Also in the measurement loop:
```c
if (strstr(raw_metric_name, "_Fake") != NULL) continue;
```

---

## Step 8 — Rebuild and Verify

```bash
# Rebuild NS-3 / NS-O-RAN
cd ns-O-RAN-flexric
./waf build
# or: cd build && make -j$(nproc)

# Rebuild FlexRIC
cd /path/to/flexric/build
make -j$(nproc)
```

**Expected result:**
```
Before: DRB.RlcSduDelayDl_Fake        = 0.000000
After:  DRB.RlcSduDelayDl.UEID_00001  = <real value in ms>
```
