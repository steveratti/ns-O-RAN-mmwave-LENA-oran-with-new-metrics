# O-RAN / srsRAN + FlexRIC: Main Reference Document

> **Purpose:** Self-contained reference for Gemini Code Assist in VS Code.  
> Contains: paper context, all existing KPIs from both papers, FlexRIC raw fields, coverage map, Gemini prompt, and standards.  
> **New KPI calculations are in the companion file:** `ORAN_FlexRIC_New_KPIs.md`

---

## PART 1 — PAPER CONTEXT

### 1.1 Research Papers Covered

#### Paper A — IEEE ICC 2023
**Title:** Machine Learning-based Early Attack Detection Using Open RAN Intelligent Controller  
**Authors:** Bruno Missi Xavier, Merim Dzaferagic, Diarmuid Collins, Giovanni Comarela, Magnos Martinello, Marco Ruffini  
**Affiliation:** Federal University of Espírito Santo (Brazil) + Trinity College Dublin (Ireland)  
**DOI:** 10.1109/ICC45041.2023.10279349  
**Conference:** IEEE International Conference on Communications, ICC 2023  

#### Paper B — Dataset Paper
**Title:** Securing Mobile Networks: An Open RAN Performance Measurement Dataset with User Mobility Patterns under Security Threats  
**Authors:** Bruno Missi Xavier, Merim Dzaferagic, Magnos Martinello, Marco Ruffini  
**Preprint:** SSRN 4829508  
**Dataset DOI:** Mendeley Data 10.17632/t2rzh9y4mp.1  
**Date:** April 2024  

---

### 1.2 What the Papers Do

Both papers address **early DDoS/DoS attack detection in Open RAN networks** using Machine Learning:

- Instead of inspecting packet headers at the core network (traditional DPI), detect attacks **at the RAN edge** — at the Distributed Unit (DU) level.
- Attacks create **anomalies in PHY and MAC layer measurements** visible to the base station before malicious traffic reaches the core.
- The framework: **srsRAN** (open-source 4G/5G software-defined base station) + **near-RT RIC** that collects KPIs and runs ML classifiers as xApps.
- Best result: **95% accuracy, 0.96 F1-Score** for benign vs. attack classification within **1-second latency** constraint.

**Testbed hardware:**
- 5× Ettus Research USRP X310 (1 Base Station, 4 User Equipment)
- Dell PowerEdge R440 servers with Virtual Machines
- OpenIreland testbed, CONNECT Centre, Trinity College Dublin

---

### 1.3 Traffic Classes

| Category | Traffic Type | Generator Tool | Protocol |
|----------|-------------|---------------|----------|
| Benign | Web Browsing | Browser automation (top websites) | TCP |
| Benign | VoIP | SIPp | UDP, 20–170 kbps |
| Benign | IoT | Mosquitto MQTT | MQTT (light + temperature) |
| Benign | YouTube Video Stream | MPV player (top 30 videos) | TCP/DASH |
| Attack | DDoS Ripper | PyPI ddos-ripper | TCP flood (trash headers) |
| Attack | DoS Hulk | PyPI hulk | TCP SYN + HTTP GET flood |
| Attack | PortScan | Custom script | TCP/UDP scan of FTP, SSH |
| Attack | Slowloris | PySlowloris | HTTP keep-alive flood |

---

### 1.4 Mobility Patterns (Paper B)

| Pattern | Speed | Description |
|---------|-------|-------------|
| Static | 0 km/h | UE not moving |
| Pedestrian | ~5 km/h | Walking |
| Car | ~50 km/h | Urban driving |
| Bus | ~30 km/h | Urban stops |
| Train | ~120 km/h | High-speed rail |

**Dataset size:** 3,175,140 samples × 27 features, 795 MB CSV  

**Samples per class (Paper B, Table 3):**

| Class | Static | Pedestrian | Car | Bus | Train | Total |
|-------|--------|-----------|-----|-----|-------|-------|
| Web Browsing | 23,580 | 64,344 | 90,304 | 42,043 | 17,869 | 238,140 |
| VoIP | 32,749 | 115,107 | 135,727 | 73,234 | 26,952 | 383,769 |
| IoT | 19,786 | 182,820 | 203,261 | 82,257 | 20,063 | 508,187 |
| YouTube | 32,815 | 36,330 | 130,203 | 44,235 | 23,318 | 319,119 |
| DDoS Ripper | 42,679 | 145,367 | 183,847 | 73,130 | 45,402 | 490,425 |
| DoS Hulk | 81,733 | 130,635 | 187,594 | 101,296 | 62,750 | 564,008 |
| PortScan | 48,939 | 133,116 | 182,215 | 69,023 | 27,858 | 461,151 |
| Slowloris | 17,749 | 70,157 | 81,972 | 34,837 | 5,626 | 210,341 |
| **Benign total** | 108,930 | 450,819 | 559,495 | 241,769 | 88,202 | **1,449,215** |
| **Attack total** | 191,100 | 479,275 | 635,628 | 278,286 | 141,636 | **1,725,925** |

