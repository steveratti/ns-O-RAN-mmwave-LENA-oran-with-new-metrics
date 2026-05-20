# List of Parameters – NS3 Statistics
## 4G/5G Simulator with ORAN
### Parameters observed in InfluxDB

---

## Parameter Format

Parameters follow this naming convention:

```
CARR_PDSCHMCSDist_Bin1_UEID_00001_du
CARR_PDSCHMCSDist_Bin1_UEID_00012_du
CARR_PDSCHMCSDist_Bin6_cell_5
```

---

## Parameters

### `CARR_PDSCHMCSDist_BinZ`

**Cell-specific** periodic distribution of MCS from NR serving cells.

3GPP format is `CARR.PDSCHMCSDist.BinX.BinY.BinZ.UEID`, but since X = 1 (for SISO) and Y is always 1, only BinZ is reported. For each cell, fetch MCS values across all UEs grouped by cell ID from `RxPacketTrace.txt`, then compute the distribution according to the bins below:

| Bin | Values |
|-----|--------|
| Bin 1 | [0, 4] |
| Bin 2 | [5, 9] |
| Bin 3 | [10, 14] |
| Bin 4 | [15, 19] |
| Bin 5 | [20, 24] |
| Bin 6 | [25, 29] |

### `CARR.PDSCHMCSDist.BinZ.UEID`

**UE-specific** periodic distribution of MCS from NR serving cells.

---

### `DRB_BufferSize_Qos_UEID_00001_du` / `DRB_BufferSize_Qos_cell_2`

**Data Radio Bearer Buffer Size.** Amount of memory allocated for buffering data associated with a specific Data Radio Bearer.

- `UEID` – from UE point of view
- `cell` – from Cell point of view

---

### `DRB_EstabSucc_5QI_UEID(numDrb)_00001_cp`

**Number of DRBs successfully setup.**

a) Provides the number of DRBs successfully setup to support all requested QoS flows in the PDU sessions to be setup by `INITIAL CONTEXT SETUP REQUEST`, `PDU SESSION RESOURCE SETUP REQUEST`, and `PDU SESSION RESOURCE MODIFY REQUEST` messages received by the gNB from AMF. Split into subcounters per mapped 5QI and per S-NSSAI.

b) CC.

c) On transmission of `INITIAL CONTEXT SETUP RESPONSE`, `PDU SESSION RESOURCE SETUP RESPONSE` containing the "PDU Session Resource Setup Response List" IE (see 3GPP TS 38.413), or by the `PDU SESSION RESOURCE MODIFY REQUEST` from the gNB to the AMF. The counter increases by the number of DRBs successfully setup indicated by the `RRCReconfigurationComplete` message from the UE. Each DRB increments the relevant subcounter per mapped 5QI by 1, and the relevant subcounter per S-NSSAI by 1.

d) Each subcounter is an integer value.

e) `DRB.EstabSucc.5QI` — where 5QI identifies mapped 5QI; `DRB.EstabSucc.SNSSAI` — where SNSSAI identifies the S-NSSAI.

---

### `DRB_MeanActiveUeDl_cell_2`

**DRB.MeanActiveUeDl:** Cell-specific number of active UEs.

- **Operand A:** For a given cell ID, count of distinct IMSIs grouped by cell ID within a given time window from `RxPacketTrace.txt`
- **Operand B:** Count of distinct IMSIs from the cell ID who were subject to handover to another cell during the time window, available in `UeHandoverEndStats.txt` if the IMSI was counted in Operand A
- **Result:** Cell-specific number of active UEs = Operand A – Operand B

---

### `DRB_PdcpPduNbrDl_Qos_UEID(txPdcpPduNrRlc)_00001_up`

**UE-specific** number of PDCP PDUs split with NR gNB.

---

### `DRB_PdcpSduBitRateDl_UEID(pdcpThroughput)_00001_up`

**DRB.PdcpSduBitRateDl.UEID (pdcpThroughput):** UE-specific Downlink IP combined EN-DC throughput from LTE eNB (since PDCP split is anchored at eNB in ns-3). Unit: **kbps**.

---

### `DRB_PdcpSduDelayDl(cellAverageLatency)_cell_1`

**Cell Average Latency.**

---

### `DRB_PdcpSduDelayDl_UEID(pdcpLatency)_00001_up`

**DRB.PdcpSduDelayDl.UEID (pdcpLatency):** UE-specific Downlink IP combined EN-DC latency from LTE eNB (since PDCP split is anchored at eNB in ns-3). Unit: **× 0.1 ms**.

---

### `DRB_PdcpSduVolumeDl_Filter_UEID(txBytes)_00001_up`

