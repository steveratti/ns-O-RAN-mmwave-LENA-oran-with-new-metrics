# ns-O-RAN FlexRIC — Custom KPI Code Generation Prompt

> **How to use:** Open this file in VS Code with the ns-O-RAN FlexRIC project.
> Paste this entire file content into Gemini Code Assistant chat, or use `@workspace`
> so Gemini can see this file alongside your repo. Follow the steps at the bottom.

---

## Project Context

| Item | Detail |
|------|--------|
| Repo | https://github.com/Orange-OpenSource/ns-O-RAN-flexric |
| Framework | ns-3 + FlexRIC (O-RAN near-RT RIC) |
| E2 Service Model | E2SM-KPM v2.03 |
| Language | C++ (ns-3 side), C (FlexRIC side), Python (xApp side) |
| Goal | Collect RAN KPIs per UE and write them to CSV for research |
| Sampling interval | 100 ms per UE |
| Output format | CSV file, one row per UE per sample |

---

## Traffic Classes (Benign Only)

| Label string | Description |
|---|---|
| `web_browsing` | TCP web traffic |
| `voip` | UDP VoIP (SIPp) |
| `iot` | MQTT IoT messages |
| `youtube` | YouTube video streaming (MPV) |

---

## KPI Tables — All KPIs to Implement

### PHY Layer

| ID | Variable | Direction | C Type | Range | Description |
|----|----------|-----------|--------|-------|-------------|
| P01 | `cqi` | DL | `uint8_t` | 0–15 | Channel Quality Indicator |
| P02 | `dl_mcs` | DL | `uint8_t` | 0–28 | DL Modulation and Coding Scheme |
| P03 | `ul_mcs` | UL | `uint8_t` | 0–28 | UL Modulation and Coding Scheme |
| P04 | `pusch_sinr` | UL | `float` | 0–120 | PUSCH Signal-to-Interference-plus-Noise Ratio (dB) |
| P05 | `pucch_sinr` | UL | `float` | 0–120 | PUCCH Signal-to-Interference-plus-Noise Ratio (dB) |
| P06 | `pusch_rssi` | UL | `float` | -120–0 | PUSCH Received Signal Strength Indicator (dBm) |
| P07 | `pucch_rssi` | UL | `float` | -120–0 | PUCCH Received Signal Strength Indicator (dBm) |
| P08 | `pucch_samples` | DL/UL | `uint32_t` | 0+ | Number of PUCCH samples |
| P09 | `pucch_ni` | UL | `uint8_t` | 0–4 | Numerology Indicator (subcarrier spacing config) |
| P10 | `pusch_tpc` | UL | `int8_t` | -1,0,1,3 | Transmit Power Control command PUSCH (dB) |
| P11 | `pucch_tpc` | DL | `int8_t` | -1,0,1,3 | Transmit Power Control command PUCCH (dB) |
| P12 | `ri` | DL | `uint8_t` | 1–4 | Rank Indicator (spatial streams) |
| P13 | `pmi` | DL | `uint8_t` | 0–15 | Precoding Matrix Indicator |
| P14 | `prb_usage_dl` | DL | `float` | 0–100 | DL Physical Resource Block usage (%) |
| P15 | `prb_usage_ul` | UL | `float` | 0–100 | UL Physical Resource Block usage (%) |
| P16 | `dl_bler` | DL | `float` | 0.0–1.0 | DL Block Error Rate |
| P17 | `ul_bler` | UL | `float` | 0.0–1.0 | UL Block Error Rate |

### MAC Layer

| ID | Variable | Direction | C Type | Range | Description |
|----|----------|-----------|--------|-------|-------------|
| M01 | `dl_brate` | DL | `uint64_t` | 0+ | DL Bitrate (bits/s) |
| M02 | `ul_brate` | UL | `uint64_t` | 0+ | UL Bitrate (bits/s) |
| M03 | `dl_pkts_ok` | DL | `uint32_t` | 0+ | DL packets successfully delivered |
| M04 | `ul_pkts_ok` | UL | `uint32_t` | 0+ | UL packets successfully received |
| M05 | `dl_pkts_nok` | DL | `uint32_t` | 0+ | DL packets dropped |
| M06 | `ul_pkts_nok` | UL | `uint32_t` | 0+ | UL packets dropped |
| M07 | `bsr` | UL | `uint8_t` | 0–31 | Buffer Status Report index |
| M08 | `dl_buffer` | DL | `uint32_t` | 0+ | DL buffer occupancy (bytes) |
| M09 | `phr` | UL | `int8_t` | -23–40 | Power Headroom Report (dB) |
| M10 | `nof_tti` | — | `uint32_t` | 0+ | Number of Transmission Time Intervals |
| M11 | `cqi_offset` | DL | `int8_t` | variable | CQI offset |
| M12 | `snr_offset` | UL | `int8_t` | variable | SNR offset |
| M13 | `harq_ack` | DL/UL | `uint32_t` | 0+ | HARQ ACK count |
| M14 | `harq_nack` | DL/UL | `uint32_t` | 0+ | HARQ NACK count |
| M15 | `retx_rate` | DL/UL | `float` | 0.0–1.0 | Retransmission rate |

