# Context Index — NS-O-RAN Knowledge Base
# Quick lookup: which file answers which question

> This file is a navigation aid for Gemini Code Assist.
> Always keep GEMINI.md open alongside whichever file is listed here.

---

## By Topic

### Path Loss Models (3GPP TR 38.901 §7.4)

| What you need | File |
|---------------|------|
| All path loss formulas (UMa, UMi, RMa, InH) — compact | `@01_channel_models_38901.md` §3 |
| Path loss formulas — full spec text | `@sections/pathloss.md` |
| LOS/NLOS probability formulas | `@01_channel_models_38901.md` §4, `@sections/los_probability.md` |
| O2I building penetration loss | `@01_channel_models_38901.md` §5 |
| All 375 equations with page refs | `@formulas/FORMULAS_EXTRACTED.md` |
| Machine-readable path loss parameters (JSON) | `@schemas/pathloss_models.json` |
| Path loss formula as plain table | `@3GPP_PATHLOSS_SPEC.md` |

### Channel Model — Fast Fading (3GPP TR 38.901 §7.5)

| What you need | File |
|---------------|------|
| Fast fading steps 1–11 overview | `@sections/fast_fading.md` |
| Channel coefficient generation (Step 11) | `@sections/channel_coefficients.md` |
| Delay spread and angular spread parameters | `@sections/delay_spread.md` |
| CDL/TDL models | `@sections/cdl_tdl.md` |
| Antenna pattern, polarization | `@sections/antenna.md` |
| Coordinate system (LCS↔GCS) | `@sections/coordinate_system.md` |
| Oxygen absorption (mmWave) | `@sections/oxygen_absorption.md` |

### Radio Measurements

| What you need | File |
|---------------|------|
| LTE measurements: RSRP, RSRQ, RSSI, RS-SINR | `@02_lte_measurements_36214.md` |
| NR measurements: SS-RSRP, SS-RSRQ, SS-SINR | `@03_nr_measurements_38215.md` |
| Measurement reporting ranges and encoding | `@02_lte_measurements_36214.md` §6, `@03_nr_measurements_38215.md` §6 |
| All 41 NS-O-RAN KPIs — quick table | `@kpi/KPI_QUICK_REFERENCE.md` |
| KPI full descriptions, bin decoders, source files | `@kpi/KPI_CATALOG.md` |
| KPI machine-readable database (JSON) | `@kpi/kpi_database.json` |
| KPI parameters by layer (PHY/MAC/PDCP/RRC) | `@ORAN_KPI_SPECS.md` |

### O-RAN xApp / DRL

| What you need | File |
|---------------|------|
| GradFA backdoor detection algorithm | `@04_gradfa_oran_xapp.md` |
| ColO-RAN 15-dim state space | `@04_gradfa_oran_xapp.md` §1, `@schemas/measurements.json` |
| Shannon throughput and latency models | `@04_gradfa_oran_xapp.md` §3 |
| FlexRIC xApp subscription pattern | `@04_gradfa_oran_xapp.md` §7 |
| KPM/RC xApp source files | `@code_context/flexric_kpi_files.md` |

### NS-3 / NS-O-RAN Source Code

| What you need | File |
|---------------|------|
| Which .cc/.h file implements what | `@05_ns3_file_map.md` |
| NS-3 channel model source files detail | `@code_context/ns3_channel_files.md` |
| C++ path loss implementation template | `@ns3-patterns/pathloss_template.cc` |
| C++ KPM measurement reporter template | `@ns3-patterns/kpm_measurement_template.cc` |
| Validation reference values | `@ns3-patterns/channel_model_validation.cc` |
| RLC SDU delay implementation guide | `@07_drb_rlc_delay.md` |
| **C++ library map — FlexRIC + ns-O-RAN + NS-3 NR paths + build commands** | `@06_cpp_modification_guide.md` |

### KPI Debugging & New KPI Development

| What you need | File |
|---------------|------|
| All 50 KPIs — working / zero-bug / not-yet status | `@kpi/08_kpi_zero_analysis.md` |
| Root causes for zero-value KPIs + fix patches | `@kpi/08_kpi_zero_analysis.md` §3–5 |
| 15 new KPIs from Xavier et al. ICC 2023 + SSRN 2024 | `@kpi/09_custom_kpi_from_papers.md` |
| Paper feature → E2SM-KPM name mapping table | `@kpi/09_custom_kpi_from_papers.md` §1–2 |
| Step-by-step C++ implementation per new KPI | `@kpi/09_custom_kpi_from_papers.md` §4 |
| Attack detection ML feature vector (Python xApp) | `@kpi/09_custom_kpi_from_papers.md` §6 |
| Complete FlexRIC xApp subscription — all 50 KPIs | `@kpi/09_custom_kpi_from_papers.md` §5 |

### Setup / Workflow

| What you need | File |
|---------------|------|
| Full setup guide (install, VS Code, workspace) | `@SETUP_GUIDE.md` |
| AI-assisted workflow steps | `@00_GEMINI_WORKFLOW.md` |
| Formula CLI search | `scripts/search_formulas.py` |
| KPI CLI search | `scripts/search_kpis.py` |
| Add 3GPP annotations to C++ | `scripts/annotate_cpp.py` |
| Extract new PDF spec | `scripts/extract_pdf.py` |

---

## By File — What Each File Contains

