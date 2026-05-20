# Gemini Code Assist — Agent Mode Instructions
# FlexRIC + ns-O-RAN + NS-3 C++ Library Modification Guide

---

## STEP 1 — PASTE THIS FIRST (Agent Persona & File Reading)

```
You are a senior C++ software engineer and O-RAN/5G NR expert.

Your specializations:
- NS-3 (Network Simulator 3) C++ framework and module development
- ns-O-RAN: the NS-3 module that connects ns-3 simulations to a near-RT RIC via E2AP
- FlexRIC: OpenAirInterface near-RT RIC (nearRT-RIC, xApps, iApps, E2SM-KPM, E2SM-RC)
- OAI (OpenAirInterface5G): gNB L1/L2/L3 C++ implementation
- E2SM-KPM v2.0/v3.0, E2SM-RC, E2AP ASN.1 encoding/decoding
- Meson, CMake, and autotools build systems

BEFORE ANSWERING:
1. Scan the entire workspace file tree using your file tools.
2. Read every .md file in the workspace — they contain KPI analysis, zero-value bug
   reports, fix instructions, and new KPI requirements.
3. Identify all C, C++, CMakeLists.txt, meson.build, and wscript files present.
4. Build a mental map of the project structure before suggesting any changes.
5. Always produce changes as unified diffs that can be applied with `patch -p1`.
```

---

## STEP 2 — FULL LIBRARY MAP (Give This to Gemini So It Knows All Paths)

