# 3GPP TS 38.215 v19.2.0 — 5G NR Physical Layer Measurements
## Extracted Reference for NS-O-RAN KPM Implementation

**Source:** ETSI TS 138 215 V19.2.0 (2026-02) — 3GPP TS 38.215 Release 19  
**Scope:** Physical layer measurements for NR.  
**NS-3/NS-O-RAN Relevance:** Maps to NR KPM measurements, E2SM-KPM PM containers,  
`NrUePhy`, `NrGnbPhy`, and FlexRIC xApp state observation space.

---

## 1. Measurement Control Architecture (Section 4)

- NG-RAN sends measurement configuration; UE reports when criteria fulfilled
- L1 measurements in UE or NG-RAN
- States: `RRC_IDLE`, `RRC_INACTIVE`, `RRC_CONNECTED`

---

## 2. UE Measurement Definitions (Section 5.1)

### 2.1 SS-RSRP — SS Reference Signal Received Power (Section 5.1.1)

```
Definition:   Linear average (in W) over RE power contributions of resource
              elements carrying Secondary Synchronization Signals (SSS).

Measurement window: Confined within SS/PBCH Block Measurement Time
                    Configuration (SMTC) window.

Additional inputs (if indicated by higher layers):
  - PBCH demodulation reference signals (DMRS)
  - CSI reference signals

Reference point:
  - FR1: UE antenna connector
  - FR2: Combined signal from antenna elements per receiver branch

Formula concept:
  SS-RSRP_W = (1/N_SSS_RE) · Σ |SSS_RE_power_W|
  SS-RSRP_dBm = 10·log10(SS-RSRP_W / 1e-3)

Note: Power per RE = energy during useful symbol (excluding CP)

Applicable states:
  RRC_IDLE  intra/inter-frequency
  RRC_INACTIVE  intra/inter-frequency
  RRC_CONNECTED  intra/inter-frequency
  RRC_CONNECTED  (L1-RSRP)
  WUR (Wake-Up Receiver): RRC_IDLE/INACTIVE serving cell
```

**Key constraint:** Only measure SSBs with same SS/PBCH block index and same PCI.

**NS-3/NR mapping:** `NrUePhy::GetSsRsrp()`, E2SM-KPM `SS-RSRP`

---

### 2.2 CSI-RSRP — CSI Reference Signal Received Power (Section 5.1.2)

```
Definition:   Linear average over RE power contributions of resource
              elements carrying CSI reference signals (CSI-RS).

Reference point: UE antenna connector (FR1), per receiver branch (FR2)

Formula concept:
  CSI-RSRP_W = (1/N_CSI_RE) · Σ |CSI_RS_RE_power_W|
  CSI-RSRP_dBm = 10·log10(CSI-RSRP_W / 1e-3)

Note: Power per RE excludes CP energy.

Applicable states:
  RRC_CONNECTED  intra/inter-frequency
```

**NS-3/NR mapping:** `NrUePhy::GetCsiRsrp()`

---

### 2.3 SS-RSRQ — SS Reference Signal Received Quality (Section 5.1.3)

```
Definition:   SS-RSRQ = N_RB · SS-RSRP / (NR carrier RSSI)

N_RB = number of RBs of NR carrier RSSI measurement bandwidth
NR carrier RSSI = linear average total received power (in W)
                  from all sources in measurement bandwidth

Formula (dB):
  SS-RSRQ [dB] = 10·log10(N_RB) + SS-RSRP [dBm] - NR_RSSI [dBm]

Applicable states:
  RRC_IDLE  intra/inter-frequency
  RRC_INACTIVE  intra/inter-frequency
  RRC_CONNECTED  intra/inter-frequency
```

---

### 2.4 CSI-RSRQ — CSI Reference Signal Received Quality (Section 5.1.4)

