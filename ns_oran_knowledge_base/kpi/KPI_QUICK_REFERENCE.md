# NS-O-RAN KPI Quick Reference Card
# For use with Gemini Code Assist — keep this tab open alongside GEMINI.md

---

## All 41 KPIs at a Glance

| InfluxDB Tag Pattern | 3GPP / NS3 ID | Unit | Level | Interface |
|----------------------|--------------|------|-------|-----------|
| `CARR_PDSCHMCSDist_Bin{1-6}_cell_{N}` | CARR.PDSCHMCSDist.BinZ | count | Cell | — |
| `CARR_PDSCHMCSDist_Bin{1-6}_UEID_{N}_du` | CARR.PDSCHMCSDist.BinZ.UEID | count | UE | DU |
| `DRB_BufferSize_Qos_cell_{N}` | DRB.BufferSize.QoS | bytes | Cell | DU |
| `DRB_BufferSize_Qos_UEID_{N}_du` | DRB.BufferSize.QoS | bytes | UE | DU |
| `DRB_EstabSucc_5QI_UEID(numDrb)_{N}_cp` | DRB.EstabSucc.5QI | count | UE | CP |
| `DRB_MeanActiveUeDl_cell_{N}` | DRB.MeanActiveUeDl | count | Cell | — |
| `DRB_PdcpPduNbrDl_Qos_UEID(txPdcpPduNrRlc)_{N}_up` | DRB.PdcpPduNbrDl.QoS.UEID | count | UE | UP |
| `DRB_PdcpSduBitRateDl_UEID(pdcpThroughput)_{N}_up` | DRB.PdcpSduBitRateDl.UEID | **kbps** | UE | UP |
| `DRB_PdcpSduDelayDl(cellAverageLatency)_cell_{N}` | DRB.PdcpSduDelayDl | **×0.1 ms** | Cell | — |
| `DRB_PdcpSduDelayDl_UEID(pdcpLatency)_{N}_up` | DRB.PdcpSduDelayDl.UEID | **×0.1 ms** | UE | UP |
| `DRB_PdcpSduVolumeDl_Filter_UEID(txBytes)_{N}_up` | DRB.PdcpSduVolumeDl_Filter.UEID | **kbit** | UE | UP |
| `DRB_RelActNbr_5QI_UEID(0)_{N}_cp` | DRB.RelActNbr.5QI | count | UE | CP |
| `DRB_UEThpDl_UEID_{N}_du` | DRB.UEThpDl | **kbps** | UE | DU |
| `DRB_UEThpDlPdcpBased_UEID_{N}_du` | DRB.UEThpDlPdcpBased.UEID | kbps | UE | DU |
| `L1M_RS-SINR_Bin{34/46/58/70/82/94/127}_UEID_{N}_du` | L1M.RS-SINR.BinX.UEID | count | UE | DU |
| `L1M_RS-SINR_Bin{34/46/58/70/82/94/127}_cell_{N}` | L1M.RS-SINR.BinX | count | Cell | DU |
| `L3servingSINR_cell_{N}` | L3servingSINR | **dB** | Cell | — |
| `L3servingSINR3gpp_cell_{N}` | L3servingSINR3gpp | int [0-127] | Cell | — |
| `L3servingId(m_cellId)_cell_{N}` | L3servingId | integer | Cell | — |
| `L3neighSINR{1,2,3}_cell_{N}` | L3neighSINR | **dB** | Cell | — |
| `L3neighSINR3gpp{1,2,3}(convertedSinr)_cell_{N}` | L3neighSINR3gpp | int [0-127] | Cell | — |
| `L3neighId{1,2,3}(cellId)_cell_{N}` | L3neighId | integer | Cell | — |
| `QosFlow_PdcpPduVolumeDL_Filter_UEID(txPdcpPduBytesNrRlc)_{N}_up` | QosFlow.PdcpPduVolumeDL_Filter.UEID | **bytes** | UE | UP |
| `QosFlow_PdcpPduVolumeDL_Filter_cell_{N}` | QosFlow.PdcpPduVolumeDL_Filter | bytes | Cell | UP |
| `RRU_PrbUsedDl_UEID_{N}_du` | RRU.PrbUsedDl.UEID | PRBs | UE | DU |
| `RRU_PrbUsedDl_cell_{N}` | RRU.PrbUsedDl | PRBs | Cell | DU |
| `dlAvailablePrbs_cell_{N}` | dlAvailablePrbs | PRBs (=139) | Cell | — |
| `dlPrbUsage_cell_{N}` | dlPrbUsage | **% [0-100]** | Cell | — |
| `ulAvailablePrbs_cell_{N}` | ulAvailablePrbs | PRBs | Cell | — |
| `ulPrbUsage_cell_{N}` | ulPrbUsage | **% [0-100]** | Cell | — |
| `TB_ErrTotalNbrDl_1_UEID_{N}_du` | TB.ErrTotalNbrDl.1 | count | UE | DU |
| `TB_ErrTotalNbrDl_1_cell_{N}` | TB.ErrTotalNbrDl.1 | count | Cell | DU |
| `TB_TotNbrDlInitial_{UEID/cell}_{N}_{du}` | TB.TotNbrDlInitial | count | UE+Cell | DU |
| `TB_TotNbrDlInitial_{Qpsk/16Qam/64Qam}_{UEID/cell}` | TB.TotNbrDlInitial.{mod} | count | UE+Cell | DU |
| `TB_TotNbrDl_1_UEID_{N}_du` | TB.TotNbrDl.1 | count | UE | DU |
| `TB_TotNbrDl_1_cell_{N}` | TB.TotNbrDl.1 | count | Cell | DU |
| `m_pDCPBytesDL(cellDlTxVolume)_cell_{N}` | m_pDCPBytesDL | bytes | Cell | UP |
| `m_pDCPBytesUL(0)_cell_{N}` | m_pDCPBytesUL | bytes | Cell | UP |
| `Tot_PdcpSduNbrDl_UEID(txDlPackets)_{N}_up` | Tot.PdcpSduNbrDl.UEID | count | UE | UP |
| `numActiveUes_cell_{N}` | numActiveUes | count | Cell | — |
| `timestamp_cell_{N}` | timestamp | ms (epoch) | Cell | — |

