# ns-O-RAN FlexRIC — Full Scenario, Path Loss, Calculations & KPI Prompt
# For Gemini Code Assistant

> **How to use in VS Code:**
> 1. Open this file alongside the ns-O-RAN FlexRIC project folder.
> 2. In Gemini Code Assistant, type `@workspace` and paste or reference this file.
> 3. Follow the numbered steps at the bottom in order.
> 4. All code must use real ns-3 simulation values — no mock or placeholder data.

---

## 1. Project Overview

| Item | Value |
|------|-------|
| Repo | https://github.com/Orange-OpenSource/ns-O-RAN-flexric |
| Simulator | ns-3.36+ (LTE/NR stack) |
| RIC | FlexRIC (near-RT RIC, E2SM-KPM v2.03) |
| Standards | 3GPP TS 36.214 v19 (LTE measurements), 3GPP TS 38.215 v19.2 (NR measurements) |
| Languages | C++ (ns-3), C (FlexRIC), Python (xApp) |
| Slices | eMBB, URLLC, mMTC |
| Resource blocks | NPRB = 100 |
| Sampling interval | 100 ms per UE |
| Output | CSV file, one row per UE per sample |

---

## 2. Network Scenario Environments

### 2.1 Base Scenario — Single Cell with Multiple UEs

```
Topology:
  1 x eNB / gNB (Base Station)
  4 x UE (User Equipment)

Configuration:
  - Carrier frequency: 2.0 GHz (LTE) or 3.5 GHz (NR)
  - System bandwidth: 10 MHz (50 PRBs) or 20 MHz (100 PRBs)
  - NPRB = 100 (total physical resource blocks)
  - BPRB = bandwidth per PRB (180 kHz for LTE, 15 kHz SCS x 12 subcarriers)
  - Tx power eNB: 46 dBm
  - Tx power UE: 23 dBm
  - Noise figure UE: 7 dB
  - Noise figure eNB: 5 dB
  - Antenna: 1 Tx / 1 Rx (SISO) or 2x2 MIMO
  - Simulation duration: 60 seconds
  - Mobility: static UEs (fixed positions)
```

### 2.2 Slice Configuration (ColO-RAN Style)

Three network slices sharing the same cell:

| Slice | Type | Traffic | PRB Share | Latency Requirement | Priority |
|-------|------|---------|-----------|---------------------|----------|
| Slice 0 | eMBB | High throughput video/web | 40–60% | 100 ms | Medium |
| Slice 1 | URLLC | Low-latency control | 20–30% | 1 ms | High |
| Slice 2 | mMTC | IoT sensor data | 10–20% | 1000 ms | Low |

### 2.3 UE Mobility Patterns

```
Static:     UE fixed at random position within cell radius (200 m)
Pedestrian: Speed = 3 km/h, random walk model
Car:        Speed = 60 km/h, random waypoint model
Bus:        Speed = 40 km/h, fixed route trajectory
Train:      Speed = 120 km/h, linear trajectory
```

Use `ns3::RandomWalk2dMobilityModel` (pedestrian/car) or
`ns3::ConstantPositionMobilityModel` (static) or
`ns3::WaypointMobilityModel` (bus/train).

---

## 3. Path Loss Models

### 3.1 Free Space Path Loss (FSPL)

```
PL_FSPL (dB) = 20*log10(d) + 20*log10(f) + 20*log10(4*pi/c)

Where:
  d = distance in meters
  f = carrier frequency in Hz
  c = speed of light = 3e8 m/s

Simplified:
  PL_FSPL (dB) = 20*log10(d_km) + 20*log10(f_MHz) + 32.45
```

### 3.2 3GPP Urban Macro (UMa) Path Loss — TS 38.901

Used for outdoor macro cells (recommended for ns-O-RAN scenarios).

**Line-of-Sight (LOS):**
```
PL_UMa_LOS (dB) = 28.0 + 22*log10(d_3D) + 20*log10(f_GHz)

Breakpoint distance:
  d_BP = 4 * h_BS * h_UT * f_c / c
  h_BS = 25 m (base station height)
  h_UT = 1.5 m (UE height)

For d_2D <= d_BP:
  PL1 = 28.0 + 22*log10(d_3D) + 20*log10(f_GHz)

For d_BP < d_2D <= 5000 m:
  PL2 = 28.0 + 40*log10(d_3D) + 20*log10(f_GHz)
        - 9*log10((d_BP)^2 + (h_BS - h_UT)^2)
```