```
Definition:   CSI-RSRQ = N_RB · CSI-RSRP / (NR carrier RSSI)

Formula (dB):
  CSI-RSRQ [dB] = 10·log10(N_RB) + CSI-RSRP [dBm] - NR_RSSI [dBm]

Applicable states:
  RRC_CONNECTED  intra/inter-frequency
```

---

### 2.5 SS-SINR — SS Signal-to-Noise-and-Interference Ratio (Section 5.1.5)

```
Definition:   Linear ratio of SS reference signal received power to
              noise and interference power within measurement bandwidth.

Formula (dB):
  SS-SINR [dB] = SS-RSRP [dBm] - noise_and_interference_per_RE [dBm]

More precisely:
  Numerator  = RE power of SSS
  Denominator = total power (interference + noise) in same BW, excluding SSS

Range: -23 dB to +40 dB (typical)

Applicable states:
  RRC_IDLE  intra/inter-frequency
  RRC_INACTIVE  intra/inter-frequency
  RRC_CONNECTED  intra/inter-frequency
```

---

### 2.6 CSI-SINR — CSI Signal-to-Noise-and-Interference Ratio (Section 5.1.6)

```
Definition:   Linear ratio of CSI-RS received power to noise and
              interference power within measurement bandwidth.

Formula (dB):
  CSI-SINR [dB] = CSI-RSRP [dBm] - noise_and_interference [dBm]

Applicable states:
  RRC_CONNECTED  intra/inter-frequency
```

---

### 2.7 SRS-RSRP — SRS Reference Signal Received Power (Section 5.1.19)

```
Definition:   Linear average over RE power contributions of resource
              elements carrying SRS (Sounding Reference Signals).

Used for: UL channel estimation, beamforming, reciprocity-based precoding
```

---

### 2.8 LP-RSRP — Low Power Reference Signal Received Power (Section 5.1.53)

```
Definition:   Linear average over RE power contributions of low power
              reference signals (for reduced-power UE operation / WUR).
```

---

### 2.9 LP-RSRQ — Low Power Reference Signal Received Quality (Section 5.1.54)

```
Definition:   Ratio of LP-RSRP to total received power (similar to SS-RSRQ
              but using low power reference signals).
```

---

### 2.10 Sidelink Measurements

#### PSBCH-RSRP (Section 5.1.22)

```
Definition:   Linear average over RE power of PSBCH reference signals
              (Physical Sidelink Broadcast Channel).
```

#### PSSCH-RSRP (Section 5.1.23)

```
Definition:   Linear average over RE power of PSSCH reference signals
              (Physical Sidelink Shared Channel).
```

#### SL RSSI (Section 5.1.25)

```
Definition:   Total received power on sidelink resource pool.
```

---

### 2.11 Positioning Measurements

#### DL PRS-RSRP (Section 5.1.28)

```
Definition:   Linear average over RE power of DL Positioning Reference Signals.
              Used for DL-TDOA and DL-AoD positioning.
```

#### DL RSTD — DL Reference Signal Time Difference (Section 5.1.29)

```
Definition:   Time difference between DL PRS from two TRPs.
              Used for DL-TDOA positioning.
```

#### UE Rx–Tx Time Difference (Section 5.1.30)

```
Definition:   T_UE-RX - T_UE-TX

Used for UL-TDOA and multi-RTT positioning.
```

---

## 3. NG-RAN Network Measurements (Section 5.2)

### 3.1 SSS Transmit Power (Section 5.2.1)

```
Definition:   Mean SSS EPRE (Energy Per Resource Element) transmitted by gNB.
              Used by UE to calibrate absolute received power.

Units: dBm/RE
```

### 3.2 UL SRS-RSRP (Section 5.2.5)

```
Definition:   Linear average over RE power of uplink SRS received at gNB.

Used for: UL path loss estimation, beam management, positioning
```

### 3.3 UL AoA — Uplink Angle of Arrival (Section 5.2.4)

```
Definition:   Angle of the uplink signal arrival at the gNB antenna array.

Used for: DL-AoD / UL-AoA positioning
```

### 3.4 Timing Advance (TADV) (Section 5.2.7)

