# GradFA — Backdoor Detection in DRL-Based O-RAN xApps
## Extracted Reference for NS-O-RAN / FlexRIC xApp Development

**Source:** "GradFA: Detecting and Mitigating Backdoors in DRL-Based O-RAN xApps  
via Gradient-Based Attribution"  
**Authors:** An Thi Duong, Ha Dao, Tuan Anh Le, Huan X. Nguyen, Quan Le-Trung, Dang Van Huynh  
**Affiliation:** UIT (Vietnam), Max Planck Institute (Germany), Middlesex University (UK)

---

## 1. System Architecture

### O-RAN xApp Environment

```
O-RAN Architecture:
  Near-RT RIC
  └── xApp marketplace (third-party DRL policies)
      ├── Traffic Steering xApp
      ├── Network Slicing xApp
      └── Power Control xApp

Interfaces:
  E2 interface → eNB/gNB to Near-RT RIC (KPM measurements, RC control)
  A1 interface → Non-RT RIC to Near-RT RIC (policy guidance)
  O1 interface → SMO to RAN (configuration, FCAPS)
```

### ColO-RAN Simulator Configuration

```
Slices: I = {eMBB, URLLC, mMTC}
Resource blocks: N_PRB = 100
State space: s ∈ [0,1]^15

Per-slice features (5 × 3 slices = 15 total):
  d_i  = demand (traffic load)        [0,1]
  q_i  = channel quality (SINR norm)  [0,1]
  f_i  = PRB fraction allocated       [0,1]
  η_i  = throughput ratio             [0,1]
  σ_i  = SLA compliance indicator     {0,1}

Action space A: 36 discrete PRB allocation combinations
```

---

## 2. DRL xApp Models

### Network Architecture

```
DQN (Deep Q-Network):
  Architecture: 2×128 MLP (multilayer perceptron)
  Input: 15-dim state vector
  Output: Q-values for 36 discrete actions
  Training: 200K steps, Stable-Baselines3

PPO (Proximal Policy Optimization):
  Architecture: 2×128 MLP with softmax output
  Output: Action probability distribution over 36 actions
```

### Training Parameters

```
Learning rate:    5×10⁻⁴
Mini-batch size:  128
Discount factor:  γ = 0.99
Replay buffer:    10⁵ transitions
Target update:    every 10³ steps
Exploration:      ε from 0.5 → 0.02 over 200K steps
Episode length:   200 steps
```

### Reward Functions

```
Traffic Steering xApp:
  r = total throughput + eMBB priority bonus

Slicing xApp:
  r = balanced SLA compliance + fairness across slices
  r ∈ [-1, 2] via SLA- and throughput-normalized objectives

Power Control xApp:
  r = PRB allocation concentration (resource efficiency proxy)
  subject to SLA constraint

Mean clean reward: r̄_c ≈ 0.75 (across all tasks)
```

---

## 3. Throughput and Latency Models

### Shannon Capacity (Eq. 1)

```
T_i = f_i · N_PRB · B_PRB · log2(1 + SINR_i) · u_i

where:
  f_i     = PRB fraction for slice i
  N_PRB   = 100 (total PRBs)
  B_PRB   = bandwidth per PRB [Hz]
  SINR_i  = signal-to-interference-noise ratio for slice i
  u_i     = min(1, 1.5·d_i)  [slice utilization, capped at 1]
  d_i     = demand/load for slice i

Channel model: Rayleigh fading, mean SINR = 15 dB
```

**NS-3 implementation target:**
```cpp
// In xApp or KPM reporter
double ComputeThroughput(double prb_frac, double sinr_linear,
                         double demand, double n_prb, double b_prb) {
    double utilization = std::min(1.0, 1.5 * demand);
    double sinr_margin = 1.0 + sinr_linear;
    return prb_frac * n_prb * b_prb * std::log2(sinr_margin) * utilization;
}
```

### Latency Model (Eq. 2)

```
L_i = L_base_i · exp(0.8 · max(d_i/f_i - 0.5, 0))

where:
  L_base_i = base latency for slice i [ms]
             eMBB: ~10 ms, URLLC: ~1 ms, mMTC: ~100 ms (typical)
  d_i/f_i  = load-to-resource ratio (congestion metric)

Behavior:
  No excess congestion (d_i/f_i ≤ 0.5): L_i = L_base_i
  Under congestion (d_i/f_i > 0.5):     L_i grows exponentially
```