| File | Size | Contents |
|------|------|----------|
| `GEMINI.md` | ~7KB | Master context: SOP, all key formulas, file map, prompt templates |
| `CONTEXT_INDEX.md` | ~3KB | This navigation index |
| `SETUP_GUIDE.md` | ~9KB | Installation, VS Code workspace, prompt patterns |
| `00_GEMINI_WORKFLOW.md` | ~6KB | Step-by-step AI workflow for path loss, KPM, xApp tasks |
| `01_channel_models_38901.md` | ~11KB | **Compact** path loss formulas, LOS probability, O2I — best for context |
| `02_lte_measurements_36214.md` | ~7KB | LTE measurements: RSRP/RSRQ/RSSI/RS-SINR definitions + NS-3 mapping |
| `03_nr_measurements_38215.md` | ~9KB | NR measurements: SS-RSRP/SS-SINR/CSI variants + NS-3 mapping |
| `04_gradfa_oran_xapp.md` | ~10KB | GradFA detection algo, ColO-RAN simulator, xApp DRL |
| `05_ns3_file_map.md` | ~8KB | NS-3 source file map with class names and method signatures |
| `ORAN_KPI_SPECS.md` | ~3KB | All KPI parameters organized by network layer |
| `3GPP_PATHLOSS_SPEC.md` | ~3KB | Path loss table (plain math — no LaTeX) |
| `06_cpp_modification_guide.md` | ~19KB | **C++ library map** — FlexRIC/ns-O-RAN/NS-3 NR paths, build cmds, Agent Mode fix prompts per KPI |
| `07_drb_rlc_delay.md` | ~7KB | Step-by-step: implement real DRB.RlcSduDelayDl.UEID metric |
| `kpi/08_kpi_zero_analysis.md` | ~19KB | **KPI status audit** — all 50 KPIs, root causes for zero values, full fix prompts |
| `kpi/09_custom_kpi_from_papers.md` | ~23KB | **New KPIs from ICC 2023 + SSRN 2024** — 15 UL/PHY KPIs, paper→E2SM mapping, C++ impl steps |
| `kpi/KPI_QUICK_REFERENCE.md` | ~8KB | All 41 existing KPIs in one table with units and SINR/MCS bin decoder |
| `kpi/KPI_CATALOG.md` | ~17KB | Full KPI descriptions, formulas, source files |
| `kpi/kpi_database.json` | ~16KB | Machine-readable KPI database |
| `formulas/FORMULAS_EXTRACTED.md` | ~37KB | All 375 equations, tagged by section and page |
| `formulas/formula_catalog.json` | ~62KB | Machine-readable formula database |
| `sections/pathloss.md` | ~46KB | Path loss — full spec text |
| `sections/fast_fading.md` | ~53KB | Fast fading — full spec text |
| `sections/antenna.md` | ~58KB | Antenna model — full spec text |
| `sections/delay_spread.md` | ~79KB | Delay/angular spread — full spec text |
| `sections/cdl_tdl.md` | ~40KB | CDL/TDL models |
| `sections/los_probability.md` | ~104KB | LOS probability — full spec text |
| `sections/coordinate_system.md` | ~92KB | Coordinate transforms — full spec text |
| `sections/channel_coefficients.md` | ~148KB | Channel coefficients — full spec text |
| `sections/oxygen_absorption.md` | ~24KB | Oxygen absorption |
| `schemas/pathloss_models.json` | ~10KB | Machine-readable path loss parameters |
| `schemas/measurements.json` | ~12KB | Machine-readable measurement definitions |
| `ns3-patterns/pathloss_template.cc` | ~14KB | Complete C++ path loss template |
| `ns3-patterns/kpm_measurement_template.cc` | ~10KB | C++ KPM measurement reporter template |
| `ns3-patterns/channel_model_validation.cc` | ~8KB | Validation test cases with reference values |
| `code_context/ns3_channel_files.md` | ~4KB | NS-3 file × formula cross-reference |
| `code_context/flexric_kpi_files.md` | ~5KB | FlexRIC file × KPI cross-reference |
| `3GPP_TR38901_full.md` | ~242KB | Complete spec as Markdown — use Ctrl+F |

---

## Recommended Files to Keep Open Together

**For path loss work:**
```
GEMINI.md  +  01_channel_models_38901.md  +  code_context/ns3_channel_files.md
```

**For KPM / xApp work:**
```
GEMINI.md  +  kpi/KPI_QUICK_REFERENCE.md  +  code_context/flexric_kpi_files.md
```

**For NR measurements:**
```
GEMINI.md  +  03_nr_measurements_38215.md  +  05_ns3_file_map.md
```

**For DRL / GradFA xApp:**
```
GEMINI.md  +  04_gradfa_oran_xapp.md  +  schemas/measurements.json
```

**For fixing zero-value KPIs (DRB.RlcSduDelayDl, DRB.BufferSize):**
```
GEMINI.md  +  kpi/08_kpi_zero_analysis.md  +  06_cpp_modification_guide.md  +  07_drb_rlc_delay.md
```

**For adding new KPIs from research papers (UL bitrate, BSR, PHR, CQI, SINR):**
```
GEMINI.md  +  kpi/09_custom_kpi_from_papers.md  +  06_cpp_modification_guide.md  +  kpi/KPI_CATALOG.md
```

**For attack detection ML xApp:**
```
GEMINI.md  +  kpi/09_custom_kpi_from_papers.md  +  04_gradfa_oran_xapp.md  +  schemas/measurements.json
```