**Non-Line-of-Sight (NLOS):**
```
PL_UMa_NLOS (dB) = 13.54 + 39.08*log10(d_3D) + 20*log10(f_GHz)
                   - 0.6*(h_UT - 1.5)

Apply: PL = max(PL_LOS, PL_UMa_NLOS)
Valid range: 10 m <= d_2D <= 5000 m
             1.5 m <= h_UT <= 22.5 m
             f in 0.5–100 GHz
```

### 3.3 3GPP Urban Micro (UMi) Path Loss — TS 38.901

For small cells or indoor scenarios.

**LOS:**
```
PL_UMi_LOS (dB) = 32.4 + 21*log10(d_3D) + 20*log10(f_GHz)

Breakpoint:
  d_BP = 4 * h_BS * h_UT * f_c / c
  h_BS = 10 m, h_UT = 1.5 m
```

**NLOS:**
```
PL_UMi_NLOS (dB) = 35.3*log10(d_3D) + 22.4 + 21.3*log10(f_GHz)
                   - 0.3*(h_UT - 1.5)

Apply: PL = max(PL_LOS, PL_UMi_NLOS)
```

### 3.4 Indoor Hotspot (InH) Path Loss — TS 38.901

For indoor UEs.

**LOS:**
```
PL_InH_LOS (dB) = 32.4 + 17.3*log10(d_3D) + 20*log10(f_GHz)
```

**NLOS:**
```
PL_InH_NLOS (dB) = 38.3*log10(d_3D) + 17.30 + 24.9*log10(f_GHz)
```

### 3.5 Shadowing (Log-Normal)

Add to all path loss models:
```
Shadow_dB ~ N(0, sigma_SF^2)

Sigma values by scenario:
  UMa LOS:   sigma_SF = 4 dB
  UMa NLOS:  sigma_SF = 6 dB
  UMi LOS:   sigma_SF = 4 dB
  UMi NLOS:  sigma_SF = 7.82 dB
  InH LOS:   sigma_SF = 3 dB
  InH NLOS:  sigma_SF = 8.03 dB
```

### 3.6 ns-3 Path Loss Model Selection

```cpp
// In ns-3 simulation file:

// For LTE UMa scenario:
Ptr<HybridBuildingsPropagationLossModel> lossModel =
    CreateObject<HybridBuildingsPropagationLossModel>();

// For NR UMa scenario (using 3GPP channel model):
Ptr<ThreeGppPropagationLossModel> lossModel =
    CreateObject<ThreeGppUmaPropagationLossModel>();
lossModel->SetAttribute("Frequency", DoubleValue(3.5e9));
lossModel->SetAttribute("ShadowingEnabled", BooleanValue(true));

// For UMi:
Ptr<ThreeGppPropagationLossModel> lossModel =
    CreateObject<ThreeGppUmiStreetCanyonPropagationLossModel>();

// For InH:
Ptr<ThreeGppPropagationLossModel> lossModel =
    CreateObject<ThreeGppIndoorOfficePropagationLossModel>();
```

---

## 4. Channel Model — Rayleigh Fading

### 4.1 Rayleigh Fading Model

Used in the ColO-RAN simulator and srsRAN-based testbeds.

```
SINR_i (dB) = P_tx - PL - P_noise - P_interference + G_antenna

Rayleigh fading amplitude: r ~ Rayleigh(sigma)
  where sigma^2 = mean received power / 2

Mean SINR target: 15 dB (from literature baseline)

Instantaneous SINR with Rayleigh fading:
  SINR_inst = SINR_mean * |h|^2
  where |h|^2 ~ Exponential(1) (normalized Rayleigh power)
```

### 4.2 SINR to CQI Mapping (3GPP TS 36.213 Table 7.2.3-1)

