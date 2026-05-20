# ORAN_KPI_SPECS.md — NS-O-RAN KPI Parameters by Layer
# Organized for Gemini Code Assist — maps parameters to ns-3 source files

> These are the KPI parameters reported to InfluxDB / Grafana in NS-O-RAN.
> Organized by network layer so Gemini can identify which ns-3 source file to modify.
> For the full 41-KPI table with InfluxDB tag patterns, see `@kpi/KPI_QUICK_REFERENCE.md`.

---

## 1. PHY Layer & Radio Resources (L1 / RRU)

| KPI Parameter | Description | NS-3 Source File |
|---------------|-------------|-----------------|
| `L1M_RS-SINR_Bin{34/46/58/70/82/94/127}_UEID` | UE-specific SINR distribution (7 bins) | `nr-gnb-phy.cc`, `nr-ue-phy.cc` |
| `L1M_RS-SINR_Bin{34/46/58/70/82/94/127}_cell` | Cell-level SINR distribution (7 bins) | `nr-gnb-phy.cc` |
| `L3neighId{1,2,3}` | Neighbor cell IDs | `lte-ue-rrc.cc`, `nr-ue-rrc.cc` |
| `L3neighSINR{1,2,3}` | Neighbor cell SINR [dB] | `lte-ue-rrc.cc`, `nr-ue-rrc.cc` |
| `L3neighSINR3gpp{1,2,3}` | Neighbor SINR encoded (TS 38.133): `floor(2*SINR_dB)+46` | `lte-ue-rrc.cc` |
| `L3servingId` | Serving cell ID | `lte-ue-rrc.cc` |
| `L3servingSINR` | Serving cell SINR [dB] | `lte-ue-rrc.cc` |
| `L3servingSINR3gpp` | Serving SINR encoded [0..127] | `lte-ue-rrc.cc` |
| `RRU_PrbUsedDl_UEID` | UE-specific DL PRBs scheduled | `nr-mac-scheduler*.cc` |
| `RRU_PrbUsedDl_cell` | Cell-level DL PRBs scheduled | `nr-mac-scheduler*.cc` |
| `dlAvailablePrbs_cell` | Total DL PRBs available (= 139 for 25 MHz NR) | `nr-mac-scheduler*.cc` |
| `dlPrbUsage_cell` | DL PRB usage percentage [0–100] | Derived: `RRU_PrbUsedDl / dlAvailablePrbs * 100` |
| `ulAvailablePrbs_cell` | Total UL PRBs available | `nr-mac-scheduler*.cc` |
| `ulPrbUsage_cell` | UL PRB usage percentage [0–100] | Derived |

**SINR bin thresholds (L1M.RS-SINR):**

| Bin Tag | SINR Range | Interpretation |
|---------|------------|----------------|
| Bin34 | < -6 dB | Very poor (cell edge, likely NLOS) |
| Bin46 | -6 to 0 dB | Poor |
| Bin58 | 0 to 6 dB | Below average |
| Bin70 | 6 to 12 dB | Average |
| Bin82 | 12 to 18 dB | Good |
| Bin94 | 18 to 24 dB | Very good |
| Bin127 | ≥ 24 dB | Excellent (likely LOS, close range) |

**3GPP SINR encoding (TS 38.133):**
```
SINR_3gpp = floor(2 * SINR_dB) + 46
SINR_dB   = (SINR_3gpp - 46) / 2
```

---

## 2. MAC Layer & Transport Blocks (TB / HARQ)

| KPI Parameter | Description | NS-3 Source File |
|---------------|-------------|-----------------|
| `CARR_PDSCHMCSDist_Bin{1..6}_UEID` | UE MCS distribution (6 bins) | `nr-mac-scheduler*.cc` |
| `CARR_PDSCHMCSDist_Bin{1..6}_cell` | Cell MCS distribution (6 bins) | `nr-mac-scheduler*.cc` |
| `TB_ErrTotalNbrDl_1_UEID` | DL transport block errors per UE | `nr-spectrum-phy.cc` |
| `TB_ErrTotalNbrDl_1_cell` | DL transport block errors cell total | `nr-spectrum-phy.cc` |
| `TB_TotNbrDlInitial_UEID` | Initial TBs transmitted (rv=0) per UE | `nr-spectrum-phy.cc` |
| `TB_TotNbrDlInitial_cell` | Initial TBs transmitted cell total | `nr-spectrum-phy.cc` |
| `TB_TotNbrDlInitial_Qpsk` | Initial TBs using QPSK | `nr-spectrum-phy.cc` |
| `TB_TotNbrDlInitial_16Qam` | Initial TBs using 16-QAM | `nr-spectrum-phy.cc` |
| `TB_TotNbrDlInitial_64Qam` | Initial TBs using 64-QAM | `nr-spectrum-phy.cc` |
| `TB_TotNbrDl_1_UEID` | Total MAC/RLC PDUs per UE | `nr-spectrum-phy.cc` |
| `TB_TotNbrDl_1_cell` | Total MAC/RLC PDUs cell total | `nr-spectrum-phy.cc` |