---

### 1.5 ML Results (Paper A, Tables III & IV)

| Classifier | Accuracy | Fit Time (s) | Inference Time (ms) |
|-----------|----------|-------------|-------------------|
| **Random Forest** (100 trees, depth 15) | **0.95** | 0.783 | 2.86 |
| Decision Tree (depth 15) | 0.93 | 0.627 | **1.25** |
| k-Nearest Neighbors | 0.90 | 0.793 | 2.10 |
| AdaBoost | 0.87 | 19.615 | 3.05 |
| SVM (RBF) | 0.64 | 1,952.220 | 3.02 |
| MLP | 0.56 | 15.720 | 1.29 |

**Online classifier performance (Table IV — Random Forest deployed as xApp):**

| Traffic Class | Precision | Recall | F1-Score |
|--------------|-----------|--------|----------|
| Web Browsing | 0.93 | 0.96 | 0.94 |
| VoIP | 0.97 | 0.95 | 0.96 |
| DDoS Ripper | 0.94 | 0.87 | 0.90 |
| DoS Hulk | 0.87 | 0.95 | 0.91 |
| Slowloris | 0.97 | 0.95 | 0.96 |
| **Benign (binary)** | 0.94 | 0.96 | **0.95** |
| **Attack (binary)** | 0.98 | 0.96 | **0.97** |

**Control loop latency:**  
`Td = tn + 2δd + δi` must be **< 1000 ms** (near-RT RIC requirement)  
Paper's setup: `tn = 670 µs`, `δd = 45 µs` → `δi < ~239 ms` available for inference  
Random Forest inference: **2.86 ms** — 83× under budget  

---

### 1.6 System Architecture

```
┌─────────────────────────────────────────────────┐
│                  Non-RT RIC                      │
│   Dataset Collector  ←→  ML Model Training       │
│                    A1 Interface                  │
└─────────────────────────────────────────────────┘
                         │
┌─────────────────────────────────────────────────┐
│                 Near-RT RIC                      │
│   Feature Extractor → Online ML Classifier       │
│          Messaging Broker (ZMQ / FlexRIC)        │
│            E2 Interface    O2 Interface           │
└─────────────────────────────────────────────────┘
                         │
┌─────────────────────────────────────────────────┐
│              RAN + Core Network                  │
│   UE ─(air interface)─ BS (srsRAN on USRP X310) │
│                         │                        │
│                    Core Network                  │
└─────────────────────────────────────────────────┘
```

**FlexRIC** replaces the paper's custom ZMQ-based RIC with an **O-RAN Alliance compliant E2 interface**. It supports srsRAN natively (SRS-5g column = Y for E2SM-KPM and E2SM-RC in FlexRIC README).

---

## PART 2 — ALL EXISTING KPIs FROM THE PAPERS

### 2.1 Paper A KPIs — Used for ML Attack Detection (Table I)

| # | Layer | DL | UL | Feature | Description | Range |
|---|-------|----|----|---------|-------------|-------|
| 1 | PHY | ✓ | | `cqi` | Channel Quality Indicator | 0–15 |
| 2 | PHY | ✓ | ✓ | `mcs` | Modulation and Coding Scheme | 0–28 |
| 3 | PHY | | ✓ | `pusch_sinr` | PUSCH Signal-to-Interference-plus-Noise Ratio | 0–120 dB |
| 4 | PHY | | ✓ | `pucch_sinr` | PUCCH Signal-to-Interference-plus-Noise Ratio | 0–120 dB |
| 5 | MAC | ✓ | ✓ | `brate` | Bitrate (throughput) | bits/unit time |
| 6 | MAC | ✓ | ✓ | `pkt_ok` | Packets successfully delivered | count |
| 7 | MAC | ✓ | ✓ | `pkt_nok` | Packets dropped | count |

### 2.2 Full Dataset KPIs — Paper B (Table 2) — Complete Feature Set