**DRB.PdcpSduVolumeDl_Filter.UEID (txBytes):** UE-specific PDCP SDU volume from LTE eNB. Unit: **kbit**.

---

### `DRB_RelActNbr_5QI_UEID(0)_00001_cp`

Source: `cu-cp-cell-m_cellId.txt` (gNB)

**Number of released active DRBs.**

Measurement name form: `DRB.RelActNbr.5QI`, where 5QI identifies the mapped 5QI.

---

### `DRB_UEThpDlPdcpBased_UEID_00001_du`

**Received throughput.**

---

### `DRB_UEThpDl_UEID_00001_du`

**Average DL UE throughput in gNB.**

Provides the average UE throughput in downlink. Intended for data bursts large enough to require transmissions split across multiple slots. The UE data volume refers to the total volume scheduled for each UE regardless of primary or supplemental aggregated carriers. Optionally split into subcounters per QoS level (mapped 5QI or QCI in NR option 3) and subcounters per supported S-NSSAI.

Measurement name forms:
- `DRB.UEThpDl`
- `DRB.UEThpDl.QOS` — where QOS identifies the target quality of service class
- `DRB.UEThpDl.SNSSAI` — where SNSSAI identifies the S-NSSAI

---

### `L1M_RS-SINR_Bin127_UEID_00001_du`

**L1M.RS-SINR.BinX.UEID:** UE-specific periodic distribution of (L1) SINR from NR serving cells.

For each UE/cell and time window, fetch SINR values of the UE from `RxPacketTrace.txt`, then compute the distribution according to the bins below:

| Bin | X Value | Range |
|-----|---------|-------|
| Bin 1 | 34 | < -6 dB |
| Bin 2 | 46 | -6 dB to 0 dB |
| Bin 3 | 58 | 0 dB to 6 dB |
| Bin 4 | 70 | 6 dB to 12 dB |
| Bin 5 | 82 | 12 dB to 18 dB |
| Bin 6 | 94 | 18 dB to 24 dB |
| Bin 7 | 127 | > 24 dB |

---

### `L1M_RS-SINR_Bin127_cell_2`

**L1M.RS-SINR.BinX:** Cell-specific periodic distribution of L1 SINR. For each NR cell in `RxPacketTrace.txt`.

---

### `L3neighId1(cellId)_cell_2`

**Neighbor cell ID.** Source: `cu-cp-cell-m_cellId.txt` (eNB).

---

### `L3neighSINR1_cell_2`

**Neighbor cell SINR.**

---

### `L3neighSINR3gpp1(convertedSinr)_cell_2`

**3GPP encoded SINR** (neighbor cell).

---

### `L3servingId(m_cellId)_cell_2`

**L3 serving cell ID.**

---

### `L3servingSINR3gpp_cell_2`

**3GPP encoded SINR** (serving cell).

---

### `L3servingSINR_cell_2`

**Cell serving SINR.**

---

### `QosFlow_PdcpPduVolumeDL_Filter_UEID(txPdcpPduBytesNrRlc)_00001_up`

**QosFlow.PdcpPduVolumeDL_Filter.UEID:** UE-specific PDCP PDU Volume from NR gNB.

Source: `RxPacketTrace_DL.txt`. For each cell/UE, compute the sum of `tbsize` across rows (PDUs or TTIs) grouped by IMSI and cell ID (note: cell ID ≠ 1) where TTI type = "DL" and `rv` == 0.

---

### `QosFlow_PdcpPduVolumeDL_Filter_cell_2`

**QosFlow.PdcpPduVolumeDL_Filter (bytes):** Node-specific PDCP Volume from NR gNB.

Source: `RxPacketTrace.txt`.

---

### `RRU_PrbUsedDl_UEID_00001_du`

**RRU.PrbUsedDl.UEID:** UE-specific number of PRBs scheduled from NR gNB.

- **Denominator** = Periodicity of the report time window (ms) × 14
- **Numerator** = Sum of number of symbols across all rows (TTIs) grouped by cell ID/UE ID within a given time window
- **Average Number of PRBs allocated for the UE** = (NR / DR) × 139  
  *(where 139 is the total number of PRBs available per NR cell, given numerology 2 with 60 kHz SCS)*

---

### `RRU_PrbUsedDl_cell_2`

**RRU.PrbUsedDl:** Cell-specific number of PRBs scheduled from NR gNB.

---

### `TB_ErrTotalNbrDl_1_UEID_00001_du`

**Total Number of Downlink Transport Block Errors** from UE side.

---

### `TB_ErrTotalNbrDl_1_cell_2`

**Total Number of Downlink Transport Block Errors** from Cell side.

---

