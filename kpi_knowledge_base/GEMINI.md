# Gemini Code Assist — Project Context File
# 3GPP TR 38.901 Channel Model Implementation in NS-O-RAN / FlexRIC

> This file is the **primary context document** for Gemini Code Assist.
> Keep it open in VS Code or reference it in every Gemini prompt.
> Last updated from: ETSI TR 138 901 V14.3.0 (2018-01)

---

## What This Project Does

This project implements the **3GPP TR 38.901 5G channel model** (frequencies 0.5–100 GHz)
inside **NS-O-RAN** (NS-3 based O-RAN simulation) and **FlexRIC** (near-RT RIC with xApps).

The formulas and parameters in this knowledge base come directly from the 3GPP spec and must
be faithfully translated into C/C++ inside the NS-3 channel modules and FlexRIC xApp logic.

---

## Knowledge Base File Map

| File | Purpose |
|------|---------|
| `3GPP_TR38901_full.md` | Complete spec as Markdown — search with Ctrl+F |
| `formulas/FORMULAS_EXTRACTED.md` | All 375 equations, tagged by section and page |
| `formulas/formula_catalog.json` | Machine-readable formula database |
| `sections/pathloss.md` | Path loss model (UMa, UMi, RMa, InH, etc.) |
| `sections/fast_fading.md` | Fast fading channel model steps |
| `sections/antenna.md` | Antenna pattern, polarization, beam gain |
| `sections/channel_coefficients.md` | Channel coefficient generation procedure |
| `sections/cdl_tdl.md` | CDL/TDL models for link-level simulation |
| `sections/los_probability.md` | LOS/NLOS probability formulas |
| `sections/delay_spread.md` | Delay spread and angular spread parameters |
| `sections/coordinate_system.md` | LCS↔GCS transformation |
| `sections/oxygen_absorption.md` | Oxygen absorption at high frequencies |
| `scripts/extract_pdf.py` | Re-run extraction on any new PDF |
| `scripts/search_formulas.py` | CLI search of the formula catalog |
| `code_context/ns3_channel_files.md` | NS-3 source files that implement the channel model |
| `code_context/flexric_kpi_files.md` | FlexRIC files for KPI / xApp logic |

---

## Critical Formulas Quick Reference

### Path Loss (Section 7.4.1)

**UMa (Urban Macro) LOS — Eq 7.4-1:**
```
PL_UMa-LOS = 28.0 + 22·log10(d_3D) + 20·log10(f_c)    [dB]
  where: d_3D = 3D distance [m], f_c = carrier frequency [GHz]
  valid: 10m ≤ d_2D ≤ d_BP'
```