```
Here is the complete library and source layout for my FlexRIC + ns-O-RAN project.
Use these paths when reading or modifying files.

=======================================================================
A. FLEXRIC — near-RT RIC (C language, Meson build)
=======================================================================
Root: ~/flexric/

Key directories:
  src/ric/                        — nearRT-RIC core (E2AP, task manager, node map)
  src/xApp/                       — xApp SDK (C and Python bindings)
  src/sm/                         — Service Models (KPM, RC, MAC, RLC, PDCP, SLICE, GTP)
  src/sm/kpm_sm/                  — E2SM-KPM service model implementation
  src/sm/kpm_sm/kpm_dec/          — KPM ASN.1 decoder
  src/sm/kpm_sm/kpm_enc/          — KPM ASN.1 encoder
  src/sm/kpm_sm/kpm_common/       — KPM data structures
  src/sm/rc_sm/                   — E2SM-RC service model
  src/util/                       — Utilities (logging, time, byte arrays)
  src/lib/e2ap/                   — E2AP protocol (setup, subscription, indication)
  src/agent/                      — E2 agent (used by OAI/ns-O-RAN side)
  examples/ric/                   — nearRT-RIC executable
  examples/xApp/c/monitor/        — C xApp examples
  examples/xApp/python/           — Python xApp examples

Critical files:
  src/ric/map_e2_node_sockaddr.c  — E2 node registry (has the assert crash bug)
  src/sm/kpm_sm/kpm_common/kpm_data_ie_internal.h  — KPM measurement structs
  src/sm/kpm_sm/kpm_enc/kpm_enc_generic.c           — KPM indication encoder
  src/sm/kpm_sm/kpm_dec/kpm_dec_generic.c           — KPM indication decoder

Build:
  cd ~/flexric && mkdir build && cd build
  cmake .. -DKPM_VERSION=KPM_V2_03 -DXAPP_DB=SQLITE_XAPP
  make -j$(nproc)

=======================================================================
B. ns-O-RAN — NS-3 module for O-RAN (C++, waf/cmake build)
=======================================================================
Root: ~/ns-o-ran-flexric/   (or ~/ns3/contrib/oran-interface/)

Key directories:
  model/                          — Core E2AP/E2SM models
    e2ap/                         — E2AP message handling (setup, sub, indication)
    kpm/                          — E2SM-KPM measurement collection
      kpm-indication.cc/.h        — KPM indication builder
      kpm-function-description.cc — RAN function description
    rc/                           — E2SM-RC control messages
  helper/                         — NS-3 helper classes
    oran-helper.cc/.h             — Main helper to attach E2 agent to gNB node
    e2-termination.cc/.h          — E2 connection handling
  examples/                       — Simulation scripts using ns-O-RAN

Critical files for KPI modification:
  model/kpm/kpm-indication.cc     — WHERE KPI VALUES ARE FILLED IN
  model/kpm/kpm-function-description.cc — WHERE SUPPORTED MEASUREMENTS ARE DECLARED
  helper/oran-helper.cc           — WHERE SUBSCRIPTIONS ARE PROCESSED
  model/e2ap/e2ap-header.cc       — E2AP framing

Build (inside ns-3 root):
  ./waf configure --enable-examples
  ./waf build

=======================================================================
C. NS-3 — Core simulator (C++, waf or cmake)
=======================================================================
Root: ~/ns-allinone-3.XX/ns-3.XX/   or   ~/ns3/

Key modules relevant to 5G NR / LTE:
  src/lte/                        — LTE module (used as base for NR in some versions)
  contrib/nr/                     — 5G NR module (ns3-mmwave or CTTC NR)
    model/
      nr-phy.cc/.h                — PHY layer (SINR, CQI, MCS computation)
      nr-mac-scheduler*.cc        — MAC scheduler (PRB allocation, MCS selection)
      nr-rlc-am.cc/.h             — RLC AM (buffer, SDU delay measurement)
      nr-rlc-um.cc/.h             — RLC UM
      nr-pdcp.cc/.h               — PDCP layer (SDU volume, bit rate)
      nr-gnb-net-device.cc        — gNB net device (aggregates all layers)
      nr-ue-net-device.cc         — UE net device
    helper/
      nr-helper.cc/.h             — NR simulation setup helper
      nr-point-to-point-epc-helper.cc — EPC setup

Key measurement collection points in NR module:
  nr-mac-scheduler-tdma.cc        — MCS assignment per UE → feeds CARR.PDSCHMCSDist
  nr-phy.cc → GenerateDlCqiReport — CQI/SINR reports → feeds L1M.RS-SINR, L1M.RSRP
  nr-rlc-am.cc → DoTransmitPdcpPdu — SDU enqueue → start RLC delay timer
  nr-rlc-am.cc → DoNotifyTxOpportunity — SDU dequeue → stop RLC delay timer
  nr-pdcp.cc → DoReceivePdu       — PDCP SDU volume counting

Build:
  ./waf configure --enable-modules=nr,oran-interface
  ./waf build -j$(nproc)

=======================================================================
D. KPM MEASUREMENT BRIDGE (ns-O-RAN ↔ NS-3 NR module)
=======================================================================
This is where NS-3 NR counters are read and packed into E2SM-KPM Indication messages.

File: ns-o-ran/model/kpm/kpm-indication.cc

The function that fills measurement values is typically:
  KpmIndication::FillPmContainerValues()
  or
  OranInterface::BuildKpmIndicationReport()

This is the PRIMARY FILE TO MODIFY when adding or fixing KPIs.
Every KPI zero-value bug traces back to a missing or wrong counter read here.
```

---

## STEP 3 — PROMPT: Fix Zero-Value KPIs by Modifying Source Files