### `TB.TotNbrDlInitial` / `TB.TotNbrDlInitial.64Qam` / `TB.TotNbrDlInitial.256Qam`

**Total number of DL initial TBs.**

Provides the total number of initial TBs transmitted on the downlink in a cell. HARQ re-transmissions are excluded. Optionally split into subcounters per modulation scheme.

Measurement name forms:
- `TB.TotNbrDlInitial`
- `TB.TotNbrDlInitial.Qpsk`
- `TB.TotNbrDlInitial.16Qam`

---

### UE-Specific TB Counters

| Parameter | Description |
|-----------|-------------|
| `TB_TotNbrDlInitial_UEID_00001_du` | All modulations |
| `TB_TotNbrDlInitial_Qpsk_UEID_00001_du` | QPSK |
| `TB_TotNbrDlInitial_16Qam_UEID_00001_du` | 16QAM |
| `TB_TotNbrDlInitial_64Qam_UEID_00001_du` | 64QAM |

**TB.TotNbrDlInitial.UEID:** UE-specific number of initially-transmitted MAC (HARQ) PDUs from NR gNB. Source: `RxPacketTrace_DL.txt`. Count rows grouped by IMSI and cell ID (cell ID ≠ 1) where TTI Type = "DL" and `rv` == 0.

| Modulation | MCS Range | Condition |
|------------|-----------|-----------|
| QPSK | mcs ∈ [0, 9] | TTI = "DL", rv == 0 |
| 16QAM | mcs ∈ [10, 16] | TTI = "DL", rv == 0 |
| 64QAM | mcs ∈ [17, 28] | TTI = "DL", rv == 0 |

---

### Cell-Specific TB Counters

| Parameter | Description |
|-----------|-------------|
| `TB_TotNbrDlInitial_cell_2` | All modulations |
| `TB_TotNbrDlInitial_16Qam_cell_2` | 16QAM |
| `TB_TotNbrDlInitial_64Qam_cell_2` | 64QAM |
| `TB_TotNbrDlInitial_Qpsk_cell_2` | QPSK |

**TB.TotNbrDlInitial (cell):** Cell-specific version, same thresholds as UE-specific above.

---

### `TB_TotNbrDl_1_UEID_00001_du`

**TB.TotNbrDl.1.UEID:** UE-specific number of MAC (HARQ)/RLC PDUs from NR gNB.

Source: `RxPacketTrace_DL.txt`. Count rows grouped by IMSI and cell ID (cell ID ≠ 1) where TTI Type = "DL". Each row corresponds to a PDU and a TTI.

---

### `TB_TotNbrDl_1_cell_2`

**TB.TotNbrDl.1:** Cell-specific number of MAC (HARQ) PDUs from NR gNB.

Source: `RxPacketTrace_DL.txt`. Count rows grouped by cell ID where TTI Type = "DL".

---

### `Tot_PdcpSduNbrDl_UEID(txDlPackets)_00001_up`

**Tot.PdcpSduNbrDl.UEID (txDlPackets):** UE-specific number of PDCP SDUs from LTE eNB.

---

### `UE(imsi)_c`

**IMSI of the UE.**

---

### `dlAvailablePrbs_cell_2`

**dlAvailablePrbs:** Number of available PRBs in downlink (DL).

---

### `dlPrbUsage_cell_2`

**dlPrbUsage:** Integer value from NS3 capped at 100. Physical Resource Block usage (%).

---

### `m_pDCPBytesDL(cellDlTxVolume)_cell_1`

**DL PDCP Bytes per Cell.** Source: `Cu-up-cell-m_cellId.txt` (eNB and gNB).

---

### `m_pDCPBytesUL(0)_cell_1`

**UL PDCP Bytes per Cell.** Source: `Cu-up-cell-m_cellId.txt` (eNB and gNB).

---

### `nrCellId_cell_2`

**nrCellId:** ID value of the cell reporting. Included for consistency with ASN1.C messages. The value is always `m_cellId`.

---

### `numActiveUes_cell_1`

**Number of UEs active in the cell** at the moment.

---

### `plmId_cell_2`

**plmId:** Public Land Mobile Network (PLMN) ID. Included for consistency with ASN1.C messages. The value is always `111`.

---

### `qci_cell_2`

**qci:** QoS Class Identifier. Included for consistency with ASN1.C messages. The value is always `1`.

---

### `timestamp_cell_1`

**Unix Timestamp** in milliseconds.

---

### `ueImsiComplete_cell_1`

**IMSI of the UE.**

---

### `ulAvailablePrbs_cell_2`

**Number of available PRBs in uplink (UL).**

---

### `ulPrbUsage_cell_2`

Integer value from NS3 capped at 100. Physical Resource Block usage (%).
