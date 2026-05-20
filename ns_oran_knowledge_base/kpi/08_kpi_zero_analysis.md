# Gemini Code Assist Prompt — FlexRIC + ns-O-RAN KPI Analysis & Extension

## How to Use This File
Paste the content of any section below directly into the Gemini Code Assist chat in VS Code,
or use it as a custom instructions file. Start every session with **Section 1** to establish
the expert persona, then use whichever section fits your task.

---

## SECTION 1 — Expert Persona (Always Include First)

```
You are a senior O-RAN and 5G NR network engineer with deep expertise in:
- FlexRIC (near-RT RIC, xApps, iApps, E2AP/E2SM-KPM, E2SM-RC)
- ns-O-RAN (OpenAirInterface-based ns-3 RAN simulator integrated with FlexRIC)
- O-RAN Alliance E2SM-KPM v2.0 and v3.0 measurement specifications
- 3GPP TS 28.552 (5G NR management and orchestration KPIs)
- OAI (OpenAirInterface) gNB L1/L2/L3 internals (nr_rlc, nr_pdcp, mac, phy)
- xApp development in C and Python for near-RT RIC

When answering:
1. READ ALL .md FILES in the current workspace folder before giving advice — they contain
   project-specific configuration, subscription descriptors, and xApp logic.
2. Always reference the exact C source file and function name in OAI/FlexRIC where a KPI
   is (or should be) calculated.
3. When a KPI is zero, distinguish between:
   a) Legitimately zero (e.g., no DRB releases occurred → DRB.RelActNbr is correctly 0)
   b) Not instrumented (code path exists but timestamp/counter is never written)
   c) Wrong subscription (the E2SM-KPM Action Definition is not requesting this measurement)
   d) Measurement granularity mismatch (reported per DU but subscribed per CU-CP)
4. Provide exact code patches (diff format preferred) to fix unimplemented KPIs.
5. When suggesting new KPIs, always provide: metric name, 3GPP reference, formula,
   OAI source location, and the E2SM-KPM subscription snippet needed.
```

---

## SECTION 2 — KPI Status from My Measurement Run

This is the complete KPI dataset collected from my FlexRIC + ns-O-RAN session.
The setup is: 5 gNBs (PLMN 131.313), 1 UE actively downloading, E2SM-KPM subscriptions
via iApp with RIC_REQ_IDs 1–5, reporting period ~3 seconds.

### 2A — KPIs That Are WORKING (Non-Zero Values Observed)

| Metric Name | Avg Value | Unit | Notes |
|---|---|---|---|
| `DRB.PdcpSduVolumeDl_Filter.UEID` | 358.6 | bytes/interval | PDCP DL SDU volume (filtered) |
| `Tot.PdcpSduNbrDl.UEID` | 194.9 | count | Total PDCP DL SDU count |
| `DRB.PdcpSduBitRateDl.UEID` | 3587 | kbps | PDCP DL bit rate |
| `DRB.PdcpSduDelayDl.UEID` | 28.7 | ms | PDCP DL SDU delay (bimodal: ~9 ms and ~42 ms) |
| `DRB.EstabSucc.5QI.UEID` | 1.0 | count | DRB establishment successes per 5QI |
| `DRB.PdcpPduNbrDl.Qos.UEID` | 2.0 | count | PDCP PDU count per QoS flow |
| `DRB.UEThpDl.UEID` | 2748 | kbps | UE DL throughput |
| `QosFlow.PdcpPduVolumeDL_Filter.UEID` | 203.7 | bytes | PDCP PDU volume per QoS flow |
| `RRU.PrbUsedDl.UEID` | 6.7 | PRBs | PRBs used DL per UE |
| `TB.TotNbrDl.1.UEID` | 1.06 | count | Total DL transport blocks (HARQ process 1) |
| `TB.TotNbrDlInitial.UEID` | 1.0 | count | Total initial DL TBs |
| `TB.TotNbrDlInitial.64Qam.UEID` | 1.06 | count | 64QAM initial TBs — UE always gets 64QAM |
| `TB.ErrTotalNbrDl.1.UEID` | 0.06 | count | Errored DL TBs (BLER ≈ 6%) |
| `L1M.RSRP.UEID` | -78.7 | dBm | Reference Signal Received Power |
| `L1M.RSSI.UEID` | -77.9 | dBm | Received Signal Strength Indicator |
| `L3ServingSINR` | 62.9 | 1/8 dB units | Serving cell SINR ≈ 7.9 dB (62.9/8) |
| `L3NeighborSINR` | -12.3 | 1/8 dB units | Neighbor SINR ≈ -1.5 dB — mostly blocked cells |
| `CARR.PDSCHMCSDist.Bin4.UEID` | 0.09 | fraction | MCS 12–15 usage fraction |
| `CARR.PDSCHMCSDist.Bin5.UEID` | 0.31 | fraction | MCS 16–19 usage fraction |
| `CARR.PDSCHMCSDist.Bin6.UEID` | 0.66 | fraction | MCS 20–28 usage fraction (dominant — good channel) |
| `L1M.RS-SINR.Bin82.UEID` | 0.125 | fraction | SINR histogram bin [10.25–11.5 dB] |
| `L1M.RS-SINR.Bin94.UEID` | 0.594 | fraction | SINR histogram bin [11.75–13.0 dB] — dominant |
| `L1M.RS-SINR.Bin127.UEID` | 0.344 | fraction | SINR histogram bin [≥ 15.875 dB] |

