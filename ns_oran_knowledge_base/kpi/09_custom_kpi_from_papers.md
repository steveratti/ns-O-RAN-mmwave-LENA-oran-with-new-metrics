# Gemini Code Assist — Custom KPI Addition Guide
# ns-O-RAN + FlexRIC | Based on Xavier et al. ICC 2023 & SSRN Dataset Paper

---

## SOURCE REFERENCES

| # | Paper | KPIs Covered |
|---|---|---|
| P1 | Xavier et al., *ML-based Early Attack Detection Using Open RAN Intelligent Controller*, IEEE ICC 2023 | cqi, mcs, pusch_sinr, pucch_sinr, brate, pkt_ok, pkt_nok |
| P2 | Xavier et al., *Securing Mobile Networks: Open RAN Performance Measurement Dataset with User Mobility Patterns*, SSRN 2024 | Full 30-feature dataset — PHY + MAC + Extrinsic |
| R1 | Orange-OpenSource/ns-O-RAN-flexric, GitHub | E2SM-KPM bridge between NS-3 NR and FlexRIC |

---

## SECTION 1 — COMPLETE KPI LIST FROM THE TWO PAPERS

### PHY Layer KPIs (from Papers P1 + P2)

| Paper Feature Name | Direction | Range | Description | E2SM-KPM Equivalent |
|---|---|---|---|---|
| `cqi` | DL | 0–15 | Channel Quality Indicator — UE reports to BS | `L1M.DL.CQI.UEID` |
| `phy_dl_mcs` | DL | 0–28 | DL Modulation & Coding Scheme assigned by scheduler | `CARR.PDSCHMCSDist.BinN.UEID` *(histogram, already in ns-O-RAN)* |
| `phy_ul_mcs` | UL | 0–28 | UL Modulation & Coding Scheme | `CARR.ULSCHMCSDist.BinN.UEID` *(NOT in ns-O-RAN yet)* |
| `phy_ul_pusch_sinr` | UL | 0–120 | UL PUSCH Signal-to-Interference-plus-Noise Ratio | `L1M.UL.PUSCH.SINR.UEID` *(NOT in ns-O-RAN yet)* |
| `phy_ul_pucch_sinr` | UL | 0–120 | UL PUCCH Signal-to-Interference-plus-Noise Ratio | `L1M.UL.PUCCH.SINR.UEID` *(NOT in ns-O-RAN yet)* |
| `phy_ul_pusch_rssi` | UL | −120–0 dBm | UL PUSCH Received Signal Strength Indicator | `L1M.UL.PUSCH.RSSI.UEID` *(NOT in ns-O-RAN yet)* |
| `phy_ul_pucch_rssi` | UL | −120–0 dBm | UL PUCCH Received Signal Strength Indicator | `L1M.UL.PUCCH.RSSI.UEID` *(NOT in ns-O-RAN yet)* |
| `phy_ul_n_samples_pucch` | UL | count | Number of PUCCH measurement samples | `L1M.UL.PUCCH.NSamples.UEID` *(custom)* |
| `phy_ul_pucch_ni` | UL | — | Numerology Indicator for PUCCH subcarrier spacing | `L1M.UL.PUCCH.NI.UEID` *(custom)* |
| `phy_ul_pusch_tpc` | UL | — | Transmit Power Control for PUSCH | `L1M.UL.PUSCH.TPC.UEID` *(custom)* |
| `phy_ul_pucch_tpc` | DL | — | Transmit Power Control for PUCCH | `L1M.DL.PUCCH.TPC.UEID` *(custom)* |
| `phy_dl_n_samples` | DL | count | Number of DL measurement samples per interval | `L1M.DL.NSamples.UEID` *(custom)* |

### MAC Layer KPIs (from Papers P1 + P2)