```
Definition:   Round-trip propagation delay at gNB.

T_ADV = 2 · d / c

d = distance BS-UE [m]
c = 3×10⁸ m/s
T_ADV [Ts] ≈ 2·d / (c · Ts)   where Ts = 1/(480000·4096·15000) s ≈ 0.509 ns
```

---

## 4. NS-O-RAN / FlexRIC xApp State Space Mapping

The ColO-RAN simulator (GradFA paper) uses 15 features per 3 slices:

| Feature Index | Name | 3GPP Measurement | Units |
|--------------|------|-----------------|-------|
| d_i (per slice) | Demand | Traffic load | [0,1] normalized |
| q_i (per slice) | Channel quality | SS-SINR or CSI-SINR | [0,1] normalized |
| f_i (per slice) | PRB fraction | Resource block allocation | [0,1] |
| η_i (per slice) | Throughput ratio | Achieved / target throughput | [0,1] |
| σ_i (per slice) | SLA indicator | SLA compliance flag | {0,1} |

**Throughput model (Shannon capacity, Eq. 1 of GradFA paper):**
```
T_i = f_i · N_PRB · B_PRB · log2(1 + SINR_i) · u_i

N_PRB = 100 resource blocks
B_PRB = per-PRB bandwidth [Hz]
u_i = min(1, 1.5·d_i)   [slice utilization]
SINR_i = Rayleigh fading, mean SINR = 15 dB
```

**Latency model (Eq. 2 of GradFA paper):**
```
L_i = L_base_i · exp(0.8 · max(d_i/f_i - 0.5, 0))

L_base_i = slice base latency [ms]
```

---

## 5. KPM Measurement Report Format (E2SM-KPM)

```
PM Container:
  MeasurementRecord:
    - MeasurementTypeName: "SS-RSRP"
    - MeasurementValue: <integer or real>
    - Timestamp: <NR frame/slot reference>

Indication Header:
  - Cell ID (NR CGI)
  - Granularity Period [ms]

Indication Message:
  - List of UE KPM containers
    Per UE: { UE ID, RNTI, SS-RSRP, SS-RSRQ, SS-SINR, PRB usage }
```

---

## 6. Reporting Ranges and Quantization

| Measurement | Min | Max | Step | Reported as |
|------------|-----|-----|------|-------------|
| SS-RSRP | -156 dBm | -31 dBm | 1 dB | SS-RSRP + 156 (0–127) |
| CSI-RSRP | -156 dBm | -31 dBm | 1 dB | CSI-RSRP + 156 (0–127) |
| SS-RSRQ | -43 dB | 20 dB | 0.5 dB | 2·(SS-RSRQ + 43) (0–127) |
| CSI-RSRQ | -43 dB | 20 dB | 0.5 dB | 2·(CSI-RSRQ + 43) (0–127) |
| SS-SINR | -23 dB | 40 dB | 0.5 dB | 2·(SS-SINR + 23) (0–127) |
| CSI-SINR | -23 dB | 40 dB | 0.5 dB | 2·(CSI-SINR + 23) (0–127) |

---

## 7. NS-3 NR Implementation Notes

### SS-RSRP in NS-3-NR:

```cpp
// Conceptual mapping in src/nr/model/nr-ue-phy.cc
// SS-RSRP is measured on SSB (SS/PBCH Block) resource elements

double ssRsrp_W = 0.0;
int ssCount = 0;
for (const auto& ssRe : sssResourceElements) {
    ssRsrp_W += ssRe.linearPower_W;
    ssCount++;
}
double ssRsrp_dBm = 10.0 * std::log10(ssRsrp_W / ssCount / 1e-3);
```

### SINR in NS-3-NR:

```cpp
// SINR from signal power and interference+noise
double signal_W = ssRsrp_W / ssCount;
double interference_noise_W = totalRxPower_W - signal_W;
double sinr_dB = 10.0 * std::log10(signal_W / interference_noise_W);
```