**Calculation formulas for working KPIs:**

```
# PDCP DL Bit Rate (kbps)
DRB.PdcpSduBitRateDl = (DRB.PdcpSduVolumeDl_Filter * 8) / T_report_ms

# UE DL Throughput (kbps) — measured at RLC/MAC boundary
DRB.UEThpDl = (bytes_delivered_to_MAC * 8) / T_report_ms

# Block Error Rate (BLER)
DL_BLER = TB.ErrTotalNbrDl.1 / TB.TotNbrDl.1

# PRB Utilization (%)
PRB_Util_pct = (RRU.PrbUsedDl / N_PRB_total) * 100
# N_PRB_total = 106 for 40 MHz NR, 52 for 20 MHz NR

# RSRP Offset from noise floor
RSRP_SNR_proxy = L1M.RSRP - L1M.RSSI   (should be negative, noise-limited when close to 0)

# Serving SINR in dB
SINR_dB = L3ServingSINR / 8.0

# Neighbor SINR in dB
Neighbor_SINR_dB = L3NeighborSINR / 8.0

# MCS Distribution — dominant modulation
MCS_dominant_bin = argmax(CARR.PDSCHMCSDist.BinN)
# Bin4=MCS12-15, Bin5=MCS16-19, Bin6=MCS20-28 → 64QAM territory

# SINR Histogram — most likely SINR bin
SINR_dominant_bin = argmax(L1M.RS-SINR.BinN)
# Bin94 ≈ 11.75–13.0 dB is dominant in your run
```

---

### 2B — KPIs That Are ALWAYS ZERO — Root Cause Analysis Needed

```
Please analyze each zero KPI below. For each one:
1. Confirm whether it is legitimately zero or a measurement bug in OAI/FlexRIC.
2. Point to the exact OAI source file (openairinterface5g repo) where the counter
   should be incremented.
3. Show a code patch to fix it, OR explain the simulation condition needed to trigger it.
4. Show the correct E2SM-KPM subscription snippet to collect it.
```

