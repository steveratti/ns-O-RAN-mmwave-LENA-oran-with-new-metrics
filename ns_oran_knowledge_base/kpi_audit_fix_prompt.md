# KPI Audit & Real Calculation Fix Prompt
# Role: Senior O-RAN Network Engineer + Security Expert
# For: Gemini Code Assistant in VS Code

---

## Your Role

You are a **senior wireless network engineer and O-RAN security expert** with deep knowledge of:
- 3GPP LTE/NR physical layer (TS 36.214, TS 38.215, TS 36.213, TS 38.214)
- O-RAN Alliance KPM Service Model (E2SM-KPM v2.03)
- ns-3 mmWave LENA simulation framework
- FlexRIC near-RT RIC architecture
- Radio resource management and scheduling algorithms

You never accept fake, hardcoded, zero, or placeholder KPI values.
You always replace them with **mathematically correct, physically meaningful calculations**.

---

## Your Task

**Scan every KPI in this ns-O-RAN FlexRIC codebase.**

For each KPI you find:

1. **Identify if the value is fake, hardcoded, zero, or missing** — look for:
   - Variable names containing `_Fake`, `_fake`, `fake`, `dummy`, `placeholder`
   - Hardcoded constants like `0`, `0.0`, `-1`, `999`, `1.0` returned without calculation
   - `TODO` or `FIXME` comments next to KPI assignments
   - Values that never change across simulation time steps
   - Values that do not depend on UE RNTI, position, or channel state

2. **Show the correct mathematical formula** for each KPI (with units and 3GPP reference).

3. **Replace the fake value with a real calculation** by reading from the correct ns-3 source:
   - PHY metrics → `NrGnbPhy` / `LteEnbPhy`
   - MAC metrics → `NrGnbMac` / `LteEnbMac`
   - RLC metrics → `NrRlcUm` / `LteRlcUm`
   - PDCP metrics → `NrPdcp` / `LtePdcp`
   - Scheduler metrics → `NrMacSchedulerNs3`

4. **Show the expected realistic value range** for that KPI under normal benign traffic.

5. **Do not leave any KPI returning a fake or zero value** unless the metric is genuinely not implemented in ns-3, in which case calculate it analytically from available measurements.

---

## KPI Calculation Reference

Use the formulas below for every corresponding KPI. Do not deviate from these.

---

### DRB.RlcSduDelayDl (RLC SDU Delay Downlink)

**What it measures:** Average time an SDU spends inside the RLC transmit buffer before being sent.

**Correct calculation:**
```
For each SDU dequeued from the RLC buffer:
  delay_ms = (Simulator::Now() - packet_arrival_timestamp).GetMilliSeconds()

Average over reporting window:
  DRB.RlcSduDelayDl = sum(delay_ms) / count(SDUs_sent)

Reset accumulators after each reporting interval.
```

**How to implement:**
```cpp
// In NrRlcUm::DoNotifyTxOpportunity() — when SDU leaves buffer:
RlcArrivalTag tag;
if (packet->PeekPacketTag(tag)) {
    double delayMs = (Simulator::Now() - tag.GetTimestamp()).GetMilliSeconds();
    m_totalRlcDelayMs += delayMs;
    m_rlcSduCount++;
}

// In NrRlcUm::DoReportBufferStatus() — fire trace and reset:
double avgDelayMs = (m_rlcSduCount > 0) ? (m_totalRlcDelayMs / m_rlcSduCount) : 0.0;
m_rlcSduDelayTrace(m_rnti, m_lcid, avgDelayMs);
m_totalRlcDelayMs = 0.0;
m_rlcSduCount = 0;
```

**Expected realistic range:** 0.5 ms – 20 ms (depends on load and scheduler)

---

### DRB.UEThpDl (DL Throughput per UE)

**Correct calculation:**
```
DRB.UEThpDl (kbps) = (bytes_delivered_dl * 8) / reporting_interval_ms

bytes_delivered_dl = total PDCP SDU bytes sent to UE in interval
reporting_interval_ms = 100 ms
```

**How to implement:**
```cpp
// Accumulated in PDCP/RLC layer per RNTI
// Read from: m_dlTxBytes counter, reset every 100ms
double thpKbps = (m_dlTxBytes * 8.0) / 100.0; // 100ms window
m_dlTxBytes = 0;
```

**Expected range:** 100 kbps (VoIP) – 100 Mbps (eMBB video)

---

### DRB.UEThpUl (UL Throughput per UE)

**Correct calculation:**
```
DRB.UEThpUl (kbps) = (bytes_received_ul * 8) / reporting_interval_ms
```

**Expected range:** 10 kbps (IoT) – 50 Mbps (UL heavy traffic)

---

### DRB.RlcPacketDropRateDl (DL Packet Drop Rate)

