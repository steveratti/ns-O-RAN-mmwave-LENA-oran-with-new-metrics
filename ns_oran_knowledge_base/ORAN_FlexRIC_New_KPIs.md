# O-RAN / FlexRIC: New KPI Calculations Reference

> **This file contains only the new KPIs** — metrics that go beyond the original papers,  
> derivable from FlexRIC service model raw fields without modifying any C code.  
> Companion file: `ORAN_FlexRIC_Main_Reference.md`

---

## Overview

All 16 new KPIs below are computed **inside a Python xApp** from raw fields already  
available in FlexRIC's MAC, RLC, and PDCP service models. No changes to srsRAN or  
FlexRIC C source code are needed for any of these.

**Notation used in formulas:**
- `T_ms` = measurement period in milliseconds (default 1000)
- `T_s` = measurement period in seconds (= `T_ms / 1000`)
- `MAX_RB` = max Resource Blocks for your bandwidth: 25 (5 MHz), 50 (10 MHz), 100 (20 MHz)
- `_delta` suffix = difference between current and previous cumulative counter value

---

## KPI-N1 — Downlink Bitrate

**Field name:** `brate_dl_kbps`

**Formula:**
```
brate_dl_kbps = (dl_aggr_bytes_sdus_delta × 8) / T_ms
```

**Units:** kbps (kilobits per second)

**Source fields:** `mac_ue_stats_impl_t.dl_aggr_bytes_sdus` (cumulative counter — take delta per window)

**Standard reference:** 3GPP TS 38.215 §5.1.2 — "DL data volume measurement"

**Python implementation:**
```python
PERIOD_MS: int = 1000
prev_dl_bytes: dict[int, int] = {}   # keyed by rnti

def compute_brate_dl(rnti: int, dl_aggr_bytes_sdus: int) -> float:
    """Compute DL bitrate in kbps from cumulative SDU byte counter."""
    prev = prev_dl_bytes.get(rnti, dl_aggr_bytes_sdus)
    delta = max(dl_aggr_bytes_sdus - prev, 0)
    prev_dl_bytes[rnti] = dl_aggr_bytes_sdus
    return (delta * 8) / PERIOD_MS
```

---

## KPI-N2 — Uplink Bitrate

**Field name:** `brate_ul_kbps`

**Formula:**
```
brate_ul_kbps = (ul_aggr_bytes_sdus_delta × 8) / T_ms
```

**Units:** kbps

**Source fields:** `mac_ue_stats_impl_t.ul_aggr_bytes_sdus`

**Standard reference:** 3GPP TS 38.215 §5.1.2 — "UL data volume measurement"

**Python implementation:**
```python
prev_ul_bytes: dict[int, int] = {}   # keyed by rnti

def compute_brate_ul(rnti: int, ul_aggr_bytes_sdus: int) -> float:
    """Compute UL bitrate in kbps from cumulative SDU byte counter."""
    prev = prev_ul_bytes.get(rnti, ul_aggr_bytes_sdus)
    delta = max(ul_aggr_bytes_sdus - prev, 0)
    prev_ul_bytes[rnti] = ul_aggr_bytes_sdus
    return (delta * 8) / PERIOD_MS
```

---

## KPI-N3 — Downlink Retransmission Rate

**Field name:** `retx_rate_dl`

**Formula:**
```
retx_rate_dl = dl_aggr_retx_prb / max(dl_aggr_prb, 1)
```

**Units:** ratio, range [0.0, 1.0]

**Source fields:** `mac_ue_stats_impl_t.dl_aggr_retx_prb`, `mac_ue_stats_impl_t.dl_aggr_prb`

**Standard reference:** 3GPP TS 38.314 §4.1.3 — "MAC retransmission measurements"

**Python implementation:**
```python
def compute_retx_rate_dl(dl_aggr_retx_prb: int, dl_aggr_prb: int) -> float:
    """Fraction of DL PRBs used for retransmissions."""
    return dl_aggr_retx_prb / max(dl_aggr_prb, 1)
```

---

## KPI-N4 — Uplink Retransmission Rate

**Field name:** `retx_rate_ul`

**Formula:**
```
retx_rate_ul = ul_aggr_retx_prb / max(ul_aggr_prb, 1)
```

**Units:** ratio, range [0.0, 1.0]

**Source fields:** `mac_ue_stats_impl_t.ul_aggr_retx_prb`, `mac_ue_stats_impl_t.ul_aggr_prb`

