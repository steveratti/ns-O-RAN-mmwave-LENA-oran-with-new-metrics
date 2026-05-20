# 3GPP TS 36.214 v19.0.0 — LTE Physical Layer Measurements
## Extracted Reference for NS-O-RAN KPM Implementation

**Source:** ETSI TS 136 214 V19.0.0 (2025-10) — 3GPP TS 36.214 Release 19  
**Scope:** Physical layer measurements at UE and E-UTRAN for idle and connected mode.  
**NS-3/NS-O-RAN Relevance:** Maps to KPM (Key Performance Measurement) service, E2SM-KPM,  
and `LteUePhy`, `LteEnbPhy`, `LteRrc` measurement reporting.

---

## 1. Measurement Control Architecture (Section 4)

- E-UTRAN sends `RRC Connection Reconfiguration` with measurement ID, type, and reporting criteria
- UE responds with `Measurement Report` when criteria are fulfilled
- L1 measurements are classified: intra-frequency, inter-frequency, inter-system, quality

---

## 2. UE Measurement Definitions (Section 5.1)

### 2.1 RSRP — Reference Signal Received Power

```
Definition:   Linear average (in W) over RE power contributions of cell-specific
              reference signals within measurement bandwidth.

Reference signals: R0 (mandatory), R1 (optional if reliably detected)
Reference point: UE antenna connector

Formula concept:
  RSRP = (1/N_RE) · Σ |h_i|² · P_tx_RE

Range: -140 dBm to -44 dBm (reported as integer: RSRP - (-140))

Applicable states:
  RRC_IDLE  intra-frequency
  RRC_IDLE  inter-frequency
  RRC_CONNECTED  intra-frequency
  RRC_CONNECTED  inter-frequency
```

**NS-3 mapping:** `LteUePhy::GetRsrp()`, `cv2x_lte-ue-phy.cc`

---

### 2.2 RSRQ — Reference Signal Received Quality

```
Definition:   RSRQ = N · RSRP / (E-UTRA carrier RSSI)

N = number of RBs of the E-UTRA carrier RSSI measurement bandwidth
RSSI = linear average total received power (in W) from all sources
       (serving cells, non-serving cells, interference, thermal noise)
       measured only from OFDM symbols containing reference symbols for
       antenna port 0

Formula:
  RSRQ [dB] = 10·log10(N) + RSRP [dBm] - RSSI [dBm]

Range: -19.5 dB to -3 dB (3GPP 36.133 Table 9.1.7-1)

Applicable states:
  RRC_IDLE  intra-frequency
  RRC_IDLE  inter-frequency
  RRC_CONNECTED  intra-frequency
  RRC_CONNECTED  inter-frequency
```

**NS-3 mapping:** `EutranMeasurementMapping::RsrqDbToUint8()`

---

### 2.3 RS-SINR — Reference Signal Signal-to-Noise-and-Interference Ratio (Section 5.1.23)

```
Definition:   The ratio of the received power of reference signals to the
              sum of interference and noise power within the measurement
              bandwidth.

RS-SINR [dB] = RSRP [dBm] - (RSSI/N - RSRP) [dBm]
             = RSRP - noise_and_interference_per_RE

Applicable states:
  RRC_CONNECTED intra-frequency
  RRC_CONNECTED inter-frequency
```

---

### 2.4 RSSI — Received Signal Strength Indicator (Section 5.1.24)

```
Definition:   Wide-band power within the relevant channel bandwidth.
              Linear average of total received power from all sources.

RSSI [W] = Σ (received power from all sources in measurement BW)

Used as denominator in RSRQ calculation.
```

---

### 2.5 CSI-RSRP (Section 5.1.20)

```
Definition:   Linear average over RE power contributions of CSI reference
              signals configured for discovery signal measurements.

Reference signals: R15 (CSI-RS)
Reference point: UE antenna connector

Applicable states:
  RRC_CONNECTED intra-frequency
  RRC_CONNECTED inter-frequency
```

---

### 2.6 S-RSRP — Sidelink RSRP (Section 5.1.21)

```
Definition:   Linear average over RE power contributions of demodulation
              reference signals associated with PSBCH, within the central
              6 PRBs of applicable subframes.

Reference point: UE antenna connector
```

---

### 2.7 NR-SS-RSRP (Section 5.1.32)

