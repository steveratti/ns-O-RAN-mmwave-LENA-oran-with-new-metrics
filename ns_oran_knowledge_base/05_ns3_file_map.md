# NS-3 / NS-O-RAN / FlexRIC Source File Map
## Propagation, Channel Models, and O-RAN Integration Points

This file maps the 3GPP models in the knowledge base to the actual source files
you need to modify in your NS-3 / NS-O-RAN / FlexRIC installation.

---

## 1. NS-3 Core Propagation Models

### Location: `src/propagation/model/`

| File | Class | 3GPP Model | Knowledge Base Ref |
|------|-------|-----------|-------------------|
| `three-gpp-propagation-loss-model.h` | `ThreeGppPropagationLossModel` | Base class | TR 38.901 §7.4 |
| `three-gpp-propagation-loss-model.cc` | All subclasses | UMa, UMi, InH, RMa | TR 38.901 Table 7.4.1-1 |
| `propagation-loss-model.h` | `PropagationLossModel` | Base interface | — |
| `propagation-loss-model.cc` | All NS-3 models | Free space, Friis, etc. | — |

#### Key Classes in `three-gpp-propagation-loss-model.cc`:

```
ThreeGppPropagationLossModel     - abstract base, shadow fading
ThreeGppRmaPropagationLossModel  - Rural Macro (RMa)
ThreeGppUmaPropagationLossModel  - Urban Macro (UMa)
ThreeGppUmiStreetCanyonPropagationLossModel  - UMi Street Canyon
ThreeGppIndoorOfficePropagationLossModel     - Indoor Hotspot
```

#### Key Methods to Modify:

```cpp
// Path loss calculation (returns path loss in dB)
virtual double DoCalcRxPower(double txPowerDbm,
                              Ptr<MobilityModel> a,
                              Ptr<MobilityModel> b) const override;

// Condition generation (LOS/NLOS/O2I)
Ptr<ChannelCondition> GetChannelCondition(Ptr<const MobilityModel> a,
                                           Ptr<const MobilityModel> b);

// LOS probability
double GetLosProb(double distance2D, double hUt) const;
```

---

## 2. NS-3 Channel Condition Model

### Location: `src/propagation/model/`

| File | Class | Purpose |
|------|-------|---------|
| `channel-condition-model.h/.cc` | `ThreeGppChannelConditionModel` | LOS/NLOS probability |
| `channel-condition-model.h/.cc` | `ThreeGppRmaChannelConditionModel` | RMa LOS/NLOS |
| `channel-condition-model.h/.cc` | `ThreeGppUmaChannelConditionModel` | UMa LOS/NLOS |
| `channel-condition-model.h/.cc` | `ThreeGppUmiStreetCanyonChannelConditionModel` | UMi LOS/NLOS |
| `channel-condition-model.h/.cc` | `ThreeGppIndoorMixedOfficeChannelConditionModel` | InH-Mixed LOS/NLOS |
| `channel-condition-model.h/.cc` | `ThreeGppIndoorOpenOfficeChannelConditionModel` | InH-Open LOS/NLOS |

#### Key Method:

```cpp
// Returns LOS probability for given distance and UT height
double ComputeP(double distance2D) const override;
```

---

## 3. NS-3 3GPP Channel Model (Fast Fading)

### Location: `src/spectrum/model/`

| File | Class | Purpose | Knowledge Base Ref |
|------|-------|---------|-------------------|
| `three-gpp-channel-model.h/.cc` | `ThreeGppChannelModel` | GBSM channel matrix | TR 38.901 §7.5 |
| `three-gpp-spectrum-propagation-loss-model.h/.cc` | `ThreeGppSpectrumPropagationLossModel` | Applies fading to spectrum signal | — |

#### Key Attributes:

```cpp
// Set via SetAttribute()
"Scenario"         // "UMa", "UMi-StreetCanyon", "InH-OfficeMixed", "RMa"
"Frequency"        // Center frequency in Hz
"UpdatePeriod"     // Channel update interval (Time)
"XprnEnabled"      // Enable cross-polarization
"ClusterNumberEnabled" // Random cluster count
"Blockage"         // Enable blockage model
"PortraitMode"     // UE orientation
```

---

## 4. NS-3 NR Module (5G New Radio)

### Location: `src/nr/model/` (or `contrib/nr/`)

| File | Class | Purpose |
|------|-------|---------|
| `nr-ue-phy.h/.cc` | `NrUePhy` | UE physical layer, RSRP/SINR measurement |
| `nr-gnb-phy.h/.cc` | `NrGnbPhy` | gNB physical layer, UL measurement |
| `nr-spectrum-phy.h/.cc` | `NrSpectrumPhy` | Spectrum sensing and transmission |
| `nr-ue-mac.h/.cc` | `NrUeMac` | MAC-layer PRB allocation |
| `nr-gnb-mac.h/.cc` | `NrGnbMac` | Scheduler interface |

#### SS-RSRP measurement location:

```cpp
// nr-ue-phy.cc
// Look for: ReportRsrpSinr(), GenerateSsb(), ComputeSinr()
double NrUePhy::ComputeSsRsrp(const Ptr<SpectrumValue>& sinr) { ... }
```

---

## 5. NS-O-RAN Integration

### Location: `contrib/ns-o-ran/` or `contrib/oran/`