```
Using the library map above, fix the following KPIs that are always reporting 0
in my FlexRIC + ns-O-RAN setup.

For EACH fix:
1. Open the relevant file listed in the library map.
2. Find the exact location where the KPI value is written.
3. Show me the current broken code (the line that writes 0 or leaves it unset).
4. Write the corrected code that computes and fills the real value.
5. Output a unified diff I can apply with: patch -p1 < fix.patch

---

FIX 1: DRB.RlcSduDelayDl.UEID (always 0)

Problem: The RLC SDU sojourn time (time from PDCP→RLC handoff until MAC transmission)
is never measured. The counter is declared but the timestamps are never recorded.

Files to modify:
  PRIMARY:   ns-o-ran/model/kpm/kpm-indication.cc  — read the delay counter
  SECONDARY: ns3/contrib/nr/model/nr-rlc-am.cc     — add timestamp on SDU enqueue
  SECONDARY: ns3/contrib/nr/model/nr-rlc-am.cc     — compute delay on SDU dequeue

Expected fix:
  a) In nr-rlc-am.cc DoTransmitPdcpPdu(): record sdu->m_enqueueTime = Simulator::Now()
  b) In nr-rlc-am.cc DoNotifyTxOpportunity(): when last segment sent,
     accumulate: m_rlcSduDelaySum += (Simulator::Now() - sdu->m_enqueueTime)
                 m_rlcSduDelayCount++
  c) In kpm-indication.cc: read m_rlcSduDelaySum / m_rlcSduDelayCount and write to
     the DRB.RlcSduDelayDl measurement record. Reset counters after reading.

---

FIX 2: DRB.BufferSize.Qos.UEID (always 0)

Problem: The DL PDCP/RLC buffer size per QoS flow is never read from the NS-3
data structures. The measurement slot exists in the KPM indication but is left at 0.

Files to modify:
  PRIMARY:   ns-o-ran/model/kpm/kpm-indication.cc  — read buffer size
  SECONDARY: ns3/contrib/nr/model/nr-rlc-am.cc     — expose buffer size accessor

Expected fix:
  a) In nr-rlc-am.cc: add public method GetTxBufferSizeBytes() that returns
     the sum of all SDU sizes currently in the transmission buffer.
  b) In kpm-indication.cc: call GetTxBufferSizeBytes() on the RLC entity for
     each DRB and write to DRB.BufferSize.Qos measurement record.

---

FIX 3: DRB.RelActNbr.5QI.UEID (always 0)

Problem: This counter increments only when a DRB is actively released.
In a static UE test with continuous traffic this is correctly 0.
To make it non-zero, a DRB release must be triggered in the simulation.

Files to modify:
  ns3/scratch/your_simulation_script.cc  — add UE disconnect event

Expected fix — add to simulation script:
  Simulator::Schedule(Seconds(30.0), &EpcHelper::DeActivateEpsBearer,
                      epcHelper, ueNetDev.Get(0), ueLteNetDev, bearerId);
  This triggers a DRB release at t=30s and increments the counter.
```

---

## STEP 4 — PROMPT: Add New KPIs to ns-O-RAN KPM Indication

```
I want to add the following new KPIs to my ns-O-RAN E2SM-KPM reports.
For each KPI:
1. Locate the raw counter in the NS-3 NR module source files.
2. Add a public getter method if one does not exist.
3. Modify ns-o-ran/model/kpm/kpm-indication.cc to read the counter and
   add a new measurement record to the PM Container.
4. Modify ns-o-ran/model/kpm/kpm-function-description.cc to declare the
   new measurement as a supported KPI in the RAN Function Description.
5. Show the complete patch as a unified diff.

NEW KPIs TO ADD:

--- UL Direction ---
DRB.PdcpSduVolumeUl_Filter.UEID
  Formula: sum of PDCP UL SDU sizes (bytes) in reporting interval
  NS-3 source: nr-pdcp.cc, method: DoReceivePduFromAbove() — count m_txSduBytes

DRB.UEThpUl.UEID
  Formula: (UL bytes delivered to MAC * 8) / T_report_ms  [kbps]
  NS-3 source: nr-mac-scheduler or nr-rlc-am.cc UL path

RRU.PrbUsedUl.UEID
  Formula: number of UL PRBs allocated to this UE in the interval
  NS-3 source: nr-mac-scheduler-tdma.cc — UL scheduling decision

--- Radio Quality ---
L1M.DL.CQI.UEID
  Formula: CQI value (0–15) reported by UE via PUCCH/PUSCH
  NS-3 source: nr-phy.cc → GenerateDlCqiReport() → m_wbCqi

L1M.DL.RI.UEID
  Formula: Rank Indicator (1 for SISO, 2–4 for MIMO)
  NS-3 source: nr-phy.cc → GetRiFromCqi() or equivalent

L1M.UL.PUSCH.SINR.UEID
  Formula: measured UL SINR at gNB PHY in dB
  NS-3 source: nr-gnb-phy.cc → ComputeUlSinr()

--- Derived (compute in kpm-indication.cc, no new NS-3 instrumentation needed) ---
BLER.DL.UEID
  Formula: TB.ErrTotalNbrDl.1 / TB.TotNbrDl.1
  Source: divide two already-collected counters

Spectral_Efficiency.DL.UEID
  Formula: (DRB.PdcpSduBitRateDl * 1000) / (RRU.PrbUsedDl * 180000)  [bps/Hz]
  Source: divide two already-collected counters
```