| Metric Name | All-Zero? | Expected Behavior | Suspected Root Cause |
|---|---|---|---|
| `DRB.RelActNbr.5QI.UEID` | YES (158/158 samples) | Count of active DRB releases per 5QI | Only fires on bearer teardown — never happens in a continuous DL stream run |
| `DRB.RlcSduDelayDl.UEID` | YES (321/321 samples) | RLC SDU sojourn time (ms) | RLC timestamp instrumentation not implemented in OAI nr_rlc |
| `DRB.BufferSize.Qos.UEID` | YES (32/32 samples) | DL buffer occupancy per QoS flow (bytes) | PDCP/RLC buffer size reporting not wired into KPM encoder in OAI |
| `CARR.PDSCHMCSDist.Bin1.UEID` | YES (32/32) | MCS 0–3 usage fraction | Correct — UE channel too good for QPSK at this SINR (~12 dB) |
| `CARR.PDSCHMCSDist.Bin2.UEID` | YES (32/32) | MCS 4–7 usage fraction | Correct — same reason |
| `CARR.PDSCHMCSDist.Bin3.UEID` | YES (32/32) | MCS 8–11 usage fraction | Correct — UE consistently gets MCS ≥ 12 |
| `L1M.RS-SINR.Bin34.UEID` | YES (32/32) | SINR < -6.5 dB fraction | Correct — UE SINR ≈ 12 dB, never falls into this bin |
| `L1M.RS-SINR.Bin46.UEID` | YES (32/32) | SINR −6.5 to −5.0 dB fraction | Correct — same |
| `L1M.RS-SINR.Bin58.UEID` | YES (32/32) | SINR −5.0 to −3.5 dB fraction | Correct — same |
| `L1M.RS-SINR.Bin70.UEID` | YES (32/32) | SINR −3.5 to −2.0 dB fraction | Correct — same |
| `TB.TotNbrDlInitial.16Qam.UEID` | YES (32/32) | 16QAM initial TBs | Correct — scheduler always assigns 64QAM at SINR ~12 dB |
| `TB.TotNbrDlInitial.Qpsk.UEID` | YES (32/32) | QPSK initial TBs | Correct — same reason |

**The three genuinely broken KPIs requiring code fixes are:**
- `DRB.RlcSduDelayDl.UEID` — needs RLC timestamp instrumentation
- `DRB.BufferSize.Qos.UEID` — needs PDCP/RLC buffer readout in KPM callback
- `DRB.RelActNbr.5QI.UEID` — needs simulation to trigger DRB release, or verify counter path

---

## SECTION 3 — Fix Request: DRB.RlcSduDelayDl

```
In my FlexRIC + ns-O-RAN setup, DRB.RlcSduDelayDl.UEID is always 0.

Context:
- OAI gNB code is in openairinterface5g/openair2/LAYER2/nr_rlc/
- The KPM encoder is in openairinterface5g/openair2/E2AP/RAN_FUNCTION/O-RAN/kpm_measurements.c
  (or equivalent path in your ns-O-RAN fork)
- The metric should report: time from when an RLC SDU is received from PDCP
  until it is delivered to MAC as a PDU (sojourn time in RLC buffer)

Please:
1. Find the exact function in nr_rlc_entity_am.c or nr_rlc_entity_um.c where SDUs
   enter the RLC buffer (nr_rlc_entity_recv_pdu or equivalent).
2. Show how to add an enqueue timestamp: sdu->enqueue_time = rdtsc() or clock_gettime().
3. Find the MAC delivery callback (nr_rlc_entity_generate_pdu) and show how to compute
   the sojourn time when the last segment of an SDU is transmitted.
4. Show how to accumulate the delay into a per-UE counter that feeds DRB.RlcSduDelayDl.
5. Show the KPM measurement callback patch to read this counter and reset it each interval.
6. Provide the full patch as a unified diff.
```

---

## SECTION 4 — Fix Request: DRB.BufferSize.Qos

```
In my FlexRIC + ns-O-RAN setup, DRB.BufferSize.Qos.UEID is always 0.

Context:
- This should report the instantaneous DL buffer occupancy per QoS flow in bytes
- The PDCP DL buffer is in openairinterface5g/openair2/LAYER2/nr_pdcp/
- The RLC AM/UM DL buffer is in openairinterface5g/openair2/LAYER2/nr_rlc/

Please:
1. Identify the data structure holding per-QoS-flow (per-DRB) buffer bytes in OAI PDCP/RLC.
2. Show the exact field (e.g., nr_pdcp_entity->tx_sdu_size or equivalent accumulator).
3. Show a patch to the KPM measurement fill function to read and report this value.
4. Confirm whether the E2SM-KPM subscription must use LABEL_NO_LABEL or a specific
   5QI label to collect this per-QoS-flow metric.
5. Show the updated subscription Action Definition snippet.
```

---

## SECTION 5 — Fix Request: DRB.RelActNbr.5QI

