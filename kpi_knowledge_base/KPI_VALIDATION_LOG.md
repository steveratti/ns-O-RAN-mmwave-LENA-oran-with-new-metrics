────────────────────────────────────────────────────────
KPI:              DRB.RlcSduDelayDl.UEID
FIX STATUS:       [FIXED / IN-PROGRESS / FAILED]
DATE TESTED:      [date]
SIMULATION RUN:   [scenario file name e.g. nsoran_full_kpi_test.cc]

VERIFY COMMAND USED:
  grep "DRB.RlcSduDelayDl.UEID" all_kpis.csv

ACTUAL OUTPUT (paste runtime log lines here):
  [copy raw output lines from terminal]

VALUE OBSERVED:   [number + unit e.g. 3.7 ms]
EXPECTED RANGE:   0.5 to 50.0 ms
RESULT:           [PASS / FAIL / SUSPICIOUS]

IF FAIL — ROOT CAUSE:
  [why it is still zero or out of range]

IF SUSPICIOUS — NOTES:
  [e.g. value never changes across UEs, always same number, spikes to unrealistic value]

REGRESSION CHECK RESULT:
  [did any WORKING KPI break after this fix — yes/no, which one]
────────────────────────────────────────────────────────

────────────────────────────────────────────────────────
KPI:              DRB.BufferSize.Qos.UEID
FIX STATUS:       [FIXED / IN-PROGRESS / FAILED]
DATE TESTED:      [date]
SIMULATION RUN:   [scenario file name e.g. nsoran_full_kpi_test.cc]

VERIFY COMMAND USED:
  grep "DRB.BufferSize.Qos.UEID" all_kpis.csv

ACTUAL OUTPUT (paste runtime log lines here):
  [copy raw output lines from terminal]

VALUE OBSERVED:   [number + unit e.g. 3.7 ms]
EXPECTED RANGE:   0 to 500000 bytes
RESULT:           [PASS / FAIL / SUSPICIOUS]

IF FAIL — ROOT CAUSE:
  [why it is still zero or out of range]

IF SUSPICIOUS — NOTES:
  [e.g. value never changes across UEs, always same number, spikes to unrealistic value]

REGRESSION CHECK RESULT:
  [did any WORKING KPI break after this fix — yes/no, which one]
────────────────────────────────────────────────────────

────────────────────────────────────────────────────────
KPI:              DRB.RelActNbr.5QI.UEID
FIX STATUS:       [FIXED / IN-PROGRESS / FAILED]
DATE TESTED:      [date]
SIMULATION RUN:   [scenario file name e.g. nsoran_full_kpi_test.cc]

VERIFY COMMAND USED:
  grep "DRB.RelActNbr.5QI.UEID" all_kpis.csv

ACTUAL OUTPUT (paste runtime log lines here):
  [copy raw output lines from terminal]

VALUE OBSERVED:   [number + unit e.g. 3.7 ms]
EXPECTED RANGE:   1.0
RESULT:           [PASS / FAIL / SUSPICIOUS]

IF FAIL — ROOT CAUSE:
  [why it is still zero or out of range]

IF SUSPICIOUS — NOTES:
  [e.g. value never changes across UEs, always same number, spikes to unrealistic value]

REGRESSION CHECK RESULT:
  [did any WORKING KPI break after this fix — yes/no, which one]
────────────────────────────────────────────────────────

────────────────────────────────────────────────────────
KPI:              DRB.PdcpSduVolumeUl_Filter.UEID
FIX STATUS:       [FIXED / IN-PROGRESS / FAILED]
DATE TESTED:      [date]
SIMULATION RUN:   [scenario file name e.g. nsoran_full_kpi_test.cc]

VERIFY COMMAND USED:
  grep "DRB.PdcpSduVolumeUl_Filter.UEID" all_kpis.csv

ACTUAL OUTPUT (paste runtime log lines here):
  [copy raw output lines from terminal]

VALUE OBSERVED:   [number + unit e.g. 3.7 ms]
EXPECTED RANGE:   1000 to 150000 bytes
RESULT:           [PASS / FAIL / SUSPICIOUS]

