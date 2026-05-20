NS-O-RAN KPI CHEAT SHEET — KPI → ns-3 Class → Method → Member Variable

Every KPI listed below. For each one: exact ns-3 class, exact source file,
exact method to read from, and exact member variable or trace to use.

═══════════════════════════════════════
PHY LAYER
═══════════════════════════════════════

KPI: L1M_RS-SINR bins (Bin34/46/58/70/82/94/127) per UE and per cell
  Class:    NrGnbPhy  /  LteEnbPhy
  File:     contrib/nr/model/nr-gnb-phy.cc
  Method:   ReportUlCqiToCentralController() or DlDataSinrCallback()
  Variable: m_sinrMap[rnti]  or  SlotStatsTrace sinrDb field
  Action:   Read SINR per RNTI per TTI, accumulate bin counters over 100ms window
            bins: <-6, -6:0, 0:6, 6:12, 12:18, 18:24, >=24  (all in dB)

KPI: L3servingSINR, L3servingSINR3gpp, L3servingId
  Class:    LteUeRrc  /  NrUeRrc
  File:     src/lte/model/lte-ue-rrc.cc
  Method:   DoReportUeMeasurements()
  Variable: m_servingCellMeasures.rsrp / rsrq / sinr
  Encode:   sinr3gpp = floor(2 * SINR_dB) + 46

KPI: L3neighId1/2/3, L3neighSINR1/2/3, L3neighSINR3gpp1/2/3
  Class:    LteUeRrc  /  NrUeRrc
  File:     src/lte/model/lte-ue-rrc.cc
  Method:   DoReportUeMeasurements()
  Variable: m_measurementReportList — sorted by SINR descending, take top 3
  Encode:   Same formula: floor(2 * SINR_dB) + 46

KPI: RRU_PrbUsedDl per UE and per cell
  Class:    NrMacSchedulerNs3  (or NrMacSchedulerTdma / NrMacSchedulerOfdma)
  File:     contrib/nr/model/nr-mac-scheduler-ns3.cc
  Method:   DoSchedDlTriggerReq()  or  ScheduleDlHarq()
  Variable: m_dlHarqProcesses[rnti].m_prbAllocationMap — count allocated PRBs per RNTI per slot
  Formula:  AvgPRBs = (sum_symbols_rnti / (window_ms * 14)) * 139

KPI: dlAvailablePrbs, dlPrbUsage, ulAvailablePrbs, ulPrbUsage
  Class:    NrMacSchedulerNs3
  File:     contrib/nr/model/nr-mac-scheduler-ns3.cc
  Variable: m_dlBandwidthInRbg * m_numRbsPerRbg  (= 139 for 25MHz mu=2)
  Formula:  dlPrbUsage = floor(RRU_PrbUsedDl_cell / dlAvailablePrbs * 100), cap at 100

═══════════════════════════════════════
MAC LAYER
═══════════════════════════════════════

KPI: CARR_PDSCHMCSDist_Bin1-6 per UE and per cell
  Class:    NrMacSchedulerNs3  /  NrGnbMac
  File:     contrib/nr/model/nr-gnb-mac.cc
  Method:   DoSchedDlConfig()
  Variable: m_dlMcsMap[rnti] — read MCS value per allocation per TTI
  Bins:     [0-4]=Bin1, [5-9]=Bin2, [10-14]=Bin3, [15-19]=Bin4, [20-24]=Bin5, [25-29]=Bin6

KPI: TB_TotNbrDl_1 per UE and per cell  (all TBs including retx)
  Class:    NrSpectrumPhy  /  LteSpectrumPhy
  File:     contrib/nr/model/nr-spectrum-phy.cc
  Method:   UpdateSinrPerceived()  or  HarqFeedbackCallback()
  Variable: m_tbMap — count every entry where rnti matches, TTI type = DL

KPI: TB_TotNbrDlInitial per UE and per cell  (rv=0 only)
  Class:    NrSpectrumPhy
  File:     contrib/nr/model/nr-spectrum-phy.cc
  Variable: m_tbMap — count entries where rv == 0 AND TTI = DL per RNTI

KPI: TB_TotNbrDlInitial_Qpsk / 16Qam / 64Qam
  Class:    NrSpectrumPhy
  File:     contrib/nr/model/nr-spectrum-phy.cc
  Variable: Same m_tbMap, filter by rv==0 AND mcs range:
            QPSK: mcs in [0,9]   16QAM: mcs in [10,16]   64QAM: mcs in [17,28]