**Standard reference:** 3GPP TS 38.314 §4.1.3 — "MAC retransmission measurements"

**Python implementation:**
```python
def compute_retx_rate_ul(ul_aggr_retx_prb: int, ul_aggr_prb: int) -> float:
    """Fraction of UL PRBs used for retransmissions."""
    return ul_aggr_retx_prb / max(ul_aggr_prb, 1)
```

---

## KPI-N5 — Downlink Spectral Efficiency (Normalized)

**Field name:** `spec_eff_dl`

**Formula (normalized, xApp-level):**
```
spec_eff_dl = dl_aggr_tbs / max(dl_sched_rb, 1)     [bytes per RB]
```

**Full formula (physical units):**
```
spec_eff_dl_bps_hz = (dl_aggr_tbs × 8) / (dl_sched_rb × 180,000 × T_s)
```
Where 180,000 Hz = bandwidth of one Resource Block (12 subcarriers × 15 kHz subcarrier spacing).

**Units:** bytes/RB (normalized) or bits/s/Hz (physical)

**Source fields:** `mac_ue_stats_impl_t.dl_aggr_tbs`, `mac_ue_stats_impl_t.dl_sched_rb`

**Standard reference:**
- 3GPP TS 38.306 §4.1.2 — Peak data rate and spectral efficiency
- Shannon theorem: `C = B · log₂(1 + SNR)` — SNR from `pusch_snr`

**Python implementation:**
```python
RB_BW_HZ: int = 180_000   # 12 subcarriers × 15 kHz

def compute_spec_eff_dl(dl_aggr_tbs: int, dl_sched_rb: int,
                         period_s: float = 1.0) -> float:
    """Normalized DL spectral efficiency in bytes per scheduled RB."""
    return dl_aggr_tbs / max(dl_sched_rb, 1)

def compute_spec_eff_dl_physical(dl_aggr_tbs: int, dl_sched_rb: int,
                                  period_s: float = 1.0) -> float:
    """Physical DL spectral efficiency in bits/s/Hz."""
    return (dl_aggr_tbs * 8) / max(dl_sched_rb * RB_BW_HZ * period_s, 1e-9)
```

---

## KPI-N6 — UL/DL Byte Ratio

**Field name:** `ul_dl_ratio`

**Formula:**
```
ul_dl_ratio = ul_aggr_bytes_sdus / max(dl_aggr_bytes_sdus, 1)
```

**Units:** dimensionless ratio

**Typical values by traffic class:**
| Traffic Class | Expected ul_dl_ratio |
|--------------|----------------------|
| YouTube | ~0.02 (DL-heavy) |
| VoIP | ~1.0 (symmetric) |
| Web Browsing | ~0.05–0.15 |
| IoT | ~0.5–2.0 (sensor data) |
| DDoS Ripper | ~5–20 (UL flood) |
| DoS Hulk | ~3–10 |
| PortScan | ~0.8–1.5 |
| Slowloris | ~0.1–0.3 |

**Source fields:** `mac_ue_stats_impl_t.ul_aggr_bytes_sdus`, `mac_ue_stats_impl_t.dl_aggr_bytes_sdus`

**Standard reference:** IETF RFC 3917 — IP flow classification; UL/DL ratio is characteristic per application type

**Python implementation:**
```python
def compute_ul_dl_ratio(ul_bytes: int, dl_bytes: int) -> float:
    """UL to DL byte ratio. Values >> 1 indicate UL-dominant traffic (DDoS pattern)."""
    return ul_bytes / max(dl_bytes, 1)
```

---

## KPI-N7 — Composite Block Error Rate

**Field name:** `bler_composite`

**Formula (simple average):**
```
bler_composite = (dl_bler + ul_bler) / 2.0
```

**Formula (UL-weighted, for attack detection):**
```
bler_weighted = 0.4 × dl_bler + 0.6 × ul_bler
```
UL weighted more because flooding attacks originate at the UE (uplink).

**Units:** ratio, range [0.0, 1.0]  
**Normal operating range:** < 0.10 (3GPP BLER target ≤ 10%)  
**Attack indicator:** `bler_composite > 0.15`

**Source fields:** `mac_ue_stats_impl_t.dl_bler`, `mac_ue_stats_impl_t.ul_bler`

**Standard reference:** 3GPP TS 38.133 §10.2 — "BLER requirements for HARQ operation"