IF FAIL — ROOT CAUSE:
  [why it is still zero or out of range]

IF SUSPICIOUS — NOTES:
  [e.g. value never changes across UEs, always same number, spikes to unrealistic value]

REGRESSION CHECK RESULT:
  [did any WORKING KPI break after this fix — yes/no, which one]
────────────────────────────────────────────────────────

────────────────────────────────────────────────────────
KPI:              DRB.UEThpUl.UEID
FIX STATUS:       [FIXED / IN-PROGRESS / FAILED]
DATE TESTED:      [date]
SIMULATION RUN:   [scenario file name e.g. nsoran_full_kpi_test.cc]

VERIFY COMMAND USED:
  grep "DRB.UEThpUl.UEID" all_kpis.csv

ACTUAL OUTPUT (paste runtime log lines here):
  [copy raw output lines from terminal]

VALUE OBSERVED:   [number + unit e.g. 3.7 ms]
EXPECTED RANGE:   500 to 50000 kbps
RESULT:           [PASS / FAIL / SUSPICIOUS]

IF FAIL — ROOT CAUSE:
  [why it is still zero or out of range]

IF SUSPICIOUS — NOTES:
  [e.g. value never changes across UEs, always same number, spikes to unrealistic value]

REGRESSION CHECK RESULT:
  [did any WORKING KPI break after this fix — yes/no, which one]
────────────────────────────────────────────────────────

────────────────────────────────────────────────────────
KPI:              RRU.PrbUsedUl.UEID
FIX STATUS:       [FIXED / IN-PROGRESS / FAILED]
DATE TESTED:      [date]
SIMULATION RUN:   [scenario file name e.g. nsoran_full_kpi_test.cc]

VERIFY COMMAND USED:
  grep "RRU.PrbUsedUl.UEID" all_kpis.csv

ACTUAL OUTPUT (paste runtime log lines here):
  [copy raw output lines from terminal]

VALUE OBSERVED:   [number + unit e.g. 3.7 ms]
EXPECTED RANGE:   0 to 273
RESULT:           [PASS / FAIL / SUSPICIOUS]

IF FAIL — ROOT CAUSE:
  [why it is still zero or out of range]

IF SUSPICIOUS — NOTES:
  [e.g. value never changes across UEs, always same number, spikes to unrealistic value]

REGRESSION CHECK RESULT:
  [did any WORKING KPI break after this fix — yes/no, which one]
────────────────────────────────────────────────────────


| KPI_NAME | FIX_STATUS | VALUE_OBSERVED | EXPECTED_RANGE | RESULT | REGRESSION_OK |
|---|---|---|---|---|---|
| `DRB.RlcSduDelayDl.UEID` | [ ] | [ ] | 0.5 to 50.0 ms | [ ] | [ ] |
| `DRB.BufferSize.Qos.UEID` | [ ] | [ ] | 0 to 500000 bytes | [ ] | [ ] |
| `DRB.RelActNbr.5QI.UEID` | [ ] | [ ] | 1.0 | [ ] | [ ] |
| `DRB.PdcpSduVolumeUl_Filter.UEID` | [ ] | [ ] | 1000 to 150000 bytes | [ ] | [ ] |
| `DRB.UEThpUl.UEID` | [ ] | [ ] | 500 to 50000 kbps | [ ] | [ ] |
| `RRU.PrbUsedUl.UEID` | [ ] | [ ] | 0 to 273 | [ ] | [ ] |


TOTAL KPIS TESTED:      [6]
PASS:                   [ ]
FAIL:                   [ ]
SUSPICIOUS:             [ ]
REGRESSIONS FOUND:      [ ]
NEXT ACTION:            [what to fix next]

SAVE AS:  KPI_VALIDATION_LOG.md
USE WITH: KPI_FIX_PATCHES.md + KPI_BUG_LIST.md + KPI_SOURCE_MAP.md + GEMINI.md
PURPOSE:  Permanent record of verified runtime values — confirms each KPI
          produces realistic non-zero output from real ns-3 simulation data.