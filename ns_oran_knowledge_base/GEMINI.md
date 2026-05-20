# GEMINI.md — Primary Context File
# NS-3 / NS-O-RAN / FlexRIC + 3GPP TR 38.901 Knowledge Base

> **Always keep this file open in VS Code.**
> Gemini Code Assist reads open editor tabs as context.
> This is a PhD-level wireless network research workflow for modifying path loss models,
> propagation calculations, and O-RAN xApp logic in NS-3/NS-O-RAN/FlexRIC.
>
> **Source spec:** ETSI TR 138 901 V14.3.0 (2018-01) — 3GPP TR 38.901 Release 14
> **Frequency range:** 0.5–100 GHz
> **Development environment:** Ubuntu/WSL + VS Code + NS-3 (C/C++) + FlexRIC (C)

---

## Standard Operating Procedure

### When modifying a path loss model:
1. Look up formula in `@01_channel_models_38901.md` (Section 3)
2. Find NS-3 source file in `@05_ns3_file_map.md` (Section 1–2)
3. Use `@ns3-patterns/pathloss_template.cc` as the C++ pattern
4. Verify against `@ns3-patterns/channel_model_validation.cc`

### When adding a KPM measurement:
1. Look up definition in `@02_lte_measurements_36214.md` or `@03_nr_measurements_38215.md`
2. Find reporter class in `@05_ns3_file_map.md` (Section 5)
3. Use `@ns3-patterns/kpm_measurement_template.cc` as the C++ pattern

### When working on O-RAN xApp / DRL:
1. Reference `@04_gradfa_oran_xapp.md` for ColO-RAN state space and GradFA algorithm
2. The 15-dim state vector is in `@schemas/measurements.json` → `gradfa_observation_space`
3. FlexRIC integration points are in `@code_context/flexric_kpi_files.md`

### When generating C++ code for NS-3:
- Use `std::log10()` (not `log()`), `std::sqrt()`, `std::exp()`, `std::pow()`, `std::max()`, `std::min()`
- Frequency: **GHz** in path loss formulas; **Hz** for breakpoint distance calculation
- Path loss values are in **dB**; received power in **dBm** or **W** (linear)
- NS-3 returns path loss as **negative dB** offset from `DoCalcRxPower()`
- Always add shadow fading separately: `N(0, σSF²)` additive term in log domain

---

## File Map — What to Open for Each Task

| Task | Open These Files |
|------|-----------------|
| Path loss formula (UMa/UMi/RMa/InH) | `GEMINI.md` + `@01_channel_models_38901.md` |
| LTE measurements (RSRP, RSRQ, RSSI) | `GEMINI.md` + `@02_lte_measurements_36214.md` |
| NR measurements (SS-RSRP, SS-SINR)  | `GEMINI.md` + `@03_nr_measurements_38215.md` |
| O-RAN xApp / DRL / GradFA detection  | `GEMINI.md` + `@04_gradfa_oran_xapp.md` |
| NS-3 source file locations           | `GEMINI.md` + `@05_ns3_file_map.md` |
| NS-O-RAN KPI names and InfluxDB tags | `GEMINI.md` + `@kpi/KPI_QUICK_REFERENCE.md` |
| KPI detail, formulas, bin decoders   | `GEMINI.md` + `@kpi/KPI_CATALOG.md` |
| **KPI zero-value bug analysis + fix patches** | `GEMINI.md` + `@kpi/08_kpi_zero_analysis.md` |
| **New KPIs from research papers (UL/PHY/BSR/PHR)** | `GEMINI.md` + `@kpi/09_custom_kpi_from_papers.md` |
| **C++ library paths + Agent Mode fix prompts** | `GEMINI.md` + `@06_cpp_modification_guide.md` |
| All 375 extracted equations          | `GEMINI.md` + `@formulas/FORMULAS_EXTRACTED.md` |
| Fast fading channel steps            | `GEMINI.md` + `@sections/fast_fading.md` |
| Antenna pattern, polarization        | `GEMINI.md` + `@sections/antenna.md` |
| Channel coefficient generation       | `GEMINI.md` + `@sections/channel_coefficients.md` |
| LOS/NLOS probability                 | `GEMINI.md` + `@sections/los_probability.md` |
| Delay / angular spread parameters    | `GEMINI.md` + `@sections/delay_spread.md` |
| CDL/TDL link-level models            | `GEMINI.md` + `@sections/cdl_tdl.md` |
| Coordinate system (LCS↔GCS)         | `GEMINI.md` + `@sections/coordinate_system.md` |
| Oxygen absorption (mmWave)           | `GEMINI.md` + `@sections/oxygen_absorption.md` |
| FlexRIC xApp KPI files               | `GEMINI.md` + `@code_context/flexric_kpi_files.md` |
| NS-3 channel model source files      | `GEMINI.md` + `@code_context/ns3_channel_files.md` |
| RLC SDU delay implementation         | `GEMINI.md` + `@07_drb_rlc_delay.md` |
| Full spec text (search)              | `@3GPP_TR38901_full.md` (Ctrl+F) |