KPI: TB_ErrTotalNbrDl_1 per UE and per cell  (HARQ NACK count)
  Class:    NrSpectrumPhy
  File:     contrib/nr/model/nr-spectrum-phy.cc
  Method:   DlHarqFeedback()
  Variable: m_harqPhyModule — count NACK responses per RNTI per window

KPI: BLER  (derived)
  Formula:  BLER = TB_ErrTotalNbrDl_1 / TB_TotNbrDl_1
  Never hardcode. Always compute from the two counters above.

KPI: Retx_rate  (derived)
  Formula:  retx_rate = (TB_TotNbrDl_1 - TB_TotNbrDlInitial) / TB_TotNbrDl_1
  Never hardcode.

KPI: CQI per UE
  Class:    NrGnbMac  /  LteEnbMac
  File:     contrib/nr/model/nr-gnb-mac.cc
  Method:   DoCschedUlCqiInfoReq()  or  DoReportMacCeToScheduler()
  Variable: m_cqiTimers[rnti] or m_ulCqiReceived[rnti].m_ri — uint8_t 0-15

KPI: DL MCS per UE
  Class:    NrMacSchedulerNs3
  File:     contrib/nr/model/nr-mac-scheduler-ns3.cc
  Method:   GetDlMcs(rnti)
  Variable: m_dlAmc->GetMcsFromCqi(cqi)  — uint8_t 0-28

KPI: UL MCS per UE
  Class:    NrMacSchedulerNs3
  File:     contrib/nr/model/nr-mac-scheduler-ns3.cc
  Method:   GetUlMcs(rnti)
  Variable: m_ulAmc->GetMcsFromCqi(cqi)  — uint8_t 0-28

KPI: BSR index per UE
  Class:    NrGnbMac  /  LteEnbMac
  File:     contrib/nr/model/nr-gnb-mac.cc
  Method:   DoReportMacCeToScheduler()
  Variable: m_ulCeReceived — MacCeListElement_s with BSR field, type BSR
  Encode:   Use 3GPP TS 36.321 Table 6.1.3.1-1 to map buffer_bytes to index 0-31

KPI: PHR per UE
  Class:    NrGnbMac  /  LteEnbMac
  File:     contrib/nr/model/nr-gnb-mac.cc
  Method:   DoReportMacCeToScheduler()
  Variable: m_ulCeReceived — MacCeListElement_s with PHR field, type PHR
  Range:    int8_t -23 to +40 dB

KPI: HARQ ACK / NACK count per UE
  Class:    NrSpectrumPhy
  File:     contrib/nr/model/nr-spectrum-phy.cc
  Method:   DlHarqFeedback()
  Variable: Count ACK vs NACK responses per RNTI per 100ms window

KPI: HARQ retransmission rate per UE
  Formula:  retx_rate = m_harqNackCount[rnti] / (m_harqAckCount[rnti] + m_harqNackCount[rnti])

KPI: nof_tti per UE
  Class:    NrGnbMac
  File:     contrib/nr/model/nr-gnb-mac.cc
  Variable: Count DoSlotDlIndication() calls per RNTI per 100ms = 100 (one per ms)

KPI: DL buffer occupancy per UE
  Class:    NrRlcUm  /  LteRlcUm
  File:     contrib/nr/model/nr-rlc-um.cc
  Method:   DoReportBufferStatus()
  Variable: m_txQueueSize  (bytes, uint32_t)  — read directly, never return 0 if queue non-empty

KPI: PUSCH SINR per UE
  Class:    NrGnbPhy
  File:     contrib/nr/model/nr-gnb-phy.cc
  Method:   UlCqiReport()  or  ReportUlCqiToCentralController()
  Variable: m_ulSinrMap[rnti]  — float in dB

KPI: PUSCH RSSI per UE
  Class:    NrGnbPhy
  File:     contrib/nr/model/nr-gnb-phy.cc
  Variable: m_noiseAndFilter (or received power trace) — float dBm
  Formula:  RSSI = P_rx_total = RSRP + noise + interference (dBm)

KPI: Rank Indicator (ri) per UE
  Class:    NrGnbMac
  File:     contrib/nr/model/nr-gnb-mac.cc
  Variable: m_riMap[rnti]  — uint8_t 1-4 (SISO=1, 2x2 MIMO=up to 2)

