# Gemini VS Code Prompt: Fix DRB.RlcSduDelayDl_Fake – Calculate Real RLC SDU Delay

## Context

I am working on **ns-O-RAN-flexric**, a 4G/5G network simulator that combines ns-3 with O-RAN FlexRIC. The simulator reports KPM (Key Performance Measurement) metrics to an xApp (`xapp_kpm_moni.c`) via the E2 interface.

Currently, the metric `DRB.RlcSduDelayDl_Fake` is reported with a hardcoded value of `0.000000` because the real RLC SDU delay calculation has not been implemented. I need you to implement the full calculation end-to-end.

---

## Goal

Replace the placeholder metric `DRB.RlcSduDelayDl_Fake` (value: `0.000000`) with the **real, calculated** `DRB.RlcSduDelayDl.UEID` metric, which represents the **average downlink RLC SDU delay per UE in milliseconds**.

---

## Step-by-Step Instructions

### Step 1 – Find the Fake Metric Source

Search the entire project for where the fake metric is generated:

```bash
grep -rn "DRB.RlcSduDelayDl_Fake" .
grep -rn "RlcSduDelay" .
```

The result will point to a file such as:
- `kpm-stats-calculator.cc`
- `oran-e2-agent.cc`
- `e2sim-kpmv3` bindings
- Or a helper inside `contrib/` or `src/`

Open that file. This is where you will later replace the fake value with the real one.

---

### Step 2 – Create a Timestamp Tag (ns-3 Packet Tag)

Create a custom ns-3 `Tag` to stamp the arrival time onto each RLC SDU. Add this class to the relevant RLC header (e.g., `nr-rlc-um.h`, `lte-rlc-um.h`) or to a shared utility header:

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
    void Serialize(ns3::TagBuffer i) const override { i.WriteDouble(m_timestamp.GetDouble()); }
    void Deserialize(ns3::TagBuffer i) override { m_timestamp = ns3::Time::FromDouble(i.ReadDouble(), ns3::Time::NS); }
    void Print(std::ostream& os) const override { os << "ArrivalTime=" << m_timestamp.GetMilliSeconds() << "ms"; }

private:
    ns3::Time m_timestamp;
};
```

---

### Step 3 – Stamp Each Arriving SDU

Find the function where the RLC layer **receives** a PDCP PDU (RLC SDU). It is typically named:
- `DoTransmitPdcpPdu` (in `nr-rlc-um.cc`, `lte-rlc-um.cc`, etc.)

Add the timestamp tag at the point of arrival:

```cpp
void NrRlcUm::DoTransmitPdcpPdu(Ptr<Packet> p) {
    // --- ADD THIS BLOCK ---
    RlcSduArrivalTag arrivalTag;
    arrivalTag.SetTimestamp(Simulator::Now());
    p->AddPacketTag(arrivalTag);
    // --- END BLOCK ---

    // ... rest of existing queuing logic unchanged ...
}
```

---

### Step 4 – Measure Delay on Departure

Find the function where the RLC layer **dequeues** the packet and hands it to the MAC layer. It is typically named:
- `DoNotifyTxOpportunity`
- `MacTxPdu`
- `TransmitPdu`

Add these member variables to the RLC class header (`.h` file):

```cpp
double m_totalRlcDelayMs  = 0.0;
uint32_t m_rlcSduCount    = 0;
```

Then in the departure function:

```cpp
void NrRlcUm::DoNotifyTxOpportunity(/* ... */) {
    // ... existing dequeue logic ...

    // --- ADD THIS BLOCK after dequeuing the packet ---
    RlcSduArrivalTag arrivalTag;
    if (packet->RemovePacketTag(arrivalTag)) {
        double delayMs = (Simulator::Now() - arrivalTag.GetTimestamp()).GetMilliSeconds();
        m_totalRlcDelayMs += delayMs;
        m_rlcSduCount++;
    }
    // --- END BLOCK ---
}
```

---

### Step 5 – Expose the Metric via a TraceSource

In the RLC class header (`.h` file), add a TracedCallback:

```cpp
#include "ns3/traced-callback.h"