| Paper Feature Name | Direction | Range | Description | E2SM-KPM Equivalent |
|---|---|---|---|---|
| `mac_dl_brate` | DL | bps | DL MAC bitrate | `DRB.PdcpSduBitRateDl.UEID` *(already in ns-O-RAN)* |
| `mac_ul_brate` | UL | bps | UL MAC bitrate | `DRB.PdcpSduBitRateUl.UEID` *(NOT in ns-O-RAN yet)* |
| `mac_dl_ok` | DL | count | DL packets successfully delivered | `Tot.PdcpSduNbrDl.UEID` *(already in ns-O-RAN)* |
| `mac_ul_ok` | UL | count | UL packets successfully delivered | `Tot.PdcpSduNbrUl.UEID` *(NOT in ns-O-RAN yet)* |
| `mac_dl_nok` | DL | count | DL packets dropped / errored | `TB.ErrTotalNbrDl.1.UEID` *(already in ns-O-RAN)* |
| `mac_ul_nok` | UL | count | UL packets dropped / errored | `TB.ErrTotalNbrUl.1.UEID` *(NOT in ns-O-RAN yet)* |
| `mac_ul_bsr` | UL | 0–31 | Buffer Status Report index — UL buffer fullness | `MAC.UL.BSR.UEID` *(NOT in ns-O-RAN yet)* |
| `mac_dl_buffer` | DL | bytes | DL RLC/PDCP buffer occupancy | `DRB.BufferSize.Qos.UEID` *(in ns-O-RAN but always 0 — BUG)* |
| `mac_dl_ri` | DL | 1–4 | Rank Indicator — number of MIMO spatial streams | `L1M.DL.RI.UEID` *(NOT in ns-O-RAN yet)* |
| `mac_dl_pmi` | DL | — | Precoding Matrix Indicator (MIMO precoder selection) | `L1M.DL.PMI.UEID` *(NOT in ns-O-RAN yet)* |
| `mac_dl_cqi_offset` | DL | — | CQI offset for link adaptation | `L1M.DL.CQIOffset.UEID` *(custom)* |
| `mac_ul_snr_offset` | UL | — | SNR offset for UL link adaptation | `L1M.UL.SNROffset.UEID` *(custom)* |
| `mac_phr` | UL | −23–+40 dB | Power Headroom Report — UE transmit power margin | `MAC.UL.PHR.UEID` *(NOT in ns-O-RAN yet)* |
| `mac_nof_tti` | Both | count | Number of Transmission Time Intervals in reporting period | `MAC.NofTTI.UEID` *(NOT in ns-O-RAN yet)* |

### Extrinsic / Context Features (from Paper P2)

| Paper Feature Name | Description | How to Add |
|---|---|---|
| `rnti` | Temporary UE connection ID (changes per session) | Already in UE ID field of E2SM-KPM |
| `n_ues` | Number of UEs connected to BS at measurement time | `RRU.ActiveUEDl` cell-level KPI |
| `user_id` | Unique UE identifier (permanent) | Already in ue_id field of CSV |
| `timestamp` | Measurement timestamp in microseconds | Already in timestamp_ms field |
| `mob_pattern` | UE mobility class (static/pedestrian/car/bus/train) | Add as simulation metadata, not KPI |
| `label` | Traffic class (benign/attack type) | xApp-level label, not KPI |

---

## SECTION 2 — KPIs THAT CAN BE ADDED TO ns-O-RAN-flexric

### Priority 1: HIGH VALUE — Add These First (Needed for Attack Detection)

These are in the papers and directly useful for ML-based traffic classification:

| KPI Name | Why Critical | Status |
|---|---|---|
| `DRB.PdcpSduBitRateUl.UEID` | UL throughput spike = DoS flood indicator | **NOT IN ns-O-RAN** |
| `Tot.PdcpSduNbrUl.UEID` | UL packet count = detects packet flood attacks | **NOT IN ns-O-RAN** |
| `TB.ErrTotalNbrUl.1.UEID` | UL packet error rate spike = interference/attack | **NOT IN ns-O-RAN** |
| `MAC.UL.BSR.UEID` | Buffer overflow = early DoS indicator | **NOT IN ns-O-RAN** |
| `DRB.BufferSize.Qos.UEID` | DL buffer size = congestion detection | **IN ns-O-RAN but always 0 (BUG)** |
| `L1M.DL.CQI.UEID` | CQI drop = channel degradation during attack | **NOT IN ns-O-RAN** |
| `L1M.UL.PUSCH.SINR.UEID` | UL SINR = interference from attack traffic | **NOT IN ns-O-RAN** |
| `MAC.UL.PHR.UEID` | Power headroom = UE transmit behavior change | **NOT IN ns-O-RAN** |