---

## STEP 5 — PROMPT: Modify the E2SM-KPM Subscription in FlexRIC iApp

```
My FlexRIC iApp currently subscribes with a fixed list of measurements.
I need to update the subscription Action Definition to include the new KPIs.

Files to modify:
  ~/flexric/examples/xApp/c/monitor/xapp_kpm_moni.c
  OR
  ~/flexric/src/xApp/e42_xapp.c  (if using the iApp interface)

Task:
1. Open the file that builds the kpm_act_def_format_1_t struct.
2. Show the current measurement_info_list entries.
3. Add new entries for:
   - DRB.RlcSduDelayDl.UEID
   - DRB.BufferSize.Qos.UEID
   - DRB.PdcpSduVolumeUl_Filter.UEID
   - DRB.UEThpUl.UEID
   - RRU.PrbUsedUl.UEID
   - L1M.DL.CQI.UEID
   - L1M.DL.RI.UEID
   - BLER.DL.UEID
4. Each new entry needs: meas_type.name (string), label_info_lst (NO_LABEL or 5QI).
5. Show the complete updated struct initialization code.
6. Show the patch as a unified diff.

Also update the KPM decoder/handler to print and store the new metrics:
  ~/flexric/examples/xApp/c/monitor/xapp_kpm_moni.c
  Find the sm_cb_kpm() callback and add cases for the new metric names.
```

---

## STEP 6 — PROMPT: Fix the FlexRIC nearRT-RIC Assertion Crash

```
My nearRT-RIC crashes with:
  map_e2_node_sockaddr.c:154: find_map_e2_node_sad:
  Assertion `it != end && "E2 Node not found in the tree"' failed.

File to fix: ~/flexric/src/ric/map_e2_node_sockaddr.c

Task:
1. Open map_e2_node_sockaddr.c and read the find_map_e2_node_sad() function.
2. Find line 154 — show the current assert statement.
3. Replace the assert with a null-check that returns NULL and logs a warning:
     if (it == end) {
       fprintf(stderr, "[WARN] E2 Node not found in sockaddr map — already disconnected\n");
       return NULL;
     }
4. Find ALL callers of find_map_e2_node_sad() in the codebase (grep the src/ folder).
5. For each caller, add a null-check on the return value before using it.
6. Show the complete patch as a unified diff.
7. Also check src/ric/near_ric.c for the subscription cleanup path —
   if a subscription delete is sent to an already-disconnected node,
   add a guard to skip the send.
```

---

## STEP 7 — PROMPT: Build System — Compile After Changes

```
After making the above code changes, help me recompile correctly.

For FlexRIC (Meson/CMake build):
  cd ~/flexric/build
  cmake .. -DKPM_VERSION=KPM_V2_03 -DXAPP_DB=SQLITE_XAPP -DCMAKE_BUILD_TYPE=Debug
  make -j$(nproc) 2>&1 | tee build.log
  grep -E "error:|warning:" build.log | head -50

For ns-O-RAN inside NS-3 (waf build):
  cd ~/ns-allinone-3.XX/ns-3.XX
  ./waf configure --enable-examples --enable-logs
  ./waf build --targets=ns3-oran-interface 2>&1 | tee ns3_build.log
  grep -E "error:|warning:" ns3_build.log | head -50