| CQI | Modulation | Code Rate | Efficiency | SINR threshold (dB) |
|-----|-----------|-----------|------------|----------------------|
| 0 | — | — | — | < -6.7 |
| 1 | QPSK | 0.0762 | 0.1523 | -6.7 |
| 2 | QPSK | 0.1172 | 0.2344 | -4.7 |
| 3 | QPSK | 0.1885 | 0.3770 | -2.3 |
| 4 | QPSK | 0.3008 | 0.6016 | 0.2 |
| 5 | QPSK | 0.4385 | 0.8770 | 2.4 |
| 6 | QPSK | 0.5879 | 1.1758 | 4.3 |
| 7 | 16QAM | 0.3691 | 1.4766 | 5.9 |
| 8 | 16QAM | 0.4785 | 1.9141 | 8.1 |
| 9 | 16QAM | 0.6016 | 2.4063 | 10.3 |
| 10 | 64QAM | 0.4551 | 2.7305 | 11.7 |
| 11 | 64QAM | 0.5537 | 3.3223 | 14.1 |
| 12 | 64QAM | 0.6504 | 3.9023 | 16.3 |
| 13 | 64QAM | 0.7539 | 4.5234 | 18.7 |
| 14 | 64QAM | 0.8525 | 5.1152 | 21.0 |
| 15 | 64QAM | 0.9258 | 5.5547 | 22.7 |

### 4.3 MCS to CQI Mapping

```
MCS range 0–28 (3GPP TS 36.213 / TS 38.214):
  MCS 0–9:   QPSK modulation
  MCS 10–16: 16QAM modulation
  MCS 17–28: 64QAM modulation

MCS is selected by the scheduler based on reported CQI.
Higher CQI → higher MCS → higher spectral efficiency.
```

---

## 5. Throughput and Latency Calculations

### 5.1 Shannon Capacity Throughput (per slice)

From ColO-RAN / GradFA paper:

```
Ti = fi * NPRB * BPRB * log2(1 + SINRi) * ui

Where:
  Ti      = throughput of slice i (bits/s)
  fi      = PRB fraction allocated to slice i (0 to 1)
  NPRB    = 100 (total PRBs)
  BPRB    = bandwidth per PRB (Hz)
            LTE: 180,000 Hz (12 subcarriers x 15 kHz)
            NR:  varies by numerology (mu=0: 180 kHz, mu=1: 360 kHz)
  SINRi   = SINR of slice i (linear, not dB)
  ui      = min(1, 1.5 * di)  = slice utilization
  di      = demand fraction of slice i (0 to 1)

Note: SINRi (linear) = 10^(SINRi_dB / 10)
```

### 5.2 Latency Model (per slice)

```
Li = Lbase_i * exp(0.8 * max(di/fi - 0.5, 0))

Where:
  Li      = latency of slice i (ms)
  Lbase_i = base latency per slice (ms):
              eMBB:  100 ms
              URLLC: 1 ms
              mMTC:  1000 ms
  di      = demand fraction
  fi      = PRB fraction allocated

When di/fi < 0.5 (lightly loaded): Li = Lbase_i (no penalty)
When di/fi > 0.5 (heavily loaded): exponential latency increase
```

### 5.3 Received Power Calculation

```
P_rx (dBm) = P_tx (dBm) - PL (dB) - Shadow (dB) + G_tx (dBi) + G_rx (dBi)

Thermal noise:
  N0 = -174 dBm/Hz + 10*log10(BW_Hz) + NF_dB

SINR (dB):
  SINR = P_rx - N0 - I_dB

Where I_dB = interference power from other cells/UEs
```

### 5.4 RSRP Calculation (3GPP TS 36.214 / TS 38.215)

**LTE RSRP (TS 36.214 §5.1.1):**
```
RSRP = linear average of power (in Watts) of all resource elements
       carrying cell-specific reference signals (CRS: ports R0/R1)
       within the measurement bandwidth.

RSRP range: -140 dBm to -44 dBm (reported as -140 to -44 in dBm)
Measurement accuracy: ±6 dB (normal), ±11 dB (extreme)
Applicable: RRC_IDLE and RRC_CONNECTED
```

**5G NR SS-RSRP (TS 38.215 §5.1.1):**
```
SS-RSRP = linear average of power (in Watts) of resource elements
          carrying Secondary Synchronization Signals (SSS)
          within SS/PBCH Block (SSB) measurement window (SMTC).

SS-RSRP range: -156 dBm to -31 dBm
Applicable: RRC_IDLE, RRC_INACTIVE, RRC_CONNECTED
```

