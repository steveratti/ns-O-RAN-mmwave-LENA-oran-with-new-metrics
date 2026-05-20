# 3GPP TR 38.901 v14.3.0 — Channel Models for 0.5–100 GHz
## Extracted Reference for NS-3 / NS-O-RAN Implementation

**Source:** ETSI TR 138 901 V14.3.0 (2018-01) — 3GPP TR 38.901 Release 14  
**Scope:** Channel models for frequencies 0.5 GHz to 100 GHz for link and system simulations.  
**NS-3 Relevance:** Directly maps to `ThreeGppPropagationLossModel` class hierarchy.

---

## 1. Supported Scenarios

| Scenario | Abbreviation | BS Height | UT Height | ISD | Freq Range |
|----------|-------------|-----------|-----------|-----|-----------|
| Urban Micro - Street Canyon | UMi | 10 m | 1.5–22.5 m | 200 m | 0.5–100 GHz |
| Urban Macro | UMa | 25 m | 1.5–22.5 m | 500 m | 0.5–100 GHz |
| Indoor Hotspot - Office | InH | 3 m (ceiling) | 1 m | 20 m | 0.5–100 GHz |
| Rural Macro | RMa | 35 m | 1.5 m | 1732 m / 5000 m | 0.5–7 GHz |

---

## 2. Key Symbols and Definitions

| Symbol | Meaning |
|--------|---------|
| `d2D` | 2D horizontal distance between BS and UT [m] |
| `d3D` | 3D distance between BS and UT [m]: `d3D = sqrt(d2D² + (hBS - hUT)²)` |
| `d2D-out` | Outdoor 2D distance |
| `d2D-in` | Indoor 2D distance (depth into building) |
| `d3D-out`, `d3D-in` | Outdoor/indoor 3D distances; `d3D-out + d3D-in = sqrt((d2D-out+d2D-in)² + (hBS-hUT)²)` |
| `fc` | Center frequency in **GHz** (normalized by 1 GHz) |
| `hBS` | BS antenna height [m] |
| `hUT` | UT antenna height [m] |
| `hE` | Effective environment height [m] |
| `h'BS`, `h'UT` | Effective antenna heights: `h'BS = hBS - hE`, `h'UT = hUT - hE` |
| `dBP` | Breakpoint distance (RMa) = `2π·hBS·hUT·fc/c` [m] |
| `d'BP` | Breakpoint distance (UMi/UMa) = `4·h'BS·h'UT·fc/c` [m] |
| `c` | Speed of light = 3.0×10⁸ m/s |
| `σSF` | Shadow fading standard deviation [dB] |
| `W` | Average street width [m] (RMa) |
| `h` | Average building height [m] (RMa) |

---

## 3. Path Loss Models (Table 7.4.1-1)

> **NOTE:** `fc` is in GHz, distances in meters. All PL values in dB.  
> Shadow fading is log-normal: add `N(0, σSF²)` in log domain.

---

### 3.1 RMa (Rural Macro)

**Default values:** `hBS = 35 m`, `hUT = 1.5 m`, `W = 20 m`, `h = 5 m`  
**Frequency range:** `0.5 < fc < 30 GHz`  
**Breakpoint distance:** `dBP = 2π·hBS·hUT·fc / c`

#### RMa LOS

```
PLRMa-LOS = PL1   for 10m ≤ d2D ≤ dBP
PLRMa-LOS = PL2   for dBP ≤ d2D ≤ 10 km

PL1 = 20·log10(40π·d3D·fc / 3)
      + min(0.03·h^1.72, 10)·log10(d3D)
      - min(0.044·h^1.72, 14.77)
      + 0.002·log10(h)·d3D
      σSF = 4 dB

PL2 = PL1(dBP) + 40·log10(d3D / dBP)
      σSF = 6 dB
```

#### RMa NLOS

```
PLRMa-NLOS = max(PLRMa-LOS, PL'RMa-NLOS)
             for 10m ≤ d2D ≤ 5 km
             σSF = 8 dB

PL'RMa-NLOS = 161.04 - 7.1·log10(W) + 7.5·log10(h)
              - (24.37 - 3.7·(h/hBS)²)·log10(hBS)
              + (43.42 - 3.1·log10(hBS))·(log10(d3D) - 3)
              + 20·log10(fc)
              - (3.2·(log10(11.75·hUT))² - 4.97)

Applicability: 5m ≤ h ≤ 50m, 5m ≤ W ≤ 50m,
               10m ≤ hBS ≤ 150m, 1m ≤ hUT ≤ 10m
```