### Priority 2: MEDIUM VALUE — Add for Rich Dataset

| KPI Name | Why Useful | Status |
|---|---|---|
| `L1M.DL.RI.UEID` | MIMO rank — spatial multiplexing quality | **NOT IN ns-O-RAN** |
| `L1M.UL.PUCCH.SINR.UEID` | UL control channel quality | **NOT IN ns-O-RAN** |
| `L1M.UL.PUSCH.RSSI.UEID` | UL received power level | **NOT IN ns-O-RAN** |
| `RRU.PrbUsedUl.UEID` | UL PRB utilization per UE | **NOT IN ns-O-RAN** |
| `TB.TotNbrUlInitial.UEID` | Total UL transport blocks | **NOT IN ns-O-RAN** |
| `MAC.NofTTI.UEID` | TTI count normalizes other counters | **NOT IN ns-O-RAN** |
| `RRU.ActiveUEDl` | Number of scheduled UEs (cell-level) | **NOT IN ns-O-RAN** |

### Priority 3: ALREADY WORKING (Verify These Match Paper Features)

| Paper Feature | ns-O-RAN KPI | Status |
|---|---|---|
| `cqi` | `L1M.RS-SINR.BinN.UEID` (histogram proxy) | Working but binned — add raw CQI |
| `phy_dl_mcs` | `CARR.PDSCHMCSDist.BinN.UEID` | Working (histogram) |
| `mac_dl_brate` | `DRB.PdcpSduBitRateDl.UEID` | Working |
| `mac_dl_ok` | `Tot.PdcpSduNbrDl.UEID` | Working |
| `mac_dl_nok` | `TB.ErrTotalNbrDl.1.UEID` | Working |
| `pusch_sinr` (DL proxy) | `L3ServingSINR` | Working but UL not covered |
| `buffer` (DL) | `DRB.BufferSize.Qos.UEID` | **Always 0 — needs fix** |

---

## SECTION 3 — GEMINI AGENT INSTRUCTIONS: ADD ALL MISSING KPIs

```
You are a senior C++ engineer and O-RAN expert.

READ ALL .md FILES in this workspace first, then do the following tasks in order.

The target repository is: Orange-OpenSource/ns-O-RAN-flexric
The NS-3 NR module path: contrib/nr/model/
The KPM bridge file:     contrib/oran-interface/model/kpm/kpm-indication.cc
The RAN function desc:   contrib/oran-interface/model/kpm/kpm-function-description.cc

For EVERY KPI listed below:
  a) Find the raw counter in the NS-3 NR C++ source code
  b) Add a public getter if needed
  c) Add the metric to kpm-indication.cc FillPmContainerValues()
  d) Register it in kpm-function-description.cc
  e) Output a unified diff

Produce ALL diffs in one response, grouped by KPI priority.
```

---

## SECTION 4 — DETAILED FIX INSTRUCTIONS PER KPI

### FIX A: DRB.PdcpSduBitRateUl.UEID — UL PDCP Bit Rate

```
Paper reference: mac_ul_brate (Papers P1 + P2)
3GPP reference: TS 28.552 Section 5.1.1.2.2
Formula: (UL PDCP SDU bytes * 8) / T_report_ms  [kbps]

NS-3 NR source file: contrib/nr/model/nr-pdcp.cc
Counter location: nr-pdcp.cc → DoTransmitPdcpSdu() — UL SDU reception from RLC
Counter to add:
  m_txSduBytesUl += packet->GetSize();  // add per-SDU UL byte counter

KPM bridge: kpm-indication.cc
Add to FillPmContainerValues():
  double ulBitRate = (m_pdcpStats->GetTxBytesUl(rnti) * 8.0) / reportingPeriodMs;
  AddMeasRecord(pmContainer, "DRB.PdcpSduBitRateUl.UEID", ulBitRate);

E2SM-KPM subscription entry:
  meas_type.name = "DRB.PdcpSduBitRateUl.UEID";
  label_info = NO_LABEL;
```

### FIX B: MAC.UL.BSR.UEID — Buffer Status Report