**5G NR CSI-RSRP (TS 38.215 §5.1.2):**
```
CSI-RSRP = linear average of power of resource elements
           carrying CSI Reference Signals (CSI-RS)
           within the configured measurement bandwidth.
```

### 5.5 RSRQ Calculation

**LTE RSRQ (TS 36.214 §5.1.3):**
```
RSRQ = (N * RSRP) / RSSI

Where:
  N    = number of resource blocks in measurement bandwidth
  RSRP = measured RSRP (Watts)
  RSSI = total received power (Watts) on all subcarriers
         = signal + interference + noise

RSRQ range: -19.5 dB to -3 dB
```

**5G NR SS-RSRQ (TS 38.215 §5.1.3):**
```
SS-RSRQ = (N_SSB * SS-RSRP) / NR-RSSI

Where N_SSB = number of RBs in the SSB bandwidth
NR-RSSI measured over the reference resource within SMTC window
```

### 5.6 SINR / RS-SINR Calculation

**LTE RS-SINR (TS 36.214 §5.1.23):**
```
RS-SINR = mean of reference signal power / (interference + noise power)
          measured on resource elements carrying cell-specific
          reference signals within configured bandwidth.

RS-SINR range: -23 dB to +40 dB
```

**5G NR SS-SINR (TS 38.215 §5.1.5):**
```
SS-SINR = linear average of SS signal power /
          (interference + noise)
          on resource elements carrying SSS
          within SMTC window.

SS-SINR range: -23 dB to +40 dB
```

**5G NR CSI-SINR (TS 38.215 §5.1.6):**
```
CSI-SINR = linear average of CSI-RS power /
           (interference + noise)
           on CSI-RS resource elements.
```

### 5.7 RSSI Calculation

**LTE RSSI (TS 36.214 §5.1.24):**
```
RSSI = total received wideband power observed by the UE
       from all sources (signal + interference + noise)
       over one OFDM symbol on the antenna connector.

Units: dBm
```

**NR RSSI (TS 38.215 §5.1.21):**
```
NR-RSSI = total received power within the measurement bandwidth
          on downlink resource elements in the configured
          measurement time resources.
```

---

## 6. O-RAN KPM Groups and State Space

### 6.1 State Vector (per slice, ColO-RAN style)

Each slice has 5 features. Total state: s ∈ [0,1]^15 (3 slices × 5 features).

| Feature | Variable | Range | Description |
|---------|----------|-------|-------------|
| Demand | `d_i` | 0–1 | Traffic demand fraction for slice i |
| Channel Quality | `q_i` | 0–1 | Normalized channel quality (SINR-based) for slice i |
| PRB Fraction | `f_i` | 0–1 | Fraction of total PRBs allocated to slice i |
| Throughput Ratio | `eta_i` | 0–1 | Achieved throughput / maximum possible throughput |
| SLA Indicator | `sigma_i` | 0–1 | SLA satisfaction (1 = satisfied, 0 = violated) |

**Normalization:**
```
q_i = (SINR_i_dB - SINR_min) / (SINR_max - SINR_min)
      where SINR_min = -10 dB, SINR_max = 40 dB

eta_i = achieved_rate_i / (fi * NPRB * BPRB * log2(1 + SINR_max))

sigma_i = 1 if Li <= Lreq_i else 0
```

### 6.2 Five O-RAN KPM Groups (GradFA / ColO-RAN)

| Group | Features | Variables |
|-------|----------|-----------|
| Traffic | Demand per slice | `d_0, d_1, d_2` |
| Channel | Channel quality per slice | `q_0, q_1, q_2` |
| PRB | PRB fraction per slice | `f_0, f_1, f_2` |
| Throughput | Throughput ratio per slice | `eta_0, eta_1, eta_2` |
| SLA | SLA indicator per slice | `sigma_0, sigma_1, sigma_2` |

### 6.3 Action Space

```
36 discrete PRB allocation actions:
  Each action specifies (f_eMBB, f_URLLC, f_mMTC)
  Subject to: f_eMBB + f_URLLC + f_mMTC = 1

Allocation granularity: PRB allocations in steps of ~5%
Action is applied every TTI (1 ms) or every RIC interval (100 ms)
```

---

## 7. Full KPI List to Implement

### 7.1 PHY Layer KPIs