---

## Critical Formulas Quick Reference

### Breakpoint Distances

```
d'BP (UMa/UMi) = 4 * h'BS * h'UT * fc_Hz / c        [m]
dBP  (RMa)     = 2*pi * hBS * hUT * fc_Hz / c        [m]

h'BS = hBS - hE   (hE = 1m for UMi; hE depends on hUT for UMa)
h'UT = hUT - hE
c    = 3.0e8 m/s
```

### UMa Path Loss (Table 7.4.1-1)

```
LOS  (d2D <= d'BP):  PL = 28.0 + 22*log10(d3D) + 20*log10(fc_GHz)           sigSF=4dB
LOS  (d2D >  d'BP):  PL = 28.0 + 40*log10(d3D) + 20*log10(fc_GHz)
                          - 9*log10((d'BP)^2 + (hBS-hUT)^2)                  sigSF=4dB
NLOS:                PL = max(PL_UMa_LOS,
                         13.54 + 39.08*log10(d3D) + 20*log10(fc) - 0.6*(hUT-1.5))
                                                                               sigSF=6dB
```

### UMi-Street Canyon Path Loss (Table 7.4.1-1)

```
LOS  (d2D <= d'BP):  PL = 32.4 + 21*log10(d3D) + 20*log10(fc_GHz)           sigSF=4dB
LOS  (d2D >  d'BP):  PL = 32.4 + 40*log10(d3D) + 20*log10(fc_GHz)
                          - 9.5*log10((d'BP)^2 + (hBS-hUT)^2)                sigSF=4dB
NLOS:                PL = max(PL_UMi_LOS,
                         35.3*log10(d3D) + 22.4 + 21.3*log10(fc) - 0.3*(hUT-1.5))
                                                                               sigSF=7.82dB
```

### InH-Office Path Loss (Table 7.4.1-1)

```
LOS:   PL = 32.4 + 17.3*log10(d3D) + 20*log10(fc)   sigSF=3dB
NLOS:  PL = max(PL_InH_LOS, 38.3*log10(d3D) + 17.3 + 24.9*log10(fc))
                                                       sigSF=8.03dB
```

### RMa Path Loss (Table 7.4.1-1)

```
LOS PL1 (d2D <= dBP):
  PL1 = 20*log10(40*pi*d3D*fc/3)
        + min(0.03*h^1.72, 10)*log10(d3D)
        - min(0.044*h^1.72, 14.77)
        + 0.002*log10(h)*d3D                          sigSF=4dB

LOS PL2 (dBP <= d2D <= 10km):
  PL2 = PL1(dBP) + 40*log10(d3D/dBP)                sigSF=6dB

NLOS: PL = max(PL_RMa_LOS,
          161.04 - 7.1*log10(W) + 7.5*log10(h)
          - (24.37 - 3.7*(h/hBS)^2)*log10(hBS)
          + (43.42 - 3.1*log10(hBS))*(log10(d3D) - 3)
          + 20*log10(fc) - (3.2*(log10(11.75*hUT))^2 - 4.97))
                                                       sigSF=8dB
```

### LOS Probability (Section 7.4.2)

```
UMa: P_LOS = min(18/d2D, 1)*(1 - exp(-d2D/63)) + exp(-d2D/63)
             [+ C'(hUT) correction for hUT > 13m, see 01_channel_models_38901.md §4]
UMi: P_LOS = min(18/d2D, 1)*(1 - exp(-d2D/36)) + exp(-d2D/36)
RMa: P_LOS = exp(-(d2D - 10)/1000)   for d2D >= 10m
```

