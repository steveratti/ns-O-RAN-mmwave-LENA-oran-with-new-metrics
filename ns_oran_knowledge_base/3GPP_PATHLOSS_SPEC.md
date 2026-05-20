# 3GPP_PATHLOSS_SPEC.md — Path Loss Models Table
# Source: 3GPP TR 38.901 Table 7.4.1-1 (plain math, no LaTeX)

> All formulas use plain code-block math for Gemini Code Assist readability.
> fc = center frequency in GHz, d2D/d3D in meters, PL in dB.
> For full derivations and context see @01_channel_models_38901.md.

---

## Symbol Definitions

```
d2D    = horizontal 2D distance between BS and UE [m]
d3D    = 3D distance: sqrt(d2D^2 + (hBS - hUT)^2) [m]
fc     = center frequency [GHz]
hBS    = BS antenna height [m]
hUT    = UE antenna height [m]
h'BS   = hBS - hE  (effective BS height, hE = 1m for UMi/UMa)
h'UT   = hUT - hE  (effective UE height)
d'BP   = breakpoint distance = 4 * h'BS * h'UT * fc_Hz / c  [m]
dBP    = RMa breakpoint = 2*pi * hBS * hUT * fc_Hz / c  [m]
sigSF  = shadow fading std deviation [dB]
```

---

## 1. UMi — Urban Micro Street Canyon

```
Applicability: 10m <= d2D <= 5000m
Default:       hBS = 10m, hUT in [1.5m, 22.5m]
Breakpoint:    d'BP = 4 * (hBS-1) * (hUT-1) * fc_Hz / c

LOS (d2D <= d'BP):
  PL = 32.4 + 21*log10(d3D) + 20*log10(fc)          sigSF = 4.0 dB

LOS (d'BP <= d2D <= 5000m):
  PL = 32.4 + 40*log10(d3D) + 20*log10(fc)
       - 9.5*log10((d'BP)^2 + (hBS-hUT)^2)           sigSF = 4.0 dB

NLOS (10m <= d2D <= 5000m):
  PL = max(PL_UMi_LOS, 35.3*log10(d3D) + 22.4
           + 21.3*log10(fc) - 0.3*(hUT-1.5))          sigSF = 7.82 dB
```

---

## 2. UMa — Urban Macro

```
Applicability: 10m <= d2D <= 5000m
Default:       hBS = 25m, hUT in [1.5m, 22.5m]
Breakpoint:    d'BP = 4 * (hBS-1) * (hUT-1) * fc_Hz / c

LOS (d2D <= d'BP):
  PL = 28.0 + 22*log10(d3D) + 20*log10(fc)           sigSF = 4.0 dB

LOS (d'BP <= d2D <= 5000m):
  PL = 28.0 + 40*log10(d3D) + 20*log10(fc)
       - 9*log10((d'BP)^2 + (hBS-hUT)^2)              sigSF = 4.0 dB

NLOS (10m <= d2D <= 5000m):
  PL = max(PL_UMa_LOS, 13.54 + 39.08*log10(d3D)
           + 20*log10(fc) - 0.6*(hUT-1.5))            sigSF = 6.0 dB
```

---

## 3. RMa — Rural Macro

```
Applicability: 10m <= d2D <= 10000m
Default:       hBS = 35m, hUT = 1.5m, h = 5m (building height), W = 20m (street width)
Breakpoint:    dBP = 2*pi * hBS * hUT * fc_Hz / c

LOS PL1 (10m <= d2D <= dBP):
  PL = 20*log10(40*pi*d3D*fc/3)
       + min(0.03*h^1.72, 10)*log10(d3D)
       - min(0.044*h^1.72, 14.77)
       + 0.002*log10(h)*d3D                            sigSF = 4.0 dB

LOS PL2 (dBP <= d2D <= 10km):
  PL = PL1(dBP) + 40*log10(d3D/dBP)                  sigSF = 6.0 dB

NLOS (10m <= d2D <= 5000m):
  PL = max(PL_RMa_LOS,
       161.04 - 7.1*log10(W) + 7.5*log10(h)
       - (24.37 - 3.7*(h/hBS)^2)*log10(hBS)
       + (43.42 - 3.1*log10(hBS))*(log10(d3D) - 3)
       + 20*log10(fc)
       - (3.2*(log10(11.75*hUT))^2 - 4.97))           sigSF = 8.0 dB
```

---

## 4. InH — Indoor Hotspot Mixed Office

```
Applicability: 1m <= d3D <= 150m

LOS:
  PL = 32.4 + 17.3*log10(d3D) + 20*log10(fc)         sigSF = 3.0 dB

NLOS:
  PL = max(PL_InH_LOS,
       17.30 + 38.3*log10(d3D) + 24.9*log10(fc))      sigSF = 8.03 dB
```

---

## NS-3 Class → Scenario Mapping

| Scenario | NS-3 Class |
|----------|-----------|
| UMi Street Canyon | `ThreeGppUmiStreetCanyonPropagationLossModel` |
| UMa | `ThreeGppUmaPropagationLossModel` |
| RMa | `ThreeGppRmaPropagationLossModel` |
| InH Mixed Office | `ThreeGppIndoorOfficePropagationLossModel` |

All in: `src/propagation/model/three-gpp-propagation-loss-model.cc`