| # | Layer | DL | UL | Feature | Description | Range |
|---|-------|----|----|---------|-------------|-------|
| 1 | PHY | ✓ | | `cqi` | Channel Quality Indicator | 0–15 |
| 2 | PHY | ✓ | ✓ | `mcs_dl` / `mcs_ul` | Modulation and Coding Scheme | 0–28 |
| 3 | PHY | | ✓ | `pusch_sinr` | PUSCH SINR | 0–120 dB |
| 4 | PHY | | ✓ | `pucch_sinr` | PUCCH SINR | 0–120 dB |
| 5 | PHY | | ✓ | `pusch_rssi` | PUSCH Received Signal Strength | 0 to −120 dBm |
| 6 | PHY | | ✓ | `pucch_rssi` | PUCCH Received Signal Strength | 0 to −120 dBm |
| 7 | PHY | ✓ | ✓ | `pucch_samples` | Number of PUCCH samples | count |
| 8 | PHY | | ✓ | `pucch_ni` | Numerology Indicator (PUCCH resource spacing) | integer |
| 9 | PHY | | ✓ | `pusch_tpc` | Transmit Power Control command — PUSCH | integer |
| 10 | PHY | ✓ | | `pucch_tpc` | Transmit Power Control command — PUCCH | integer |
| 11 | MAC | ✓ | ✓ | `brate_dl` / `brate_ul` | Bitrate (throughput) | bits/unit time |
| 12 | MAC | ✓ | ✓ | `pkt_ok_dl` / `pkt_ok_ul` | Packets successfully delivered | count |
| 13 | MAC | ✓ | ✓ | `pkt_nok_dl` / `pkt_nok_ul` | Packets dropped | count |
| 14 | MAC | | ✓ | `bsr` | Buffer Status Report index | 0–31 |
| 15 | MAC | ✓ | | `buffer` | Buffer size at BS (bytes) | bytes |
| 16 | MAC | ✓ | | `ri` | Rank Indicator (MIMO spatial streams) | integer |
| 17 | MAC | ✓ | | `pmi` | Precoding Matrix Indicator | integer |
| 18 | MAC | ✓ | | `cqi_offset` | CQI offset applied at BS | integer |
| 19 | MAC | | ✓ | `snr_offset` | SNR offset (dB) | dB |
| 20 | MAC | ✓ | ✓ | `phr` | Power Headroom Report | −23 to +40 dB |
| 21 | MAC | | | `nof_tti` | Number of consecutive Transmission Time Intervals | count |
| 22 | Extrinsic | | | `rnti` | Radio Network Temporary Identifier (per-UE) | hex |
| 23 | Extrinsic | | | `n_ues` | Number of UEs connected to BS at measurement time | count |
| 24 | Extrinsic | | | `user_id` | Pre-assigned per-UE experiment identifier | 1–4 |
| 25 | Extrinsic | | | `timestamp` | Time of sample (microseconds) | µs |
| 26 | Extrinsic | | | `mob_pattern` | Mobility pattern label | static/pedestrian/car/bus/train |
| 27 | Extrinsic | | | `label` | Traffic class label | see §1.3 |

---

## PART 3 — FLEXRIC SERVICE MODEL RAW FIELDS

### 3.1 MAC SM — `mac_ue_stats_impl_t` (`mac_data_ie.h`)

```c
typedef struct {
  /* Transport Block sizes */
  uint64_t dl_aggr_tbs;         // Aggregate DL Transport Block Size (bytes)
  uint64_t ul_aggr_tbs;         // Aggregate UL Transport Block Size (bytes)

  /* SDU application bytes */
  uint64_t dl_aggr_bytes_sdus;  // Aggregate DL SDU bytes transmitted
  uint64_t ul_aggr_bytes_sdus;  // Aggregate UL SDU bytes transmitted

  /* Current TBS */
  uint64_t dl_curr_tbs;         // Current DL TBS (bytes)
  uint64_t ul_curr_tbs;         // Current UL TBS (bytes)

  /* Resource Block scheduling */
  uint64_t dl_sched_rb;         // DL scheduled Resource Blocks count
  uint64_t ul_sched_rb;         // UL scheduled Resource Blocks count

  /* Signal quality (named SNR but represents SINR) */
  float    pusch_snr;           // PUSCH SNR/SINR (dB) → paper: pusch_sinr
  float    pucch_snr;           // PUCCH SNR/SINR (dB) → paper: pucch_sinr

  /* Block Error Rates */
  float    dl_bler;             // DL Block Error Rate (0.0–1.0)
  float    ul_bler;             // UL Block Error Rate (0.0–1.0)

  /* HARQ process stats */
  uint32_t dl_harq[5];          // DL HARQ rounds 0–4 (index 0 = first TX)
  uint32_t ul_harq[5];          // UL HARQ rounds 0–4
  uint32_t dl_num_harq;         // Active DL HARQ processes
  uint32_t ul_num_harq;         // Active UL HARQ processes

  /* UE identity */
  uint32_t rnti;                // Radio Network Temporary Identifier

  /* Physical Resource Blocks */
  uint32_t dl_aggr_prb;         // Aggregate DL PRBs used
  uint32_t ul_aggr_prb;         // Aggregate UL PRBs used

  /* Packet counts (SDU = application packet) */
  uint32_t dl_aggr_sdus;        // Aggregate DL SDUs → paper: pkt_ok_dl
  uint32_t ul_aggr_sdus;        // Aggregate UL SDUs → paper: pkt_ok_ul

  /* Retransmission PRBs (proxy for dropped packets) */
  uint32_t dl_aggr_retx_prb;   // DL retransmission PRBs → proxy: pkt_nok_dl
  uint32_t ul_aggr_retx_prb;   // UL retransmission PRBs → proxy: pkt_nok_ul

  /* Buffer */
  uint32_t bsr;                 // Buffer Status Report index (0–31) → paper: bsr

  /* Frame timing */
  uint16_t frame;               // Radio frame number
  uint16_t slot;                // Slot within frame

  /* Channel quality */
  uint8_t  wb_cqi;              // Wideband CQI (0–15) → paper: cqi
  uint8_t  dl_mcs1;             // DL MCS (0–28) → paper: mcs_dl
  uint8_t  ul_mcs1;             // UL MCS (0–28) → paper: mcs_ul
  uint8_t  dl_mcs2;             // DL MCS alternate
  uint8_t  ul_mcs2;             // UL MCS alternate

  /* Power */
  int8_t   phr;                 // Power Headroom (−23 to +40 dB) → paper: phr
} mac_ue_stats_impl_t;
```