### Shadow Fading

```
PL_total = PL_mean + X_sigSF   where X_sigSF ~ N(0, sigSF^2)
Applied additively in dB domain.
sigSF values: UMa-LOS=4dB, UMa-NLOS=6dB, UMi-LOS=4dB, UMi-NLOS=7.82dB
```

### O2I Penetration Loss (Section 7.4.3)

```
PL_total = PL_b + PL_tw + PL_in + N(0, sigP^2)

Low-loss model:
  PL_tw = 5  - 10*log10(0.3*10^(-(2+0.2*f)/10) + 0.7*10^(-(5+4*f)/10))
  sigP = 4.4 dB

High-loss model:
  PL_tw = 5  - 10*log10(0.7*10^(-L_IRRglass/10) + 0.3*10^(-L_concrete/10))
  L_IRRglass = 23 + 0.3*f,  L_concrete = 5 + 4*f   [f in GHz]
  sigP = 6.5 dB

PL_in = 0.5 * d2D_in   [d2D_in = random indoor depth, m]
```

### Antenna Element Pattern (Section 7.3, Eq 7.3-1 to 7.3-4)

```
A_E,H(phi)   = -min[12*(phi/phi_3dB)^2, SLA_V]          [horizontal]
A_E,V(theta) = -min[12*((theta-90)/theta_3dB)^2, A_max]  [vertical]
A_E(theta,phi) = GE_max - min[-(A_E,V + A_E,H), A_max]

Default values:
  phi_3dB = 65 deg, theta_3dB = 65 deg, A_max = 30 dB, GE_max = 8 dBi
```

### Delay / Angular Spread (Section 7.5, Table 7.5-6)

```
DS  = 10^(mu_lgDS  + sig_lgDS  * X)    X ~ N(0,1)
ASD = 10^(mu_lgASD + sig_lgASD * Y)
ASA = 10^(mu_lgASA + sig_lgASA * Z)

UMa LOS parameters (fc in GHz):
  mu_lgDS  = -7.03 + 0.66*log10(1+fc)
  sig_lgDS = 0.66
  mu_lgASA = 1.81,  sig_lgASA = 0.20
  r_tau    = 2.5
  c_DS     = max(0.25, 6.5622 - 3.4084*log10(fc))
```

### KPM / Radio Measurements

```
RSRP (LTE, TS 36.214):
  RSRP_W   = (1/N_RE) * sum(|RS_RE_power_W|)
  RSRP_dBm = 10*log10(RSRP_W * 1000)
  Report encoding: RSRP + 140 → integer [0..97]

SS-RSRP (NR, TS 38.215):
  SS-RSRP_W   = (1/N_SSS_RE) * sum(|SSS_RE_power_W|)
  SS-RSRP_dBm = 10*log10(SS-RSRP_W * 1000)
  Report encoding: SS-RSRP + 156 → integer [0..127]

RSRQ / SS-RSRQ:
  RSRQ_dB = 10*log10(N_RB) + RSRP_dBm - RSSI_dBm

Shannon Throughput (ColO-RAN/GradFA, Eq. 1):
  T_i = f_i * N_PRB * B_PRB * log2(1 + SINR_linear) * min(1, 1.5*d_i)
```

---

## Key Physical Constants (use in C++)

```cpp
static constexpr double C_LIGHT_M_S     = 3.0e8;    // speed of light [m/s]
static constexpr double PI              = M_PI;      // pi
static constexpr double K_BOLTZMANN    = 1.38e-23;  // Boltzmann [J/K]
static constexpr double T_REFERENCE_K  = 290.0;     // reference temperature [K]
static constexpr double THERMAL_NOISE_DBM_HZ = -174.0; // noise density [dBm/Hz]
```

---

## Key Parameters — UMa (fc = 2–6 GHz range)

| Parameter | LOS | NLOS |
|-----------|-----|------|
| mu_lgDS   | -7.03 + 0.66*log10(1+fc) | -6.44 + 0.39*log10(1+fc) |
| sig_lgDS  | 0.66 | 0.39 |
| mu_lgASA  | 1.81 | 1.87 + 0.11*log10(1+fc) |
| sig_lgASA | 0.20 | 0.11 |
| mu_lgZSA  | 0.95 | -0.04*log10(1+fc) + 1.06 |
| r_tau     | 2.5  | 2.3 |
| c_DS      | max(0.25, 6.5622 - 3.4084*log10(fc)) | — |