| ID | Variable | Dir | C Type | Range | 3GPP Reference | Description |
|----|----------|-----|--------|-------|----------------|-------------|
| P01 | `cqi` | DL | `uint8_t` | 0–15 | TS 36.213 §7.2 | Channel Quality Indicator |
| P02 | `dl_mcs` | DL | `uint8_t` | 0–28 | TS 36.213 §7.1 | DL Modulation and Coding Scheme |
| P03 | `ul_mcs` | UL | `uint8_t` | 0–28 | TS 36.213 §8.6 | UL Modulation and Coding Scheme |
| P04 | `pusch_sinr` | UL | `float` | 0–120 dB | TS 36.214 §5.1.23 | PUSCH Signal-to-Interference-plus-Noise Ratio |
| P05 | `pucch_sinr` | UL | `float` | 0–120 dB | TS 36.214 §5.1.23 | PUCCH Signal-to-Interference-plus-Noise Ratio |
| P06 | `pusch_rssi` | UL | `float` | -120–0 dBm | TS 36.214 §5.1.24 | PUSCH Received Signal Strength Indicator |
| P07 | `pucch_rssi` | UL | `float` | -120–0 dBm | TS 36.214 §5.1.24 | PUCCH Received Signal Strength Indicator |
| P08 | `rsrp` | DL | `float` | -140 to -44 dBm | TS 36.214 §5.1.1 | LTE Reference Signal Received Power |
| P09 | `rsrq` | DL | `float` | -19.5 to -3 dB | TS 36.214 §5.1.3 | LTE Reference Signal Received Quality |
| P10 | `ss_rsrp` | DL | `float` | -156 to -31 dBm | TS 38.215 §5.1.1 | NR SS-Block Reference Signal Received Power |
| P11 | `ss_rsrq` | DL | `float` | -43 to -20 dB | TS 38.215 §5.1.3 | NR SS-Block Reference Signal Received Quality |
| P12 | `ss_sinr` | DL | `float` | -23 to +40 dB | TS 38.215 §5.1.5 | NR SS Signal-to-Noise-and-Interference Ratio |
| P13 | `csi_rsrp` | DL | `float` | -140 to -44 dBm | TS 38.215 §5.1.2 | NR CSI Reference Signal Received Power |
| P14 | `csi_sinr` | DL | `float` | -23 to +40 dB | TS 38.215 §5.1.6 | NR CSI Signal-to-Noise-and-Interference Ratio |
| P15 | `pucch_samples` | DL/UL | `uint32_t` | 0+ | — | Number of PUCCH samples collected |
| P16 | `pucch_ni` | UL | `uint8_t` | 0–4 | TS 38.211 | Numerology Indicator (subcarrier spacing) |
| P17 | `pusch_tpc` | UL | `int8_t` | -1,0,1,3 dB | TS 36.213 §5.1.1 | Transmit Power Control PUSCH |
| P18 | `pucch_tpc` | DL | `int8_t` | -1,0,1,3 dB | TS 36.213 §5.1.2 | Transmit Power Control PUCCH |
| P19 | `ri` | DL | `uint8_t` | 1–4 | TS 36.213 §7.2 | Rank Indicator (spatial streams) |
| P20 | `pmi` | DL | `uint8_t` | 0–15 | TS 36.213 §7.2 | Precoding Matrix Indicator |
| P21 | `prb_usage_dl` | DL | `float` | 0–100 % | O-RAN KPM | DL Physical Resource Block utilization |
| P22 | `prb_usage_ul` | UL | `float` | 0–100 % | O-RAN KPM | UL Physical Resource Block utilization |
| P23 | `dl_bler` | DL | `float` | 0.0–1.0 | O-RAN KPM | DL Block Error Rate |
| P24 | `ul_bler` | UL | `float` | 0.0–1.0 | O-RAN KPM | UL Block Error Rate |
| P25 | `path_loss_db` | DL | `float` | 50–200 dB | TS 38.901 | Estimated path loss |
| P26 | `channel_quality` | DL | `float` | 0–1 | ColO-RAN | Normalized channel quality qi per slice |

### 7.2 MAC Layer KPIs