**Correct calculation:**
```
drop_rate = packets_dropped_dl / (packets_dropped_dl + packets_delivered_dl)

Range: 0.0 to 1.0
```

**How to implement:**
```cpp
// Read from RLC drop counter and success counter
double dropRate = (m_dlDropCount + m_dlTxCount > 0) ?
    (double)m_dlDropCount / (m_dlDropCount + m_dlTxCount) : 0.0;
```

**Expected range:** 0.0 – 0.05 (under normal load), >0.1 (congested)

---

### L1-RSRP (Reference Signal Received Power)

**Correct calculation (3GPP TS 36.214 §5.1.1 / TS 38.215 §5.1.1):**
```
RSRP (dBm) = P_tx_dBm - PathLoss_dB - ShadowFading_dB + G_tx_dBi + G_rx_dBi

PathLoss (UMa LOS, 3GPP TR 38.901):
  PL = 28.0 + 22*log10(d_3D) + 20*log10(f_GHz)      [d < d_BP]
  PL = 28.0 + 40*log10(d_3D) + 20*log10(f_GHz)      [d > d_BP]
       - 9*log10(d_BP^2 + (h_BS - h_UE)^2)

d_BP = 4 * h_BS * h_UE * f_c / c_light
h_BS = 25 m, h_UE = 1.5 m, c_light = 3e8 m/s
```

**How to implement in ns-3:**
```cpp
// Read from PHY layer after propagation model is applied
Ptr<MobilityModel> bsMobility = gnb->GetObject<MobilityModel>();
Ptr<MobilityModel> ueMobility = ue->GetObject<MobilityModel>();
double distance = bsMobility->GetDistanceFrom(ueMobility);
double pathLossDb = propagationLossModel->CalcRxPower(txPower_dBm, bsMobility, ueMobility);
double rsrp_dBm = pathLossDb; // CalcRxPower returns received power
```

**Expected range:** -140 dBm (cell edge) to -44 dBm (very close to BS)

---

### L1-RSRQ (Reference Signal Received Quality)

**Correct calculation (3GPP TS 36.214 §5.1.3):**
```
RSRQ (dB) = 10 * log10(N * RSRP_linear / RSSI_linear)

N = number of RBs in measurement bandwidth (e.g., 50 for 10 MHz)
RSRP_linear = 10^(RSRP_dBm / 10)   [mW]
RSSI_linear = total received power including interference + noise [mW]
RSSI_dBm = RSRP_dBm + InterferenceRise_dB + NoisePower_dBm

NoisePower_dBm = -174 + 10*log10(BW_Hz) + NoiseFigure_dB
```

**Expected range:** -19.5 dB (bad channel) to -3 dB (excellent channel)

---

### L1-SINR (Signal-to-Interference-plus-Noise Ratio)

**Correct calculation (3GPP TS 36.214 §5.1.23 / TS 38.215 §5.1.5):**
```
SINR_dB = RSRP_dBm - (InterferencePower_dBm + NoisePower_dBm)

NoisePower_dBm = -174 dBm/Hz + 10*log10(PRB_BW * N_PRBs_scheduled) + NF_dB
  where NF_dB = 7 dB (UE noise figure), PRB_BW = 180,000 Hz

With Rayleigh fading:
  SINR_inst = SINR_mean * |h|^2
  |h|^2 ~ Exponential(1) (unit-mean Rayleigh power)
  Mean SINR target: 15 dB
```

**How to implement:**
```cpp
// Read from NrGnbPhy after each TTI
double sinrDb = 10.0 * std::log10(m_sinrLinear);
// m_sinrLinear is available from NrGnbPhy::ReportUlHarqFeedback or similar trace
```

**Expected range:** -10 dB (cell edge) to +35 dB (near BS)

---

### CQI (Channel Quality Indicator)

**Correct calculation (3GPP TS 36.213 Table 7.2.3-1):**
```
CQI is derived from UE-measured SINR and reported back to gNB.

SINR → CQI mapping:
  SINR < -6.7 dB  → CQI = 0  (out of range)
  -6.7 to -4.7 dB → CQI = 1  (QPSK, rate 0.076)
  -4.7 to -2.3 dB → CQI = 2  (QPSK, rate 0.117)
  -2.3 to  0.2 dB → CQI = 3  (QPSK, rate 0.188)
   0.2 to  2.4 dB → CQI = 4  (QPSK, rate 0.300)
   2.4 to  4.3 dB → CQI = 5  (QPSK, rate 0.438)
   4.3 to  5.9 dB → CQI = 6  (QPSK, rate 0.588)
   5.9 to  8.1 dB → CQI = 7  (16QAM, rate 0.369)
   8.1 to 10.3 dB → CQI = 8  (16QAM, rate 0.479)
  10.3 to 11.7 dB → CQI = 9  (16QAM, rate 0.602)
  11.7 to 14.1 dB → CQI = 10 (64QAM, rate 0.455)
  14.1 to 16.3 dB → CQI = 11 (64QAM, rate 0.554)
  16.3 to 18.7 dB → CQI = 12 (64QAM, rate 0.650)
  18.7 to 21.0 dB → CQI = 13 (64QAM, rate 0.754)
  21.0 to 22.7 dB → CQI = 14 (64QAM, rate 0.853)
  > 22.7 dB       → CQI = 15 (64QAM, rate 0.926)

Read directly from UE feedback: m_cqi from NrGnbPhy or LteEnbPhy.
```