---

## O-RAN Architecture Reminders

```
E2 interface:   gNB/eNB  <-->  Near-RT RIC   (KPM reports, RC control)
A1 interface:   Non-RT RIC --> Near-RT RIC   (ML models, policy)
O1 interface:   SMO      -->  gNB            (config, FCAPS)

xApp:  runs inside Near-RT RIC
       subscribes to E2SM-KPM (read measurements)
       sends E2SM-RC (control scheduler/resources)

FlexRIC:  implements Near-RT RIC + E2 termination in C
NS-O-RAN: connects NS-3 simulations to real/emulated Near-RT RIC
```

---

## NS-3 Source Files Most Likely Needing Modification

```
src/propagation/model/three-gpp-propagation-loss-model.cc  ← Path loss (UMa/UMi/RMa/InH)
src/propagation/model/channel-condition-model.cc           ← LOS probability
src/spectrum/model/three-gpp-channel-model.cc              ← Fast fading (Section 7.5)
src/nr/model/nr-ue-phy.cc                                  ← SS-RSRP/SS-SINR measurement
contrib/ns-o-ran/model/oran-reporter.cc                    ← KPM reporter base
contrib/flexric/src/sm/kpm_sm/                             ← KPM service model
contrib/flexric/examples/xApp/c/kpm/xapp_kpm_moni.c       ← KPM monitoring xApp
contrib/flexric/examples/xApp/c/rc/xapp_rc_ctrl.c         ← RC control xApp
```

---

## Gemini Prompt Templates

### Formula → Code verification
```
GEMINI.md and @01_channel_models_38901.md are open.
In three-gpp-propagation-loss-model.cc, find GetLossUma() (or equivalent).
Verify the UMa LOS formula matches exactly:
  PL = 28.0 + 22*log10(d3D) + 20*log10(fc_GHz)   [d2D <= d'BP]
  PL = 28.0 + 40*log10(d3D) + 20*log10(fc_GHz) - 9*log10((d'BP)^2 + (hBS-hUT)^2)   [d2D > d'BP]
If it does not match, show the corrected implementation as a unified diff.
```

### Implement a path loss formula
```
GEMINI.md and @01_channel_models_38901.md are open.
Implement UMi-Street Canyon NLOS path loss in C++ matching NS-3 ThreeGppPropagationLossModel:
  PL = max(PL_UMi_LOS, 35.3*log10(d3D) + 22.4 + 21.3*log10(fc) - 0.3*(hUT-1.5))
  sigSF = 7.82 dB
Use ns3-patterns/pathloss_template.cc as the structural reference. Show as unified diff.
```

### KPI / xApp modification
```
GEMINI.md and @code_context/flexric_kpi_files.md are open.
I want to add path-loss-based distance estimation to xapp_kpm_moni.c.
Using UMa LOS inverted: d_3D = 10^((RSRP_ref - RSRP_meas) / 22.0)
where RSRP_ref = P_tx + G_tx - 28.0 - 20*log10(fc_GHz).
Add this computation in sm_cb_kpm() and log to CSV: timestamp, ue_id, rsrp, d3D_estimated.
Show as unified diff.
```

### Add NR measurement
```
GEMINI.md and @03_nr_measurements_38215.md are open.
Add SS-RSRP reporting to the NS-O-RAN KPM service.
  SS-RSRP_W = (1/N_SSS_RE) * sum(SSS_RE_power_W)
  SS-RSRP_dBm = 10*log10(SS-RSRP_W / 1e-3)
  Encoding: integer = SS-RSRP_dBm + 156 (range 0..127)
Create OranReportNrUeSsRsrp inheriting OranReporter. Show new files + diff.
```

### Scheduler modification (delay spread aware)
```
GEMINI.md and @sections/delay_spread.md are open.
UMa NLOS has higher delay spread: mu_lgDS(NLOS) = -6.44 + 0.39*log10(1+fc)
vs LOS: mu_lgDS(LOS) = -7.03 + 0.66*log10(1+fc).
In nr-mac-scheduler-ofdma.cc, add logic that reduces allocated MCS by 1 step
when estimated delay spread > 100ns (NLOS condition).
Show implementation.
```