| ID | Variable | Dir | C Type | Range | Description |
|----|----------|-----|--------|-------|-------------|
| M01 | `dl_brate` | DL | `uint64_t` | 0+ bps | DL Bitrate |
| M02 | `ul_brate` | UL | `uint64_t` | 0+ bps | UL Bitrate |
| M03 | `dl_pkts_ok` | DL | `uint32_t` | 0+ | DL packets delivered |
| M04 | `ul_pkts_ok` | UL | `uint32_t` | 0+ | UL packets received |
| M05 | `dl_pkts_nok` | DL | `uint32_t` | 0+ | DL packets dropped |
| M06 | `ul_pkts_nok` | UL | `uint32_t` | 0+ | UL packets dropped |
| M07 | `bsr` | UL | `uint8_t` | 0–31 | Buffer Status Report index |
| M08 | `dl_buffer` | DL | `uint32_t` | 0+ bytes | DL buffer occupancy |
| M09 | `phr` | UL | `int8_t` | -23 to +40 dB | Power Headroom Report |
| M10 | `nof_tti` | — | `uint32_t` | 0+ | Number of TTIs elapsed |
| M11 | `cqi_offset` | DL | `int8_t` | variable | CQI offset applied |
| M12 | `snr_offset` | UL | `int8_t` | variable | SNR offset applied |
| M13 | `harq_ack` | DL/UL | `uint32_t` | 0+ | HARQ ACK count |
| M14 | `harq_nack` | DL/UL | `uint32_t` | 0+ | HARQ NACK count |
| M15 | `retx_rate` | DL/UL | `float` | 0.0–1.0 | Retransmission rate |
| M16 | `prb_alloc_embb` | DL | `float` | 0–1 | PRB fraction allocated to eMBB slice |
| M17 | `prb_alloc_urllc` | DL | `float` | 0–1 | PRB fraction allocated to URLLC slice |
| M18 | `prb_alloc_mmtc` | DL | `float` | 0–1 | PRB fraction allocated to mMTC slice |

### 7.3 RLC / PDCP Layer KPIs

| ID | Variable | Dir | C Type | Description |
|----|----------|-----|--------|-------------|
| R01 | `dl_pdu_bytes` | DL | `uint64_t` | DL bytes at RLC layer |
| R02 | `ul_pdu_bytes` | UL | `uint64_t` | UL bytes at RLC layer |
| R03 | `dl_delay_ms` | DL | `float` | DL average packet delay (ms) |
| R04 | `ul_delay_ms` | UL | `float` | UL average packet delay (ms) |
| R05 | `rlc_dl_drop` | DL | `float` | RLC DL drop rate (0–1) |
| R06 | `rlc_ul_drop` | UL | `float` | RLC UL drop rate (0–1) |

### 7.4 Slice / Cell / UE Level KPIs

| ID | Variable | C Type | Description |
|----|----------|--------|-------------|
| S01 | `slice_id` | `uint8_t` | Slice index (0=eMBB, 1=URLLC, 2=mMTC) |
| S02 | `demand_embb` | `float` | Traffic demand fraction for eMBB |
| S03 | `demand_urllc` | `float` | Traffic demand fraction for URLLC |
| S04 | `demand_mmtc` | `float` | Traffic demand fraction for mMTC |
| S05 | `throughput_ratio_embb` | `float` | eta_eMBB = achieved/max throughput |
| S06 | `throughput_ratio_urllc` | `float` | eta_URLLC |
| S07 | `throughput_ratio_mmtc` | `float` | eta_mMTC |
| S08 | `sla_embb` | `uint8_t` | SLA satisfied for eMBB (1=yes, 0=no) |
| S09 | `sla_urllc` | `uint8_t` | SLA satisfied for URLLC (1=yes, 0=no) |
| S10 | `sla_mmtc` | `uint8_t` | SLA satisfied for mMTC (1=yes, 0=no) |
| S11 | `latency_embb_ms` | `float` | Computed latency for eMBB (ms) |
| S12 | `latency_urllc_ms` | `float` | Computed latency for URLLC (ms) |
| S13 | `latency_mmtc_ms` | `float` | Computed latency for mMTC (ms) |
| E01 | `rnti` | `uint16_t` | Temporary UE radio identifier |
| E02 | `n_ues` | `uint8_t` | Number of UEs connected to BS |
| E03 | `timestamp_us` | `uint64_t` | Sample timestamp (microseconds) |
| E04 | `cell_dl_tput` | `uint64_t` | Aggregate cell DL throughput (bits/s) |
| E05 | `cell_ul_tput` | `uint64_t` | Aggregate cell UL throughput (bits/s) |
| E06 | `ho_count` | `uint32_t` | Handover count since last report |
| E07 | `distance_m` | `float` | UE distance from BS (meters) |
| E08 | `mob_pattern` | `string` | Mobility pattern (static/pedestrian/car/bus/train) |