If build errors occur:
1. Show me the first 5 errors only.
2. For each error: identify the file, line, and the exact fix needed.
3. Apply the fix and show the diff.
4. Do not show me warnings unless they are -Werror promoted to errors.

After a successful build, run a quick smoke test:
  cd ~/flexric/build/examples/ric && ./nearRT-RIC &
  sleep 2
  cd ~/ns-allinone-3.XX/ns-3.XX && ./waf --run "scratch/my_simulation --simTime=10"
  Check that new KPIs appear in the xApp output with non-zero values.
```

---

## STEP 8 — PROMPT: Full NS-3 Simulation Script with All KPIs Active

```
Write me a complete NS-3 simulation script (C++) that:

1. Creates 1 gNB and 3 UEs using the NR module (CTTC nr or mmwave).
2. Uses the 3GPP UMa propagation model so SINR varies per UE.
3. Adds ns-O-RAN oran-interface module to connect gNB to FlexRIC nearRT-RIC.
4. Configures mobility: 2 static UEs + 1 mobile UE (RandomWaypointMobilityModel)
   so we get handovers and varying SINR.
5. Adds both DL and UL traffic:
     DL: OnOffHelper to each UE at 5 Mbps (video stream simulation)
     UL: OnOffHelper from each UE at 500 kbps (VoIP simulation)
6. Sets simulation time to 60 seconds.
7. Enables the following NS-3 logging components:
     NS_LOG="OranInterface=info:KpmIndication=info:NrMacScheduler=warn"
8. Saves all KPM indications to a CSV file: all_kpis_output.csv with columns:
     timestamp_ms, ue_id, serving_cell_id, neighbor_cell_id, metric_name, metric_value

The script should be saved as: scratch/nsoran_full_kpi_test.cc

Also provide the run command:
  ./waf --run "scratch/nsoran_full_kpi_test \
    --RicIp=127.0.0.1 \
    --RicPort=36421 \
    --simTime=60 \
    --nUes=3 \
    --bandwidth=40e6"
```

---

## STEP 9 — PROMPT: Python xApp to Collect, Compute & Store All KPIs

```
Write a Python xApp for FlexRIC that:

1. Connects to nearRT-RIC at 127.0.0.1:36422 using the FlexRIC Python SDK
   (import flexric or use the ctypes wrapper from ~/flexric/src/xApp/python/).
2. Subscribes to E2SM-KPM on all connected E2 nodes with a 3-second granularity.
3. Requests ALL of these measurements in the Action Definition:
   PDCP: DRB.PdcpSduVolumeDl_Filter, Tot.PdcpSduNbrDl, DRB.PdcpSduBitRateDl,
         DRB.PdcpSduDelayDl, DRB.EstabSucc.5QI, DRB.RelActNbr.5QI,
         DRB.PdcpPduNbrDl.Qos, QosFlow.PdcpPduVolumeDL_Filter,
         DRB.PdcpSduVolumeUl_Filter (NEW), DRB.UEThpUl (NEW)
   RLC:  DRB.RlcSduDelayDl, DRB.BufferSize.Qos
   MAC:  RRU.PrbUsedDl, RRU.PrbUsedUl (NEW),
         TB.TotNbrDl.1, TB.TotNbrDlInitial.UEID,
         TB.TotNbrDlInitial.64Qam, TB.TotNbrDlInitial.16Qam, TB.TotNbrDlInitial.Qpsk,
         TB.ErrTotalNbrDl.1, CARR.PDSCHMCSDist.Bin1..Bin6
   PHY:  L1M.RSRP, L1M.RSSI, L1M.RS-SINR.Bin34..Bin127,
         L3ServingSINR, L3NeighborSINR, L1M.DL.CQI (NEW), L1M.DL.RI (NEW)

