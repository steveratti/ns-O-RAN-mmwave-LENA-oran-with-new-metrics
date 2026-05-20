────────────────────────────────────────────────────────
KPI:          DRB.RlcSduDelayDl.UEID
BUG TYPE:     FAKE
STATUS:       OPEN

FILE:         contrib/nr/model/nr-rlc-um.cc
CLASS:        NrRlcUm
METHOD:       DoNotifyTxOpportunity
LINE (BEFORE):930 (in kpm-indication.cc)

FORMULA:
  avgDelayMs = sum(departure_time - arrival_time) / num_sdus
  3GPP TS 28.552 Section 5.1.1.1

HEADER CHANGES (nr-rlc-um.h):
  class RlcSduArrivalTag : public ns3::Tag { /* ... */ };
  double m_totalRlcDelayMs = 0.0;
  uint32_t m_rlcSduCount = 0;
  ns3::TracedCallback<uint16_t, uint8_t, double> m_rlcSduDelayTrace;

BEFORE (broken code):
  meas_value = 0.0;
  metric_name = "DRB.RlcSduDelayDl_Fake";

AFTER (fixed code):
  RlcSduArrivalTag arrivalTag;
  if (packet->RemovePacketTag(arrivalTag)) {
      double delayMs = (Simulator::Now() - arrivalTag.GetTimestamp()).GetMilliSeconds();
      m_totalRlcDelayMs += delayMs;
      m_rlcSduCount++;
  }
  // Trace fired at reporting interval
  double avgDelayMs = (m_rlcSduCount > 0) ? (m_totalRlcDelayMs / m_rlcSduCount) : 0.0;
  m_rlcSduDelayTrace(m_rnti, m_lcid, avgDelayMs);

CONNECT IN:
  File:   contrib/oran-interface/model/kpm-indication.cc
  Method: FillKpmIndicationMessageFormat1
  Code:   
    double delay = g_rlcDelayPerUe.count(rnti) ? g_rlcDelayPerUe[rnti] : 0.0;
    measure_record_item->choice.integer = static_cast<int32_t>(delay * 100);
    std::string name = "DRB.RlcSduDelayDl.UEID";
    g_rlcDelayPerUe[rnti] = 0.0; // Reset every 100ms reporting window

VERIFY COMMAND:
  grep "DRB.RlcSduDelayDl.UEID" all_kpis.csv

EXPECTED OUTPUT AFTER FIX:
  0.5 to 50.0 ms

REGRESSION CHECK:
  Fragmentation at RLC might split tags, leading to missing `RemovePacketTag` reads and inaccurate SDU counts.
────────────────────────────────────────────────────────

────────────────────────────────────────────────────────
KPI:          DRB.BufferSize.Qos.UEID
BUG TYPE:     ZERO-BUG
STATUS:       OPEN

FILE:         contrib/nr/model/nr-rlc-am.cc
CLASS:        NrRlcAm
METHOD:       GetTxBufferSizeBytes (new method)
LINE (BEFORE):N/A

FORMULA:
  bufferSizeBytes = sum(SDU_bytes_in_TX_buffer_per_RNTI)
  3GPP TS 28.552 Section 5.1.1.4

HEADER CHANGES (nr-rlc-am.h):
  uint32_t GetTxBufferSizeBytes() const;

BEFORE (broken code):
  // Metric implicitly 0 because buffer size was never queried
  measure_record_item->choice.integer = 0;

AFTER (fixed code):
  uint32_t NrRlcAm::GetTxBufferSizeBytes() const {
      return m_txBufferSize; 
  }

CONNECT IN:
  File:   contrib/oran-interface/model/kpm-indication.cc
  Method: FillKpmIndicationMessageFormat1
  Code:   
    uint32_t bufferSize = rlcAmInstance->GetTxBufferSizeBytes();
    measure_record_item->choice.integer = static_cast<int32_t>(bufferSize * 100); // Float cast encoding

VERIFY COMMAND:
  NS_LOG_DEBUG("Tx Buffer Size for RNTI " << rnti << " = " << bufferSize);

EXPECTED OUTPUT AFTER FIX:
  0 to 500000 bytes

REGRESSION CHECK:
  If `m_txBufferSize` does not accurately deduct byte size upon PDU segmentation, the buffer size metric will perpetually grow.