### 3.2 RLC SM — `rlc_radio_bearer_stats_t` (`rlc_data_ie.h`)

```c
typedef struct {
  /* TX PDU (Packet Data Unit) stats */
  uint32_t txpdu_pkts;          // Transmitted RLC PDUs count
  uint32_t txpdu_bytes;         // Transmitted bytes in RLC PDUs
  uint32_t txpdu_wt_ms;         // Head-of-line TX waiting time (ms)
  uint32_t txpdu_dd_pkts;       // Dropped/discarded TX packets
  uint32_t txpdu_dd_bytes;      // Dropped/discarded TX bytes
  uint32_t txpdu_retx_pkts;     // Retransmitted PDUs (AM mode only)
  uint32_t txpdu_retx_bytes;    // Retransmitted bytes (AM mode only)
  uint32_t txpdu_segmented;     // Segmentation events count
  uint32_t txpdu_status_pkts;   // TX status PDUs (AM mode only)
  uint32_t txpdu_status_bytes;  // TX status bytes (AM mode only)
  uint32_t txbuf_occ_bytes;     // TX buffer occupancy (bytes)
  uint32_t txbuf_occ_pkts;      // TX buffer occupancy (packets)

  /* RX PDU stats */
  uint32_t rxpdu_pkts;          // Received RLC PDUs
  uint32_t rxpdu_bytes;         // Received bytes
  uint32_t rxpdu_dup_pkts;      // Duplicate received packets
  uint32_t rxpdu_dup_bytes;     // Duplicate received bytes
  uint32_t rxpdu_dd_pkts;       // Dropped/discarded RX packets
  uint32_t rxpdu_dd_bytes;      // Dropped/discarded RX bytes
  uint32_t rxpdu_ow_pkts;       // Out-of-window RX PDUs
  uint32_t rxpdu_ow_bytes;      // Out-of-window RX bytes
  uint32_t rxpdu_status_pkts;   // RX status PDUs (AM mode)
  uint32_t rxpdu_status_bytes;  // RX status bytes (AM mode)
  uint32_t rxbuf_occ_bytes;     // RX buffer occupancy (bytes)
  uint32_t rxbuf_occ_pkts;      // RX buffer occupancy (packets)

  /* TX SDU (Service Data Unit) stats */
  uint32_t txsdu_pkts;          // SDUs delivered to MAC
  uint64_t txsdu_bytes;         // SDU bytes successfully transmitted
  double   txsdu_avg_time_to_tx;// Avg SDU sojourn to MAC (µs, 100ms window)
  uint32_t txsdu_wt_us;         // Head-of-line delay of current bearer (µs)

  /* RX SDU stats */
  uint32_t rxsdu_pkts;          // SDUs received from MAC
  uint64_t rxsdu_bytes;         // SDU bytes received
  uint32_t rxsdu_dd_pkts;       // Dropped/discarded SDUs
  uint32_t rxsdu_dd_bytes;      // Dropped/discarded SDU bytes

  uint32_t rnti;                // UE identifier
  uint8_t  mode;                // 0=AM, 1=UM, 2=TM
  uint8_t  rbid;                // Radio Bearer ID
} rlc_radio_bearer_stats_t;
```

### 3.3 PDCP SM — `pdcp_radio_bearer_stats_t` (`pdcp_data_ie.h`)