KPI: PMI per UE
  Class:    NrGnbMac
  File:     contrib/nr/model/nr-gnb-mac.cc
  Variable: m_pmiMap[rnti]  — uint8_t 0-15

KPI: TPC commands (pusch_tpc, pucch_tpc) per UE
  Class:    NrGnbMac  /  LteEnbMac
  File:     contrib/nr/model/nr-gnb-mac.cc
  Variable: m_tpcMap[rnti]  — int8_t values: -1, 0, 1, 3

═══════════════════════════════════════
RLC / PDCP LAYER
═══════════════════════════════════════

KPI: DRB.RlcSduDelayDl.UEID  (was DRB.RlcSduDelayDl_Fake = 0.0)
  Class:    NrRlcUm  /  LteRlcUm
  File:     contrib/nr/model/nr-rlc-um.cc  +  nr-rlc-um.h
  Tag in:   DoTransmitPdcpPdu()  — add RlcSduArrivalTag with Simulator::Now()
  Measure:  DoNotifyTxOpportunity()  — remove tag, compute delay_ms
  Report:   DoReportBufferStatus()  — fire trace, reset accumulators
  Members:  double m_totalRlcDelayMs = 0.0;  uint32_t m_rlcSduCount = 0;
  Full guide: drb.md steps 1-9

KPI: DRB.PdcpSduDelayDl per UE  (x0.1 ms)
  Class:    LtePdcp  /  NrPdcp
  File:     src/lte/model/lte-pdcp.cc
  Method:   DoTransmitPdcpSdu()  (tag arrival)  +  DoTransmitPdcpPdu()  (measure departure)
  Encode:   integer = floor(delay_ms * 10)  — report in units of 0.1ms

KPI: DRB.PdcpSduDelayDl cell average
  Formula:  cell_avg = sum(pdcp_delay_dl all active UEs) / numActiveUEs
  Compute in the KPM reporter after collecting per-UE values

KPI: DRB.BufferSize.Qos per UE
  Class:    NrRlcUm
  File:     contrib/nr/model/nr-rlc-um.cc
  Method:   DoReportBufferStatus()
  Variable: m_txQueueSize  — read directly (bytes, uint32_t)
  Note:     Must be non-zero when UE has active DL traffic

KPI: DRB.UEThpDl per UE  (kbps)
  Class:    NrGnbMac
  File:     contrib/nr/model/nr-gnb-mac.cc
  Method:   DoSchedDlConfig()  or  ReceiveBsrMessage()
  Variable: Accumulate bytes_scheduled[rnti] per window, then:
            thrput_kbps = (bytes_scheduled * 8) / window_ms

KPI: DRB.PdcpSduBitRateDl per UE  (kbps)
  Class:    LtePdcp
  File:     src/lte/model/lte-pdcp.cc
  Method:   DoTransmitPdcpSdu()
  Variable: Accumulate m_txBytes[rnti] per window, then:
            bitrate_kbps = (m_txBytes * 8) / window_ms

KPI: DRB.UEThpDlPdcpBased per UE
  Class:    NrPdcp
  File:     contrib/nr/model/nr-pdcp.cc
  Variable: Same pattern as DRB.PdcpSduBitRateDl but read from NR PDCP layer

KPI: DRB.PdcpSduVolumeDl_Filter per UE  (kbit)
  Class:    LtePdcp
  File:     src/lte/model/lte-pdcp.cc
  Variable: m_txBytes[rnti] cumulative per window
  Encode:   kbit = (m_txBytes * 8) / 1000

KPI: DRB.PdcpPduNbrDl.Qos per UE  (count)
  Class:    LtePdcp  /  NrPdcp
  File:     src/lte/model/lte-pdcp.cc
  Method:   DoTransmitPdcpPdu()
  Variable: Increment m_pdcpPduCount[rnti] on each PDU transmission

KPI: QosFlow.PdcpPduVolumeDL_Filter per UE  (bytes)
  Class:    NrPdcp
  File:     contrib/nr/model/nr-pdcp.cc
  Variable: Sum of tbsize values for rv=0 DL transmissions per RNTI per window
  Source:   RxPacketTrace_DL — filter by IMSI + cellId != 1 + rv=0

KPI: QosFlow.PdcpPduVolumeDL_Filter per cell  (bytes)
  Formula:  sum(QosFlow_PdcpPduVolumeDL all UEs in cell)

