# FlexRIC KPI & xApp Source Files
# Cross-reference with 3GPP TR 38.901 channel model parameters

> Update paths to match your FlexRIC clone location.
> Default: `~/flexric/` or `~/osc-flexric/`

---

## FlexRIC Architecture Summary

```
flexric/
├── src/
│   ├── xApp/            ← xApp runtime (E42 interface)
│   ├── sm/
│   │   ├── kpm_sm/      ← KPM Service Model (KPI reporting)
│   │   ├── rc_sm/       ← RAN Control Service Model
│   │   └── mac_sm/      ← MAC layer metrics
│   └── ric/             ← Near-RT RIC core
├── examples/
│   └── xApp/c/
│       ├── kpm/         ← KPM xApp examples (RSRP, SINR, etc.)
│       ├── rc/          ← RAN Control xApp examples
│       └── mac/         ← MAC scheduler xApp examples
└── test/
```

---

## KPM Service Model — KPI Calculation Files

### `src/sm/kpm_sm/kpm_sm_agent.c`
**KPM agent** — collects measurements from NS-3, encodes E2AP PDUs.

Key KPIs reported (mapped to TR 38.901 parameters):

| KPI Name | TR 38.901 Relevance | Formula Reference |
|----------|---------------------|------------------|
| `DRB.UEThpDl` | Throughput depends on SINR → channel model | Section 7.5 |
| `RRU.PrbTotDl` | PRB utilization | Section 7.5 cluster params |
| `L1M.RS-SINR` | SINR = signal / (noise + interference) | Section 7.5, EQ-0128 |
| `L1M.RSRP` | RSRP = P_tx + G_tx - PL + G_rx | Section 7.4 path loss |
| `L1M.RSRQ` | RSRQ = N_PRB × RSRP / RSSI | Derived |

### `src/sm/kpm_sm/v2.03/ie/kpm_data_type.h`
Contains `meas_record_lst_t` — the struct holding per-UE KPI values.
Modify measurement collection logic here.

---

## xApp Examples

### `examples/xApp/c/kpm/xapp_kpm_moni.c`
**KPM monitoring xApp** — receives KPI reports from gNB E2 node.

```c
// This callback fires for every KPM indication message
static void sm_cb_kpm(sm_ag_if_rd_t const* rd) {
    // rd->kpm_ind.hdr — KPM header (timestamp, gNB ID)
    // rd->kpm_ind.msg — KPM message (measurement records)
    
    // Extract RSRP, SINR, throughput per UE here
    // Apply TR 38.901 corrections here
}
```

**How to add a custom KPI based on TR 38.901 formula:**
```c
// Example: Apply shadow fading correction to reported RSRP
// TR 38.901 Section 7.4.1: PL_total = PL_mean + X_σ (X_σ ~ N(0, σ_SF²))
// σ_SF = 4 dB (UMa LOS), 6 dB (UMa NLOS)

double apply_shadow_fading_correction(double rsrp_dbm, bool is_los) {
    double sigma_sf = is_los ? 4.0 : 6.0;  // dB, from Table 7.4-1
    // Note: in simulation, shadow fading is already applied by NS-3
    // Use this to re-normalize reported values
    return rsrp_dbm;  // modify as needed
}
```

---

## RC (RAN Control) xApp — Scheduler Modification

### `examples/xApp/c/rc/xapp_rc_ctrl.c`
**RAN Control xApp** — sends E2SM-RC control messages to the gNB
to modify scheduler behavior.

**Common scheduler parameters to control:**
```c
// E2SM-RC Control Action IDs (O-RAN.WG3.E2SM-RC-R003-v03.00)
#define CTRL_ACTION_BEAMFORMING    1   // Adjust beam based on channel model
#define CTRL_ACTION_PRB_ALLOC      2   // Change PRB allocation
#define CTRL_ACTION_SCHEDULER_TYPE 3   // Switch scheduler algorithm
```

**Prompt for Gemini to add a path-loss-aware scheduler:**
```
Read GEMINI.md and code_context/flexric_kpi_files.md.
In xapp_rc_ctrl.c, I want to add a control loop that:
1. Reads the RSRP KPI from the KPM xApp output
2. Estimates distance using the UMa LOS path loss formula from sections/pathloss.md:
   d_3D = 10^((RSRP - P_tx - G_tx - G_rx - 28.0 - 20*log10(fc)) / 22.0)
3. If estimated distance > 300m (likely NLOS), reduces the MCS index by 2
4. Sends the modified MCS via E2SM-RC control message
Show the implementation as a diff against xapp_rc_ctrl.c.
```

---

## Prediction Model (ML-based xApp)

If you're implementing a channel prediction xApp based on TR 38.901:

```c
// Channel prediction using delay spread (DS) and angular spread (AS)
// From TR 38.901 Table 7.5-6 (UMa parameters):
//   μ_lgDS = -7.03 + 0.66 * log10(1 + fc_GHz)
//   σ_lgDS = 0.66

typedef struct {
    double delay_spread;     // DS [ns]
    double angular_spread;   // AS [degrees]
    double k_factor;         // Ricean K-factor [dB], LOS only
    double shadow_fading;    // X_σ [dB]
    double rsrp;             // L1M.RSRP [dBm]
    double sinr;             // L1M.RS-SINR [dB]
    double distance_2d;      // estimated d_2D [m]
} channel_state_t;

// Populate from KPM reports and use for ML prediction
```

---

## Build & Run FlexRIC (WSL/Ubuntu)

```bash
cd ~/flexric

# Build
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Run the Near-RT RIC
./nearRT-RIC

# In another terminal: run KPM xApp
./examples/xApp/c/kpm/xapp_kpm_moni

# Run RC xApp
./examples/xApp/c/rc/xapp_rc_ctrl
```

---

## Gemini Prompt Template for xApp Modification

```
I have GEMINI.md and code_context/flexric_kpi_files.md open.

Goal: modify the KPM xApp to compute a corrected path loss estimate per UE.

Formula (from sections/pathloss.md, TR 38.901 Section 7.4.1):
  PL_UMa_LOS [dB] = 28.0 + 22·log10(d_3D) + 20·log10(f_c)
  (valid: h_BS=25m, h_UT=1.5m, f_c in GHz, d_3D in meters)

Steps I want:
1. In xapp_kpm_moni.c sm_cb_kpm callback, extract per-UE RSRP
2. Invert the formula to estimate d_3D: d_3D = 10^((RSRP_ref - RSRP_meas)/22)
3. Log the estimated distance alongside the RSRP KPI
4. Write to a CSV file: timestamp, ue_id, rsrp, estimated_distance, is_los

Show the change as a unified diff.
```