```c
typedef struct {
  uint32_t txpdu_pkts;      // Transmitted PDCP PDUs
  uint32_t txpdu_bytes;     // Transmitted PDCP bytes
  uint32_t txpdu_sn;        // TX sequence number (TX_NEXT)
  uint32_t rxpdu_pkts;      // Received PDCP PDUs
  uint32_t rxpdu_bytes;     // Received PDCP bytes
  uint32_t rxpdu_sn;        // RX sequence number (RX_NEXT)
  uint32_t rxpdu_oo_pkts;   // Out-of-order received PDUs
  uint32_t rxpdu_oo_bytes;  // Out-of-order received bytes
  uint32_t rxpdu_dd_pkts;   // Discarded duplicate packets
  uint32_t rxpdu_dd_bytes;  // Discarded duplicate bytes
  uint32_t rxpdu_ro_count;  // PDCP reordering COUNT value
  uint32_t txsdu_pkts;      // SDUs delivered (TX)
  uint32_t txsdu_bytes;     // SDU bytes delivered (TX)
  uint32_t rxsdu_pkts;      // SDUs received
  uint32_t rxsdu_bytes;     // SDU bytes received
  uint32_t rnti;            // UE identifier
  uint8_t  mode;            // 0=AM, 1=UM, 2=TM
  uint8_t  rbid;            // Radio Bearer ID
} pdcp_radio_bearer_stats_t;
```

### 3.4 GTP SM — `gtp_ngu_t_stats_t` (`gtp_data_ie.h`)

```c
typedef struct {
  uint32_t rnti;     // UE identifier
  uint32_t teidgnb;  // GTP Tunnel Endpoint ID — gNB side
  uint8_t  qfi;      // QoS Flow Indicator
  uint8_t  teidupf;  // GTP Tunnel Endpoint ID — UPF side
} gtp_ngu_t_stats_t;
```

---

## PART 4 — KPI COVERAGE MAP: PAPER → FLEXRIC

| Paper KPI | FlexRIC Field | SM | Status | Notes |
|-----------|--------------|-----|--------|-------|
| `cqi` | `wb_cqi` | MAC | ✅ Direct | Wideband CQI, same 0–15 range |
| `mcs_dl` | `dl_mcs1` | MAC | ✅ Direct | DL MCS, 0–28 |
| `mcs_ul` | `ul_mcs1` | MAC | ✅ Direct | UL MCS, 0–28 |
| `pusch_sinr` | `pusch_snr` | MAC | ✅ Direct | Named SNR, contains SINR value |
| `pucch_sinr` | `pucch_snr` | MAC | ✅ Direct | Named SNR, contains SINR value |
| `brate_dl` | Derived from `dl_aggr_bytes_sdus` | MAC | ✅ Compute | Formula in companion KPI file |
| `brate_ul` | Derived from `ul_aggr_bytes_sdus` | MAC | ✅ Compute | Formula in companion KPI file |
| `pkt_ok_dl` | `dl_aggr_sdus` | MAC | ✅ Direct | SDU = application packet |
| `pkt_ok_ul` | `ul_aggr_sdus` | MAC | ✅ Direct | SDU = application packet |
| `pkt_nok_dl` | `dl_bler` + `dl_aggr_retx_prb` | MAC | ⚠️ Partial | Proxy via BLER and retx PRBs |
| `pkt_nok_ul` | `ul_bler` + `ul_aggr_retx_prb` | MAC | ⚠️ Partial | Proxy via BLER and retx PRBs |
| `bsr` | `bsr` | MAC | ✅ Direct | Buffer Status Report 0–31 |
| `phr` | `phr` | MAC | ✅ Direct | Power headroom −23 to +40 dB |
| `rnti` | `rnti` | MAC | ✅ Direct | Per-UE radio identifier |
| `n_ues` | Count of unique RNTI per indication | MAC | ✅ Compute | Count RNTIs in ind array |
| `timestamp` | `tstamp` | MAC | ✅ Direct | Microseconds |
| `ri` | Not in struct | — | ❌ Missing | Needs srsRAN C extension |
| `pmi` | Not in struct | — | ❌ Missing | Needs srsRAN C extension |
| `pusch_rssi` | Not in struct | — | ❌ Missing | Needs srsRAN C extension |
| `pucch_rssi` | Not in struct | — | ❌ Missing | Needs srsRAN C extension |
| `pucch_ni` | Not in struct | — | ❌ Missing | Needs srsRAN C extension |
| `pusch_tpc` | Not in struct | — | ❌ Missing | Needs srsRAN C extension |
| `pucch_tpc` | Not in struct | — | ❌ Missing | Needs srsRAN C extension |
| `buffer` | `txbuf_occ_bytes` | RLC | ⚠️ Related | RLC TX buffer ≈ MAC buffer |
| `nof_tti` | Derived: `frame × 10 + slot` | MAC | ✅ Compute | TTI counter |
| `cqi_offset` | Not in struct | — | ❌ Missing | Needs srsRAN C extension |
| `snr_offset` | Not in struct | — | ❌ Missing | Needs srsRAN C extension |

