# Full KPI Source Map

| KPI_NAME | LAYER | DIRECTION | FILE_PATH | CLASS | METHOD | VARIABLE | FORMULA | UNIT | RANGE | GRANULARITY | STATUS |
|---|---|---|---|---|---|---|---|---|---|---|---|
| `L1M.RS-SINR.Bin{34..127}.UEID` | PHY | DL | `contrib/nr/model/nr-ue-phy.cc` | `NrUePhy` | `GenerateDlCqiReport()` | `m_wbCqi` | `floor(2 * SINR_dB_per_RNTI) + 46` | index | 0 to 127 | per-UE | WORKING |
| `L1M.DL.CQI.UEID` | PHY | DL | `contrib/nr/model/nr-phy.cc` | `NrPhy` | `GenerateDlCqiReport()` | `m_wbCqi` | `cqi_value_per_RNTI` | index | 0 to 15 | per-UE | NOT-IMPLEMENTED |
| `L1M.DL.RI.UEID` | PHY | DL | `contrib/nr/model/nr-phy.cc` | `NrPhy` | `GetRiFromCqi()` | `m_ri` | `rank_indicator_per_RNTI` | count | 1 to 4 | per-UE | NOT-IMPLEMENTED |
| `L1M.UL.PUSCH.SINR.UEID` | PHY | UL | `contrib/nr/model/nr-gnb-phy.cc` | `NrGnbPhy` | `ComputeUlSinr()` | `m_ulSinr` | `10 * log10(PUSCH_power_per_RNTI / Noise_power)` | dB | -23 to 40 | per-UE | NOT-IMPLEMENTED |
| `RRU.PrbUsedDl.UEID` | MAC | DL | `contrib/nr/model/nr-mac-scheduler-tdma.cc` | `NrMacSchedulerTdma` | `AssignPrbs()` | `m_prbAllocated` | `sum(allocated_DL_PRBs_per_RNTI)` | count | 0 to 273 | per-UE | WORKING |
| `CARR.PDSCHMCSDist.Bin{1..6}.UEID` | MAC | DL | `contrib/nr/model/nr-mac-scheduler-tdma.cc` | `NrMacSchedulerTdma` | `SelectMcs()` | `m_mcs` | `count(MCS_allocations_per_RNTI_in_bin_range)` | count | 0 to 29 | per-UE | WORKING |
| `TB.TotNbrDl.1.UEID` | PHY | DL | `contrib/nr/model/nr-spectrum-phy.cc` | `NrSpectrumPhy` | `EndRxData()` | `m_tbTotal` | `sum(MAC_RLC_PDUs_received_per_RNTI)` | count | 0+ | per-UE | WORKING |
| `TB.ErrTotalNbrDl.1.UEID` | PHY | DL | `contrib/nr/model/nr-spectrum-phy.cc` | `NrSpectrumPhy` | `EndRxData()` | `m_tbErrTotal` | `sum(MAC_RLC_PDUs_with_error_per_RNTI)` | count | 0+ | per-UE | WORKING |
| `DRB.BufferSize.Qos.UEID` | RLC | DL | `contrib/nr/model/nr-rlc-am.cc` | `NrRlcAm` | `GetTxBufferSizeBytes()` | `m_txBufferSize` | `sum(SDU_bytes_in_TX_buffer_per_RNTI)` | bytes | 0+ | per-UE | ZERO-BUG |
| `DRB.RlcSduDelayDl.UEID` | RLC | DL | `contrib/oran-interface/model/kpm-indication.cc` | `KpmIndicationMessage` | `FillKpmIndicationMessageFormat1()` | `meas_value` | `m_totalRlcDelayMs_per_RNTI / m_rlcSduCount_per_RNTI` | ms | 0+ | per-UE | FAKE |
| `DRB.PdcpSduVolumeDl_Filter.UEID` | PDCP | DL | `contrib/nr/model/nr-pdcp.cc` | `NrPdcp` | `DoReceivePdu()` | `m_txSduBytes` | `sum(PDCP_DL_SDU_bytes_per_RNTI)` | bytes | 0+ | per-UE | WORKING |
| `DRB.UEThpDl.UEID` | MAC | DL | `contrib/nr/model/nr-gnb-mac.cc` | `NrGnbMac` | `DoTransmitPdu()` | `m_txBytes` | `(sum(m_txBytes_per_RNTI) * 8) / T_report_ms` | kbps | 0+ | per-UE | WORKING |
| `DRB.EstabSucc.5QI.UEID` | RRC | Both | `contrib/nr/model/nr-gnb-rrc.cc` | `NrGnbRrc` | `AddUeMeasReport()` | `m_estabSucc` | `count(established_DRBs_per_RNTI)` | count | 0+ | per-UE | WORKING |
| `DRB.RelActNbr.5QI.UEID` | RRC | Both | `contrib/nr/model/nr-gnb-rrc.cc` | `NrGnbRrc` | `RemoveUe()` | `m_relActNbr` | `count(released_DRBs_per_RNTI)` | count | 0+ | per-UE | ZERO-BUG |
| `DRB.PdcpSduVolumeUl_Filter.UEID` | PDCP | UL | `contrib/nr/model/nr-pdcp.cc` | `NrPdcp` | `DoReceivePduFromAbove()` | `m_txSduBytes` | `sum(PDCP_UL_SDU_bytes_per_RNTI)` | bytes | 0+ | per-UE | NOT-IMPLEMENTED |
| `DRB.UEThpUl.UEID` | RLC | UL | `contrib/nr/model/nr-rlc-am.cc` | `NrRlcAm` | `DoReceivePdu()` | `m_rxBytes` | `(sum(m_rxBytes_per_RNTI) * 8) / T_report_ms` | kbps | 0+ | per-UE | NOT-IMPLEMENTED |
| `RRU.PrbUsedUl.UEID` | MAC | UL | `contrib/nr/model/nr-mac-scheduler-tdma.cc` | `NrMacSchedulerTdma` | `AssignPrbs()` | `m_ulPrbAllocated` | `sum(allocated_UL_PRBs_per_RNTI)` | count | 0 to 273 | per-UE | NOT-IMPLEMENTED |
| `UEID.ran_UEID` | E2AP | Both | `contrib/oran-interface/model/kpm-indication.cc` | `KpmIndicationMessage` | `FillKpmIndicationMessageFormat3()` | `ran_ue_id` | `RNTI_from_context` | ID | N/A | per-UE | FAKE |