```
Paper reference: mac_ul_bsr (Paper P2, Table 2, range 0-31)
Description: UL Buffer Status Report index — indicates how full UE UL buffer is.
             Critical for detecting DoS attacks: BSR spikes when UE sends massive data.
3GPP reference: TS 38.321 Section 6.1.3.1

NS-3 NR source file: contrib/nr/model/nr-mac-scheduler-ns3.cc or nr-ue-mac.cc
Counter location: The BSR is reported by the UE via MAC CE (Control Element)
  Find: NrMacShortBsrCe or NrMacLongBsrCe handling in nr-gnb-mac.cc
  Add accumulator: m_lastBsrValue[rnti] = bsrValue;

KPM bridge: kpm-indication.cc
Add to FillPmContainerValues():
  uint8_t bsr = m_macStats->GetLastBsr(rnti);
  AddMeasRecord(pmContainer, "MAC.UL.BSR.UEID", (double)bsr);

E2SM-KPM subscription entry:
  meas_type.name = "MAC.UL.BSR.UEID";
  label_info = NO_LABEL;
```

### FIX C: MAC.UL.PHR.UEID — Power Headroom Report

```
Paper reference: mac_phr (Paper P2, Table 2, range -23 to +40 dB)
Description: UE reports available transmit power margin.
             Negative = UE transmitting at max power (bad channel or attack).
             High positive = UE has lots of power headroom (good conditions).
3GPP reference: TS 38.321 Section 6.1.3.8

NS-3 NR source file: contrib/nr/model/nr-ue-mac.cc
Counter location: Find PHR MAC CE generation in nr-ue-mac.cc
  The PHR value = P_CMAX - P_PUSCH  (in dB)
  Add: m_lastPhrValue[rnti] = phrDb;

KPM bridge: kpm-indication.cc
  double phr = m_macStats->GetLastPhr(rnti);
  AddMeasRecord(pmContainer, "MAC.UL.PHR.UEID", phr);

E2SM-KPM subscription entry:
  meas_type.name = "MAC.UL.PHR.UEID";
  label_info = NO_LABEL;
```

### FIX D: L1M.DL.CQI.UEID — Raw CQI Value

```
Paper reference: cqi (Papers P1 + P2, range 0-15)
Description: Channel Quality Indicator reported by UE.
             Already proxied via L1M.RS-SINR histogram but raw value is needed
             for ML models that use the scalar CQI directly.
3GPP reference: TS 28.552

NS-3 NR source file: contrib/nr/model/nr-gnb-phy.cc
Counter location: GenerateDlCqiReport() callback
  Add: m_lastCqi[rnti] = cqiReport.m_wbCqi;

KPM bridge: kpm-indication.cc
  uint8_t cqi = m_phyStats->GetLastCqi(rnti);
  AddMeasRecord(pmContainer, "L1M.DL.CQI.UEID", (double)cqi);
```

### FIX E: L1M.UL.PUSCH.SINR.UEID — UL PUSCH SINR

```
Paper reference: phy_ul_pusch_sinr (Papers P1 + P2, range 0-120)
Description: UL SINR measured by gNB on PUSCH.
             Key feature for detecting interference/jamming attacks.

NS-3 NR source file: contrib/nr/model/nr-gnb-phy.cc
Counter location: UL channel estimation / demodulation
  Find: m_ulSinrStats or SpectrumPhy::StartRx UL path
  Add: m_lastPuschSinr[rnti] = sinrDb;

KPM bridge: kpm-indication.cc
  double puschSinr = m_phyStats->GetLastPuschSinr(rnti);
  AddMeasRecord(pmContainer, "L1M.UL.PUSCH.SINR.UEID", puschSinr);
```

### FIX F: L1M.DL.RI.UEID — Rank Indicator

```
Paper reference: mac_dl_ri (Paper P2, Table 2)
Description: MIMO spatial streams count reported by UE.
             RI=1 (SISO), RI=2 (2x2 MIMO), etc. Changes with channel quality.

NS-3 NR source file: contrib/nr/model/nr-gnb-phy.cc
Counter location: DL CQI feedback processing
  RI is typically part of the CQI feedback structure (DlCqiInfo.m_ri)
  Add: m_lastRi[rnti] = cqiInfo.m_ri;

KPM bridge: kpm-indication.cc
  uint8_t ri = m_phyStats->GetLastRi(rnti);
  AddMeasRecord(pmContainer, "L1M.DL.RI.UEID", (double)ri);
```

