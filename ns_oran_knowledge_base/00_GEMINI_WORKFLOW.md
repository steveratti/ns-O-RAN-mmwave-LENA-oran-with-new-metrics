# AI-Assisted R&D Workflow: NS-3 / NS-O-RAN / FlexRIC
## Gemini Code Assist Master Guide

This directory is the **knowledge base** for AI-assisted development of propagation models,
path loss calculations, and O-RAN xApp logic in NS-3/NS-O-RAN/FlexRIC.

---

## How to Use This Knowledge Base with Gemini Code Assist

### Step 1 — Load context into Gemini

Open Gemini Code Assist in VS Code and start a chat session. Paste or reference these files:

```
@knowledge-base/01_channel_models_38901.md
@knowledge-base/02_lte_measurements_36214.md
@knowledge-base/03_nr_measurements_38215.md
@knowledge-base/04_gradfa_oran_xapp.md
@knowledge-base/05_ns3_file_map.md
@knowledge-base/schemas/pathloss_models.json
@knowledge-base/schemas/measurements.json
```

### Step 2 — Locate the NS-3 source files to modify

Use these Gemini prompts to locate relevant NS-3/NS-O-RAN source files:

```
Using @knowledge-base/05_ns3_file_map.md, find the C++ files in my NS-3 source tree
that implement UMa and UMi path loss models. Show me the class names and file paths.
```

```
Using @knowledge-base/01_channel_models_38901.md, identify which NS-3 propagation
model classes correspond to the 3GPP TR 38.901 scenarios (UMa, UMi, InH, RMa).
```

### Step 3 — Generate code modifications

For path loss model updates:
```
Using the UMa LOS path loss formula from @knowledge-base/01_channel_models_38901.md
(Table 7.4.1-1, equations PL1 and PL2), generate a C++ implementation that matches
the existing NS-3 ThreeGppPropagationLossModel pattern. Include the breakpoint
distance calculation and shadow fading standard deviation.
```

For KPI/measurement updates:
```
Using @knowledge-base/02_lte_measurements_36214.md and
@knowledge-base/03_nr_measurements_38215.md, show me how to add SS-RSRP and
CSI-RSRQ measurements to the NS-O-RAN KPM (Key Performance Measurement) service.
```

### Step 4 — Validate modified models

```
Review the modified path loss implementation against the reference values in
@knowledge-base/schemas/pathloss_models.json. Check that:
1. Breakpoint distances are computed correctly
2. Shadow fading std deviations match Table 7.4.1-1
3. LOS/NLOS switching logic follows Table 7.4.2-1
```

---

## Quick Reference: Key Files in This Knowledge Base

| File | Contents |
|------|----------|
| `01_channel_models_38901.md` | All path loss formulas from 3GPP TR 38.901 (UMa, UMi, InH, RMa), LOS probability, O2I penetration, antenna modelling, fast fading |
| `02_lte_measurements_36214.md` | Complete LTE (4G) measurement definitions: RSRP, RSRQ, RSSI, RS-SINR, S-RSRP, timing measurements |
| `03_nr_measurements_38215.md` | Complete 5G NR measurement definitions: SS-RSRP, CSI-RSRP, SS-RSRQ, CSI-RSRQ, SS-SINR, CSI-SINR |
| `04_gradfa_oran_xapp.md` | GradFA research paper: backdoor detection in DRL-based O-RAN xApps, KPM feature groups, Q-value gap methodology |
| `05_ns3_file_map.md` | NS-3 source file map for propagation, channel models, and O-RAN integration points |
| `schemas/pathloss_models.json` | Machine-readable path loss parameters for all 3GPP TR 38.901 scenarios |
| `schemas/measurements.json` | Machine-readable measurement definitions for LTE and NR |
| `ns3-patterns/pathloss_template.cc` | C++ template matching NS-3 ThreeGppPropagationLossModel pattern |
| `ns3-patterns/kpm_measurement_template.cc` | C++ template for NS-O-RAN KPM measurement reporting |

---

## Workflow Overview

```
PDF Documents (3GPP Specs + Research Papers)
        │
        ▼
knowledge-base/ (this directory)
  ├── Structured Markdown (human + AI readable)
  ├── JSON Schemas (machine-readable parameters)
  └── C++ Templates (NS-3 implementation patterns)
        │
        ▼
Gemini Code Assist in VS Code
  ├── Understands the mathematical models
  ├── Knows the NS-3 source file structure
  └── Generates/validates C++ code modifications
        │
        ▼
NS-3 / NS-O-RAN / FlexRIC Source Code
  ├── src/propagation/model/          ← Path loss models
  ├── src/nr/model/                   ← NR channel models
  ├── contrib/oran/model/             ← O-RAN KPM + xApp
  └── contrib/flexric/               ← FlexRIC integration
```

---

## Recommended Gemini Prompts by Task

### Modify path loss model
```
I need to modify the UMi-Street Canyon NLOS path loss in NS-3. According to
@knowledge-base/01_channel_models_38901.md (Section 7.4.1, UMi NLOS formula):

  PL_UMi-NLOS = max(PL_UMi-LOS, PL'_UMi-NLOS)
  PL'_UMi-NLOS = 35.3*log10(d3D) + 22.4 + 21.3*log10(fc) - 0.3*(hUT - 1.5)
  σ_SF = 7.82 dB

Find the current NS-3 implementation of this formula, show me the diff needed to
update it, and verify the shadow fading standard deviation is correctly set.
```

### Add NR measurement to xApp
```
Using @knowledge-base/03_nr_measurements_38215.md (Section 5.1.1 SS-RSRP definition)
and @knowledge-base/04_gradfa_oran_xapp.md (KPM feature groups), add SS-RSRP
reporting to the NS-O-RAN near-RT RIC KPM service. The measurement should:
- Average linearly over SSB resource elements
- Report in dBm (converted from linear W)
- Map to the E2SM-KPM ASN.1 PM container
```

### Implement LOS probability switching
```
Using @knowledge-base/01_channel_models_38901.md (Table 7.4.2-1), implement the
UMa LOS probability function in C++:
  - PrLOS = 1 for d2D ≤ 18m
  - PrLOS = complex formula for d2D > 18m (includes C'(hUT) correction)
This should be integrated into the NS-3 ThreeGppUmaPropagationLossModel.
```

### Implement O2I penetration loss
```
Using @knowledge-base/01_channel_models_38901.md (Section 7.4.3), implement the
O2I building penetration loss for the high-loss model:
  PL_total = PL_b + PL_tw + PL_in + N(0, σP²)
  PL_tw (high-loss) = 5 - 10*log10(0.7*10^(-L_IRRglass/10) + 0.3*10^(-L_concrete/10))
  L_IRRglass = 23 + 0.3f  [f in GHz]
  L_concrete = 5 + 4f
  PLin = 0.5 * d2D_in
  σP = 6.5 dB
```