**Coverage summary:** 17 / 27 paper KPIs available directly or via xApp computation.  
10 / 27 require srsRAN source instrumentation (C code change).

### How to Add a Missing KPI via C Extension

**Step 1 — Edit** `src/sm/mac_sm/ie/mac_data_ie.h`, add fields to `mac_ue_stats_impl_t`:
```c
uint16_t ri;          // Rank Indicator
uint8_t  pmi;         // Precoding Matrix Indicator
float    pusch_rssi;  // PUSCH RSSI (dBm)
float    pucch_rssi;  // PUCCH RSSI (dBm)
uint8_t  pucch_ni;    // Numerology Indicator
int8_t   pusch_tpc;   // PUSCH TPC delta
int8_t   pucch_tpc;   // PUCCH TPC delta
```

**Step 2 — Edit** `src/sm/mac_sm/ie/mac_data_ie.c`, update `cp_mac_ind_msg()` and `eq_mac_ind_msg()` to copy/compare the new fields.

**Step 3 — Instrument srsRAN** in `lib/src/scheduler/` (or equivalent), fill the new fields from srsRAN's internal UE context structs.

**Step 4 — Rebuild FlexRIC:**
```bash
mkdir build && cd build
cmake .. -DXAPP_DB=SQLITE3_XAPP
make -j$(nproc)
```

---

## PART 5 — GEMINI CODE ASSIST PROMPT

Paste everything inside the triple-backtick block directly into Gemini Code Assist chat in VS Code:

---