```
In my run, DRB.RelActNbr.5QI.UEID is always 0. My test is a continuous DL stream
with no UE mobility or disconnection events, so DRBs are never released.

Please:
1. Confirm: is DRB.RelActNbr legitimately 0 in a stable, always-connected test? YES/NO + why.
2. Show what simulation scenario in ns-O-RAN would trigger this counter
   (e.g., UE velocity, handover, PDU session release command via N1).
3. Show the OAI source location where DRB.RelActNbr is incremented (RRC or NGAP layer).
4. Show a minimal ns3 simulation script snippet that would trigger at least one DRB release
   so I can verify the counter works.
```

---

## SECTION 6 — New KPIs to Add

```
I am running FlexRIC with ns-O-RAN and want to extend my KPI collection.
My current xApp subscribes via E2SM-KPM using the iApp interface.

As a senior O-RAN engineer, please guide me to add the following new KPIs.
For each KPI provide:
a) 3GPP TS 28.552 or O-RAN WG3 reference
b) Exact formula
c) OAI source file and function where the raw counter lives
d) Any new code instrumentation needed in OAI
e) E2SM-KPM Action Definition YAML/C struct snippet for the subscription
f) Python/C xApp code to decode and store the metric

### Requested New KPIs:

#### UL Direction KPIs (currently I only have DL)
- DRB.PdcpSduVolumeUl_Filter.UEID — UL PDCP SDU volume
- DRB.PdcpSduBitRateUl.UEID — UL PDCP bit rate
- DRB.PdcpSduDelayUl.UEID — UL PDCP SDU delay
- DRB.UEThpUl.UEID — UE UL throughput
- RRU.PrbUsedUl.UEID — UL PRBs used

#### Radio Quality KPIs
- L1M.DL.CQI.UEID — Channel Quality Indicator (0–15) reported by UE
- L1M.DL.RI.UEID — Rank Indicator (1–4 for MIMO)
- L1M.UL.PUSCH.SINR.UEID — UL PUSCH SINR
- L1M.UL.SRS.RSRP.UEID — UL SRS RSRP (for UL channel estimation)

#### Scheduling KPIs
- CARR.ActiveUE.DL — Number of UEs scheduled in DL in reporting interval
- CARR.ActiveUE.UL — Number of UEs scheduled in UL
- SCHED.DL.MCS.Mean.UEID — Mean MCS assigned in DL (computed from MCS dist bins)
- SCHED.UL.MCS.Mean.UEID — Mean MCS assigned in UL

#### Handover / Mobility KPIs
- HO.ExeSucc.UEID — Handover execution successes
- HO.ExeAtt.UEID — Handover execution attempts
- HO.SuccRatio.UEID — Handover success ratio (ExeSucc / ExeAtt)

#### Derived / Computed KPIs (xApp-level, no OAI change needed)
- BLER.DL.UEID = TB.ErrTotalNbrDl.1 / TB.TotNbrDl.1
- Spectral_Efficiency.DL.UEID = DRB.PdcpSduBitRateDl / (RRU.PrbUsedDl * 180 kHz subcarrier)
- MCS.Dominant.DL.UEID = bin index of max(CARR.PDSCHMCSDist.BinN)
- SINR.Dominant.UEID = bin center of max(L1M.RS-SINR.BinN)
```

---

## SECTION 7 — xApp Code: Compute Derived KPIs from Existing Data