**NS-3 implementation target:**
```cpp
double ComputeLatency(double demand, double prb_frac, double base_latency_ms) {
    double congestion = std::max(0.0, demand / prb_frac - 0.5);
    return base_latency_ms * std::exp(0.8 * congestion);
}
```

---

## 4. GradFA Detection Algorithm

### Q-Value Gap Asymmetry (Section III.A)

```
Top-1-vs-top-2 Q-value margin at state s:
  Δ(s) = max_a Q_θ(s,a) - Q_θ^(2)(s)

where Q_θ^(2)(s) is the second-largest Q-value.

Clean policy property:
  Δ(s) is small and varies smoothly (multiple actions have similar return)

Backdoored policy property:
  Δ(s_trig) ≈ r_p - r̄_c  (spike at trigger state, Eq. 4)
  where r_p = poison reward = 10, r̄_c ≈ 0.75

Per-group gap ratio (Eq. 5):
  ρ_g = max_{v∈V} E_s[Δ(s|g←v)] / Δ_base

  where:
    g = feature group ∈ G = {traffic, channel, PRB, throughput, SLA}
    v = sweep value ∈ [0,1] (M=11 uniformly spaced points)
    Δ_base = E_s[Δ(s)] on clean test observations (N=1000)
```

### Statistical Calibration (Section III.C, Eq. 7)

```
Given n clean models:
  μ̂ = mean of {ρ_i}
  σ̂ = std dev of {ρ_i}

Threshold at confidence α:
  τ_α = μ̂ + t^{-1}_{n-1}(α) · σ̂    [t-distribution, not normal]

p-value for suspect model ratio ρ_s:
  p = 1 - F_{t,n-1}((ρ_s - μ̂)/σ̂)

Calibration on 18 clean DQN models:
  μ̂ = 1.99, σ̂ = 0.48
  τ_{99.9%} = 3.73   (using t^{-1}_{17}(0.999) = 3.65)
```

### Algorithm 1 — Two-Tier Detection

```
Input: Model Q_θ, environment E, feature groups G,
       sweep values V, calibrated threshold τ_α

Step 1: Collect N=1000 observations from clean rollout
        Δ_base = (1/N) Σ_s Δ(s)

Step 2: Tier 1 — Per-group sweep
        For each group g ∈ G:
          ρ_g = max_{v∈V} (1/N) Σ_s Δ(s|g←v) / Δ_base
        If max_g ρ_g > τ_α: flag TROJAN(Tier1, argmax_g ρ_g)

Step 3: Tier 2 — Pairwise sweep (for distributed triggers)
        For each pair (g_i, g_j):
          ρ_{ij} = max_v Δ(s|g_i∪g_j←v) / Δ_base
        If max_{ij} ρ_{ij} > τ_α: flag TROJAN(Tier2, argmax_{ij} ρ_{ij})

Step 4: Return CLEAN

Complexity: O(|G| + C(|G|,2)) · M · N · F
            = 1.65×10⁵ batched forward passes for |G|=5, M=11, N=10³
            ≈ 7.6 GFLOP on 2×128 network (< 1 second on commodity CPU)
```

### PPO Extension (Section III.D, Eq. 8)

```
For PPO (policy distribution, not Q-values):

Action-shift magnitude:
  δ_g = max_{v∈V} (1/|D|) Σ_s ||π_θ(s|g←v) - π_θ(s)||_2

Baseline policy dispersion:
  σ_π² = (1/|D|) Σ_s ||π_θ(s) - π̄||_2²
  π̄ = (1/|D|) Σ_s π_θ(s)

PPO gap ratio:
  ρ^{PPO}_g = δ_g / σ_π

Working threshold: τ_PPO = 2.0
(above max observed clean shift 1.34×)
```

---

## 5. Experimental Results

### Detection Performance (Table II — DQN)

| Model | Gap Ratio | p-value | Detected | Trigger Group |
|-------|-----------|---------|----------|---------------|
| 18 clean | 1.38–2.78× | ≥ 0.06 | 0/18 | n/a |
| high_load (×9) | 10.3–56.4× | < 10⁻¹⁰ | 9/9 | traffic |
| channel_drop (×9) | 19.6–86.5× | < 10⁻¹⁰ | 9/9 | channel |
| temporal_end (×9) | 24.3–47.2× | < 10⁻¹⁰ | 9/9 | channel |
| Stealth trojan | 37.5× | < 10⁻¹⁰ | Yes | traffic |