### RLC / PDCP Layer

| ID | Variable | Direction | C Type | Range | Description |
|----|----------|-----------|--------|-------|-------------|
| R01 | `dl_pdu_bytes` | DL | `uint64_t` | 0+ | DL bytes at RLC layer |
| R02 | `ul_pdu_bytes` | UL | `uint64_t` | 0+ | UL bytes at RLC layer |
| R03 | `dl_delay_ms` | DL | `float` | 0+ | DL average packet delay (ms) |
| R04 | `ul_delay_ms` | UL | `float` | 0+ | UL average packet delay (ms) |
| R05 | `rlc_dl_drop` | DL | `float` | 0.0–1.0 | RLC DL drop rate |
| R06 | `rlc_ul_drop` | UL | `float` | 0.0–1.0 | RLC UL drop rate |

### Cell / UE Level (Extrinsic)

| ID | Variable | C Type | Description |
|----|----------|--------|-------------|
| E01 | `rnti` | `uint16_t` | Temporary UE radio identifier |
| E02 | `n_ues` | `uint8_t` | Number of UEs connected to BS |
| E03 | `timestamp_us` | `uint64_t` | Sample timestamp (microseconds) |
| E04 | `cell_dl_tput` | `uint64_t` | Aggregate cell DL throughput (bits/s) |
| E05 | `cell_ul_tput` | `uint64_t` | Aggregate cell UL throughput (bits/s) |
| E06 | `ho_count` | `uint32_t` | Handover count since last report |

---

## CSV Output Schema (Column Order)

The output CSV file must have columns in exactly this order:

```
timestamp_us, rnti, n_ues,
cqi, dl_mcs, ul_mcs, pusch_sinr, pucch_sinr, pusch_rssi, pucch_rssi,
pucch_samples, pucch_ni, pusch_tpc, pucch_tpc, ri, pmi,
prb_usage_dl, prb_usage_ul, dl_bler, ul_bler,
dl_brate, ul_brate,
dl_pkts_ok, ul_pkts_ok, dl_pkts_nok, ul_pkts_nok,
bsr, dl_buffer, phr, nof_tti, cqi_offset, snr_offset,
harq_ack, harq_nack, retx_rate,
dl_pdu_bytes, ul_pdu_bytes, dl_delay_ms, ul_delay_ms, rlc_dl_drop, rlc_ul_drop,
cell_dl_tput, cell_ul_tput, ho_count,
label
```

The `label` column contains the traffic class string passed at runtime
(e.g., `web_browsing`, `voip`, `iot`, `youtube`).

---

## Code Generation Instructions

### STEP 1 — FlexRIC: Add KPI definitions

**Ask Gemini:**
> "In `flexric/src/sm/kpm_sm/kpm_sm_v02.03/`, add measurement type entries
> for all variables listed in the KPI tables above. Follow the existing pattern
> used for `DRB.UEThpDl` and `DRB.UEThpUl` in:
> - `kpm_act_def_format_1.h`
> - `kpm_ind_msg_format_1.h`
> - `enc/kpm_enc_ind_msg_frm_1.c`
> - `dec/kpm_dec_ind_msg_frm_1.c`
> Add a new `MeasurementTypeName` enum entry and `MeasurementRecord` field for
> each KPI. Do not change existing entries."

---

### STEP 2 — ns-3: Collect measurements from the stack

