# NS-O-RAN KPI Catalog
# Complete list of parameters observed in InfluxDB / Grafana
# Source: NS3 Statistics — 4G/5G Simulator with O-RAN

> **375 formulas** from 3GPP TR 38.901 are in `../formulas/FORMULAS_EXTRACTED.md`
> This file covers the **NS-O-RAN measurement layer** — what InfluxDB actually stores.
> Keep this file open alongside `GEMINI.md` when working on KPI logic in FlexRIC or NS-3.

---

## Quick Index

| Category | KPIs | Granularity |
|----------|------|-------------|
| [CARR — MCS Distribution](#carr--mcs-distribution) | PDSCHMCSDist (Bin1–Bin6) | UE + Cell |
| [DRB — Data Radio Bearer](#drb--data-radio-bearer) | BufferSize, EstabSucc, MeanActiveUe, PdcpPduNbr, PdcpSduBitRate, PdcpSduDelay, PdcpSduVolume, RelActNbr, UEThpDl, UEThpDlPdcpBased | UE + Cell |
| [L1M — Layer 1 Measurements](#l1m--layer-1-measurements) | RS-SINR (Bin34–Bin127) | UE + Cell |
| [L3 — Layer 3 / RRC Measurements](#l3--layer-3--rrc-measurements) | servingSINR, neighSINR, servingId, neighId | Cell |
| [QosFlow — QoS Flow Metrics](#qosflow--qos-flow-metrics) | PdcpPduVolumeDL | UE + Cell |
| [RRU — Radio Resource Utilization](#rru--radio-resource-utilization) | PrbUsedDl, dlAvailablePrbs, dlPrbUsage, ulAvailablePrbs, ulPrbUsage | UE + Cell |
| [TB — Transport Block](#tb--transport-block) | ErrTotalNbrDl, TotNbrDlInitial (QPSK/16QAM/64QAM/256QAM), TotNbrDl | UE + Cell |
| [PDCP — Volume Bytes](#pdcp--volume-bytes) | m_pDCPBytesDL, m_pDCPBytesUL, Tot.PdcpSduNbrDl | UE + Cell |
| [Cell / UE Identifiers](#cell--ue-identifiers) | nrCellId, plmId, qci, ueImsiComplete, numActiveUes, timestamp | Cell |

---

## CARR — MCS Distribution

### `CARR.PDSCHMCSDist.BinZ` — Cell-specific MCS distribution

**InfluxDB tag format:** `CARR_PDSCHMCSDist_Bin<Z>_cell_<cellId>`
**Source file:** `RxPacketTrace.txt`
**Granularity:** Cell-level, periodic

**Description:** Periodic distribution of Modulation and Coding Scheme (MCS) values
across all UEs served by a cell. Groups MCS values from `RxPacketTrace.txt` by cell ID
and computes bin distribution.

| Tag | Bin | MCS Range | Modulation |
|-----|-----|-----------|-----------|
| `Bin1` | Z=1 | 0 – 4 | QPSK (low MCS) |
| `Bin2` | Z=2 | 5 – 9 | QPSK |
| `Bin3` | Z=3 | 10 – 14 | 16QAM |
| `Bin4` | Z=4 | 15 – 19 | 16QAM / 64QAM |
| `Bin5` | Z=5 | 20 – 24 | 64QAM |
| `Bin6` | Z=6 | 25 – 29 | 64QAM (high MCS) |

**Examples:**
```
CARR_PDSCHMCSDist_Bin1_cell_5
CARR_PDSCHMCSDist_Bin6_cell_5
```

**3GPP reference:** 3GPP format is `CARR.PDSCHMCSDist.BinX.BinY.BinZ.UEID`
(X=1 for SISO, Y=1 always — only BinZ is reported here)

---

### `CARR.PDSCHMCSDist.BinZ.UEID` — UE-specific MCS distribution

**InfluxDB tag format:** `CARR_PDSCHMCSDist_Bin<Z>_UEID_<ueId>_du`
**Granularity:** Per UE, periodic

Same bin structure as cell-level above, but computed per UE (IMSI).

**Examples:**
```
CARR_PDSCHMCSDist_Bin1_UEID_00001_du
CARR_PDSCHMCSDist_Bin1_UEID_00012_du
```

---

## DRB — Data Radio Bearer

### `DRB.BufferSize.QoS` — Buffer Size

**InfluxDB tag format:**
- `DRB_BufferSize_Qos_UEID_<ueId>_du` (UE-level)
- `DRB_BufferSize_Qos_cell_<cellId>` (Cell-level)

**Description:** Amount of memory (bytes) allocated for buffering data associated
with a specific Data Radio Bearer.

**Unit:** Bytes
**Perspective:** UEID = UE view | cell = Cell view

---

### `DRB.EstabSucc.5QI` — Successfully Established DRBs

**InfluxDB tag format:** `DRB_EstabSucc_5QI_UEID(numDrb)_<ueId>_cp`
**Source:** Control Plane (CP), `cu-cp-cell-m_cellId.txt`

**Description:** Number of DRBs successfully set up, split by 5QI and S-NSSAI.
Counter increments on `RRCReconfigurationComplete` from UE.

**Trigger:** `INITIAL CONTEXT SETUP RESPONSE` or `PDU SESSION RESOURCE SETUP RESPONSE`
**Type:** Cumulative Counter (CC)
**Value:** Integer per 5QI subcounter

---

### `DRB.MeanActiveUeDl` — Active UEs per Cell

**InfluxDB tag format:** `DRB_MeanActiveUeDl_cell_<cellId>`
**Granularity:** Cell-level

**Formula:**
```
Active UEs = Operand A − Operand B

Operand A = COUNT(DISTINCT IMSI) WHERE cellId = X
            [from RxPacketTrace.txt, within time window]

Operand B = COUNT(DISTINCT IMSI) that handed over OUT of cell X
            [from UeHandoverEndStats.txt, only IMSIs also in Operand A]
```

---

### `DRB.PdcpPduNbrDl.QoS.UEID` — PDCP PDU Count (NR split)

**InfluxDB tag format:** `DRB_PdcpPduNbrDl_Qos_UEID(txPdcpPduNrRlc)_<ueId>_up`
**Source:** User Plane (UP)

**Description:** UE-specific number of PDCP PDUs transmitted via NR gNB (split bearer).

---

### `DRB.PdcpSduBitRateDl.UEID` — DL Throughput (PDCP)

**InfluxDB tag format:** `DRB_PdcpSduBitRateDl_UEID(pdcpThroughput)_<ueId>_up`
**Source:** User Plane (UP)

**Description:** UE-specific Downlink IP combined EN-DC throughput from LTE eNB.
PDCP split is anchored at the eNB in NS-3.

**Unit:** kbps

---

### `DRB.PdcpSduDelayDl` — DL Latency (Cell Average)

**InfluxDB tag format:** `DRB_PdcpSduDelayDl(cellAverageLatency)_cell_<cellId>`
**Granularity:** Cell-level

**Description:** Average PDCP SDU downlink delay across all UEs in the cell.

**Unit:** × 0.1 ms (multiply by 0.1 to get milliseconds)

---

### `DRB.PdcpSduDelayDl.UEID` — DL Latency (Per UE)

**InfluxDB tag format:** `DRB_PdcpSduDelayDl_UEID(pdcpLatency)_<ueId>_up`
**Source:** User Plane (UP)

**Description:** UE-specific downlink PDCP SDU delay.

**Unit:** × 0.1 ms

---

### `DRB.PdcpSduVolumeDl_Filter.UEID` — DL Volume (PDCP SDU)

**InfluxDB tag format:** `DRB_PdcpSduVolumeDl_Filter_UEID(txBytes)_<ueId>_up`
**Source:** User Plane (UP)

**Description:** UE-specific PDCP SDU volume transmitted from LTE eNB.

**Unit:** kbit

---

### `DRB.RelActNbr.5QI` — Released Active DRBs

**InfluxDB tag format:** `DRB_RelActNbr_5QI_UEID(0)_<ueId>_cp`
**Source:** Control Plane (CP), `cu-cp-cell-m_cellId.txt`

**Description:** Number of released active DRBs, split by 5QI.

---

### `DRB.UEThpDl` — Average DL UE Throughput

**InfluxDB tag format:** `DRB_UEThpDl_UEID_<ueId>_du`
**Source:** Distributed Unit (DU)

**Description:** Average UE throughput in downlink at gNB. Measured over data bursts
requiring multiple slots. Counts total volume scheduled per UE regardless of carrier
aggregation. Optionally split by 5QI or S-NSSAI.

**Unit:** kbps
**3GPP name:** `DRB.UEThpDl` / `DRB.UEThpDl.QOS` / `DRB.UEThpDl.SNSSAI`

---

### `DRB.UEThpDlPdcpBased.UEID` — DL Throughput (PDCP-based)

**InfluxDB tag format:** `DRB_UEThpDlPdcpBased_UEID_<ueId>_du`
**Source:** Distributed Unit (DU)

**Description:** Received throughput, PDCP-layer based measurement.

---

## L1M — Layer 1 Measurements

### `L1M.RS-SINR.BinX.UEID` — UE-specific SINR Distribution

**InfluxDB tag format:** `L1M_RS-SINR_Bin<X>_UEID_<ueId>_du`
**Source:** `RxPacketTrace.txt` (SINR per UE/cell, correlated via IMSI)
**Granularity:** Per UE, periodic

**Description:** UE-specific periodic distribution of Layer 1 Reference Signal SINR
from the NR serving cell. For each UE and time window, SINR values are binned.

| Tag | Bin Index (X) | SINR Range | Coverage Quality |
|-----|--------------|------------|-----------------|
| `Bin34` | 34 | < −6 dB | Very poor |
| `Bin46` | 46 | −6 dB to 0 dB | Poor |
| `Bin58` | 58 | 0 dB to 6 dB | Below average |
| `Bin70` | 70 | 6 dB to 12 dB | Average |
| `Bin82` | 82 | 12 dB to 18 dB | Good |
| `Bin94` | 94 | 18 dB to 24 dB | Very good |
| `Bin127` | 127 | > 24 dB | Excellent |

**Examples:**
```
L1M_RS-SINR_Bin127_UEID_00001_du    ← UE 1, excellent SINR bin
L1M_RS-SINR_Bin34_UEID_00001_du     ← UE 1, poor SINR bin
```

---

### `L1M.RS-SINR.BinX` — Cell-specific SINR Distribution

**InfluxDB tag format:** `L1M_RS-SINR_Bin<X>_cell_<cellId>`
**Source:** `RxPacketTrace.txt`
**Granularity:** Cell-level, periodic

Same bin structure as UE-level. Aggregated across all UEs in the cell.

**Example:** `L1M_RS-SINR_Bin127_cell_2`

---

## L3 — Layer 3 / RRC Measurements

### `L3servingSINR` — Serving Cell SINR

**InfluxDB tag format:** `L3servingSINR_cell_<cellId>`
**Granularity:** Cell-level

**Description:** Raw SINR (dB) of the serving cell as measured at Layer 3 (RRC).

---

### `L3servingSINR3gpp` — Serving Cell SINR (3GPP Encoded)

**InfluxDB tag format:** `L3servingSINR3gpp_cell_<cellId>`

**Description:** 3GPP-encoded SINR value (integer mapping per TS 38.133).
```
3GPP SINR encoding:  SINR_3gpp = floor(2 × SINR_dB) + 46   [TS 38.133]
Range: 0 to 127
```

---

### `L3servingId` — Serving Cell ID

**InfluxDB tag format:** `L3servingId(m_cellId)_cell_<cellId>`
**Source:** `cu-cp-cell-m_cellId.txt`

**Description:** Cell ID of the serving cell reported in L3 RRC measurements.

---

### `L3neighSINR` — Neighbour Cell SINR

**InfluxDB tag format:** `L3neighSINR<N>_cell_<cellId>` (N = neighbour index 1, 2, 3…)

**Description:** Raw SINR (dB) of the Nth-ranked neighbour cell.

**Example:** `L3neighSINR1_cell_2` — strongest neighbour of cell 2

---

### `L3neighSINR3gpp` — Neighbour Cell SINR (3GPP Encoded)

**InfluxDB tag format:** `L3neighSINR3gpp<N>(convertedSinr)_cell_<cellId>`

**Description:** 3GPP-encoded SINR of the Nth neighbour cell (same encoding as serving cell).

---

### `L3neighId` — Neighbour Cell ID

**InfluxDB tag format:** `L3neighId<N>(cellId)_cell_<cellId>`
**Source:** `cu-cp-cell-m_cellId.txt`

**Description:** Cell ID of the Nth neighbour cell (for handover / mobility decisions).

---

## QosFlow — QoS Flow Metrics

### `QosFlow.PdcpPduVolumeDL_Filter.UEID` — NR gNB PDCP PDU Volume (UE)

**InfluxDB tag format:** `QosFlow_PdcpPduVolumeDL_Filter_UEID(txPdcpPduBytesNrRlc)_<ueId>_up`
**Source:** `RxPacketTrace_DL.txt`

**Formula:**
```
For each cell/UE:
  SUM(tbsize) WHERE IMSI = X AND cellId ≠ 1 AND TTItype = "DL" AND rv = 0
  [each row = one PDU / one TTI]
```

**Unit:** Bytes

---

### `QosFlow.PdcpPduVolumeDL_Filter` — NR gNB PDCP Volume (Cell)

**InfluxDB tag format:** `QosFlow_PdcpPduVolumeDL_Filter_cell_<cellId>`
**Source:** `RxPacketTrace.txt`

**Description:** Node-specific (cell-level) PDCP PDU volume from NR gNB.

**Unit:** Bytes

---

## RRU — Radio Resource Utilization

### `RRU.PrbUsedDl.UEID` — PRBs Scheduled (UE)

**InfluxDB tag format:** `RRU_PrbUsedDl_UEID_<ueId>_du`
**Source:** Distributed Unit (DU)

**Formula:**
```
Denominator = report_window_ms × 14         (14 symbols per slot)
Numerator   = SUM(symbols) WHERE UE = X, within time window

Average PRBs = (Numerator / Denominator) × 139

[139 = total PRBs per NR cell, numerology 2, 60 kHz SCS]
```

---

### `RRU.PrbUsedDl` — PRBs Scheduled (Cell)

**InfluxDB tag format:** `RRU_PrbUsedDl_cell_<cellId>`

**Description:** Cell-specific average number of PRBs scheduled in DL. Same formula
as UE-level but aggregated across all UEs in the cell.

---

### `dlAvailablePrbs` — Available DL PRBs

**InfluxDB tag format:** `dlAvailablePrbs_cell_<cellId>`

**Description:** Total number of Physical Resource Blocks available in the downlink
direction for the cell.

**Fixed value:** 139 PRBs (numerology μ=2, 60 kHz SCS, 100 MHz bandwidth)

---

### `dlPrbUsage` — DL PRB Usage (%)

**InfluxDB tag format:** `dlPrbUsage_cell_<cellId>`

**Description:** Downlink PRB utilization as a percentage.

**Value:** Integer 0–100 (capped at 100 in NS-3)
```
dlPrbUsage = min(100, round((usedPRBs / 139) × 100))
```

---

### `ulAvailablePrbs` — Available UL PRBs

**InfluxDB tag format:** `ulAvailablePrbs_cell_<cellId>`

**Description:** Number of Physical Resource Blocks available in the uplink direction.

---

### `ulPrbUsage` — UL PRB Usage (%)

**InfluxDB tag format:** `ulPrbUsage_cell_<cellId>`

**Description:** Uplink PRB utilization percentage. Integer 0–100 (capped at 100).

---

## TB — Transport Block

### `TB.ErrTotalNbrDl.1` — DL Transport Block Errors

**InfluxDB tag format:**
- `TB_ErrTotalNbrDl_1_UEID_<ueId>_du` (UE-level)
- `TB_ErrTotalNbrDl_1_cell_<cellId>` (Cell-level)

**Description:** Total number of downlink transport block errors (including all HARQ
attempts). Used to compute BLER:
```
BLER = TB.ErrTotalNbrDl / TB.TotNbrDl
```

---

### `TB.TotNbrDlInitial` — Initial DL Transmissions (Total + by Modulation)

**InfluxDB tag formats:**
- `TB_TotNbrDlInitial_UEID_<ueId>_du` — Total, UE-level
- `TB_TotNbrDlInitial_Qpsk_UEID_<ueId>_du` — QPSK only
- `TB_TotNbrDlInitial_16Qam_UEID_<ueId>_du` — 16QAM only
- `TB_TotNbrDlInitial_64Qam_UEID_<ueId>_du` — 64QAM only
- `TB_TotNbrDlInitial_cell_<cellId>` — Total, cell-level
- `TB_TotNbrDlInitial_Qpsk_cell_<cellId>` — QPSK, cell-level
- `TB_TotNbrDlInitial_16Qam_cell_<cellId>` — 16QAM, cell-level
- `TB_TotNbrDlInitial_64Qam_cell_<cellId>` — 64QAM, cell-level

**Source:** `RxPacketTrace_DL.txt`

**Description:** Number of initial DL TB transmissions (HARQ retransmissions excluded).
Split by modulation scheme.

**Modulation thresholds:**
```
QPSK   : mcs ∈ [0,  9]
16QAM  : mcs ∈ [10, 16]
64QAM  : mcs ∈ [17, 28]
```

**Count logic:**
```
COUNT(rows) WHERE TTItype = "DL" AND rv = 0
  [rv=0 means initial transmission, not retransmission]
```

**3GPP names:** `TB.TotNbrDlInitial`, `TB.TotNbrDlInitial.Qpsk`,
`TB.TotNbrDlInitial.16Qam`, `TB.TotNbrDlInitial.64Qam`, `TB.TotNbrDlInitial.256Qam`

---

### `TB.TotNbrDl.1` — Total DL Transmissions (Including Retransmissions)

**InfluxDB tag formats:**
- `TB_TotNbrDl_1_UEID_<ueId>_du` (UE-level)
- `TB_TotNbrDl_1_cell_<cellId>` (Cell-level)

**Source:** `RxPacketTrace_DL.txt`

**Description:** Total MAC (HARQ) / RLC PDU count including retransmissions.
```
COUNT(rows) WHERE TTItype = "DL"   [all rv values included]
```

---

## PDCP — Volume Bytes

### `m_pDCPBytesDL` — DL PDCP Bytes (Cell)

**InfluxDB tag format:** `m_pDCPBytesDL(cellDlTxVolume)_cell_<cellId>`
**Source:** `cu-up-cell-m_cellId.txt` (both eNB and gNB)

**Description:** Total downlink PDCP byte volume per cell.

**Unit:** Bytes

---

### `m_pDCPBytesUL` — UL PDCP Bytes (Cell)

**InfluxDB tag format:** `m_pDCPBytesUL(0)_cell_<cellId>`
**Source:** `cu-up-cell-m_cellId.txt` (both eNB and gNB)

**Description:** Total uplink PDCP byte volume per cell.

**Unit:** Bytes

---

### `Tot.PdcpSduNbrDl.UEID` — DL PDCP SDU Count (UE)

**InfluxDB tag format:** `Tot_PdcpSduNbrDl_UEID(txDlPackets)_<ueId>_up`
**Source:** User Plane (UP)

**Description:** UE-specific number of PDCP SDUs (packets) transmitted from LTE eNB.

---

## Cell / UE Identifiers

### `nrCellId` — NR Cell ID

**InfluxDB tag format:** `nrCellId_cell_<cellId>`

**Description:** NR cell identifier. Equals `m_cellId` — included for ASN1.C message
consistency.

---

### `plmId` — PLMN ID

**InfluxDB tag format:** `plmId_cell_<cellId>`

**Description:** Public Land Mobile Network ID. Always `111` in NS-O-RAN.

---

### `qci` — QoS Class Identifier

**InfluxDB tag format:** `qci_cell_<cellId>`

**Description:** QoS Class Identifier. Always `1` in NS-O-RAN (ASN1.C consistency).

---

### `numActiveUes` — Active UE Count

**InfluxDB tag format:** `numActiveUes_cell_<cellId>`

**Description:** Number of UEs currently active in the cell at the reporting instant.

---

### `ueImsiComplete` — UE IMSI

**InfluxDB tag format:** `ueImsiComplete_cell_<cellId>`

**Description:** Full IMSI of the UE. Used to correlate measurements across trace files.

---

### `UE(imsi)` — UE IMSI (Short Form)

**InfluxDB tag format:** `UE(imsi)_c`

**Description:** IMSI of the UE (short form used in some trace correlation files).

---

### `timestamp` — Unix Timestamp

**InfluxDB tag format:** `timestamp_cell_<cellId>`

**Description:** Unix timestamp in milliseconds of the measurement window.

---

## Naming Convention Reference

### Tag suffix meaning
| Suffix | Meaning | Source interface |
|--------|---------|-----------------|
| `_du` | Distributed Unit | F1-U / DU |
| `_up` | User Plane | GTP-U / CU-UP |
| `_cp` | Control Plane | CU-CP |
| `_c` | Generic / correlation | Internal |
| `_cell_<N>` | Cell-level aggregate | Any |
| `_UEID_<NNNNN>` | Per-UE measurement | Any |

### Source file map
| Source file | Contains |
|------------|---------|
| `RxPacketTrace.txt` | Per-TTI DL/UL transmission records (MCS, SINR, tbsize, rv, RNTI, IMSI) |
| `RxPacketTrace_DL.txt` | DL-only version of above |
| `UeHandoverEndStats.txt` | Handover event records per IMSI |
| `cu-cp-cell-m_cellId.txt` | CU-CP per-cell measurements (L3, DRB setup/release) |
| `cu-up-cell-m_cellId.txt` | CU-UP per-cell PDCP byte volumes |

---

## Derived KPIs (Computed from Raw Measurements)

These are not stored directly in InfluxDB but are commonly computed in Grafana dashboards
or xApp logic from the raw measurements above:

| Derived KPI | Formula | Input KPIs |
|-------------|---------|-----------|
| **BLER** | `TB.ErrTotalNbrDl / TB.TotNbrDl` | `TB_ErrTotalNbrDl_1`, `TB_TotNbrDl_1` |
| **PRB Utilization** | `RRU.PrbUsedDl / dlAvailablePrbs × 100` | `RRU_PrbUsedDl`, `dlAvailablePrbs` |
| **Retransmission Rate** | `(TB.TotNbrDl − TB.TotNbrDlInitial) / TB.TotNbrDl` | `TB_TotNbrDl_1`, `TB_TotNbrDlInitial` |
| **SINR Mean (dB)** | Weighted mean of `L1M.RS-SINR` bins | `L1M_RS-SINR_Bin*` |
| **Average MCS** | Weighted mean of `CARR.PDSCHMCSDist` bins | `CARR_PDSCHMCSDist_Bin*` |
| **Handover Rate** | `DRB.MeanActiveUeDl` operand B / operand A | `DRB_MeanActiveUeDl` |
| **Cell Throughput** | `SUM(DRB.UEThpDl)` over all UEs | `DRB_UEThpDl` |
| **Spectral Efficiency** | `DRB.UEThpDl / RRU.PrbUsedDl / 180kHz` | `DRB_UEThpDl`, `RRU_PrbUsedDl` |