---

## SINR Bin Decoder

```
L1M.RS-SINR bin → actual SINR range:
  Bin34  → SINR < -6 dB         (very poor, likely NLOS at cell edge)
  Bin46  → -6 dB ≤ SINR < 0 dB  (poor)
  Bin58  → 0 dB ≤ SINR < 6 dB   (below average)
  Bin70  → 6 dB ≤ SINR < 12 dB  (average)
  Bin82  → 12 dB ≤ SINR < 18 dB (good)
  Bin94  → 18 dB ≤ SINR < 24 dB (very good)
  Bin127 → SINR ≥ 24 dB          (excellent, likely LOS close range)

3GPP encoding (L3 measurements):
  SINR_3gpp = floor(2 × SINR_dB) + 46     [TS 38.133]
  SINR_dB   = (SINR_3gpp - 46) / 2        [inverse]
```

---

## MCS Bin Decoder

```
CARR.PDSCHMCSDist bin → MCS range → modulation:
  Bin1 → MCS [0,4]   → QPSK      (low spectral efficiency, bad channel)
  Bin2 → MCS [5,9]   → QPSK
  Bin3 → MCS [10,14] → 16QAM
  Bin4 → MCS [15,19] → 16QAM / 64QAM
  Bin5 → MCS [20,24] → 64QAM
  Bin6 → MCS [25,29] → 64QAM     (high spectral efficiency, good channel)

TB modulation thresholds (RxPacketTrace rv=0):
  QPSK   → mcs ∈ [0,  9]
  16QAM  → mcs ∈ [10, 16]
  64QAM  → mcs ∈ [17, 28]
```

---

## Derived KPIs (Computed in Grafana / xApp)