### FIX G: RRU.PrbUsedUl.UEID — UL PRBs Used

```
Paper reference: Not in papers directly but required to compute UL spectral efficiency
3GPP reference: TS 28.552 Section 5.1.1.5.2
Formula: Number of PRBs allocated to this UE in UL direction per interval

NS-3 NR source file: contrib/nr/model/nr-mac-scheduler-ns3.cc
Counter location: UL scheduling decision
  Find: UL HARQ or UL grant generation
  Add: m_ulPrbsUsed[rnti] += allocation.m_dci->m_numSym * rbgSize;

KPM bridge: kpm-indication.cc
  uint32_t ulPrbs = m_macStats->GetUlPrbsUsed(rnti);
  AddMeasRecord(pmContainer, "RRU.PrbUsedUl.UEID", (double)ulPrbs);
```

### FIX H: MAC.NofTTI.UEID — Number of TTIs

```
Paper reference: mac_nof_tti (Paper P2, Table 2)
Description: Number of Transmission Time Intervals in the reporting period.
             Used to normalize other counters: brate_per_tti = brate / nof_tti.

NS-3 source: This is simply the reporting period / slot duration
  For NR numerology 1 (30 kHz SCS): 1 slot = 0.5 ms → nof_tti = period_ms * 2
  For NR numerology 0 (15 kHz SCS): 1 slot = 1.0 ms → nof_tti = period_ms

KPM bridge: kpm-indication.cc
  uint32_t nofTti = m_reportingPeriodMs * m_slotsPerMs;
  AddMeasRecord(pmContainer, "MAC.NofTTI.UEID", (double)nofTti);
```

---

## SECTION 5 — FULL UPDATED E2SM-KPM SUBSCRIPTION

```
Update the FlexRIC xApp subscription to request ALL new KPIs.
File to modify: ~/flexric/examples/xApp/c/monitor/xapp_kpm_moni.c
OR your iApp subscription builder.

The complete measurement list for kpm_act_def_format_1_t should be:

// ---- EXISTING WORKING KPIs ----
"DRB.PdcpSduVolumeDl_Filter.UEID"
"Tot.PdcpSduNbrDl.UEID"
"DRB.PdcpSduBitRateDl.UEID"
"DRB.PdcpSduDelayDl.UEID"
"DRB.EstabSucc.5QI.UEID"
"DRB.RelActNbr.5QI.UEID"
"DRB.PdcpPduNbrDl.Qos.UEID"
"QosFlow.PdcpPduVolumeDL_Filter.UEID"
"DRB.RlcSduDelayDl.UEID"
"DRB.UEThpDl.UEID"
"L1M.RSRP.UEID"
"L1M.RSSI.UEID"
"L3ServingSINR"
"L3NeighborSINR"
"RRU.PrbUsedDl.UEID"
"TB.TotNbrDl.1.UEID"
"TB.TotNbrDlInitial.UEID"
"TB.TotNbrDlInitial.64Qam.UEID"
"TB.TotNbrDlInitial.16Qam.UEID"
"TB.TotNbrDlInitial.Qpsk.UEID"
"TB.ErrTotalNbrDl.1.UEID"
"CARR.PDSCHMCSDist.Bin1.UEID"
"CARR.PDSCHMCSDist.Bin2.UEID"
"CARR.PDSCHMCSDist.Bin3.UEID"
"CARR.PDSCHMCSDist.Bin4.UEID"
"CARR.PDSCHMCSDist.Bin5.UEID"
"CARR.PDSCHMCSDist.Bin6.UEID"
"L1M.RS-SINR.Bin34.UEID"
"L1M.RS-SINR.Bin46.UEID"
"L1M.RS-SINR.Bin58.UEID"
"L1M.RS-SINR.Bin70.UEID"
"L1M.RS-SINR.Bin82.UEID"
"L1M.RS-SINR.Bin94.UEID"
"L1M.RS-SINR.Bin127.UEID"

// ---- NEW KPIs FROM PAPERS (add after implementing fixes above) ----
"DRB.PdcpSduBitRateUl.UEID"          // Paper: mac_ul_brate
"Tot.PdcpSduNbrUl.UEID"              // Paper: mac_ul_ok
"TB.ErrTotalNbrUl.1.UEID"            // Paper: mac_ul_nok
"DRB.BufferSize.Qos.UEID"            // Paper: mac_dl_buffer (fix zero bug first)
"MAC.UL.BSR.UEID"                    // Paper: mac_ul_bsr
"MAC.UL.PHR.UEID"                    // Paper: mac_phr
"L1M.DL.CQI.UEID"                    // Paper: cqi (raw scalar)
"L1M.UL.PUSCH.SINR.UEID"             // Paper: pusch_sinr
"L1M.UL.PUCCH.SINR.UEID"             // Paper: pucch_sinr
"L1M.UL.PUSCH.RSSI.UEID"             // Paper: pusch_rssi
"L1M.UL.PUCCH.RSSI.UEID"             // Paper: pucch_rssi
"L1M.DL.RI.UEID"                     // Paper: mac_dl_ri
"L1M.DL.PMI.UEID"                    // Paper: mac_dl_pmi
"RRU.PrbUsedUl.UEID"                 // Needed for UL spectral efficiency
"MAC.NofTTI.UEID"                    // Paper: mac_nof_tti
```