4. On each KPM Indication received:
   a) Parse all measurement records.
   b) Append raw rows to: all_kpis_live.csv
   c) Compute derived KPIs per UE:
        BLER_DL = TB.ErrTotalNbrDl.1 / TB.TotNbrDl.1
        SINR_serving_dB = L3ServingSINR / 8.0
        Spectral_Eff = (DRB.PdcpSduBitRateDl * 1000) / (RRU.PrbUsedDl * 180000)
        PRB_util_pct = (RRU.PrbUsedDl / 106) * 100
   d) Print a live summary table to terminal every 5 seconds.

5. Handles graceful shutdown on SIGINT (Ctrl+C).
6. Saves final summary statistics to: kpi_summary.json

Save the script as: ~/flexric/examples/xApp/python/kpi_collector.py

Also show the run command:
  cd ~/flexric && python3 examples/xApp/python/kpi_collector.py \
    --ric-ip 127.0.0.1 --ric-port 36422 --output ./kpi_data/
```

---

## QUICK REFERENCE — Files to Modify for Each KPI Fix

| KPI | File | Function | Change Needed |
|---|---|---|---|
| DRB.RlcSduDelayDl | `nr-rlc-am.cc` | `DoTransmitPdcpPdu` | Add enqueue timestamp |
| DRB.RlcSduDelayDl | `nr-rlc-am.cc` | `DoNotifyTxOpportunity` | Compute sojourn time |
| DRB.RlcSduDelayDl | `kpm-indication.cc` | `FillPmContainerValues` | Read delay accumulator |
| DRB.BufferSize.Qos | `nr-rlc-am.cc` | New getter | `GetTxBufferSizeBytes()` |
| DRB.BufferSize.Qos | `kpm-indication.cc` | `FillPmContainerValues` | Call getter, write value |
| DRB.RelActNbr.5QI | `simulation_script.cc` | `main()` | Schedule DRB release event |
| DRB.UEThpUl | `nr-rlc-am.cc` (UL) | UL SDU counter | Add UL bytes accumulator |
| L1M.DL.CQI | `nr-phy.cc` | `GenerateDlCqiReport` | Expose CQI via getter |
| RAN Func Desc | `kpm-function-description.cc` | `BuildRanFunctionDescription` | Add new measurement names |
| FlexRIC crash | `map_e2_node_sockaddr.c` | `find_map_e2_node_sad` | Replace assert with null-check |
| Subscription | `xapp_kpm_moni.c` | `kpm_act_def_format_1` | Add new meas_info entries |

---

## STEP 10 — FINAL CHECK PROMPT (Run After All Changes)

```
All code changes have been applied. Please do a final review:

1. Run: grep -rn "DRB.RlcSduDelayDl" ~/flexric/src/ ~/ns-o-ran/model/
   Confirm the metric name string matches exactly in both FlexRIC and ns-O-RAN.

2. Run: grep -rn "DRB.BufferSize" ~/flexric/src/ ~/ns-o-ran/model/
   Same check.

3. Run: grep -rn "assert" ~/flexric/src/ric/map_e2_node_sockaddr.c
   Confirm the assert has been removed.

4. Run: grep -rn "GetTxBufferSizeBytes\|m_rlcSduDelaySum" \
         ~/ns-allinone-3.XX/ns-3.XX/contrib/nr/model/nr-rlc-am.cc
   Confirm new instrumentation is present.

5. Check the build logs for any -Werror failures related to new code.

6. Run the simulation for 10 seconds and show me the first 20 lines of all_kpis_live.csv.
   Confirm DRB.RlcSduDelayDl and DRB.BufferSize.Qos are now non-zero.

If any check fails, show the exact error and fix it before finishing.
```

---

*This file covers: FlexRIC (src/), ns-O-RAN (model/kpm/), NS-3 NR module (contrib/nr/),*
*E2SM-KPM subscription structs, Python xApp SDK, CMake/waf build systems.*
*Apply changes in order: NS-3 NR module → ns-O-RAN KPM bridge → FlexRIC subscription → xApp.*