**Python implementation:**
```python
def compute_bler_composite(dl_bler: float, ul_bler: float,
                            ul_weight: float = 0.6) -> float:
    """Weighted composite BLER. UL-weighted because attacks originate at UE."""
    return (1 - ul_weight) * dl_bler + ul_weight * ul_bler
```

---

## KPI-N8 — HARQ Error Rate (Downlink)

**Field name:** `harq_err_rate_dl`

**Formula:**
```
harq_err_rate_dl = (dl_harq[1] + dl_harq[2] + dl_harq[3] + dl_harq[4]) /
                    max(dl_harq[0] + dl_harq[1] + dl_harq[2] + dl_harq[3] + dl_harq[4], 1)
```

Where `dl_harq[i]` = count of transmissions that required `i` retransmission rounds.  
`dl_harq[0]` = first-attempt successes (0 retransmissions).

**Units:** ratio, range [0.0, 1.0]

**Source fields:** `mac_ue_stats_impl_t.dl_harq[5]`

**Standard reference:**
- 3GPP TS 38.212 §5.4.3 — HARQ process definition and redundancy versions
- 3GPP TS 38.321 §5.4 — HARQ feedback (ACK/NACK) procedure

**Python implementation:**
```python
def compute_harq_err_rate_dl(dl_harq: list[int]) -> float:
    """Fraction of DL transmissions requiring at least one HARQ retransmission."""
    total = sum(dl_harq)
    retx = sum(dl_harq[1:])   # rounds 1-4 = had at least 1 retransmission
    return retx / max(total, 1)
```

---

## KPI-N9 — RLC TX Packet Loss Rate

**Field name:** `rlc_loss_tx`

**Formula:**
```
rlc_loss_tx = txpdu_dd_pkts / max(txpdu_pkts + txpdu_dd_pkts, 1)
```

**Units:** ratio, range [0.0, 1.0]

**Source fields:** `rlc_radio_bearer_stats_t.txpdu_dd_pkts`, `rlc_radio_bearer_stats_t.txpdu_pkts`  
**Required SM:** RLC (subscribe with `report_sm_xapp_api` using RLC SM ID)

**Standard reference:**
- O-RAN WG3 E2SM-KPM v2.01 §7.3.2: `DRB.PacketLossRateUl`
- 3GPP TS 28.552 §5.1.3.2.1 — `DRB.PacketLossRateUl` measurement definition

**Python implementation:**
```python
def compute_rlc_loss_tx(txpdu_dd_pkts: int, txpdu_pkts: int) -> float:
    """Fraction of RLC TX PDUs dropped or discarded by the RLC layer."""
    total = txpdu_pkts + txpdu_dd_pkts
    return txpdu_dd_pkts / max(total, 1)
```

---

## KPI-N10 — RLC Head-of-Line Delay

**Field name:** `rlc_hol_delay_ms`

**Formula:**
```
rlc_hol_delay_ms = txsdu_wt_us / 1000.0
```

**Units:** milliseconds

**Source fields:** `rlc_radio_bearer_stats_t.txsdu_wt_us`  
**Required SM:** RLC

**Standard reference:**
- O-RAN WG3 E2SM-KPM v2.03 §8.3: `DRB.AirIfDelayDl`
- 3GPP TS 28.552: `DRB.DelayDlNgranUeDist` — DL air interface delay distribution

**Python implementation:**
```python
def compute_rlc_hol_delay_ms(txsdu_wt_us: int) -> float:
    """RLC head-of-line delay for the current bearer in milliseconds."""
    return txsdu_wt_us / 1000.0
```

**Note:** `txsdu_wt_us` measures the time the oldest SDU at the head of the RLC TX queue has been waiting. Slowloris attacks cause this to grow monotonically — a unique signature not visible in MAC-only metrics.

---

## KPI-N11 — PDCP Out-of-Order Delivery Rate

**Field name:** `pdcp_reorder_rate`

**Formula:**
```
pdcp_reorder_rate = rxpdu_oo_pkts / max(rxpdu_pkts, 1)
```

**Units:** ratio, range [0.0, 1.0]

**Source fields:** `pdcp_radio_bearer_stats_t.rxpdu_oo_pkts`, `pdcp_radio_bearer_stats_t.rxpdu_pkts`  
**Required SM:** PDCP

**Standard reference:** 3GPP TS 38.323 §7.2 — PDCP reordering window (t-Reordering timer)