```
CONTEXT — Read before writing any code.

You are working on an Open RAN security research project replicating and extending:
[Paper A] "Machine Learning-based Early Attack Detection Using Open RAN Intelligent 
Controller", Xavier et al., IEEE ICC 2023, DOI: 10.1109/ICC45041.2023.10279349
[Paper B] "Securing Mobile Networks: Open RAN Performance Measurement Dataset...",
Xavier et al., SSRN 4829508, Mendeley Data DOI: 10.17632/t2rzh9y4mp.1

SYSTEM STACK:
- srsRAN: open-source 4G/5G software-defined base station on Ettus USRP X310 hardware
- FlexRIC (https://github.com/steveratti/flexric): O-RAN Alliance compliant nearRT-RIC
  with E2SM-KPM v2.01/v2.03/v3.00, E2SM-RC v1.03, and custom MAC/RLC/PDCP/GTP SMs.
  Supports srsRAN natively via E2 interface.
- Python xApp: runs on nearRT-RIC, subscribes to SM indications, computes KPIs, 
  runs ML inference, sends E2SM-RC control messages.
- SQLite3: persistence layer (native FlexRIC xApp SDK support).
- Measurement period: 1000 ms. Total control loop budget: < 1000 ms (near-RT requirement).

KEY FlexRIC MAC SM FIELDS (mac_ue_stats_impl_t, one entry per UE per indication):
  dl_aggr_tbs, ul_aggr_tbs           — Aggregate Transport Block Size (bytes)
  dl_aggr_bytes_sdus, ul_aggr_bytes_sdus — Aggregate SDU bytes (application data)
  dl_curr_tbs, ul_curr_tbs           — Current TBS
  dl_sched_rb, ul_sched_rb           — Scheduled Resource Blocks
  pusch_snr, pucch_snr               — SINR on PUSCH/PUCCH (dB)
  dl_bler, ul_bler                   — Block Error Rate (0.0–1.0)
  dl_harq[5], ul_harq[5]             — HARQ process round counts
  dl_num_harq, ul_num_harq           — Active HARQ processes
  rnti                               — UE radio identifier
  dl_aggr_prb, ul_aggr_prb          — Aggregate PRBs used
  dl_aggr_sdus, ul_aggr_sdus        — Aggregate SDU packets (= pkt_ok)
  dl_aggr_retx_prb, ul_aggr_retx_prb — Retransmission PRBs (= pkt_nok proxy)
  bsr                                — Buffer Status Report index (0–31)
  frame, slot                        — Radio frame and slot number
  wb_cqi                             — Wideband CQI (0–15)
  dl_mcs1, ul_mcs1                   — DL/UL Modulation Coding Scheme (0–28)
  phr                                — Power Headroom (−23 to +40 dB)

KEY FlexRIC RLC SM FIELDS (rlc_radio_bearer_stats_t, per radio bearer per UE):
  txpdu_pkts, txpdu_bytes, txpdu_dd_pkts, txpdu_retx_pkts
  txbuf_occ_bytes, txsdu_bytes, txsdu_wt_us (head-of-line delay µs)
  rxpdu_pkts, rxpdu_bytes, rxpdu_dd_pkts, rxbuf_occ_bytes
  rxsdu_bytes, rxsdu_dd_pkts, rnti, mode, rbid

KEY FlexRIC PDCP SM FIELDS (pdcp_radio_bearer_stats_t, per bearer per UE):
  txpdu_pkts, txpdu_bytes, rxpdu_pkts, rxpdu_bytes
  rxpdu_oo_pkts (out-of-order), rxpdu_dd_pkts (duplicates discarded)
  txsdu_bytes, rxsdu_bytes, rnti, mode, rbid

GTP SM FIELDS (gtp_ngu_t_stats_t):
  rnti, teidgnb, qfi, teidupf

PAPER KPIs TO COLLECT (Table I Paper A + Table 2 Paper B):
  PHY: cqi(=wb_cqi), mcs_dl(=dl_mcs1), mcs_ul(=ul_mcs1),
       pusch_sinr(=pusch_snr), pucch_sinr(=pucch_snr)
  MAC: brate_dl, brate_ul, pkt_ok_dl(=dl_aggr_sdus), pkt_ok_ul(=ul_aggr_sdus),
       pkt_nok proxy, bsr, phr, dl_bler, ul_bler
  Extrinsic: rnti, n_ues, timestamp

NEW KPIs TO COMPUTE (see companion file ORAN_FlexRIC_New_KPIs.md for full formulas):
  brate_dl = (dl_aggr_bytes_sdus_delta × 8) / T_ms          [kbps]
  brate_ul = (ul_aggr_bytes_sdus_delta × 8) / T_ms          [kbps]
  retx_rate_dl = dl_aggr_retx_prb / max(dl_aggr_prb, 1)
  retx_rate_ul = ul_aggr_retx_prb / max(ul_aggr_prb, 1)
  spec_eff_dl  = dl_aggr_tbs / max(dl_sched_rb, 1)
  ul_dl_ratio  = ul_aggr_bytes_sdus / max(dl_aggr_bytes_sdus, 1)
  bler_composite = (dl_bler + ul_bler) / 2.0
  harq_err_rate_dl = sum(dl_harq[1:5]) / max(sum(dl_harq), 1)
  rlc_loss_tx  = txpdu_dd_pkts / max(txpdu_pkts + txpdu_dd_pkts, 1)
  rlc_hol_delay_ms = txsdu_wt_us / 1000.0
  pdcp_reorder = rxpdu_oo_pkts / max(rxpdu_pkts, 1)
  overhead_ratio = pdcp_txpdu_bytes / max(mac_dl_aggr_bytes_sdus, 1)
  rb_util_dl   = dl_sched_rb / MAX_RB    (MAX_RB: 25=5MHz, 50=10MHz, 100=20MHz)
  mcs_asymmetry = abs(dl_mcs1 - ul_mcs1) / 28.0
  attack_score = 0.35×norm(brate_ul)+0.20×retx_rate_ul+0.20×bler_composite
               + 0.15×(1−spec_eff_norm)+0.10×rlc_loss_tx
  traffic_dev_ue = |brate_ul_ue − mean(brate_ul_all)| / std(brate_ul_all)

TRAFFIC LABELS:
  Benign: Web_Browsing, VoIP, IoT, YouTube
  Attack: DDoS_Ripper, DoS_Hulk, PortScan, Slowloris
  Binary: 0=Benign, 1=Attack

ML TARGETS (match or beat Paper A Table III):
  Random Forest: Accuracy≥0.95, F1≥0.96, Inference<5ms
  Decision Tree: Accuracy≥0.93, Inference<2ms
  All models must complete inference in < 50ms

ARCHITECTURAL RULES:
- xApp callbacks run in background threads → all shared state needs threading.Lock
- Queue all DB writes; never block E2 callback thread on I/O
- Python 3.10+ type hints and docstrings on every function
- Module-level logger: logging.getLogger(__name__)
- Constants at module top: MAX_RB=50, PERIOD_MS=1000, ATTACK_THRESHOLD=0.85

==========================================================================
TASK 1 — xapp_collector.py
==========================================================================
Write a Python xApp that:
1. Imports from xapp_sdk (FlexRIC Python bindings).
2. Calls init_xapp_api(args), sleeps 1s, then gets connected E2 nodes.
3. Subscribes to MAC SM, RLC SM, and PDCP SM on all E2 nodes (period 1000 ms).
4. MAC SM callback sm_cb_mac(rd):
   a. Extracts all mac_ue_stats_impl_t fields listed above.
   b. Computes all 16 new KPIs using the formulas above.
   c. For delta-based KPIs (brate_dl/ul), maintains per-RNTI prev_bytes 
      dict protected by threading.Lock.
   d. Enqueues a row dict to queue.Queue for async DB writes.
5. RLC SM callback sm_cb_rlc(rd):
   Extracts txsdu_wt_us, txpdu_dd_pkts, txpdu_pkts, txbuf_occ_bytes.
   Stores by RNTI in a shared locked dict.
6. PDCP SM callback sm_cb_pdcp(rd):
   Extracts rxpdu_oo_pkts, rxpdu_pkts, txpdu_bytes.
   Stores by RNTI in a shared locked dict.
7. Background writer thread: drains queue every 500 ms, writes batches to 
   SQLite3 table `kpi_measurements` with all raw + computed KPI columns 
   plus a `label` column (NULL during live collection).
8. Runs until SIGTERM with graceful shutdown.

==========================================================================
TASK 2 — mac_ie_extended.h
==========================================================================
Provide the updated C header adding to mac_ue_stats_impl_t:
  uint16_t ri, uint8_t pmi, float pusch_rssi, float pucch_rssi,
  uint8_t pucch_ni, int8_t pusch_tpc, int8_t pucch_tpc,
  uint8_t cqi_offset, int8_t snr_offset, uint32_t buffer_dl, uint16_t nof_tti
Each field must have: value range, 3GPP reference section, srsRAN struct location.

==========================================================================
TASK 3 — ml_pipeline.py
==========================================================================
Write an ML pipeline that:
1. Loads kpi_measurements.db, accepts --label-mode binary|multiclass.
2. Features = all KPI columns except timestamp, rnti, n_ues, label, mob_pattern.
3. Handles NaN with median imputation, applies StandardScaler.
4. Trains and evaluates with 5-fold StratifiedKFold:
   RandomForest(100,depth15), DecisionTree, KNeighbors, GaussianNB, SVC(rbf), AdaBoost.
5. Reports: Accuracy, Macro-F1, per-class P/R/F1, fit time, per-sample inference µs.
6. Saves best model as best_model.joblib.
7. Function infer_single(model, scaler, imputer, row:dict)->(class:str, conf:float)
   asserts inference < 50ms.

==========================================================================
TASK 4 — xapp_controller.py + main_xapp.py
==========================================================================
xapp_controller.py: loads best_model.joblib, exports on_new_measurement(kpi_row, 
e2_node_id, xapp_api) that runs inference and sends E2SM-RC CONTROL to deprioritize 
the UE's RNTI when attack is detected with confidence > 0.85.
main_xapp.py: argparse for --nrt-ric-ip, --db-path, --bandwidth-mhz (sets MAX_RB), 
--control-enabled; integrates collector + controller; catches SIGTERM.
```