```
BLER                = TB.ErrTotalNbrDl.1 / TB.TotNbrDl.1
Retransmission Rate = (TB.TotNbrDl - TB.TotNbrDlInitial) / TB.TotNbrDl
PRB Utilization %   = RRU.PrbUsedDl / dlAvailablePrbs × 100
SINR Mean (dB)      = weighted_mean(L1M.RS-SINR bins)   using bin midpoints
Avg MCS             = weighted_mean(CARR.PDSCHMCSDist bins) using bin midpoints
Cell Throughput     = SUM(DRB.UEThpDl) over all UEs in cell
Spectral Efficiency = DRB.UEThpDl / (RRU.PrbUsedDl × 180 kHz)    [bit/s/Hz]
Handover Rate       = DRB.MeanActiveUeDl.B / DRB.MeanActiveUeDl.A
Latency (ms)        = DRB.PdcpSduDelayDl × 0.1
```

---

## Source File → KPI Mapping

| Source File | KPIs populated |
|-------------|---------------|
| `RxPacketTrace.txt` | CARR.PDSCHMCSDist, L1M.RS-SINR (cell), DRB.MeanActiveUeDl (A) |
| `RxPacketTrace_DL.txt` | L1M.RS-SINR (UE), TB.TotNbrDlInitial, TB.TotNbrDl, QosFlow.PdcpPduVolumeDL |
| `UeHandoverEndStats.txt` | DRB.MeanActiveUeDl (B — handover-out count) |
| `cu-cp-cell-m_cellId.txt` | DRB.EstabSucc.5QI, DRB.RelActNbr.5QI, L3neighId, L3servingId |
| `cu-up-cell-m_cellId.txt` | m_pDCPBytesDL, m_pDCPBytesUL |

---

## Interface Suffix Key

| Suffix | Interface | What it means |
|--------|----------|---------------|
| `_du` | Distributed Unit | RLC/MAC layer metrics at gNB DU |
| `_up` | User Plane (CU-UP) | PDCP/GTP-U layer metrics |
| `_cp` | Control Plane (CU-CP) | RRC/NGAP layer metrics |
| `_cell_{N}` | Cell aggregate | Summed or averaged over all UEs in cell N |
| `_UEID_{NNNNN}` | Per-UE | Measurement for UE with IMSI NNNNN |

---

## Gemini Prompt Templates for KPI Work

### Verify a KPI calculation in NS-3 source
```
KPI_QUICK_REFERENCE.md and KPI_CATALOG.md are open.
Find where DRB.UEThpDl is computed in NS-O-RAN source code.
The unit should be kbps. Verify the computation matches the description:
  "average UE throughput over multi-slot bursts, all carriers aggregated"
Show the relevant code section and flag any unit conversion issues.
```

### Add a new KPI to the FlexRIC KPM xApp
```
KPI_QUICK_REFERENCE.md is open.
I want to add Spectral Efficiency as a new derived KPI in the KPM xApp:
  SE [bit/s/Hz] = DRB.UEThpDl_kbps × 1000 / (RRU.PrbUsedDl × 180000)
The inputs DRB_UEThpDl and RRU_PrbUsedDl are already in the KPM indication.
In xapp_kpm_moni.c, add computation and logging of SE per UE per cell.
Show as a unified diff.
```

### Modify a KPI bin threshold
```
KPI_QUICK_REFERENCE.md is open.
The SINR bins for L1M.RS-SINR are defined in NS-3 source (reported to InfluxDB).
I want to add a new Bin between Bin94 and Bin127 splitting the ">24dB" range into:
  Bin110: 24 dB to 30 dB
  Bin127: > 30 dB
Find where these bins are defined in the NS-O-RAN source and show the change.
```

### Map InfluxDB KPI to TR 38.901 channel model parameter
```
I have KPI_QUICK_REFERENCE.md and ../sections/pathloss.md open.
L3servingSINR is the measured SINR at the UE.
According to TR 38.901 §7.4.1, the path loss determines received signal power.
Given: P_tx = 30 dBm, G_tx = 8 dBi, G_rx = 0 dBi, noise = -174 + 10*log10(180000) + 7 dBm
Show me the formula to estimate d_2D from L3servingSINR and L3neighSINR
and suggest how to implement this estimate in the xApp.
```