KPI: Tot.PdcpSduNbrDl per UE  (count)
  Class:    LtePdcp
  File:     src/lte/model/lte-pdcp.cc
  Method:   DoTransmitPdcpSdu()
  Variable: Increment m_sdunbrDl[rnti] on each SDU sent

KPI: m_pDCPBytesDL / m_pDCPBytesUL  (per cell, bytes)
  Class:    LtePdcp
  File:     src/lte/model/lte-pdcp.cc
  Variable: Sum m_txBytes over all RNTIs in cell (DL) / m_rxBytes (UL)
  Source:   Cu-up-cell stats reporting callback

KPI: DL / UL PDU bytes at RLC (dl_pdu_bytes, ul_pdu_bytes)
  Class:    NrRlcUm  /  LteRlcUm
  File:     contrib/nr/model/nr-rlc-um.cc
  Variable: Accumulate packet sizes in DoTransmitPdcpPdu() (DL) and
            DoReceivePdu() (UL) per RNTI per window

KPI: RLC DL drop rate  (rlc_dl_drop)
  Class:    NrRlcUm
  File:     contrib/nr/model/nr-rlc-um.cc
  Variable: m_txDropped[rnti] / (m_txDropped[rnti] + m_txDelivered[rnti])
  Note:     Track drops in DoDiscardSdu()

═══════════════════════════════════════
RRC / CELL LAYER
═══════════════════════════════════════

KPI: numActiveUes per cell
  Class:    LteEnbRrc  /  NrGnbRrc
  File:     src/lte/model/lte-enb-rrc.cc
  Variable: m_ueMap.size()  — direct read, uint8_t

KPI: DRB.EstabSucc.5QI per UE
  Class:    LteEnbRrc  /  NrGnbRrc
  File:     src/lte/model/lte-enb-rrc.cc
  Method:   DoRecvRrcConnectionReconfigurationCompleted()
  Variable: Count per RNTI when DRB setup confirmed

KPI: DRB.MeanActiveUeDl per cell
  Class:    LteEnbRrc
  File:     src/lte/model/lte-enb-rrc.cc
  Variable: A = m_ueMap.size()
            B = handover-out count from m_handoverLeavingTimeout
            Result = A - B

KPI: DRB.RelActNbr.5QI per UE
  Class:    LteEnbRrc
  File:     src/lte/model/lte-enb-rrc.cc
  Method:   DoRrcConnectionRelease()
  Variable: Count active DRB releases per RNTI per 5QI

KPI: nrCellId
  Variable: m_cellId  — always equals the cell's own ID, no calculation needed

KPI: numActiveUes cell  (real-time)
  Variable: m_ueMap.size() from LteEnbRrc per cell at report time

KPI: timestamp (ms epoch)
  Variable: Simulator::Now().GetMilliSeconds() cast to uint64_t

KPI: Cell DL throughput  (cell_dl_tput)
  Formula:  sum(DRB_UEThpDl) over all active RNTIs in cell per window (kbps)

KPI: Cell UL throughput  (cell_ul_tput)
  Formula:  sum(ul_brate) over all active RNTIs in cell per window

KPI: Handover count  (ho_count)
  Class:    LteEnbRrc
  File:     src/lte/model/lte-enb-rrc.cc
  Method:   DoRecvHandoverRequestAck()
  Variable: Increment m_hoCount per RNTI, reset each window

═══════════════════════════════════════
QUICK LOOKUP: BUG vs FIXED STATE
═══════════════════════════════════════

  DRB.RlcSduDelayDl_Fake  = 0.0     BUG  → fix using drb.md steps 1-9
  DRB.BufferSize = 0 with active UE  BUG  → read m_txQueueSize directly
  BLER = 0.0 with DL traffic         BUG  → compute from TB counters
  SINR bins all zero with DL traffic BUG  → read from NrGnbPhy SINR trace
  PRB usage = 0 with active UE       BUG  → read scheduler allocation map
  BSR always same index              BUG  → map m_txQueueSize to index table
  PHR always 40                      BUG  → compute P_CMAX - P_PUSCH live
  MCS always 0                       BUG  → read from NrMacSchedulerNs3
  CQI always 15                      BUG  → read from NrGnbMac cqi map
  numActiveUes always 0              BUG  → read m_ueMap.size()