────────────────────────────────────────────────────────

────────────────────────────────────────────────────────
KPI:          DRB.RelActNbr.5QI.UEID
BUG TYPE:     ZERO-BUG
STATUS:       OPEN

FILE:         scratch/nsoran_full_kpi_test.cc
CLASS:        SimulationScript
METHOD:       main
LINE (BEFORE):N/A

FORMULA:
  count(released_DRBs_per_RNTI)
  3GPP TS 28.552 Section 5.1.1.2

HEADER CHANGES (nsoran_full_kpi_test.h):
  // None

BEFORE (broken code):
  // Simulation runs to completion without tearing down any DRBs

AFTER (fixed code):
  // Trigger intentional bearer release to validate the KPI
  Simulator::Schedule(Seconds(5.0), &EpcHelper::DeActivateEpsBearer, epcHelper, ueDevs.Get(0), epsBearer);

CONNECT IN:
  File:   contrib/nr/model/nr-gnb-rrc.cc
  Method: RemoveUe
  Code:   
    m_relActNbr[rnti]++;
    measure_record_item->choice.integer = static_cast<int32_t>(m_relActNbr[rnti] * 100);
    m_relActNbr[rnti] = 0; // Reset every 100ms reporting window

VERIFY COMMAND:
  grep "DRB.RelActNbr" all_kpis.csv

EXPECTED OUTPUT AFTER FIX:
  1.0 (at the 5.0s mark of the simulation)

REGRESSION CHECK:
  Releasing the bearer while background TCP apps are actively pumping data might cause Socket exceptions in the test script.
────────────────────────────────────────────────────────

────────────────────────────────────────────────────────
KPI:          DRB.PdcpSduVolumeUl_Filter.UEID
BUG TYPE:     NOT-IMPLEMENTED
STATUS:       OPEN

FILE:         contrib/nr/model/nr-pdcp.cc
CLASS:        NrPdcp
METHOD:       DoReceivePdu
LINE (BEFORE):N/A

FORMULA:
  ulSduVolume = sum(PDCP_UL_SDU_bytes_per_RNTI)
  3GPP TS 28.552 Section 5.1.1.2

HEADER CHANGES (nr-pdcp.h):
  ns3::TracedCallback<uint16_t, uint8_t, uint32_t> m_rxSduVolumeTrace;

BEFORE (broken code):
  // Tracing missing for Uplink SDU volume

AFTER (fixed code):
  m_rxSduVolumeTrace(m_rnti, m_lcid, packet->GetSize());

CONNECT IN:
  File:   contrib/oran-interface/model/kpm-indication.cc
  Method: OnRxSduVolume
  Code:   
    g_ulPdcpVolume[rnti] += packetSize;
    // Inside FillKpmIndicationMessageFormat1:
    measure_record_item->choice.integer = static_cast<int32_t>(g_ulPdcpVolume[rnti] * 100);
    g_ulPdcpVolume[rnti] = 0; // Reset every 100ms reporting window

VERIFY COMMAND:
  NS_LOG_DEBUG("UL PDCP Volume for RNTI " << rnti << " = " << g_ulPdcpVolume[rnti]);

EXPECTED OUTPUT AFTER FIX:
  1000 to 150000 bytes

REGRESSION CHECK:
  If trace is fired before packet reassembly is fully completed, duplicate bytes from discarded segments could be counted.
────────────────────────────────────────────────────────

────────────────────────────────────────────────────────
KPI:          DRB.UEThpUl.UEID
BUG TYPE:     NOT-IMPLEMENTED
STATUS:       OPEN

FILE:         contrib/nr/model/nr-rlc-am.cc
CLASS:        NrRlcAm
METHOD:       DoReceivePdu
LINE (BEFORE):N/A

FORMULA:
  thpKbps = (sum(m_rxBytes_per_RNTI) * 8) / T_report_ms
  3GPP TS 28.552 Section 5.1.1.3

HEADER CHANGES (nr-rlc-am.h):
  ns3::TracedCallback<uint16_t, uint8_t, uint32_t> m_rxBytesTrace;

BEFORE (broken code):
  // No trace for accumulated RX Bytes

AFTER (fixed code):
  m_rxBytesTrace(m_rnti, m_lcid, p->GetSize());