---

### 3.2 UMa (Urban Macro)

**Default values:** `hBS = 25 m`, `1.5m ≤ hUT ≤ 22.5m`

#### Effective environment height `hE` (UMa)

```
hE = 1m  with probability  1 / (1 + C(d2D, hUT))
hE = uniform(12, 15, ..., hUT-1.5)  otherwise

C(d2D, hUT) = 0                              for hUT < 13m
C(d2D, hUT) = ((hUT-13)/10)^1.5 · g(d2D)   for 13m ≤ hUT ≤ 23m

g(d2D) = 0                                   for d2D ≤ 18m
g(d2D) = (5/4)·(d2D/100)³·exp(-d2D/150)    for d2D > 18m

h'BS = hBS - hE
h'UT = hUT - hE
d'BP = 4·h'BS·h'UT·fc / c
```

#### UMa LOS

```
PLUMa-LOS = PL1   for 10m ≤ d2D ≤ d'BP
PLUMa-LOS = PL2   for d'BP ≤ d2D ≤ 5 km

PL1 = 28.0 + 22·log10(d3D) + 20·log10(fc)
      σSF = 4 dB

PL2 = 28.0 + 40·log10(d3D) + 20·log10(fc)
      - 9·log10((d'BP)² + (hBS - hUT)²)
      σSF = 4 dB
```

#### UMa NLOS

```
PLUMa-NLOS = max(PLUMa-LOS, PL'UMa-NLOS)
             for 10m ≤ d2D ≤ 5 km
             σSF = 6 dB

PL'UMa-NLOS = 13.54 + 39.08·log10(d3D)
              + 20·log10(fc)
              - 0.6·(hUT - 1.5)

Optional:
PL = 32.4 + 20·log10(fc) + 30·log10(d3D)   σSF = 7.8 dB
```

---

### 3.3 UMi — Street Canyon

**Default values:** `hBS = 10 m`, `1.5m ≤ hUT ≤ 22.5m`  
**Effective environment height:** `hE = 1.0 m` for UMi

```
h'BS = hBS - hE = hBS - 1
h'UT = hUT - hE = hUT - 1
d'BP = 4·h'BS·h'UT·fc / c
```

#### UMi LOS

```
PLUMi-LOS = PL1   for 10m ≤ d2D ≤ d'BP
PLUMi-LOS = PL2   for d'BP ≤ d2D ≤ 5 km

PL1 = 32.4 + 21·log10(d3D) + 20·log10(fc)
      σSF = 4 dB

PL2 = 32.4 + 40·log10(d3D) + 20·log10(fc)
      - 9.5·log10((d'BP)² + (hBS - hUT)²)
      σSF = 4 dB
```

#### UMi NLOS

```
PLUMi-NLOS = max(PLUMi-LOS, PL'UMi-NLOS)
             for 10m ≤ d2D ≤ 5 km
             σSF = 7.82 dB

PL'UMi-NLOS = 35.3·log10(d3D) + 22.4
              + 21.3·log10(fc)
              - 0.3·(hUT - 1.5)

Optional:
PL = 32.4 + 20·log10(fc) + 31.9·log10(d3D)   σSF = 8.2 dB
```

---

### 3.4 InH — Indoor Hotspot Office

**Frequency range:** `0.5–100 GHz`  
**Distance range:** `1m ≤ d3D ≤ 150m`

#### InH LOS

```
PLInH-LOS = 32.4 + 17.3·log10(d3D) + 20·log10(fc)
            σSF = 3 dB
```

#### InH NLOS

```
PLInH-NLOS = max(PLInH-LOS, PL'InH-NLOS)
             σSF = 8.03 dB

PL'InH-NLOS = 38.3·log10(d3D) + 17.30 + 24.9·log10(fc)

Optional:
PL = 32.4 + 20·log10(fc) + 31.9·log10(d3D)   σSF = 8.29 dB
```

---

## 4. LOS Probability (Table 7.4.2-1)

### 4.1 RMa