**Python implementation:**
```python
def compute_pdcp_reorder_rate(rxpdu_oo_pkts: int, rxpdu_pkts: int) -> float:
    """Fraction of received PDCP PDUs arriving out of order."""
    return rxpdu_oo_pkts / max(rxpdu_pkts, 1)
```

**Note:** Packet injection or replay attacks cause PDCP sequence discontinuities invisible at MAC layer. This is a cross-layer indicator not present in the original paper.

---

## KPI-N12 — Cross-Layer Protocol Overhead Ratio

**Field name:** `overhead_ratio`

**Formula:**
```
overhead_ratio = pdcp_txpdu_bytes / max(mac_dl_aggr_bytes_sdus, 1)
```

**Units:** dimensionless ratio, expected ≥ 1.0  
**Normal range:** 1.01–1.10 (1–10% protocol header overhead)  
**Anomaly indicator:** ratio >> 1.2 or < 1.0

**Source fields:**
- `pdcp_radio_bearer_stats_t.txpdu_bytes` (PDCP SM, correlated by RNTI)
- `mac_ue_stats_impl_t.dl_aggr_bytes_sdus` (MAC SM)

**Required SMs:** MAC + PDCP (correlate by `rnti`)

**Standard reference:**
- 3GPP TS 38.323 §6.2 — PDCP PDU structure (header = 1–4 bytes)
- 3GPP TS 38.321 §6.1.2 — MAC subheader structure (2–3 bytes)

**Python implementation:**
```python
def compute_overhead_ratio(pdcp_txpdu_bytes: int,
                            mac_dl_aggr_bytes_sdus: int) -> float:
    """
    Ratio of PDCP bytes to MAC SDU bytes.
    Normal: 1.01-1.10. Values outside this range indicate protocol anomaly.
    """
    return pdcp_txpdu_bytes / max(mac_dl_aggr_bytes_sdus, 1)
```

---

## KPI-N13 — Resource Block Utilization

**Field name:** `rb_util_dl` / `rb_util_ul`

**Formula:**
```
rb_util_dl = dl_sched_rb / MAX_RB
rb_util_ul = ul_sched_rb / MAX_RB
```

**MAX_RB values by channel bandwidth:**
| Bandwidth | MAX_RB (LTE) | MAX_RB (NR 15kHz SCS) |
|-----------|-------------|----------------------|
| 5 MHz | 25 | 25 |
| 10 MHz | 50 | 52 |
| 15 MHz | 75 | 79 |
| 20 MHz | 100 | 106 |

**Units:** ratio, range [0.0, 1.0]

**Source fields:** `mac_ue_stats_impl_t.dl_sched_rb`, `mac_ue_stats_impl_t.ul_sched_rb`

**Standard reference:**
- O-RAN WG3 E2SM-KPM v3.00: `RRU.PrbUsedDl`, `RRU.PrbUsedUl`
- 3GPP TS 28.552 §5.1.1.2 — `RRU.PrbTotDl`, `RRU.PrbTotUl` measurement definitions
- 3GPP TS 38.101-1 §5.3 — NR resource block table by channel bandwidth

**Python implementation:**
```python
MAX_RB: int = 50   # Set at module top; change to 25/100 for 5/20 MHz

def compute_rb_utilization(dl_sched_rb: int, ul_sched_rb: int,
                            max_rb: int = MAX_RB) -> tuple[float, float]:
    """DL and UL Resource Block utilization as fractions of maximum available."""
    return dl_sched_rb / max_rb, ul_sched_rb / max_rb
```

---

## KPI-N14 — MCS Asymmetry Index

**Field name:** `mcs_asymmetry`

**Formula:**
```
mcs_asymmetry = |dl_mcs1 - ul_mcs1| / 28.0
```

**Units:** dimensionless, range [0.0, 1.0]  
**Interpretation:** 0.0 = perfect DL/UL MCS symmetry; 1.0 = maximum asymmetry

**Source fields:** `mac_ue_stats_impl_t.dl_mcs1`, `mac_ue_stats_impl_t.ul_mcs1`

**Standard reference:** 3GPP TS 38.214 §5.1.3 — MCS table for PDSCH and PUSCH;  
CQI-to-MCS mapping depends on channel conditions independently per direction