**MCS bin thresholds (CARR.PDSCHMCSDist):**

| Bin | MCS Range | Modulation |
|-----|-----------|------------|
| Bin1 | 0–4 | QPSK (poor channel) |
| Bin2 | 5–9 | QPSK |
| Bin3 | 10–14 | 16-QAM |
| Bin4 | 15–19 | 16-QAM / 64-QAM |
| Bin5 | 20–24 | 64-QAM |
| Bin6 | 25–29 | 64-QAM (excellent channel) |

**Derived BLER and retransmission:**
```
BLER                = TB_ErrTotalNbrDl_1 / TB_TotNbrDl_1
Retransmission Rate = (TB_TotNbrDl_1 - TB_TotNbrDlInitial) / TB_TotNbrDl_1
```

---

## 3. RLC / PDCP / QoS Flow Layer

| KPI Parameter | Description | Units | NS-3 Source File |
|---------------|-------------|-------|-----------------|
| `DRB_BufferSize_Qos_UEID` | DRB buffer size per UE | bytes | `nr-rlc-um.cc` |
| `DRB_BufferSize_Qos_cell` | DRB buffer size cell total | bytes | `nr-rlc-um.cc` |
| `DRB_PdcpPduNbrDl_Qos_UEID` | PDCP PDUs split with NR gNB | count | `lte-pdcp.cc`, `nr-pdcp.cc` |
| `DRB_PdcpSduBitRateDl_UEID` | DL EN-DC combined throughput | **kbps** | `lte-pdcp.cc` |
| `DRB_PdcpSduDelayDl` | Cell average latency | **×0.1 ms** | `lte-pdcp.cc` |
| `DRB_PdcpSduDelayDl_UEID` | UE-specific latency | **×0.1 ms** | `lte-pdcp.cc` |
| `DRB_PdcpSduVolumeDl_Filter_UEID` | PDCP SDU volume from LTE eNB | **kbit** | `lte-pdcp.cc` |
| `DRB_UEThpDl_UEID` | Average DL UE throughput at gNB | **kbps** | `nr-gnb-mac.cc` |
| `DRB_UEThpDlPdcpBased_UEID` | PDCP-based DL throughput | kbps | `nr-pdcp.cc` |
| `QosFlow_PdcpPduVolumeDL_Filter_UEID` | PDCP PDU volume (tbsize sum) per UE | **bytes** | `nr-pdcp.cc` |
| `QosFlow_PdcpPduVolumeDL_Filter_cell` | PDCP PDU volume cell total | bytes | `nr-pdcp.cc` |
| `Tot_PdcpSduNbrDl_UEID` | Number of PDCP SDUs from LTE eNB | count | `lte-pdcp.cc` |
| `m_pDCPBytesDL` | PDCP bytes DL per cell | bytes | `lte-pdcp.cc` |
| `m_pDCPBytesUL` | PDCP bytes UL per cell | bytes | `lte-pdcp.cc` |

**Derived throughput and latency:**
```
Cell Throughput   = SUM(DRB_UEThpDl) over all UEs in cell       [kbps]
Spectral Eff.     = DRB_UEThpDl / (RRU_PrbUsedDl * 180 kHz)    [bit/s/Hz]
Latency (ms)      = DRB_PdcpSduDelayDl * 0.1                    [ms]
```

---

## 4. RRC Layer & General Cell Counters

| KPI Parameter | Description | NS-3 Source File |
|---------------|-------------|-----------------|
| `DRB_EstabSucc_5QI_UEID` | DRBs successfully established per UE | `lte-enb-rrc.cc`, `nr-gnb-rrc.cc` |
| `DRB_MeanActiveUeDl_cell` | Active UEs in cell (accounting for handovers) | `lte-enb-rrc.cc` |
| `DRB_RelActNbr_5QI_UEID` | Number of released active DRBs per UE | `lte-enb-rrc.cc` |
| `numActiveUes_cell` | Current active UEs in cell | `lte-enb-rrc.cc` |
| `timestamp_cell` | Unix timestamp [ms epoch] | Simulation time |

**Interface suffix key:**

| Suffix | Interface | Layer |
|--------|----------|-------|
| `_du` | Distributed Unit | RLC/MAC metrics at gNB DU |
| `_up` | User Plane (CU-UP) | PDCP/GTP-U metrics |
| `_cp` | Control Plane (CU-CP) | RRC/NGAP metrics |
| `_cell_{N}` | Cell aggregate | Sum or average over all UEs in cell N |
| `_UEID_{NNNNN}` | Per-UE | Measurement for UE with IMSI NNNNN |