```
PrLOS = 1                              for d2D-out ≤ 10m
PrLOS = exp(-(d2D-out - 10) / 1000)   for d2D-out > 10m
```

### 4.2 UMi — Street Canyon

```
PrLOS = 1                                                          for d2D-out ≤ 18m
PrLOS = (18/d2D-out) + exp(-d2D-out/36)·(1 - 18/d2D-out)         for d2D-out > 18m
```

### 4.3 UMa

```
PrLOS = 1                                                          for d2D-out ≤ 18m
PrLOS = [(18/d2D-out) + exp(-d2D-out/63)·(1 - 18/d2D-out)]
        · [1 + C'(hUT)·(5/4)·(d2D-out/100)³·exp(-d2D-out/150)]   for d2D-out > 18m

C'(hUT) = 0                      for hUT ≤ 13m
C'(hUT) = ((hUT-13)/10)^1.5     for 13m < hUT ≤ 23m
```

### 4.4 Indoor — Mixed Office

```
PrLOS = 1                                      for d2D-in ≤ 1.2m
PrLOS = exp(-(d2D-in - 1.2) / 4.7)           for 1.2m < d2D-in < 6.5m
PrLOS = exp(-(d2D-in - 6.5) / 32.6) · 0.32  for d2D-in ≥ 6.5m
```

### 4.5 Indoor — Open Office

```
PrLOS = 1                                      for d2D-in ≤ 5m
PrLOS = exp(-(d2D-in - 5) / 70.8)            for 5m < d2D-in ≤ 49m
PrLOS = exp(-(d2D-in - 49) / 211.7) · 0.54  for d2D-in > 49m
```

---

## 5. O2I Penetration Loss (Section 7.4.3)

### 5.1 Building Penetration (Eq. 7.4-2)

```
PL_total = PL_b + PL_tw + PL_in + N(0, σP²)

PL_b    = basic outdoor path loss (from Table 7.4.1-1, d3D = d3D-out + d3D-in)
PL_tw   = penetration loss through external wall
PL_in   = 0.5 · d2D-in   [dB]
d2D-in  = uniform(0, 25m) for UMa/UMi, uniform(0, 10m) for RMa
```

### 5.2 Wall Penetration Loss (Eq. 7.4-3)

```
PL_tw = PL_npi - 10·log10(Σ pi · 10^(-Lmaterial_i/10))

Material penetration losses (f in GHz):
  Standard glass:  Lglass      = 2 + 0.2·f
  IRR glass:       LIRRglass   = 23 + 0.3·f
  Concrete:        Lconcrete   = 5 + 4·f
  Wood:            Lwood       = 4.85 + 0.12·f

Low-loss model:  PL_tw = 5 - 10·log10(0.3·10^(-Lglass/10) + 0.7·10^(-Lconcrete/10))
High-loss model: PL_tw = 5 - 10·log10(0.7·10^(-LIRRglass/10) + 0.3·10^(-Lconcrete/10))
```

| Model | PL_tw | PL_in | σP |
|-------|-------|-------|-----|
| Low-loss | See formula above | 0.5·d2D-in | 4.4 dB |
| High-loss | See formula above | 0.5·d2D-in | 6.5 dB |

### 5.3 Car Penetration (Eq. 7.4-4)

```
PL = PL_b + N(μ, σP²)

μ = 9 dB  (standard)
μ = 20 dB (metallized windows)
σP = 5 dB
Applicable: 0.6–60 GHz
```

---

## 6. Shadow Fading Autocorrelation (Eq. 7.4-5)

```
R(Δx) = exp(-Δx / d_cor)

Δx = distance separation in horizontal plane [m]
d_cor = correlation length (scenario-dependent, see Table 7.5-6)
```

---

## 7. Antenna Model (Section 7.3)

### 7.1 Single Element Radiation Pattern (Table 7.3-1)

```
Vertical cut:
  A_dB(θ'', φ''=0°) = -min{12·((θ''-90°)/θ3dB)², SLAV}
  θ3dB = 65°, SLAV = 30 dB

Horizontal cut:
  A_dB(θ''=90°, φ'') = -min{12·(φ''/φ3dB)², Amax}
  φ3dB = 65°, Amax = 30 dB

3D pattern:
  A_dB(θ'', φ'') = -min{-(A_dB(θ'',0) + A_dB(90°,φ'')), Amax}

Maximum directional gain: GE,max = 8 dBi
```