---

## PART 6 — STANDARDS REFERENCE

| Reference | Standard | Section | What It Covers |
|-----------|---------|---------|---------------|
| 3GPP TS 38.215 | 5G NR Physical layer measurements | §5.1.2 | Throughput / data volume |
| 3GPP TS 38.314 | MAC layer measurements (NR) | §4.1.3 | Retransmission, PRB usage |
| 3GPP TS 38.306 | NR UE radio access capabilities | §4.1.2 | Spectral efficiency |
| 3GPP TS 38.133 | NR RRM requirements | §10.2 | BLER target (< 10%) |
| 3GPP TS 38.212 | NR multiplexing and channel coding | §5.4.3 | HARQ process definition |
| 3GPP TS 38.321 | NR MAC protocol | §5.4 | HARQ feedback ACK/NACK |
| 3GPP TS 38.323 | NR PDCP protocol | §7.2 | Reordering window |
| 3GPP TS 38.323 | NR PDCP protocol | §6.2 | PDU structure / overhead |
| 3GPP TS 38.214 | NR physical layer procedures (DL) | §5.1.3 | MCS table, CQI-to-MCS |
| 3GPP TS 38.101-1 | NR UE radio transmission | §5.3 | RB table by bandwidth |
| 3GPP TS 28.552 | 5G NR management (PM) | §5.1.1.2 | PRB utilization KPMs |
| O-RAN E2SM-KPM v2.01 | O-RAN Alliance | §7.3.1–7.3.2 | Standard KPM service model |
| O-RAN E2SM-KPM v3.00 | O-RAN Alliance | — | Updated KPM: RRU.PrbUsedDl/Ul |
| O-RAN E2SM-RC v1.03 | O-RAN Alliance | — | RAN control service model |
| IETF RFC 3917 | Internet traffic measurement | — | UL/DL ratio per-flow |
| NIST SP 800-53 Rev 5 | US Federal security controls | §SI-4 | Composite monitoring indicators |
| FlexRIC CoNEXT'21 | Schmidt, Irazabal, Nikaein | — | FlexRIC original architecture |