```
Definition:   SS-RSRP as defined in TS 38.215 Section 5.1.1, measured
              by an LTE UE on NR cells.

Applicable states:
  RRC_IDLE  intra-frequency
  RRC_CONNECTED  intra-frequency
  RRC_CONNECTED  inter-frequency
```

---

### 2.8 NR-SS-RSRQ (Section 5.1.33)

```
Definition:   SS-RSRQ as defined in TS 38.215 Section 5.1.3, measured
              by an LTE UE on NR cells.
```

---

### 2.9 Timing Measurements

#### RSTD — Reference Signal Time Difference (Section 5.1.12)

```
Definition:   TSubframeRx_j - TSubframeRx_i

Relative timing difference between neighbour cell j and reference cell i.
Used for positioning (OTDOA).

Applicable: RRC_CONNECTED intra/inter-frequency
```

#### UE Rx–Tx Time Difference (Section 5.1.15)

```
Definition:   T_UE-RX - T_UE-TX

T_UE-RX = received timing of DL radio frame #i (first detected path)
T_UE-TX = UE transmit timing of UL radio frame #i

Used for timing advance (TA) calculation.
```

---

## 3. E-UTRAN Network Measurement Definitions (Section 5.2)

### 3.1 DL RS TX Power (Section 5.2.1)

```
Definition:   The mean downlink RS EPRE (Energy Per Resource Element)
              transmitted by the eNB.

Units: dBm/RE
```

### 3.2 Received Interference Power (Section 5.2.2)

```
Definition:   Average interference power measured at eNB receiver
              per RB over the uplink bandwidth.

Used for: UL interference management, SON algorithms
```

### 3.3 Thermal Noise Power (Section 5.2.3)

```
Definition:   Thermal noise floor at the eNB receiver.

P_noise = k · T · B

k = Boltzmann constant = 1.38×10⁻²³ J/K
T = temperature = 290 K (standard)
B = bandwidth [Hz]
P_noise [dBm] = -174 + 10·log10(B_Hz) + NF_dB
NF = noise figure of the receiver [dB]
```

### 3.4 Timing Advance (TADV) (Section 5.2.4)

```
Definition:   Round-trip propagation delay observed at the eNB.

T_ADV = T_eNB-RX - T_eNB-TX + T_offset

Used to compensate UL timing at the UE.
```

---

## 4. KPM Mapping for NS-O-RAN

The following measurements map directly to E2SM-KPM PM containers:

| 3GPP Measurement | E2SM-KPM PM Name | Units | Report Interval |
|-----------------|------------------|-------|-----------------|
| RSRP | `RRCConnEstabSucc` / `DL.RSRP` | dBm | 10–1000 ms |
| RSRQ | `DL.RSRQ` | dB | 10–1000 ms |
| RS-SINR | `DL.RS-SINR` | dB | 10–1000 ms |
| RSSI | `DL.RSSI` | dBm | 10–1000 ms |
| UE Rx-Tx | `UE.RxTxTimeDiff` | Ts units | Per measurement |
| Interference Power | `UL.InterferencePower` | dBm/RB | 100–1000 ms |

---

## 5. Implementation Notes for NS-3

### RSRP calculation in NS-3 LTE:

```cpp
// From src/lte/model/lte-ue-phy.cc
// RSRP is linear average of reference signal power per RE
double rsrp_linear = 0.0;
int rsrp_count = 0;
for (auto& re : reference_signal_res) {
    rsrp_linear += re.power_W;  // linear power in W
    rsrp_count++;
}
double rsrp_W = rsrp_linear / rsrp_count;
double rsrp_dBm = 10.0 * std::log10(rsrp_W / 1e-3);  // convert to dBm
```

### RSRQ calculation:

```cpp
// RSRQ = N * RSRP / RSSI (in linear)
// RSRQ_dB = 10*log10(N) + RSRP_dBm - RSSI_dBm
double rsrq_dB = 10.0 * std::log10(N_rb) + rsrp_dBm - rssi_dBm;
```

---

## 6. Reporting Ranges and Quantization

| Measurement | Min | Max | Step | Formula |
|------------|-----|-----|------|---------|
| RSRP | -140 dBm | -44 dBm | 1 dB | Report = RSRP + 140 |
| RSRQ | -19.5 dB | -3 dB | 0.5 dB | Report = 2·(RSRQ + 19.5) |
| RS-SINR | -23 dB | +40 dB | 0.5 dB | Report = 2·(RS-SINR + 23) |