---

## SECTION 6 — ATTACK DETECTION DERIVED KPIs (xApp-Level, No C++ Change)

Once the above KPIs are collected, compute these in your Python xApp for ML features:

```python
# These replicate the features from Papers P1 and P2

# Packet Drop Rate DL (= mac_dl_nok / (mac_dl_ok + mac_dl_nok))
DL_PDR = TB.ErrTotalNbrDl.1 / (TB.TotNbrDl.1 + TB.ErrTotalNbrDl.1)

# Packet Drop Rate UL
UL_PDR = TB.ErrTotalNbrUl.1 / (TB.TotNbrUlInitial + TB.ErrTotalNbrUl.1)

# UL/DL Bitrate ratio (anomaly: attack traffic has very high UL ratio)
UL_DL_ratio = DRB.PdcpSduBitRateUl / DRB.PdcpSduBitRateDl

# CQI-to-MCS Consistency (should be tightly correlated — deviation = anomaly)
MCS_expected = cqi_to_mcs_table[L1M.DL.CQI]   # lookup table
MCS_deviation = abs(CARR.PDSCHMCSDist.dominant_bin_mcs - MCS_expected)

# SINR Degradation Rate (DoS attacks cause interference → SINR drops)
SINR_delta = L3ServingSINR_t - L3ServingSINR_t_minus_1

# Buffer Spike Detection (DDoS: buffer fills rapidly)
BSR_spike = MAC.UL.BSR > 25   # BSR index 25+ = buffer almost full

# Power Headroom Drop (UE near max power = stressed conditions)
PHR_critical = MAC.UL.PHR < 0   # negative = UE transmitting at max power

# UL SINR Drop (interference from DDoS Ripper, DoS Hulk)
PUSCH_SINR_drop = L1M.UL.PUSCH.SINR < 10   # dB threshold

# Feature vector for ML classifier (matches Paper P1 Table I + Paper P2 Table 2)
feature_vector = [
    L1M.DL.CQI,                    # cqi
    CARR.PDSCHMCSDist.dominant,    # phy_dl_mcs (dominant bin)
    UL_MCS,                        # phy_ul_mcs
    L1M.UL.PUSCH.SINR,             # pusch_sinr
    L1M.UL.PUCCH.SINR,             # pucch_sinr
    DRB.PdcpSduBitRateDl,          # mac_dl_brate
    DRB.PdcpSduBitRateUl,          # mac_ul_brate
    Tot.PdcpSduNbrDl,              # mac_dl_ok
    Tot.PdcpSduNbrUl,              # mac_ul_ok
    TB.ErrTotalNbrDl.1,            # mac_dl_nok
    TB.ErrTotalNbrUl.1,            # mac_ul_nok
    MAC.UL.BSR,                    # mac_ul_bsr
    DRB.BufferSize.Qos,            # mac_dl_buffer
    L1M.DL.RI,                     # mac_dl_ri
    MAC.UL.PHR,                    # mac_phr
    MAC.NofTTI,                    # mac_nof_tti
]
```

---

## SECTION 7 — IMPLEMENTATION ORDER FOR GEMINI AGENT