| File | Class | Purpose | E2 SM |
|------|-------|---------|-------|
| `model/oran-e2-node.h/.cc` | `OranE2Node` | E2 node (eNB/gNB) | All |
| `model/oran-reporter.h/.cc` | `OranReporter` | Base measurement reporter | KPM |
| `model/oran-report-lte-ue-rsrp.h/.cc` | `OranReportLteUeRsrp` | LTE RSRP reporting | KPM |
| `model/oran-cmm.h/.cc` | `OranCmm` | Conflict Mitigation Module | RC |
| `model/oran-lm.h/.cc` | `OranLm` | Logic Module (xApp proxy) | RC |
| `model/oran-near-rt-ric.h/.cc` | `OranNearRtRic` | Near-RT RIC implementation | All |
| `model/oran-data-repository.h/.cc` | `OranDataRepository` | Measurement storage | — |

#### Adding a new measurement reporter:

```cpp
// Inherit from OranReporter
class OranReportNrUeSsRsrp : public OranReporter {
public:
    static TypeId GetTypeId();
    virtual ~OranReportNrUeSsRsrp();
    Ptr<OranReport> GenerateReport() override;
private:
    double m_ssRsrpDb;    // SS-RSRP in dBm
    double m_ssSinrDb;    // SS-SINR in dB
};
```

---

## 6. FlexRIC Integration

### Location: `contrib/flexric/` or standalone FlexRIC repository

| File | Purpose | Knowledge Base Ref |
|------|---------|-------------------|
| `src/ric/near_rt_ric.c` | Near-RT RIC core | — |
| `src/sm/kpm_sm/` | KPM service model | TS 38.215 measurements |
| `src/sm/rc_sm/` | RC service model | PRB control |
| `src/xApp/e2_node_arr_xapp_api.h/.c` | xApp subscription API | GradFA paper |
| `src/xApp/kpm_reader_agent.c` | KPM indication reader | — |
| `examples/xApp_kpm_moni.c` | Example monitoring xApp | — |
| `examples/xApp_rc_ctrl.c` | Example control xApp | — |

#### FlexRIC KPM Measurement Types:

```c
// From src/sm/kpm_sm/kpm_data_ie/kpm_ies.h
typedef enum {
    KPM_MEAS_TYPE_SS_RSRP      = 0,
    KPM_MEAS_TYPE_SS_RSRQ      = 1,
    KPM_MEAS_TYPE_SS_SINR      = 2,
    KPM_MEAS_TYPE_DL_PRB_USED  = 3,
    KPM_MEAS_TYPE_UL_PRB_USED  = 4,
    KPM_MEAS_TYPE_DL_THROUGHPUT = 5,
    // ...
} kpm_meas_type_e;
```

---

## 7. Build System Paths

### NS-3 build (Waf/CMake):

```bash
# Configure with NR and O-RAN modules
./ns3 configure --enable-examples --enable-tests \
    --contrib=nr,oran,flexric

# Build
./ns3 build

# Run specific example
./ns3 run "scratch/my-propagation-test"
```

### FlexRIC standalone build:

```bash
cd contrib/flexric
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

---

## 8. Typical Modification Workflow

### Step 1: Modify path loss formula

```
File: src/propagation/model/three-gpp-propagation-loss-model.cc
Method: ThreeGppUmaPropagationLossModel::GetLossLos()
         ThreeGppUmaPropagationLossModel::GetLossNlos()

Reference: knowledge-base/01_channel_models_38901.md §3.2
```

### Step 2: Update LOS probability

```
File: src/propagation/model/channel-condition-model.cc
Method: ThreeGppUmaChannelConditionModel::ComputeP()

Reference: knowledge-base/01_channel_models_38901.md §4.3
```

### Step 3: Add measurement reporter

```
File: contrib/ns-o-ran/model/oran-report-nr-ue-ss-rsrp.{h,cc}  (new file)
Base: OranReporter

Reference: knowledge-base/03_nr_measurements_38215.md §2.1
```

### Step 4: Update FlexRIC KPM schema

```
File: contrib/flexric/src/sm/kpm_sm/kpm_data_ie/kpm_ies.h
Add: New measurement type enum value

Reference: knowledge-base/03_nr_measurements_38215.md §5
```

### Step 5: Implement xApp DRL observation space

```
File: contrib/flexric/examples/xApp_slicing_drl.c  (new or modified)
State: 15-dim vector per ColO-RAN paper (GradFA §II.A)

Reference: knowledge-base/04_gradfa_oran_xapp.md §1
```

---

## 9. Grep Commands for Finding Relevant Code

```bash
# Find path loss calculation
grep -r "GetLossLos\|GetLossNlos\|DoCalcRxPower" src/propagation/ --include="*.cc"

# Find RSRP measurement
grep -r "rsrp\|RSRP\|GetRsrp" src/lte/ src/nr/ --include="*.cc" -l

# Find channel condition (LOS probability)
grep -r "ComputeP\|LosProb\|GetLos" src/propagation/ --include="*.cc"

# Find KPM reporter
grep -r "OranReport\|GenerateReport" contrib/ns-o-ran/ --include="*.cc" -l

# Find FlexRIC KPM measurement
grep -r "kpm_meas_type\|KPM_MEAS" contrib/flexric/src/ --include="*.h"

# Find xApp subscription
grep -r "e2_node_arr_xapp\|kpm_sub" contrib/flexric/ --include="*.c" -l
```