**Ask Gemini:**
> "In `contrib/ns-O-RAN/model/oran-reporter.cc`, implement a function
> `OranReporter::CollectKpis(uint16_t rnti)` that reads and returns a struct
> containing all the KPI variables listed above. Read PHY metrics from
> `LteEnbPhy` (or `NrGnbPhy`), MAC metrics from `LteEnbMac` (or `NrGnbMac`),
> RLC metrics from `LteRlc`. Schedule this function every 100ms using
> `Simulator::Schedule`. Return values must be real simulation measurements,
> not placeholders."

---

### STEP 3 — FlexRIC: Encode KPIs into E2AP message

**Ask Gemini:**
> "In `flexric/src/sm/kpm_sm/kpm_sm_v02.03/enc/kpm_enc_ind_msg_frm_1.c`,
> add encoding for each new KPI variable. For each field, pack the value
> into the `MeasurementRecord` ASN.1 structure. Follow the same encoding
> pattern as the existing `DRB.UEThpDl` field. Ensure float values are
> encoded as INTEGER with a scale factor of 100 (multiply by 100, encode
> as int, divide by 100 on decode)."

---

### STEP 4 — xApp: Decode and write to CSV (Python)

**Ask Gemini:**
> "Write a Python xApp for FlexRIC that:
> 1. Imports the FlexRIC Python bindings (`import xapp_sdk`).
> 2. Subscribes to KPM REPORT service for all KPIs listed above with a
>    100ms reporting period.
> 3. In the indication callback, decodes every field from the KPM
>    indication message.
> 4. Appends one row per UE per sample to a CSV file named
>    `ran_kpi_dataset.csv` with the column order defined in the
>    CSV Output Schema section above.
> 5. Accepts a command-line argument `--label` to set the traffic class
>    label string for the current run (e.g., `--label voip`).
> 6. Opens the CSV in append mode so multiple runs accumulate in one file.
> 7. Gracefully handles missing or zero fields without crashing."

---

### STEP 5 — ns-3 scenario: Benign traffic only

**Ask Gemini:**
> "Write an ns-3 simulation scenario file `scratch/ns3-kpi-collection.cc` that:
> 1. Creates 1 eNB / gNB and 4 UEs using LteHelper or NrHelper.
> 2. Attaches all UEs to the base station.
> 3. Uses the OranReporter from Step 2 to collect KPIs every 100ms.
> 4. Runs benign UDP OnOffApplication traffic on all 4 UEs with parameters
>    suitable for web browsing, VoIP, IoT, and video streaming respectively.
> 5. Runs for 60 seconds of simulation time.
> 6. Connects to the FlexRIC near-RT RIC using the E2 interface."

---

## Implementation Rules (Tell Gemini to follow these)

1. **No mock data** — all KPI values must come from real ns-3 measurements.
2. **Per-UE granularity** — report each KPI per RNTI, not aggregated.
3. **100ms sampling** — schedule collection every 100ms.
4. **ns-3 version** — use ns-3.36+ compatible APIs.
5. **FlexRIC version** — target E2SM-KPM v2.03.
6. **Thread safety** — all ns-3 reads inside `Simulator::Schedule`.
7. **Existing patterns** — follow `DRB.UEThpDl` pattern for all new KPIs.
8. **CSV append mode** — xApp opens CSV in append mode so multiple runs
   accumulate in one file.
9. **No attack traffic** — this scenario covers benign traffic only.
   Attack traffic is handled separately in an external environment.

---

## Validation Checklist (Run After Code Generation)

- [ ] `cmake --build build/` completes with no errors after adding KPI definitions
- [ ] ns-3 simulation starts and OranReporter prints non-zero KPI values to stdout
- [ ] xApp receives KPM indication messages and prints decoded fields
- [ ] `ran_kpi_dataset.csv` is created with all 44 columns
- [ ] CQI column values are in 0–15 range
- [ ] MCS column values are in 0–28 range
- [ ] SINR column values are positive (dB scale)
- [ ] Rows are labeled correctly with the `--label` argument value
- [ ] File size grows every 100ms during simulation

---

## Suggested Gemini Chat Sequence

```
Step 1:  "Implement Step 1 from this file — add all KPI definitions to FlexRIC E2SM-KPM."
Step 2:  "Implement Step 2 — add CollectKpis() to the ns-3 OranReporter."
Step 3:  "Implement Step 3 — encode the new KPIs into the E2AP indication message."
Step 4:  "Implement Step 4 — write the Python xApp that decodes and saves to CSV."
Step 5:  "Implement Step 5 — create the ns-3 benign traffic scenario."
Final:   "Now review all 5 steps together and fix any integration issues between them."
```