```
Work through these steps in order. After each step, rebuild and verify
the new KPI appears with a non-zero value in the xApp output.

STEP 1: Fix DRB.BufferSize.Qos.UEID (already in subscription, just always 0)
  → File: contrib/nr/model/nr-rlc-am.cc
  → Add GetTxBufferSizeBytes() public method
  → File: contrib/oran-interface/model/kpm/kpm-indication.cc
  → Call getter and write value

STEP 2: Add DRB.PdcpSduBitRateUl.UEID + Tot.PdcpSduNbrUl.UEID
  → File: contrib/nr/model/nr-pdcp.cc — add UL byte/SDU counters
  → File: kpm-indication.cc — read and report

STEP 3: Add MAC.UL.BSR.UEID
  → File: contrib/nr/model/nr-gnb-mac.cc — capture BSR CE value per UE
  → File: kpm-indication.cc — report last BSR value

STEP 4: Add MAC.UL.PHR.UEID
  → File: contrib/nr/model/nr-ue-mac.cc — add PHR capture
  → File: kpm-indication.cc — report PHR

STEP 5: Add L1M.DL.CQI.UEID
  → File: contrib/nr/model/nr-gnb-phy.cc — capture raw wbCqi
  → File: kpm-indication.cc — report raw CQI (not just histogram)

STEP 6: Add L1M.UL.PUSCH.SINR.UEID + L1M.UL.PUCCH.SINR.UEID
  → File: contrib/nr/model/nr-gnb-phy.cc — capture UL SINR measurements
  → File: kpm-indication.cc — report

STEP 7: Add L1M.DL.RI.UEID + L1M.DL.PMI.UEID
  → File: contrib/nr/model/nr-gnb-phy.cc — capture RI/PMI from CQI feedback
  → File: kpm-indication.cc — report

STEP 8: Add RRU.PrbUsedUl.UEID + MAC.NofTTI.UEID
  → File: contrib/nr/model/nr-mac-scheduler-ns3.cc — UL PRB counters
  → File: kpm-indication.cc — report

STEP 9: Update FlexRIC xApp subscription
  → File: ~/flexric/examples/xApp/c/monitor/xapp_kpm_moni.c
  → Add all new metric names to kpm_act_def_format_1_t

STEP 10: Run simulation and verify all 50 KPIs appear in CSV output
  Expected new non-zero KPIs:
    DRB.PdcpSduBitRateUl > 0    (UL traffic flowing)
    MAC.UL.BSR between 0-31     (buffer status varying)
    MAC.UL.PHR between -5 to 20 (power headroom)
    L1M.DL.CQI between 8-15    (good channel)
    L1M.UL.PUSCH.SINR > 0      (UL SINR measured)
    L1M.DL.RI = 1 or 2         (SISO or 2-stream MIMO)
```

---

## SUMMARY TABLE — ALL 50 KPIs (After Implementation)