**UMa LOS (far region) — Eq 7.4-1 (d > d_BP'):**
```
PL = 28.0 + 40·log10(d_3D) + 20·log10(f_c)
   - 9·log10((d_BP')² + (h_BS - h_UT)²)
```

**UMa NLOS — Eq 7.4-2:**
```
PL_UMa-NLOS = 13.54 + 39.08·log10(d_3D) + 20·log10(f_c) - 0.6·(h_UT - 1.5)
```

**UMi-Street Canyon LOS:**
```
PL = 32.4 + 21·log10(d_3D) + 20·log10(f_c)    [dB]   (d ≤ d_BP')
PL = 32.4 + 40·log10(d_3D) + 20·log10(f_c)
   - 9.5·log10((d_BP')² + (h_BS - h_UT)²)         (d > d_BP')
```

**Breakpoint distance:**
```
d_BP' = 4 · h_BS' · h_UT' · f_c / c
  h_BS' = h_BS - 1.0 [m]
  h_UT' = h_UT - 1.0 [m]
  c = 3×10⁸ m/s
```

### Shadow Fading (Section 7.4.1, Table 7.4-1)
```
PL_total = PL_mean + X_σ   where X_σ ~ N(0, σ_SF²)
σ_SF values: UMa-LOS=4dB, UMa-NLOS=6dB, UMi-LOS=4dB, UMi-NLOS=7.82dB
```

### LOS Probability (Section 7.4.2)
```
UMa:   P_LOS = min(18/d_2D, 1)·(1 - exp(-d_2D/63)) + exp(-d_2D/63)
UMi:   P_LOS = min(18/d_2D, 1)·(1 - exp(-d_2D/36)) + exp(-d_2D/36)
RMa:   P_LOS = exp(-(d_2D - 10)/1000)   for d_2D ≥ 10m
```

### O2I Penetration Loss (Section 7.4.3)
```
PL_b  = max(0, 0.5·d_2D-in) + 0.5·d_2D-in · PLtw + PLin + N(0, σ²)
PLtw  = 10·log10(Σ pᵢ·10^(-Lmaterial,i/10))   [dB]
  Standard multi-pane glass: 2 + 0.2·f  [dB]
  IRR glass:                 23 + 0.3·f  [dB]
  Concrete:                  5 + 4·f     [dB]
  Wood:                      4.85 + 0.12·f [dB]
```

### Antenna Element Pattern (Section 7.3, Eq 7.3-1 to 7.3-4)
```
A_E,H(φ)     = -min[12·(φ/φ_3dB)², SLA_V]        horizontal
A_E,V(θ)     = -min[12·((θ-90°)/θ_3dB)², A_max]  vertical
A_E(θ,φ)    = G_E,max - min[-(A_E,V(θ) + A_E,H(φ)), A_max]

  φ_3dB = 65°, θ_3dB = 65°, A_max = 30 dB, G_E,max = 8 dBi
```

### Delay Spread / Angular Spread (Section 7.5, Table 7.5-6)
```
DS  = μ_lgDS  + σ_lgDS · X    where X ~ N(0,1)
ASD = μ_lgASD + σ_lgASD · Y
ASA = μ_lgASA + σ_lgASA · Z
ZSD = μ_lgZSD + σ_lgZSD · W
ZSA = μ_lgZSA + σ_lgZSA · V
  (X,Y,Z,W,V have cross-correlations per Table 7.5-6)
```

---

## Key Parameters (UMa, f_c = 2–6 GHz range)

| Parameter | LOS | NLOS |
|-----------|-----|------|
| μ_lgDS    | -7.03 + 0.66·log10(1+f_c) | -6.44 + 0.39·log10(1+f_c) |
| σ_lgDS    | 0.66 | 0.39 |
| μ_lgASA   | 1.81 | 1.87 + 0.11·log10(1+f_c) |
| σ_lgASA   | 0.20 | 0.11 |
| μ_lgZSA   | 0.95 | -0.04·log10(1+f_c) + 1.06 |
| r_τ       | 2.5  | 2.3 |
| c_DS      | max(0.25, 6.5622 - 3.4084·log10(f_c)) | — |

---

## NS-3 Implementation Notes

### Files most likely needing modification:
```
src/spectrum/model/three-gpp-channel-model.cc     ← Main channel model
src/spectrum/model/three-gpp-channel-model.h
src/spectrum/model/three-gpp-propagation-loss-model.cc  ← Path loss
src/spectrum/model/three-gpp-propagation-loss-model.h
scratch/nr-u/nr-u-channel.cc                      ← NR-U specific
contrib/nr/model/nr-mac-scheduler*.cc             ← Scheduler
```

### FlexRIC files (xApp / KPI):
```
flexric/src/xApp/e42_xapp.c                       ← xApp entry point
flexric/src/sm/kpm_sm/                            ← KPM Service Model
flexric/examples/xApp/c/kpm/                      ← KPM xApp examples
```

---

## How to Use This File with Gemini Code Assist

### Prompt template for formula → code:
```
Read GEMINI.md and sections/pathloss.md.
In three-gpp-propagation-loss-model.cc, find where UMa path loss is computed.
Verify the formula matches EQ-XXXX from FORMULAS_EXTRACTED.md.
If it does not match exactly, suggest the corrected C++ implementation.
```

### Prompt template for KPI modification:
```
Read GEMINI.md. I want to update the SINR calculation in the FlexRIC KPM xApp.
The target formula is in sections/fast_fading.md on page 38.
Show me the current implementation and suggest the change.
```

---

## Gemini Prompt Tips

1. **Always start prompts with:** `"Read GEMINI.md first, then..."`
2. **Reference equations by ID:** `"Using EQ-0123 from FORMULAS_EXTRACTED.md..."`
3. **Reference sections by file:** `"In sections/pathloss.md, page 25..."`
4. **Ask for diff output:** `"Show the change as a unified diff"`
5. **Validate math before code:** `"Confirm the formula is dimensionally consistent, then write the C++ implementation"`
