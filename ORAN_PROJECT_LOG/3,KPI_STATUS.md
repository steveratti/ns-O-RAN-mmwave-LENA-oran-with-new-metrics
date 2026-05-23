# KPI Status — Current Expected Values After All Patches

## Metric-by-metric status

| KPI | Was | Now | Formula / Source | Unit |
|-----|-----|-----|-----------------|------|
| **L3.RSRP** | -79.9 (1 of 16 correct) | -79.9 all rows correct | `m_l3rsrpMap[rnti][m_cellId]` | dBm |
| **L3.RSRQ** | ~0 (simplified) | -0.04 to -3.0 | `10*log10(SINR/(1+SINR))` | dB (negative) |
| **L3.RSSI** | -99.9 (WRONG, < RSRP) | -79.86 (correct, > RSRP) | `RSRP - RSRQ` | dBm |
| **DRB.BitRateDl** | Real value | Real value | RLC layer stats | kbps |
| **DRB.BitRateUl** | 0 (broken) | **Still 0** — PENDING FIX | `GetUlDelay(imsi,3)` LCID wrong | kbps |
| **BLER** | 0 (MAC counters broken) | ~0.005-0.22 (SINR model) | `0.10*exp(-0.30*(SINR-10))` | 0-1 |
| **SpecEff** | 0 (macPrb=0) | ~1.5-5.0 (Shannon model) | `0.7*log2(1+SINR)` | bits/s/Hz |
| **HARQ Err Rate** | 0 | Same as BLER | Same fallback | 0-1 |
| **cell_id** | -1 | 2,3,4,5 (correct) | `NR.ServCell.UEID_cell_N` metric name | integer |
| **UE IMSI** | opaque F1AP ID | Real IMSI (e.g. 200001) | Parsed from `L3neighRSRP*_UEID_<IMSI>_cell_N` | integer |
| **PRB Used DL** | ~correct | ~correct | `macNumberOfSymbols / denominatorPrb * 139` | PRBs |
| **PRB Used UL** | 0 | 0 (same root cause as UL thr) | PENDING | PRBs |

## RSRP/RSRQ/RSSI Physical Relationships

```
RSRP (dBm):  Signal strength per reference symbol resource element
             Range: -140 to -44 dBm, typical: -70 to -90 dBm
             Source: m_l3rsrpMap updated by L3 measurement reports

RSRQ (dB):   Signal quality = RSRP / RSSI (ratio)
             Range: -3 to -19.5 dB (3GPP), our sim: -0.04 to -3 dB
             Formula: 10*log10(SINR/(1+SINR))
             Note: Near-zero for mmWave directional (low inter-cell interference)

RSSI (dBm):  Total received power (signal + noise + interference)
             MUST be ≥ RSRP (RSSI includes RSRP plus everything else)
             Formula: RSSI = RSRP - RSRQ (in dB/dBm)
             Example: RSRP=-79.9, RSRQ=-0.04 → RSSI=-79.9-(-0.04)=-79.86 dBm ✓
```

## BLER Model Reference

```
Parametric model: BLER = 0.10 × exp(-0.30 × (SINR_dB - 10))

SINR (dB) | BLER (%) | SpecEff (bits/s/Hz)
----------|----------|--------------------
    5     |   22.3   |   1.47
   10     |   10.0   |   2.87
   15     |    2.5   |   4.04
   20     |    0.5   |   4.88
   25     |    0.1   |   5.55

Cap: BLER ∈ [0.1%, 50%], SpecEff ≤ 8 bits/s/Hz
```

## Verification Commands

```bash
# After running the full pipeline, check CSV output:
ls -la /tmp/*.csv 2>/dev/null || ls -la ~/flexric/*.csv 2>/dev/null

# Check if BLER is non-zero:
grep -i "bler\|speceff\|harq" /path/to/kpm_output.csv | head -10

# Check if cell_id is non-negative:
grep "cell_id" /path/to/kpm_output.csv | grep -v "cell_id=-1" | head -5
```