```
Given the following raw KPI CSV format collected by my Python xApp:
  timestamp_ms, ue_id, serving_cell_id, neighbor_cell_id, metric_name, metric_value

Write a Python class `KpiComputer` that:

1. Ingests rows from the CSV (or a live pandas DataFrame with the same schema).
2. Groups by (ue_id, timestamp_ms) to form per-UE snapshots.
3. Computes these derived metrics for each snapshot:

   a) DL_BLER = TB.ErrTotalNbrDl.1 / TB.TotNbrDl.1   (avoid div-by-zero)
   b) SINR_dB_serving = L3ServingSINR / 8.0
   c) SINR_dB_neighbor = L3NeighborSINR / 8.0
   d) RSRP_dBm = L1M.RSRP   (already in dBm, just rename)
   e) MCS_dominant_bin = argmax over [CARR.PDSCHMCSDist.Bin1..Bin6]
      with bin_to_mcs_range = {1:[0,3], 2:[4,7], 3:[8,11], 4:[12,15], 5:[16,19], 6:[20,28]}
   f) SINR_dominant_bin = argmax over [L1M.RS-SINR.Bin34..Bin127]
      with bin centers = {34:-7.25, 46:-5.75, 58:-4.25, 70:-2.75, 82:-1.25, 94:0.25, 127:1.75}
      NOTE: bin values in units of 1/8 dB per O-RAN spec
   g) Spectral_Efficiency_bps_Hz = (DRB.PdcpSduBitRateDl * 1000) / (RRU.PrbUsedDl * 180000)
      (converts kbps to bps, 180 kHz per PRB)
   h) PRB_Utilization_pct = (RRU.PrbUsedDl / 106) * 100   (adjust 106 for your bandwidth)

4. Returns a tidy DataFrame with columns:
   [timestamp_ms, ue_id, DL_BLER, SINR_dB_serving, SINR_dB_neighbor, RSRP_dBm,
    MCS_dominant_bin, MCS_dominant_range_label, SINR_dominant_dB,
    Spectral_Efficiency_bps_Hz, PRB_Utilization_pct]

5. Adds a method `plot_timeseries(ue_id)` using matplotlib that plots the 4 most
   important KPIs over time: DL throughput, BLER, SINR, PRB utilization.

Use pandas and numpy. Handle missing metrics gracefully (NaN, not crash).
```

---

## SECTION 8 — FlexRIC Crash Fix

```
My nearRT-RIC crashes with this assertion after my xApp disconnects:

  nearRT-RIC: /home/k2/flexric/src/ric/map_e2_node_sockaddr.c:154:
  find_map_e2_node_sad: Assertion `it != end && "E2 Node not found in the tree"' failed.
  Aborted (core dumped)

Context from the log:
- 5 gNBs connected (NB_IDs: 822083584, 838860800, 855638016, 872415232, 889192448)
- xApp (ID 7) disconnected via SCTP_SEND_FAILED
- RIC sent 5 SUBSCRIPTION DELETE REQUESTs
- Some gNBs sent SCTP_SHUTDOWN_EVENT before receiving the delete response
- The assertion fires in map_e2_node_sockaddr.c:154 during cleanup

Please:
1. Explain exactly what `find_map_e2_node_sad` does and why it asserts here.
2. Show the race condition: gNB SCTP disconnect vs. pending subscription delete.
3. Show the fix in map_e2_node_sockaddr.c to use `find` with a null-check instead
   of asserting.
4. Check if there is a related fix needed in the subscription cleanup path
   (e.g., skip delete requests for already-disconnected nodes).
5. Show the complete patch as a unified diff against the FlexRIC main branch.
```

---

## SECTION 9 — E2SM-KPM Subscription Audit

```
My iApp subscribes with RIC_REQ_IDs 1–5, one per gNB (5 gNBs in simulation).
All subscriptions use RAN_FUNC_ID 2 (ORAN-E2SM-KPM).

Please review my subscription configuration and answer:

1. Am I missing any important measurement IDs in my Action Definition?
   My current subscribed metrics (from the CSV) include:
   PDCP layer: DRB.PdcpSduVolumeDl_Filter, Tot.PdcpSduNbrDl, DRB.PdcpSduBitRateDl,
               DRB.PdcpSduDelayDl, DRB.EstabSucc.5QI, DRB.RelActNbr.5QI,
               DRB.PdcpPduNbrDl.Qos, QosFlow.PdcpPduVolumeDL_Filter
   RLC layer:  DRB.RlcSduDelayDl, DRB.BufferSize.Qos, DRB.UEThpDl
   MAC/PHY:    RRU.PrbUsedDl, TB.TotNbrDl.1, TB.TotNbrDlInitial.*,
               TB.ErrTotalNbrDl.1, CARR.PDSCHMCSDist.Bin*
   L1:         L1M.RSRP, L1M.RSSI, L1M.RS-SINR.Bin*, L3ServingSINR, L3NeighborSINR