---

## 8. CSV Output Schema

All columns in this exact order:

```
timestamp_us, rnti, n_ues, slice_id,
cqi, dl_mcs, ul_mcs,
pusch_sinr, pucch_sinr, pusch_rssi, pucch_rssi,
rsrp, rsrq, ss_rsrp, ss_rsrq, ss_sinr, csi_rsrp, csi_sinr,
pucch_samples, pucch_ni, pusch_tpc, pucch_tpc, ri, pmi,
prb_usage_dl, prb_usage_ul, dl_bler, ul_bler,
path_loss_db, channel_quality,
dl_brate, ul_brate,
dl_pkts_ok, ul_pkts_ok, dl_pkts_nok, ul_pkts_nok,
bsr, dl_buffer, phr, nof_tti, cqi_offset, snr_offset,
harq_ack, harq_nack, retx_rate,
prb_alloc_embb, prb_alloc_urllc, prb_alloc_mmtc,
dl_pdu_bytes, ul_pdu_bytes, dl_delay_ms, ul_delay_ms, rlc_dl_drop, rlc_ul_drop,
demand_embb, demand_urllc, demand_mmtc,
throughput_ratio_embb, throughput_ratio_urllc, throughput_ratio_mmtc,
sla_embb, sla_urllc, sla_mmtc,
latency_embb_ms, latency_urllc_ms, latency_mmtc_ms,
cell_dl_tput, cell_ul_tput, ho_count,
distance_m, mob_pattern,
label
```

**Label values:** `web_browsing`, `voip`, `iot`, `youtube`

---

## 9. Code Generation Steps for Gemini

### STEP 1 — FlexRIC: Add KPI definitions to E2SM-KPM

```
Target files in flexric/src/sm/kpm_sm/kpm_sm_v02.03/:
  - kpm_act_def_format_1.h       → add MeasurementTypeName enum entries
  - kpm_ind_msg_format_1.h       → add MeasurementRecord fields
  - enc/kpm_enc_ind_msg_frm_1.c  → add encoding per KPI
  - dec/kpm_dec_ind_msg_frm_1.c  → add decoding per KPI

Follow the existing DRB.UEThpDl pattern exactly.
Float values: encode as int (multiply by 100), decode by dividing by 100.
```

### STEP 2 — ns-3: Path Loss Setup

```
In scratch/ns3-kpi-collection.cc:
  - Use ThreeGppUmaPropagationLossModel at 2 GHz or 3.5 GHz
  - Enable shadowing: ShadowingEnabled = true
  - Set BS height = 25 m, UE height = 1.5 m
  - Use ThreeGppSpectrumPropagationLossModel for fast fading
  - Implement all 5 mobility patterns using ns-3 mobility models

Compute path_loss_db per UE:
  path_loss_db = P_tx_dBm - P_rx_dBm - G_tx - G_rx
```

### STEP 3 — ns-3: Collect all KPIs from stack

```
In contrib/ns-O-RAN/model/oran-reporter.cc:
  Function: OranReporter::CollectKpis(uint16_t rnti)

PHY metrics from LteEnbPhy / NrGnbPhy:
  - CQI, MCS, SINR, RSSI, RSRP, RSRQ, PRB usage, BLER, RI, PMI, TPC

MAC metrics from LteEnbMac / NrGnbMac:
  - brate, pkts_ok/nok, BSR, buffer, PHR, TTI count, HARQ

RLC metrics from LteRlc:
  - PDU bytes, delay, drop rate

Slice metrics (compute in reporter):
  - demand_i, f_i (from scheduler), throughput_i, latency_i (using formulas in §5)
  - SLA check: compare latency_i to Lreq_i

Schedule every 100 ms: Simulator::Schedule(MilliSeconds(100), ...)
```