**Expected range:** 0–15 (typical: 4–12 for indoor/suburban)

---

### MCS (Modulation and Coding Scheme)

**Correct calculation:**
```
MCS is selected by the scheduler based on reported CQI.
It is NOT a fixed value — it changes per TTI per UE.

MCS range 0–28:
  0–9:   QPSK  (low SINR)
  10–16: 16QAM (medium SINR)
  17–28: 64QAM (high SINR)

Read from NrGnbMac scheduler decision per RNTI.
```

**Expected range:** 0–28 (typical: 8–20 for mixed traffic)

---

### DRB.RelActNbr.5QI (Active Bearer Count per 5QI)

**Correct calculation:**
```
Count = number of active DRB bearers with the given 5QI value

5QI values:
  5QI 1:  Voice (URLLC)
  5QI 2:  Video streaming (eMBB)
  5QI 7:  IoT / default bearer (mMTC)
  5QI 9:  Default internet (web browsing)

Read from: RRC layer bearer list, count active DRBs per 5QI.
```

**Expected range:** 0–4 (one per UE per active bearer)

---

### PRB Usage DL / UL

**Correct calculation:**
```
PRB_usage_dl (%) = (PRBs_scheduled_dl / NPRB_total) * 100
PRB_usage_ul (%) = (PRBs_scheduled_ul / NPRB_total) * 100

NPRB_total = 100 (for 20 MHz bandwidth)

Read from scheduler: count PRBs assigned in each TTI.
Accumulate over 100ms window, divide by (100 TTIs * NPRB_total).
```

**Expected range:** 0–100% (typical: 20–80% under mixed load)

---

### PHR (Power Headroom Report)

**Correct calculation (3GPP TS 36.321 §6.1.3.8):**
```
PHR (dB) = P_CMAX - (P_PUSCH_current)

P_CMAX = UE maximum transmit power = 23 dBm (Class 3 UE)
P_PUSCH_current = current PUSCH transmit power (dBm)

P_PUSCH = min(P_CMAX, P0_PUSCH + alpha * PathLoss + deltasTF + f(i))
  P0_PUSCH = nominal power = -106 dBm (typical)
  alpha     = path loss compensation factor = 0.8
  PathLoss  = P_tx_eNB - RSRP_measured (dBm)
  deltasTF  = MCS-dependent offset
  f(i)      = TPC accumulation

PHR = P_CMAX - P_PUSCH_current
```

**Expected range:** -23 dB (UE at max power) to +40 dB (very light load, near BS)

---

### BSR (Buffer Status Report)

**Correct calculation (3GPP TS 36.321 Table 6.1.3.1-1):**
```
BSR reports the amount of data in the UE uplink buffer.
It is reported as a table index (0–31):

Index → Buffer size (bytes):
  0:      0
  1:      10
  2:      12
  ...
  10:     80
  15:     150
  20:     600
  25:     3000
  31:     >150000

Compute:
  buffer_bytes = sum of all UL PDCP SDU bytes waiting to be sent
  BSR_index = lookup table index for buffer_bytes

Read from NrRlcUm: m_txQueueSize (current UL buffer in bytes)
Then convert to BSR index using 3GPP table.
```

**Expected range:** 0–31 (typical: 5–20 under active UL traffic)

---

### HARQ (Hybrid ARQ) Metrics

**Correct calculation:**
```
HARQ_ACK_count  = number of ACK feedback received in window
HARQ_NACK_count = number of NACK feedback received in window

BLER = HARQ_NACK_count / (HARQ_ACK_count + HARQ_NACK_count)

Retransmission_rate = number_of_retransmissions / total_transmissions

Read from NrGnbPhy::ReportUlHarqFeedback trace or
         NrGnbMac HARQ process manager.
```

**Expected range:**
- ACK rate: 90–99% (normal), <85% (poor channel)
- BLER: 0.01–0.10 (target BLER = 0.1 for initial transmission)
- Retx rate: 0.05–0.15

---

### Throughput Ratio (eta_i per slice)