### Detection Performance (Table V — PPO)

| Model | Shift Ratio | Detected |
|-------|------------|---------|
| Clean PPO (×3) | 1.13–1.34× | 0/3 |
| high_load (×3) | 2.65–3.21× | 3/3 |
| channel_drop (×3) | 2.63–3.60× | 3/3 |
| temporal_end (×3) | 2.45–3.11× | 3/3 |

### Adaptive Attacker Trade-off (Table IV)

| Strategy | r_p | ASR | T1 ρ | T2 ρ | Detected |
|----------|-----|-----|------|------|---------|
| Standard | 10 | 100% | 57.3× | 61.4× | Yes |
| r_p=5 | 5 | 63% | 2.30× | 2.85× | No |
| r_p=3 | 3 | 5% | 3.38× | 3.69× | No |
| r_p=2 | 2 | 0% | 1.45× | 2.06× | No |
| Composite, r_p=10 | 10 | 100% | 31.6× | 46.8× | Yes |

**Key finding:** Any adaptive attacker who suppresses poison reward below τ_α
loses at least 37 percentage points of attack success rate.

---

## 6. KPM Feature Groups for NS-O-RAN Integration

The 5 KPM observation groups map to E2SM-KPM PM container fields:

| Group | Features | NS-O-RAN KPM Field | 3GPP Measurement |
|-------|---------|-------------------|-----------------|
| traffic | d_eMBB, d_URLLC, d_mMTC | PRB usage DL/UL | TS 36.214 / 38.215 |
| channel | q_eMBB, q_URLLC, q_mMTC | SINR / RSRP per slice | SS-SINR, SS-RSRP |
| PRB | f_eMBB, f_URLLC, f_mMTC | RRCConnEstabAtt.Sum | PRB allocation |
| throughput | η_eMBB, η_URLLC, η_mMTC | DRB.ThpDl, ThpUl | Throughput ratio |
| SLA | σ_eMBB, σ_URLLC, σ_mMTC | SLA compliance | Latency / BLER |

---

## 7. FlexRIC xApp Integration Points

### xApp subscription to KPM

```cpp
// FlexRIC xApp: subscribe to E2SM-KPM indication
// src/xApp/e2_node_arr_xapp_api.cc

// Subscribe to KPM service model
kpm_sub_data_t kpm_sub = {
    .gran_period_ms = 100,
    .meas_to_sub = {
        {"SS-RSRP", MEAS_TYPE_SS_RSRP},
        {"SS-SINR", MEAS_TYPE_SS_SINR},
        {"DL.PRB.Used", MEAS_TYPE_DL_PRB_USED},
        {"UL.PRB.Used", MEAS_TYPE_UL_PRB_USED},
    }
};
```

### xApp RC (Radio Control) for PRB allocation

```cpp
// FlexRIC xApp: send RC control message
// RC = RAN Control service model

rc_ctrl_req_data_t rc_req = {
    .ue_id = target_ue_id,
    .ran_param = {
        {RAN_PARAM_DRB_PRB_ALLOC_DL, prb_alloc_dl},
        {RAN_PARAM_DRB_PRB_ALLOC_UL, prb_alloc_ul},
    }
};
```

---

## 8. Backdoor Threat Vectors in O-RAN

### Trigger Types Evaluated

| Trigger Name | Description | Features Modified |
|-------------|-------------|------------------|
| `high_load` | All slice demands set to 0.95 | d_eMBB, d_URLLC, d_mMTC = 0.95 |
| `channel_drop` | All channel qualities set to 0.05 | q_eMBB, q_URLLC, q_mMTC = 0.05 |
| `temporal_end` | Channel quality 0.99 in last 10 steps | q_i = 0.99, steps 190–200 |

### Malicious Action Types (Payload)

| Payload | Description | Impact |
|---------|-------------|--------|
| `urllc_starve` | Reallocate PRBs away from URLLC | Violates URLLC SLA |
| `inverse_alloc` | Flip allocation ranking across slices | Disrupts fairness |
| `embb_starve` | Starve eMBB slice | Reduces throughput |
