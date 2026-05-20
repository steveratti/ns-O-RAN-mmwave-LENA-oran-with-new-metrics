# Active KPI Bug Tracker

| KPI_NAME | FILE_PATH | LINE_NUMBER | BUG_TYPE | ROOT_CAUSE | FIX_METHOD |
|---|---|---|---|---|---|
| `UEID.ran_UEID` | `contrib/oran-interface/model/kpm-indication.cc` | 1056 | FAKE | The UE ID array is hardcoded to `0x01, 0x00...` instead of using the real RNTI. | Extract the real RNTI from the `ueIndication` context and encode it. |
| `DRB.RlcSduDelayDl.UEID` | `contrib/oran-interface/model/kpm-indication.cc` | 930 | FAKE | E2 agent sends a hardcoded string `DRB.RlcSduDelayDl_Fake` and 0.0 value. | Modify `nr-rlc-um.cc` to attach/calculate `RlcSduArrivalTag` in `DoTransmitPdcpPdu` and `DoNotifyTxOpportunity`, expose via TraceSource, and map in E2 agent. |
| `DRB.BufferSize.Qos.UEID` | `contrib/nr/model/nr-rlc-am.cc` | N/A | ZERO-BUG | The E2 KPM builder extracts a value, but the RLC/PDCP buffer metric is never populated from the ns-3 queue. | Add `GetTxBufferSizeBytes()` to `NrRlcAm` to fetch active buffer volume. |
| `DRB.RelActNbr.5QI.UEID` | `scratch/nsoran_full_kpi_test.cc` | N/A | ZERO-BUG | Continuous traffic simulation doesn't trigger DRB release events naturally. | Add `Simulator::Schedule` to trigger a simulated `DeActivateEpsBearer` for a specific UE. |
| `DRB.PdcpSduVolumeUl_Filter.UEID` | `contrib/nr/model/nr-pdcp.cc` | N/A | NOT-IMPLEMENTED | Uplink data tracing is missing. | Add `m_txSduBytes` tracking in `DoReceivePduFromAbove()`. |
| `DRB.UEThpUl.UEID` | `contrib/nr/model/nr-rlc-am.cc` | N/A | NOT-IMPLEMENTED | Uplink byte tracking for throughput is not configured in E2 agent mapping. | Expose UL `m_rxBytes` accumulation to `kpm-indication.cc`. |
| `RRU.PrbUsedUl.UEID` | `contrib/nr/model/nr-mac-scheduler-tdma.cc` | N/A | NOT-IMPLEMENTED | UL PRB allocations are computed but never piped to KPM indications. | Retrieve the UL PRB allocation matrix. |