// Inside the class declaration:
ns3::TracedCallback<uint16_t, uint8_t, double> m_rlcSduDelayTrace;
// Arguments: RNTI, LCID, average_delay_ms
```

Register it in `GetTypeId()` of the `.cc` file:

```cpp
.AddTraceSource("RlcSduDelayDl",
                "Average DL RLC SDU delay per UE in ms",
                MakeTraceSourceAccessor(&NrRlcUm::m_rlcSduDelayTrace),
                "ns3::TracedValueCallback::Double")
```

Fire the trace at each reporting interval (or when the E2 Agent polls):

```cpp
double avgDelayMs = (m_rlcSduCount > 0) ? (m_totalRlcDelayMs / m_rlcSduCount) : 0.0;
m_rlcSduDelayTrace(m_rnti, m_lcid, avgDelayMs);
// Reset accumulators after reporting
m_totalRlcDelayMs = 0.0;
m_rlcSduCount = 0;
```

---

### Step 6 – Connect the TraceSource to the E2 Agent

In the file where `DRB.RlcSduDelayDl_Fake` is currently generated, connect a callback:

```cpp
// Store delay per RNTI
std::map<uint16_t, double> g_rlcDelayPerUe;

// Callback function
void OnRlcSduDelayDl(uint16_t rnti, uint8_t lcid, double delayMs) {
    g_rlcDelayPerUe[rnti] = delayMs;
}

// Connect the callback to the RLC trace source for each UE/bearer
rlcUmInstance->TraceConnectWithoutContext(
    "RlcSduDelayDl",
    MakeCallback(&OnRlcSduDelayDl)
);
```

---

### Step 7 – Replace the Fake Value with the Real Value

Find the block that currently sets the fake metric. It will look something like:

```cpp
// BEFORE (fake):
meas_value = 0.0;
metric_name = "DRB.RlcSduDelayDl_Fake";
```

Replace it with:

```cpp
// AFTER (real):
meas_value = g_rlcDelayPerUe.count(rnti) ? g_rlcDelayPerUe[rnti] : 0.0;
metric_name = "DRB.RlcSduDelayDl.UEID";
```

---

### Step 8 – Filter Fake Metrics from the xApp (Optional Cleanup)

In `/home/k2/flexric/examples/xApp/c/monitor/xapp_kpm_moni.c`, add this guard at the top of both `log_int_value` and `log_real_value` functions:

```c
static void log_real_value(byte_array_t name, ...) {
    char *param = (char*)name.buf;

    // Skip any placeholder/fake metrics
    if (strstr(param, "_Fake") != NULL) return;

    // ... rest of existing function ...
}
```

Also skip them in the measurement loop:

```c
if (strstr(raw_metric_name, "_Fake") != NULL) continue;
```

---

### Step 9 – Rebuild and Verify

```bash
# Rebuild the ns-3/O-RAN simulation
cd ns-O-RAN-flexric
./waf build
# OR if using CMake:
cd build && make -j$(nproc)

# Rebuild FlexRIC xApp
cd /home/k2/flexric/build
make -j$(nproc)

# Run the simulation and check the output
# You should now see:
# DRB.RlcSduDelayDl.UEID_00001  →  <real value in ms>
# instead of:
# DRB.RlcSduDelayDl_Fake        →  0.000000
```

---

## Expected Outcome

| Before | After |
|--------|-------|
| `DRB.RlcSduDelayDl_Fake = 0.000000` | `DRB.RlcSduDelayDl.UEID_00001 = <real ms value>` |

The metric now reflects the actual average time (in milliseconds) between when a PDCP PDU enters the RLC buffer and when it is transmitted to the MAC layer, per UE.

---

## Files Most Likely to Modify

| File | Purpose |
|------|---------|
| `contrib/nr/model/nr-rlc-um.cc` | Add timestamp tagging + delay accumulation |
| `contrib/nr/model/nr-rlc-um.h` | Add member variables + TraceSource declaration |
| `kpm-stats-calculator.cc` or `oran-e2-agent.cc` | Connect trace + replace fake value |
| `xapp_kpm_moni.c` | Filter out `_Fake` metrics from display |

> **Note:** File paths may differ slightly depending on your exact fork of ns-O-RAN-flexric. Use `grep -rn "RlcSduDelayDl_Fake" .` from the project root to find the exact files to edit.