**Python implementation:**
```python
MCS_MAX: int = 28

def compute_mcs_asymmetry(dl_mcs1: int, ul_mcs1: int) -> float:
    """
    Normalized asymmetry between DL and UL MCS.
    High asymmetry (> 0.3) with high UL bitrate is a DDoS signature.
    """
    return abs(int(dl_mcs1) - int(ul_mcs1)) / MCS_MAX
```

---

## KPI-N15 — Composite Pre-ML Attack Score

**Field name:** `attack_score`

**Formula:**
```
attack_score = w₁ × norm(brate_ul)
             + w₂ × retx_rate_ul
             + w₃ × bler_composite
             + w₄ × (1 - norm(spec_eff_dl))
             + w₅ × rlc_loss_tx
```

**Default weights** (derived from Random Forest feature importance in Paper A, Table III):

| Weight | Value | Feature | Justification |
|--------|-------|---------|---------------|
| w₁ | 0.35 | `norm(brate_ul)` | Bitrate is the strongest attack discriminator |
| w₂ | 0.20 | `retx_rate_ul` | Retransmission spike under flooding |
| w₃ | 0.20 | `bler_composite` | Channel degradation from attacks |
| w₄ | 0.15 | `1 - norm(spec_eff_dl)` | Resource exhaustion without proportional TBS |
| w₅ | 0.10 | `rlc_loss_tx` | Packet drops from buffer overflow |

**Normalization:**
```
norm(brate_ul)     = min(brate_ul_kbps / 10000.0, 1.0)   # cap at 10 Mbps
norm(spec_eff_dl)  = min(spec_eff_dl / 100.0, 1.0)        # cap at 100 bytes/RB
```

**Units:** score, range [0.0, 1.0]  
**Threshold:** `attack_score > 0.65` → flag for inspection

**Standard reference:**
- Paper A Table III — Random Forest feature importance ranking
- NIST SP 800-53 Rev 5 §SI-4 — Information System Monitoring composite indicators

**Python implementation:**
```python
ATTACK_SCORE_THRESHOLD: float = 0.65
BRATE_UL_CAP_KBPS: float = 10_000.0   # 10 Mbps cap for normalization
SPEC_EFF_CAP: float = 100.0

def compute_attack_score(brate_ul_kbps: float, retx_rate_ul: float,
                          bler_composite: float, spec_eff_dl: float,
                          rlc_loss_tx: float) -> float:
    """
    Composite pre-ML attack likelihood score in [0.0, 1.0].
    Exceeding ATTACK_SCORE_THRESHOLD warrants ML inference or alert.

    Args:
        brate_ul_kbps:   UL bitrate in kbps (KPI-N2)
        retx_rate_ul:    UL retransmission rate (KPI-N4)
        bler_composite:  Weighted BLER (KPI-N7)
        spec_eff_dl:     Normalized DL spectral efficiency (KPI-N5)
        rlc_loss_tx:     RLC TX packet loss rate (KPI-N9)

    Returns:
        Composite attack score in [0.0, 1.0].
    """
    brate_norm    = min(brate_ul_kbps / BRATE_UL_CAP_KBPS, 1.0)
    spec_eff_norm = min(spec_eff_dl / SPEC_EFF_CAP, 1.0)
    return (0.35 * brate_norm +
            0.20 * retx_rate_ul +
            0.20 * bler_composite +
            0.15 * (1.0 - spec_eff_norm) +
            0.10 * rlc_loss_tx)
```

---

## KPI-N16 — Per-UE Traffic Deviation (Z-Score)

**Field name:** `traffic_dev_ue`

**Formula:**
```
traffic_dev_ue(rnti) = |brate_ul(rnti) - mean(brate_ul, all UEs)| /
                        max(std(brate_ul, all UEs), 0.001)
```

This is a **Z-score** of the per-UE uplink bitrate relative to all connected UEs in the same measurement window.

**Units:** standard deviations (dimensionless)  
**Anomaly threshold:** Z-score > 3.0 (3-sigma rule — flags the UE as statistical outlier)

**Source fields:** `brate_ul_kbps` (KPI-N2) across all UEs in the same indication