### STEP 4 — FlexRIC: Encode into E2AP indication message

```
In flexric/src/sm/kpm_sm/kpm_sm_v02.03/enc/kpm_enc_ind_msg_frm_1.c:
  Pack each KPI into MeasurementRecord ASN.1 structure.
  Use INTEGER type for all (float x 100 scale).
  Follow existing DRB.UEThpDl encoding exactly.
```

### STEP 5 — Python xApp: Decode and write CSV

```python
# xApp must:
# 1. import xapp_sdk
# 2. Subscribe to KPM REPORT, all KPIs, 100ms period
# 3. In indication callback: decode all fields
# 4. Compute throughput_ratio, latency, SLA from received values
# 5. Append to ran_kpi_dataset.csv in append mode
# 6. Accept --label argument (web_browsing / voip / iot / youtube)
# 7. Accept --mobility argument (static / pedestrian / car / bus / train)
# 8. Handle missing/zero fields gracefully (write 0, not crash)
```

### STEP 6 — ns-3 Scenario File (benign traffic only)

```
File: scratch/ns3-kpi-collection.cc

1 gNB / eNB, 4 UEs
Path loss: ThreeGppUmaPropagationLossModel
Fading: ThreeGppSpectrumPropagationLossModel (Rayleigh)
NPRB = 100, BW = 20 MHz, freq = 3.5 GHz

Benign traffic per UE:
  UE1: Web Browsing — TCP OnOff, 512 kbps avg, 1460 byte packets
  UE2: VoIP        — UDP OnOff, 64 kbps, 160 byte packets, 20ms interval
  UE3: IoT         — UDP, 10 kbps, 50 byte packets, 1s interval
  UE4: YouTube     — TCP, 4 Mbps, 1460 byte packets

E2 interface: connect to FlexRIC near-RT RIC
OranReporter: collect KPIs every 100ms
Run for 60 seconds
```

---

## 10. Implementation Rules

1. No mock data — all values from real ns-3 simulation.
2. Per-UE and per-slice granularity on all metrics.
3. Sample every 100 ms via `Simulator::Schedule`.
4. Use ns-3.36+ APIs only.
5. Use E2SM-KPM v2.03 in FlexRIC.
6. All ns-3 reads inside simulation thread.
7. Follow existing `DRB.UEThpDl` pattern for all new KPIs.
8. CSV in append mode — multiple runs accumulate.
9. Benign traffic only in ns-3 scenario.
10. Attack traffic handled separately in external environment.
11. Compute slice-level features (demand, latency, SLA) using the formulas in Section 5.
12. Use 3GPP TS 38.901 UMa path loss model as default.

---

## 11. Validation Checklist

- [ ] FlexRIC compiles with no errors after KPI additions
- [ ] ns-3 simulation starts and reporter logs non-zero values for all KPIs
- [ ] xApp receives KPM indication messages with all new fields
- [ ] CSV has all columns from Section 8 above
- [ ] CQI column values are in 0–15
- [ ] MCS column values are in 0–28
- [ ] SINR values are in valid range (-23 to +40 dB)
- [ ] RSRP values are in valid range (-140 to -44 dBm)
- [ ] PRB allocation fractions sum to 1.0 across slices
- [ ] Latency for URLLC is near 1 ms under light load
- [ ] SLA indicator = 1 when latency < requirement
- [ ] path_loss_db increases with distance from BS
- [ ] Rows labeled correctly with --label and --mobility arguments
- [ ] CSV appends correctly across multiple simulation runs

---

## 12. Suggested Gemini Chat Sequence

```
Step 1:  "Implement Step 1 — add all KPI definitions to FlexRIC E2SM-KPM v2.03."
Step 2:  "Implement Step 2 — set up 3GPP UMa path loss and mobility models in ns-3."
Step 3:  "Implement Step 3 — add CollectKpis() to OranReporter with all PHY/MAC/RLC/slice metrics."
Step 4:  "Implement Step 4 — encode all KPIs into the E2AP indication message."
Step 5:  "Implement Step 5 — write the Python xApp to decode and write CSV."
Step 6:  "Implement Step 6 — write the ns-3 scenario file with benign traffic and all 4 UEs."
Final:   "Review all 6 steps for integration issues and fix any mismatches between FlexRIC encoding and xApp decoding."
```