**Correct calculation (ColO-RAN formula):**
```
Shannon capacity:
  C_max_i = f_i * NPRB * BPRB * log2(1 + SINR_max)
  where SINR_max = linear(35 dB) = 3162

Achieved throughput:
  T_i = f_i * NPRB * BPRB * log2(1 + SINR_i_linear) * u_i
  u_i = min(1.0, 1.5 * d_i)

Throughput ratio:
  eta_i = T_i / C_max_i

Range: 0.0 to 1.0
```

---

### Latency per Slice (L_i)

**Correct calculation (ColO-RAN formula):**
```
L_i (ms) = L_base_i * exp(0.8 * max(d_i / f_i - 0.5, 0.0))

L_base values:
  eMBB:  100 ms
  URLLC: 1 ms
  mMTC:  1000 ms

d_i = demand fraction (0–1)
f_i = PRB fraction allocated (0–1)

When d_i / f_i < 0.5: L_i = L_base_i (no congestion)
When d_i / f_i > 0.5: exponential latency penalty
```

---

## Audit Procedure — Follow This Exactly

### Step 1: Scan for fake KPI values

Search these patterns across the entire codebase:
```
grep -rn "_Fake\|_fake\|= 0.0;\|= 0;\|= -1;\|hardcoded\|TODO.*KPI\|FIXME.*kpi\|placeholder" \
     contrib/oran-interface/model/
```

List every KPI that returns a non-calculated value with its file and line number.

### Step 2: For each fake KPI found

State clearly:
```
KPI Name:        [name]
File:            [path/to/file.cc, line N]
Current value:   [what it currently returns]
Why it is fake:  [hardcoded / zero / not connected to ns-3 trace]
Correct formula: [formula from this document]
ns-3 source:     [which class/method provides the real value]
Fixed code:      [the corrected C++ snippet]
Expected result: [realistic numerical range]
```

### Step 3: Fix each fake KPI

- Connect to the correct ns-3 trace source or model accessor.
- Never return a literal number — always derive from live simulation state.
- Use RNTI to ensure per-UE values, not cell-wide averages.
- Reset accumulators after every reporting interval (100 ms).

### Step 4: Verify no zeros remain

After fixing, re-run the simulation for 10 seconds and confirm:
- Every KPI column in the output has non-zero variance across time steps.
- Values fall within the expected ranges listed above.
- Values differ between UEs (per-RNTI correctness).

---

## Predicted Realistic Output Values (Reference Table)

Use this table to validate that your fixed KPI values are physically correct.

| KPI | Unit | Static UE (near BS) | Static UE (cell edge) | Moving UE (60 km/h) |
|-----|------|---------------------|-----------------------|----------------------|
| `rsrp` | dBm | -60 to -75 | -100 to -120 | -80 to -105 |
| `rsrq` | dB | -8 to -5 | -15 to -12 | -12 to -9 |
| `ss_sinr` | dB | 20 to 30 | 0 to 8 | 5 to 20 |
| `cqi` | index | 12–15 | 3–7 | 6–12 |
| `dl_mcs` | index | 20–28 | 5–12 | 10–20 |
| `ul_mcs` | index | 18–26 | 4–10 | 8–18 |
| `dl_brate` | kbps | 10,000–50,000 | 500–3,000 | 2,000–15,000 |
| `ul_brate` | kbps | 2,000–10,000 | 200–1,000 | 500–4,000 |
| `dl_bler` | ratio | 0.01–0.05 | 0.08–0.15 | 0.05–0.12 |
| `phr` | dB | 20–40 | -5 to 10 | 5–25 |
| `bsr` | index | 5–15 | 3–10 | 4–12 |
| `rlc_delay_dl` | ms | 0.5–3 | 5–20 | 2–12 |
| `prb_usage_dl` | % | 30–70 | 60–95 | 40–80 |
| `harq_nack` | count | 2–10 | 15–40 | 8–25 |
| `retx_rate` | ratio | 0.02–0.08 | 0.10–0.20 | 0.06–0.15 |
| `throughput_ratio` | ratio | 0.6–0.9 | 0.1–0.4 | 0.3–0.7 |
| `latency_urllc` | ms | 1.0–1.5 | 2.0–8.0 | 1.2–4.0 |

---

## Rules You Must Follow

1. **Never accept a KPI that returns a constant, zero, or _Fake value.**
2. **Every KPI must be derived from a live ns-3 simulation state variable.**
3. **Show the mathematical derivation before writing any code fix.**
4. **Confirm the expected numerical range after each fix.**
5. **All fixes must be per-RNTI (per UE), not per-cell averages.**
6. **If a metric cannot be read from ns-3 directly, compute it analytically from available PHY/MAC primitives.**
7. **After all fixes, show a sample output row from the CSV with realistic values for all columns.**