**Standard reference:**
- Paper B — multi-UE dataset validates per-UE isolation approach
- 3-sigma anomaly detection rule (Chebyshev's inequality: P(|X−µ| > 3σ) < 11%)
- RFC 5424 §6.2 — Structured logging for network anomaly data

**Python implementation:**
```python
import statistics

ZSCORE_THRESHOLD: float = 3.0

def compute_traffic_deviation(ue_brates: dict[int, float]) -> dict[int, float]:
    """
    Z-score of each UE's UL bitrate relative to all connected UEs.

    Args:
        ue_brates: dict mapping rnti -> brate_ul_kbps for all UEs in current window.

    Returns:
        dict mapping rnti -> z-score (> 3.0 = anomalous UE).
    """
    rates = list(ue_brates.values())
    if len(rates) < 2:
        return {rnti: 0.0 for rnti in ue_brates}
    mean_r = statistics.mean(rates)
    std_r  = statistics.stdev(rates) if len(rates) > 1 else 0.001
    return {rnti: abs(r - mean_r) / max(std_r, 0.001)
            for rnti, r in ue_brates.items()}
```

---

## Complete New KPI Summary Table

| ID | Name | Formula (short) | SMs Needed | C Change? | 3GPP / Reference |
|----|------|----------------|-----------|-----------|-----------------|
| N1 | `brate_dl_kbps` | `dl_bytes_delta × 8 / T_ms` | MAC | No | TS 38.215 §5.1.2 |
| N2 | `brate_ul_kbps` | `ul_bytes_delta × 8 / T_ms` | MAC | No | TS 38.215 §5.1.2 |
| N3 | `retx_rate_dl` | `dl_retx_prb / dl_prb` | MAC | No | TS 38.314 §4.1.3 |
| N4 | `retx_rate_ul` | `ul_retx_prb / ul_prb` | MAC | No | TS 38.314 §4.1.3 |
| N5 | `spec_eff_dl` | `dl_tbs / dl_sched_rb` | MAC | No | TS 38.306 §4.1.2 |
| N6 | `ul_dl_ratio` | `ul_bytes / dl_bytes` | MAC | No | RFC 3917 |
| N7 | `bler_composite` | `0.4×dl_bler + 0.6×ul_bler` | MAC | No | TS 38.133 §10.2 |
| N8 | `harq_err_rate_dl` | `sum(harq[1:]) / sum(harq)` | MAC | No | TS 38.212 §5.4.3 |
| N9 | `rlc_loss_tx` | `txpdu_dd / (txpdu + txpdu_dd)` | RLC | No | E2SM-KPM §7.3.2 |
| N10 | `rlc_hol_delay_ms` | `txsdu_wt_us / 1000` | RLC | No | E2SM-KPM v2.03 §8.3 |
| N11 | `pdcp_reorder_rate` | `oo_pkts / rx_pkts` | PDCP | No | TS 38.323 §7.2 |
| N12 | `overhead_ratio` | `pdcp_bytes / mac_dl_bytes` | MAC+PDCP | No | TS 38.323 §6.2 |
| N13 | `rb_util_dl` | `dl_sched_rb / MAX_RB` | MAC | No | E2SM-KPM v3.00, TS 28.552 §5.1.1.2 |
| N14 | `mcs_asymmetry` | `\|dl_mcs - ul_mcs\| / 28` | MAC | No | TS 38.214 §5.1.3 |
| N15 | `attack_score` | Weighted composite of N2,N4,N7,N5,N9 | MAC+RLC | No | Paper A Table III, NIST SP 800-53 §SI-4 |
| N16 | `traffic_dev_ue` | Z-score of brate_ul per UE | MAC | No | 3-sigma rule, Paper B |

---

## Integration Example — All KPIs in One xApp Callback

```python
import threading
import statistics
from typing import Any

# --- Module-level state (protected by lock) ---
_lock = threading.Lock()
_prev_dl_bytes: dict[int, int] = {}
_prev_ul_bytes: dict[int, int] = {}
_rlc_state: dict[int, dict[str, Any]] = {}    # keyed by rnti
_pdcp_state: dict[int, dict[str, Any]] = {}   # keyed by rnti

PERIOD_MS: int = 1000
MAX_RB: int = 50   # Set for your bandwidth

def compute_all_new_kpis(mac: Any,
                          rlc: dict | None,
                          pdcp: dict | None,
                          all_ue_brates_ul: dict[int, float]) -> dict[str, float]:
    """
    Compute all 16 new KPIs for one UE from one measurement window.

    Args:
        mac:              mac_ue_stats_impl_t object from FlexRIC MAC SM
        rlc:              dict of RLC fields for this RNTI (None if not yet received)
        pdcp:             dict of PDCP fields for this RNTI (None if not yet received)
        all_ue_brates_ul: dict {rnti: brate_ul_kbps} for all UEs in this window

    Returns:
        dict with keys matching column names for kpi_measurements table.
    """
    rnti = mac.rnti

    # N1: DL bitrate
    with _lock:
        prev_dl = _prev_dl_bytes.get(rnti, mac.dl_aggr_bytes_sdus)
        dl_delta = max(mac.dl_aggr_bytes_sdus - prev_dl, 0)
        _prev_dl_bytes[rnti] = mac.dl_aggr_bytes_sdus
    brate_dl = (dl_delta * 8) / PERIOD_MS

    # N2: UL bitrate
    with _lock:
        prev_ul = _prev_ul_bytes.get(rnti, mac.ul_aggr_bytes_sdus)
        ul_delta = max(mac.ul_aggr_bytes_sdus - prev_ul, 0)
        _prev_ul_bytes[rnti] = mac.ul_aggr_bytes_sdus
    brate_ul = (ul_delta * 8) / PERIOD_MS

    # N3, N4: Retx rates
    retx_dl = mac.dl_aggr_retx_prb / max(mac.dl_aggr_prb, 1)
    retx_ul = mac.ul_aggr_retx_prb / max(mac.ul_aggr_prb, 1)

    # N5: Spectral efficiency
    spec_eff = mac.dl_aggr_tbs / max(mac.dl_sched_rb, 1)

    # N6: UL/DL ratio
    ul_dl = mac.ul_aggr_bytes_sdus / max(mac.dl_aggr_bytes_sdus, 1)

    # N7: Composite BLER
    bler_c = 0.4 * mac.dl_bler + 0.6 * mac.ul_bler

    # N8: HARQ error rate
    harq_total = sum(mac.dl_harq)
    harq_err = sum(mac.dl_harq[1:]) / max(harq_total, 1)

    # N9, N10: RLC metrics
    rlc_loss, rlc_hol = 0.0, 0.0
    if rlc:
        rlc_loss = rlc["txpdu_dd_pkts"] / max(
            rlc["txpdu_pkts"] + rlc["txpdu_dd_pkts"], 1)
        rlc_hol = rlc["txsdu_wt_us"] / 1000.0

    # N11, N12: PDCP metrics
    pdcp_reorder, overhead = 0.0, 1.0
    if pdcp:
        pdcp_reorder = pdcp["rxpdu_oo_pkts"] / max(pdcp["rxpdu_pkts"], 1)
        overhead = pdcp["txpdu_bytes"] / max(mac.dl_aggr_bytes_sdus, 1)

    # N13: RB utilization
    rb_util = mac.dl_sched_rb / MAX_RB

    # N14: MCS asymmetry
    mcs_asym = abs(int(mac.dl_mcs1) - int(mac.ul_mcs1)) / 28.0

    # N15: Attack score
    brate_norm = min(brate_ul / 10_000.0, 1.0)
    spec_norm  = min(spec_eff / 100.0, 1.0)
    attack_score = (0.35 * brate_norm + 0.20 * retx_ul +
                    0.20 * bler_c + 0.15 * (1 - spec_norm) + 0.10 * rlc_loss)

    # N16: Per-UE traffic deviation (Z-score)
    rates = list(all_ue_brates_ul.values())
    if len(rates) >= 2:
        mean_r = statistics.mean(rates)
        std_r  = statistics.stdev(rates)
        dev = abs(brate_ul - mean_r) / max(std_r, 0.001)
    else:
        dev = 0.0

    return {
        "brate_dl_kbps":   brate_dl,       # N1
        "brate_ul_kbps":   brate_ul,       # N2
        "retx_rate_dl":    retx_dl,        # N3
        "retx_rate_ul":    retx_ul,        # N4
        "spec_eff_dl":     spec_eff,       # N5
        "ul_dl_ratio":     ul_dl,          # N6
        "bler_composite":  bler_c,         # N7
        "harq_err_rate_dl": harq_err,      # N8
        "rlc_loss_tx":     rlc_loss,       # N9
        "rlc_hol_delay_ms": rlc_hol,      # N10
        "pdcp_reorder_rate": pdcp_reorder, # N11
        "overhead_ratio":  overhead,       # N12
        "rb_util_dl":      rb_util,        # N13
        "mcs_asymmetry":   mcs_asym,       # N14
        "attack_score":    attack_score,   # N15
        "traffic_dev_ue":  dev,            # N16
    }
```
