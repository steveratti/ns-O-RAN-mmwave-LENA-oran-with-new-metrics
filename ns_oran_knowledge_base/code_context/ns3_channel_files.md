# NS-3 / NS-O-RAN Channel Model Source Files
# Cross-reference with 3GPP TR 38.901 formulas

> Update the file paths below to match your actual NS-3 source tree location.
> Default NS-3 path on Ubuntu/WSL: `~/ns-3-dev/` or `~/ns-o-ran/`

---

## Core Channel Model Files

### `src/spectrum/model/three-gpp-channel-model.cc`
**3GPP TR 38.901 sections covered:** 7.5 (Fast fading), 7.6 (Additional components)

Key functions to check against spec:
| Function | TR 38.901 Reference | Formula IDs |
|----------|--------------------|-----------  |
| `GetNewChannel()` | Section 7.5, Steps 1-11 | EQ-0089 to EQ-0134 |
| `GetSpatialCorrelation()` | Section 7.5, Step 4 | — |
| `GenerateChannelCoefficients()` | Section 7.5, Step 11 | EQ-0128 |
| `CalcAttenuationOfBlockage()` | Section 7.6.4 | — |
| `CalcBeamformingWeights()` | Section 7.3 | EQ-0021 to EQ-0035 |

---

### `src/spectrum/model/three-gpp-propagation-loss-model.cc`
**3GPP TR 38.901 sections covered:** 7.4 (Path loss, LOS probability, O2I)

Key functions to check against spec:
| Function | TR 38.901 Reference | Key Formula |
|----------|--------------------|-----------  |
| `GetLossUma()` | Section 7.4.1, Table 7.4-1 | PL_UMa = 28+22·log10(d)+20·log10(fc) |
| `GetLossUmi()` | Section 7.4.1, Table 7.4-1 | PL_UMi = 32.4+21·log10(d)+20·log10(fc) |
| `GetLossRma()` | Section 7.4.1, Table 7.4-1 | — |
| `GetLossInH()` | Section 7.4.1, Table 7.4-1 | — |
| `GetLossO2i()` | Section 7.4.3 | PLtw, PLin |
| `GetBreakpointDistance()` | Section 7.4.1 | d_BP' = 4·h_BS'·h_UT'·fc/c |

**Shadow fading:** Applied as `N(0, σ_SF²)` additive term — values from Table 7.4-1.

---

### `src/spectrum/model/three-gpp-channel-model.h`
Key structs mirroring TR 38.901 parameters:
```cpp
// Cluster parameters (Section 7.5, Table 7.5-6)
struct ChannelParams {
    double m_DS;    // Delay spread
    double m_ASD;   // Azimuth spread of departure
    double m_ASA;   // Azimuth spread of arrival
    double m_ZSD;   // Zenith spread of departure
    double m_ZSA;   // Zenith spread of arrival
    double m_K;     // Ricean K-factor (LOS only)
    double m_SF;    // Shadow fading
};
```

---

## NS-O-RAN Specific Files

### `contrib/nr/model/nr-mac-scheduler-ofdma.cc`
**Scheduler logic** — where PRB allocation decisions are made.
Relevant TR 38.901 parameter: `N_PRB`, resource block bandwidth.

### `contrib/nr/model/nr-gnb-phy.cc`
**gNB PHY layer** — SINR computation, beamforming weights application.
```
SINR = P_signal / (P_noise + P_interference)
```
Reference: TR 38.901 Section 7.5, channel coefficient application.

### `scratch/` (your custom scripts)
Place modified simulation scripts here. Suggested naming:
```
scratch/tr38901_uma_pathloss_test.cc     ← Validate path loss formulas
scratch/tr38901_channel_coeff_test.cc    ← Validate fast fading
scratch/nr_oran_kpi_experiment.cc        ← Full experiment with KPI collection
```

---

## Coordinate System (Section 7.1)

NS-3 uses a Global Coordinate System (GCS). Antenna patterns defined in LCS.

**LCS → GCS transformation (Section 7.1.3):**
```
[F_GCS_θ]   [cos(ψ)  -sin(ψ)] [F_LCS_θ']
[F_GCS_φ] = [sin(ψ)   cos(ψ)] [F_LCS_φ']

  ψ = polarization rotation angle
```

In NS-3 this is handled by `ThreeGppAntennaModel::GetGainDb()` and the
`AntennaModel` class hierarchy. Check for the rotation matrix implementation.

---

## Build & Test Commands (WSL/Ubuntu)

```bash
# Configure NS-3 with NR module
cd ~/ns-o-ran
./ns3 configure --enable-examples --enable-tests

# Build
./ns3 build

# Run a channel model test
./ns3 run "three-gpp-channel-model-test"

# Run with verbose channel logging
NS_LOG="ThreeGppChannelModel=all" ./ns3 run "your-script"

# Run with path loss debug
NS_LOG="ThreeGppPropagationLossModel=all:ThreeGppChannelModel=info" \
  ./ns3 run "your-script" 2>&1 | tee pathloss_log.txt
```

---

## How to Ask Gemini to Modify a Formula

Example prompt (paste into Gemini Code Assist chat):

```
I have GEMINI.md and code_context/ns3_channel_files.md open.

In three-gpp-propagation-loss-model.cc, find the GetLossUma() function.
According to sections/pathloss.md (page 24-26 of TR 38.901),
the UMa NLOS path loss formula should be:
  PL = 13.54 + 39.08·log10(d_3D) + 20·log10(f_c) - 0.6·(h_UT - 1.5)

Check if the current implementation matches this exactly.
If not, show me the corrected implementation as a diff.
Also check that the breakpoint distance d_BP' uses h_BS' = h_BS - 1.0 and h_UT' = h_UT - 1.0.
```