2. What is the correct E2SM-KPM Granularity Period for a ~3-second reporting interval?
   (I see gaps of ~2.8–3.0 seconds between timestamp_ms values in my CSV.)

3. Is it correct to use UE ID type = gNB-DU for all metrics, or should some metrics
   (e.g., PDCP which lives at CU-UP) use a different UE ID type?

4. Show the complete corrected E2SM-KPM Action Definition structure in C (using the
   FlexRIC kpm_act_def_format_1_t struct) for a subscription that collects all the
   working metrics plus DRB.RlcSduDelayDl and DRB.BufferSize.Qos once fixed.
```

---

## SECTION 10 — Adding More Parameters to ns-O-RAN Simulation

```
I want to make my ns-O-RAN simulation more realistic and generate richer KPI data.
My current setup: 5 gNBs, 1 static UE, continuous DL iPerf stream.

As a senior network engineer, guide me to extend the simulation with:

1. MORE UEs: How to add 5–20 UEs with mixed traffic (video, web browsing, VoIP).
   Show the ns3 NodeContainer and LteHelper configuration lines.

2. UE MOBILITY: Add random waypoint mobility so UEs trigger handovers and generate
   non-zero DRB.RelActNbr, HO.ExeSucc, and varying SINR bins.
   Show the MobilityHelper configuration.

3. UL TRAFFIC: Add UL iPerf so I get UL KPIs (DRB.UEThpUl, RRU.PrbUsedUl).
   Show the UdpClientHelper or OnOffHelper setup for UL direction.

4. CHANNEL VARIATION: Configure a more realistic propagation model (e.g., 3GPP UMa)
   so RSRP and SINR vary across UEs and I see all MCS bins used.
   Show the propagation model configuration.

5. MULTIPLE QoS FLOWS: Add a second QoS flow (e.g., QCI 1 for VoIP + QCI 9 for data)
   per UE so DRB.BufferSize.Qos shows differentiated values per flow.

6. INTERFERENCE: Enable inter-cell interference (ICI) so neighbor SINR values become
   meaningful and L3NeighborSINR shows realistic negative values.

For each item: show the specific ns3 C++ code changes and the expected impact on the KPI CSV.
```

---

## Quick Reference: KPI Source Locations in OAI

| KPI | OAI Source File | Key Function |
|---|---|---|
| DRB.PdcpSduVolumeDl | `openair2/LAYER2/nr_pdcp/nr_pdcp_entity.c` | `nr_pdcp_entity_recv_pdu` |
| DRB.PdcpSduBitRateDl | `openair2/E2AP/RAN_FUNCTION/O-RAN/kpm_measurements.c` | `fill_kpm_measurement_record` |
| DRB.RlcSduDelayDl | `openair2/LAYER2/nr_rlc/nr_rlc_entity_am.c` | **NOT IMPLEMENTED** — needs patch |
| DRB.BufferSize.Qos | `openair2/LAYER2/nr_pdcp/nr_pdcp_entity.c` | **NOT IMPLEMENTED** — needs patch |
| RRU.PrbUsedDl | `openair2/PHY/NR_UE_TRANSPORT/` or MAC scheduler | `nr_schedule_ue_spec` |
| L1M.RSRP / RSSI | `openair2/RRC/NR/rrc_gNB_radio_bearers.c` or PHY | PHY measurement callback |
| L3ServingSINR | `openair2/RRC/NR/` | `nr_rrc_reconfiguration_ind` |
| TB.TotNbrDl | `openair2/LAYER2/NR_MAC_gNB/` | `nr_schedule_dlsch` |
| CARR.PDSCHMCSDist | `openair2/LAYER2/NR_MAC_gNB/` | `nr_compute_mcs` |

---

*Generated for FlexRIC + ns-O-RAN KPI debugging session.*
*Measurement data: 2103 rows, 35 unique KPIs, 1 UE (ID: 808464432), 5 gNBs (PLMN 131.313).*
*SINR observed: ~12 dB serving, ~−1.5 dB neighbor.*
*Dominant modulation: 64QAM (MCS Bin6 = 66% of samples).*