| # | KPI Name | Layer | Direction | Source | Status |
|---|---|---|---|---|---|
| 1 | DRB.PdcpSduVolumeDl_Filter.UEID | PDCP | DL | ns-O-RAN | ✅ Working |
| 2 | Tot.PdcpSduNbrDl.UEID | PDCP | DL | ns-O-RAN | ✅ Working |
| 3 | DRB.PdcpSduBitRateDl.UEID | PDCP | DL | ns-O-RAN | ✅ Working |
| 4 | DRB.PdcpSduDelayDl.UEID | PDCP | DL | ns-O-RAN | ✅ Working |
| 5 | DRB.EstabSucc.5QI.UEID | PDCP | DL | ns-O-RAN | ✅ Working |
| 6 | DRB.RelActNbr.5QI.UEID | PDCP | DL | ns-O-RAN | ✅ Correct (0 = no releases) |
| 7 | DRB.PdcpPduNbrDl.Qos.UEID | PDCP | DL | ns-O-RAN | ✅ Working |
| 8 | QosFlow.PdcpPduVolumeDL_Filter.UEID | PDCP | DL | ns-O-RAN | ✅ Working |
| 9 | DRB.RlcSduDelayDl.UEID | RLC | DL | ns-O-RAN | ⚠️ Always 0 (needs patch) |
| 10 | DRB.UEThpDl.UEID | RLC/MAC | DL | ns-O-RAN | ✅ Working |
| 11 | DRB.BufferSize.Qos.UEID | RLC | DL | ns-O-RAN | ⚠️ Always 0 (needs patch) |
| 12 | L1M.RSRP.UEID | PHY | DL | ns-O-RAN | ✅ Working (negative values) |
| 13 | L1M.RSSI.UEID | PHY | DL | ns-O-RAN | ✅ Working (negative values) |
| 14 | L3ServingSINR | PHY | DL | ns-O-RAN | ✅ Working |
| 15 | L3NeighborSINR | PHY | DL | ns-O-RAN | ✅ Working |
| 16 | RRU.PrbUsedDl.UEID | MAC | DL | ns-O-RAN | ✅ Working |
| 17 | TB.TotNbrDl.1.UEID | MAC | DL | ns-O-RAN | ✅ Working |
| 18 | TB.TotNbrDlInitial.UEID | MAC | DL | ns-O-RAN | ✅ Working |
| 19 | TB.TotNbrDlInitial.64Qam.UEID | MAC | DL | ns-O-RAN | ✅ Working |
| 20 | TB.TotNbrDlInitial.16Qam.UEID | MAC | DL | ns-O-RAN | ✅ Working (0 = 64QAM dominant) |
| 21 | TB.TotNbrDlInitial.Qpsk.UEID | MAC | DL | ns-O-RAN | ✅ Working (0 = good channel) |
| 22 | TB.ErrTotalNbrDl.1.UEID | MAC | DL | ns-O-RAN | ✅ Working |
| 23-28 | CARR.PDSCHMCSDist.Bin1-6.UEID | MAC | DL | ns-O-RAN | ✅ Working |
| 29-35 | L1M.RS-SINR.Bin34-127.UEID | PHY | DL | ns-O-RAN | ✅ Working |
| 36 | **DRB.PdcpSduBitRateUl.UEID** | PDCP | **UL** | Paper P1+P2 | ❌ Add new |
| 37 | **Tot.PdcpSduNbrUl.UEID** | PDCP | **UL** | Paper P1+P2 | ❌ Add new |
| 38 | **TB.ErrTotalNbrUl.1.UEID** | MAC | **UL** | Paper P1+P2 | ❌ Add new |
| 39 | **DRB.BufferSize.Qos.UEID (fix)** | RLC | DL | Paper P2 | ❌ Fix bug |
| 40 | **MAC.UL.BSR.UEID** | MAC | **UL** | Paper P2 | ❌ Add new |
| 41 | **MAC.UL.PHR.UEID** | MAC | **UL** | Paper P2 | ❌ Add new |
| 42 | **L1M.DL.CQI.UEID** | PHY | DL | Paper P1+P2 | ❌ Add new |
| 43 | **L1M.UL.PUSCH.SINR.UEID** | PHY | **UL** | Paper P1+P2 | ❌ Add new |
| 44 | **L1M.UL.PUCCH.SINR.UEID** | PHY | **UL** | Paper P2 | ❌ Add new |
| 45 | **L1M.UL.PUSCH.RSSI.UEID** | PHY | **UL** | Paper P2 | ❌ Add new |
| 46 | **L1M.UL.PUCCH.RSSI.UEID** | PHY | **UL** | Paper P2 | ❌ Add new |
| 47 | **L1M.DL.RI.UEID** | PHY | DL | Paper P2 | ❌ Add new |
| 48 | **L1M.DL.PMI.UEID** | PHY | DL | Paper P2 | ❌ Add new |
| 49 | **RRU.PrbUsedUl.UEID** | MAC | **UL** | Derived | ❌ Add new |
| 50 | **MAC.NofTTI.UEID** | MAC | Both | Paper P2 | ❌ Add new |

**Legend: ✅ Working | ⚠️ Bug (zero) | ❌ Not yet in ns-O-RAN**

---

*Based on: Xavier et al. IEEE ICC 2023 + SSRN 2024 Dataset Paper + Orange ns-O-RAN-flexric GitHub*
*Current working KPIs: 33 | KPIs with bugs: 2 | New KPIs to add: 15*
*After all fixes: 50 KPIs covering full PHY+MAC+PDCP+RLC in DL and UL directions*