CONNECT IN:
  File:   contrib/oran-interface/model/kpm-indication.cc
  Method: OnRxRlcBytes
  Code:   
    g_ulRxBytes[rnti] += size;
    // Inside FillKpmIndicationMessageFormat1:
    double thpKbps = (g_ulRxBytes[rnti] * 8.0) / 100.0; // Assuming 100ms window
    measure_record_item->choice.integer = static_cast<int32_t>(thpKbps * 100);
    g_ulRxBytes[rnti] = 0; // Reset every 100ms reporting window

VERIFY COMMAND:
  grep "DRB.UEThpUl.UEID" all_kpis.csv

EXPECTED OUTPUT AFTER FIX:
  500 to 50000 kbps

REGRESSION CHECK:
  Incorrect reporting window logic. If E2 Agent queries offset from 100ms, the hardcoded `/ 100.0` logic will skew the kbps calculation.
────────────────────────────────────────────────────────

────────────────────────────────────────────────────────
KPI:          RRU.PrbUsedUl.UEID
BUG TYPE:     NOT-IMPLEMENTED
STATUS:       OPEN

FILE:         contrib/nr/model/nr-mac-scheduler-tdma.cc
CLASS:        NrMacSchedulerTdma
METHOD:       AssignPrbs
LINE (BEFORE):N/A

FORMULA:
  prbUsed = sum(allocated_UL_PRBs_per_RNTI)
  3GPP TS 28.552 Section 5.1.1.2

HEADER CHANGES (nr-mac-scheduler-tdma.h):
  ns3::TracedCallback<uint16_t, uint32_t> m_ulPrbTrace;

BEFORE (broken code):
  // PRB Allocation is internal to the MAC scheduler only

AFTER (fixed code):
  m_ulPrbTrace(rnti, allocatedPrbs);

CONNECT IN:
  File:   contrib/oran-interface/model/kpm-indication.cc
  Method: OnUlPrbAllocated
  Code:   
    g_ulPrbs[rnti] += prbs;
    // Inside FillKpmIndicationMessageFormat1:
    measure_record_item->choice.integer = static_cast<int32_t>(g_ulPrbs[rnti] * 100);
    g_ulPrbs[rnti] = 0; // Reset every 100ms reporting window

VERIFY COMMAND:
  NS_LOG_DEBUG("UL PRB Allocation for RNTI " << rnti << " = " << prbs);

EXPECTED OUTPUT AFTER FIX:
  0 to 273 (depending on BWP size)

REGRESSION CHECK:
  Differentiating UL vs DL traces. Tracing the DL scheduler by mistake would duplicate metrics and corrupt PrbUsedUl values.
────────────────────────────────────────────────────────

### Summary Table

| KPI_NAME | BUG_TYPE | FILE | METHOD | STATUS | EXPECTED_RANGE |
|---|---|---|---|---|---|
| `DRB.RlcSduDelayDl.UEID` | FAKE | `contrib/nr/model/nr-rlc-um.cc` | `DoNotifyTxOpportunity` | OPEN | `0.5 to 50.0 ms` |
| `DRB.BufferSize.Qos.UEID` | ZERO-BUG | `contrib/nr/model/nr-rlc-am.cc` | `GetTxBufferSizeBytes` | OPEN | `0 to 500000 bytes` |
| `DRB.RelActNbr.5QI.UEID` | ZERO-BUG | `scratch/nsoran_full_kpi_test.cc` | `main` | OPEN | `1.0` |
| `DRB.PdcpSduVolumeUl_Filter.UEID` | NOT-IMPLEMENTED | `contrib/nr/model/nr-pdcp.cc` | `DoReceivePdu` | OPEN | `1000 to 150000 bytes` |
| `DRB.UEThpUl.UEID` | NOT-IMPLEMENTED | `contrib/nr/model/nr-rlc-am.cc` | `DoReceivePdu` | OPEN | `500 to 50000 kbps` |
| `RRU.PrbUsedUl.UEID` | NOT-IMPLEMENTED | `contrib/nr/model/nr-mac-scheduler-tdma.cc` | `AssignPrbs` | OPEN | `0 to 273` |
| `UEID.ran_UEID` | FAKE | `contrib/oran-interface/model/kpm-indication.cc` | `FillUeID` | OPEN | `Valid RNTIs` |