### 7.2 Electrical Beamtilt Weights (Eq. 7.3-1)

```
w_m = (1/M) · exp(-j · (2π/λ) · (m-1) · dV · cos(θ_etilt))

m = 1, ..., M (antenna element index)
θ_etilt = electrical vertical steering angle (0°–180°; 90° = broadside)
λ = wavelength
dV = vertical element spacing
```

### 7.3 Coordinate System Transformation (GCS ↔ LCS)

Rotation matrix (bearing α, downtilt β, slant γ):

```
R = Rz(α) · Ry(β) · Rx(γ)

Full matrix (Eq. 7.1-4):
R[0][0] = cos(α)cos(β)
R[0][1] = cos(α)sin(β)sin(γ) - sin(α)cos(γ)
R[0][2] = cos(α)sin(β)cos(γ) + sin(α)sin(γ)
R[1][0] = sin(α)cos(β)
R[1][1] = sin(α)sin(β)sin(γ) + cos(α)cos(γ)
R[1][2] = sin(α)sin(β)cos(γ) - cos(α)sin(γ)
R[2][0] = -sin(β)
R[2][1] = cos(β)sin(γ)
R[2][2] = cos(β)cos(γ)
```

Downtilt-only simplified transform (Eq. 7.1-18, 7.1-19):
```
θ' = arccos(cos(φ)·sin(θ)·sin(β) + cos(θ)·cos(β))
φ' = arg(cos(φ)·sin(θ)·cos(β) - cos(θ)·sin(β) + j·sin(φ)·sin(θ))
```

---

## 8. Fast Fading Model Overview (Section 7.5)

The channel generation follows a step-wise procedure (Figure 7.5-1):

1. **Set environment** — scenario, layout, antenna parameters
2. **Generate large scale parameters** — DS, ASA, ASD, ZSA, ZSD, SF, K (correlated)
3. **Generate small scale parameters** — cluster delays, powers, angles
4. **Generate channel coefficients** — combine ray contributions
5. **Apply path loss and shadowing**

**Key parameters per cluster:**
- Delay spread (DS)
- Azimuth angle spread of arrival/departure (ASA, ASD)
- Zenith angle spread of arrival/departure (ZSA, ZSD)
- Ricean K-factor (K) — LOS scenarios only
- Cross-polarization ratio (XPR, κ)

---

## 9. Additional Modelling Components (Section 7.6)

| Component | Section | NS-3 Relevance |
|-----------|---------|----------------|
| Oxygen absorption | 7.6.1 | Relevant above 60 GHz |
| Spatial consistency | 7.6.3 | Correlated LSPs for mobility |
| Blockage Model A | 7.6.4.1 | Human body, vehicles |
| Blockage Model B | 7.6.4.2 | Simplified geometric |
| Doppler shift | 7.6.6 | Mobility > 0 |
| Ground reflection | 7.6.8 | Low-height BS/UT |

---

## 10. CDL and TDL Channel Models (Section 7.7)

For link-level simulations:

| Model | Type | Use Case |
|-------|------|----------|
| CDL-A | NLOS | Dense urban, rich scattering |
| CDL-B | NLOS | Urban macro |
| CDL-C | NLOS | Urban micro |
| CDL-D | LOS | LOS with K-factor |
| CDL-E | LOS | LOS, low delay spread |
| TDL-A–E | Tapped Delay Line | Simplified single-antenna |

Delay scaling: `τ_n' = DS_desired · τ_n / DS_model`

---

## 11. NS-3 Implementation Mapping

| 3GPP Model | NS-3 Class |
|------------|-----------|
| UMa path loss | `ThreeGppUmaPropagationLossModel` |
| UMi path loss | `ThreeGppUmiStreetCanyonPropagationLossModel` |
| InH path loss | `ThreeGppIndoorOfficePropagationLossModel` |
| RMa path loss | `ThreeGppRmaPropagationLossModel` |
| Channel matrix | `ThreeGppChannelModel` |
| CDL model | `ThreeGppChannelModel` (with CDL tables) |

**Source files:**
- `src/propagation/model/three-gpp-propagation-loss-model.{h,cc}`
- `src/spectrum/model/three-gpp-channel-model.{h,cc}`
