TASK: For every KPI listed in KPI_BUG_LIST.md, produce a structured fix record.
Output will be saved as KPI_FIX_PATCHES.md and used as permanent Gemini context.

FILES OPEN IN VS CODE (use as source of truth):
  - KPI_SOURCE_MAP.md
  - KPI_BUG_LIST.md
  - GEMINI.md
  - ORAN_KPI_SPECS.md
  - drb.md
  - NS3_List_of_parameter_grafana.md

FOR EACH BUG IN KPI_BUG_LIST.md, PRODUCE ONE PATCH RECORD IN THIS FORMAT:

────────────────────────────────────────────────────────
KPI:          [exact 3GPP name]
BUG TYPE:     [FAKE / ZERO-BUG / NOT-IMPLEMENTED]
STATUS:       [OPEN / FIXED / IN-PROGRESS]

FILE:         [exact file path e.g. contrib/nr/model/nr-rlc-um.cc]
CLASS:        [C++ class name]
METHOD:       [exact method name to modify]
LINE (BEFORE):[line number of broken code]

FORMULA:
  [plain text formula used in the fix]
  [reference: which 3GPP spec and section, e.g. TS 36.321 Table 6.1.3.1-1]

HEADER CHANGES (file.h):
  [any new member variables, TracedCallback, or includes to add to the .h file]
  example:
    double m_totalRlcDelayMs = 0.0;
    uint32_t m_rlcSduCount = 0;
    ns3::TracedCallback<uint16_t, uint8_t, double> m_rlcSduDelayTrace;

BEFORE (broken code):
  [exact C++ lines as they are now — copy from the file]

AFTER (fixed code):
  [corrected C++ replacement — zero literals only allowed when traffic is truly zero]

CONNECT IN (file where trace is consumed):
  File:   [e.g. contrib/oran-interface/model/kpm-indication.cc]
  Method: [e.g. FillMeasurementRecord()]
  Code:
    [C++ snippet that reads the fixed value and puts it into the E2 message]

VERIFY COMMAND:
  [grep or NS_LOG_DEBUG line to confirm non-zero output at runtime]
  example:
    grep "RlcSduDelayDl" /tmp/ns3-output.log | head -20

EXPECTED OUTPUT AFTER FIX:
  [realistic value range, e.g. "DRB.RlcSduDelayDl.UEID = 1.2 to 8.5 ms for active UE"]

REGRESSION CHECK:
  [what other KPI or method could break if this change is wrong]
────────────────────────────────────────────────────────

RULES:
  - C++ only. No Python.
  - Do not change any existing working KPI while fixing a broken one.
  - Every AFTER block must compile cleanly — no undefined variables.
  - Member variable names must not clash with existing ns-3 variables.
  - All per-UE fixes must be keyed by RNTI, not by index or position.
  - Float values encoded as int32_t: encoded = static_cast<int32_t>(value * 100)
  - After writing all patch records, print a summary table:

SUMMARY TABLE:
  Columns: KPI_NAME | BUG_TYPE | FILE | METHOD | STATUS | EXPECTED_RANGE

SAVE INSTRUCTIONS:
  SAVE AS:  KPI_FIX_PATCHES.md
  PURPOSE:  Tracks every C++ fix — before/after code, formula, verify command
  OPEN IN:  VS Code when applying or reviewing KPI fixes
  USE WITH: KPI_SOURCE_MAP.md + KPI_BUG_LIST.md + GEMINI.md