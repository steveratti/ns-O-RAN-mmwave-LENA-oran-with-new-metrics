#!/usr/bin/env python3
import sys, shutil, os

TARGET = "mmwave-LENA-oran/src/mmwave/model/mmwave-enb-net-device.cc"

if not os.path.isfile(TARGET):
    sys.exit(f"ERROR: Cannot find {TARGET} — run from repo root: cd ~/ns-O-RAN-flexric")

shutil.copy(TARGET, TARGET + ".bak")
print(f"Backup: {TARGET}.bak")

with open(TARGET, "r") as f:
    src = f.read()

# ── PATCH 1: Fix DI→Dl typo in CSV header AND in any subscription string ────
fixes = [
    ("DRB.SpecEffDI.UEID",    "DRB.SpecEffDl.UEID"),
    ("DRB.HarqErrRateDI.UEID","DRB.HarqErrRateDl.UEID"),
]
for old, new in fixes:
    if old in src:
        src = src.replace(old, new)
        print(f"Fixed typo: {old} -> {new}")
    else:
        print(f"WARN: not found: {old}  (may already be fixed)")

# ── PATCH 2: Extend ue_header CSV string with new KPIs ──────────────────────
OLD_UE_HDR = (
    '"DRB.BlerComposite.UEID,DRB.SpecEffDl.UEID,DRB.HarqErrRateDl.UEID";'
)
NEW_UE_HDR = (
    '"DRB.BlerComposite.UEID,DRB.SpecEffDl.UEID,DRB.HarqErrRateDl.UEID,"'
    "\n                  "
    '"DRB.BitRateDl.UEID,DRB.BitRateUl.UEID,RRU.PrbUsedUl.UEID,DRB.UlDlRatio.UEID,"'
    "\n                  "
    '"DRB.RetxRateDl.UEID,DRB.RetxRateUl.UEID,DRB.McsAsymmetry.UEID,"'
    "\n                  "
    '"DRB.RlcSduDelayDl.UEID,DRB.RlcHolDelayMs.UEID,"'
    "\n                  "
    '"DRB.PdcpReorderRate.UEID,DRB.RlcLossTx.UEID,"'
    "\n                  "
    '"DRB.CqiDl.UEID,DRB.EffSinrDl.UEID,"'
    "\n                  "
    '"DRB.PrbEfficiencyDl.UEID,DRB.CapacityHeadroomDl.UEID,"'
    "\n                  "
    '"DRB.HarqRoundTripEff.UEID,DRB.ThroughputAsymmetryIdx.UEID,"'
    "\n                  "
    '"DRB.LoadIndexDl.UEID,DRB.SliceProfileId.UEID,"'
    "\n                  "
    '"DRB.InterferencePowerDl.UEID,DRB.CellLoadRatio.UEID,"'
    "\n                  "
    '"DRB.SinrBinDl.UEID,DRB.QoSClassDl.UEID,"'
    "\n                  "
    '"DRB.BlerSpikeFlag.UEID,DRB.LinkQualityScore.UEID,"'
    "\n                  "
    '"DRB.UlDlImbalanceFlag.UEID,DRB.PrbTrend.UEID,"'
    "\n                  "
    '"NR.RSRP.UEID,NR.RSRQ.UEID,NR.RSSI.UEID,"'
    "\n                  "
    '"NR.ServCell.UEID,NR.UE_x.UEID,NR.UE_y.UEID";'
)

if OLD_UE_HDR in src:
    src = src.replace(OLD_UE_HDR, NEW_UE_HDR, 1)
    print("PATCH 2 applied: 26 new KPIs added to ue_header CSV string")
else:
    print("WARN: ue_header anchor not found — patch 1 must have run, check file manually")
    print(f"  Looking for: {repr(OLD_UE_HDR[:60])}")

with open(TARGET, "w") as f:
    f.write(src)

print("\nDone. Verify:")
print(f"  grep -n 'DRB.BitRateDl\\|NR.RSRP.UEID\\|DRB.SpecEffDl' {TARGET}")
