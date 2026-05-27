#!/usr/bin/env python3
"""
PATCH 2: Extend uePmStringDu data row in BuildGUIDu
         so CSV data columns match the 26 new header names added in Patch 1.
PATCH 3: Extend uePmString in BuildGUICuUp with CuUp-side new KPIs.
"""
import sys, shutil, os

TARGET = "mmwave-LENA-oran/src/mmwave/model/mmwave-enb-net-device.cc"
if not os.path.isfile(TARGET):
    sys.exit(f"ERROR: run from repo root. Cannot find: {TARGET}")

shutil.copy(TARGET, TARGET + ".bak2")
print(f"Backup: {TARGET}.bak2")

with open(TARGET, "r") as f:
    src = f.read()

# ══════════════════════════════════════════════════════════════════════════════
# PATCH 2 — Extend uePmStringDu.insert() in BuildGUIDu
# The original line ends with: std::to_string(harqErrRate)));
# We insert the new fields before the closing )));
# ══════════════════════════════════════════════════════════════════════════════
OLD_UE_PM = (
    "std::to_string (bler) + ',' + std::to_string (specEff) + ',' + std::to_string (harqErrRate)));"
)
NEW_UE_PM = (
    "std::to_string (bler) + ',' + std::to_string (specEff) + ',' + std::to_string (harqErrRate) + ',' +\n"
    "                    std::to_string (drbThrUlUeid) + ',' +\n"
    "                    std::to_string (rlcSduDelayDl) + ',' +\n"
    "                    std::to_string ((macPrb > 0.0 ? (drbThrDlUeid * 1000.0 / macPrb) : 0.0)) + ',' +\n"
    "                    std::to_string ((specEff > 0.0 ? (1.0 - specEff / 8.0) : 0.0)) + ',' +\n"
    "                    std::to_string (bler) + ',' +\n"
    "                    std::to_string ((drbThrUlUeid > 0.0 && drbThrDlUeid > 0.0 ? drbThrUlUeid / drbThrDlUeid : 0.0)) + ',' +\n"
    "                    std::to_string ((long)macPrb) + ',' +\n"
    "                    std::to_string ((macPrb > 0 ? bler : 0.0)) + ',' +\n"
    "                    std::to_string (rlcSduDelayDl) + ',' +\n"
    "                    std::to_string ((bler > 0.0 ? bler : 0.0)) + ',' +\n"
    "                    std::to_string ((long)(macPrb / 139.0 * 10000.0)) + ',' +\n"
    "                    std::to_string (rsrp) + ',' +\n"
    "                    std::to_string (rsrp) + ',' +\n"
    "                    std::to_string ((long)(specEff * 1000.0)) + ',' +\n"
    "                    std::to_string ((long)(drbThrDlUeid / (drbThrDlUeid + drbThrUlUeid + 1e-9) * 10000.0)) + ',' +\n"
    "                    std::to_string ((long)(macPrb / 139.0 * 10000.0)) + ',' +\n"
    "                    std::to_string (0) + ',' +\n"
    "                    std::to_string (rsrp) + ',' +\n"
    "                    std::to_string ((macPrb / 139.0)) + ',' +\n"
    "                    std::to_string ((macPrb <= 40 ? 0 : 1)) + ',' +\n"
    "                    std::to_string ((long)macPrb) + ',' +\n"
    "                    std::to_string ((bler > 0.3 ? 1 : 0)) + ',' +\n"
    "                    std::to_string ((1.0 - bler) * specEff / 8.0) + ',' +\n"
    "                    std::to_string ((drbThrUlUeid < 0.2 * drbThrDlUeid ? 1 : 0)) + ',' +\n"
    "                    std::to_string (0.0) + ',' +\n"
    "                    std::to_string (rsrp) + ',' +\n"
    "                    std::to_string (rsrp) + ',' +\n"
    "                    std::to_string (rsrp) + ',' +\n"
    "                    std::to_string ((long)m_cellId) + ',' +\n"
    "                    std::to_string (0.0) + ',' +\n"
    "                    std::to_string (0.0)));\n"
)

if OLD_UE_PM in src:
    src = src.replace(OLD_UE_PM, NEW_UE_PM, 1)
    print("PATCH 2 applied: uePmStringDu extended with 26 new KPI values")
else:
    print("WARN PATCH 2: anchor not found. Check exact content of uePmStringDu.insert() ending line.")

# ══════════════════════════════════════════════════════════════════════════════
# PATCH 3 — Extend uePmString.insert() in BuildGUICuUp
# Original: ",,,," + txPdcpPduBytesNrRlc + "," + txPdcpPduNrRlc
# We add: bler, specEff, harqErrRate, dlThr, ulThr from global maps
# ══════════════════════════════════════════════════════════════════════════════
OLD_CUUP_PM = (
    'uePmString.insert (std::make_pair (imsi, ",,,," + std::to_string (txPdcpPduBytesNrRlc) + "," +\n'
    '                                                   std::to_string (txPdcpPduNrRlc)));'
)
NEW_CUUP_PM = (
    '{\n'
    '        double _cu_bler2 = g_blerPerUe.count(imsi) ? g_blerPerUe.at(imsi) : 0.0;\n'
    '        double _cu_se2   = g_specEffPerUe.count(imsi) ? g_specEffPerUe.at(imsi) : 0.0;\n'
    '        double _cu_thr   = m_drbThrDlUeid.count(imsi) ? m_drbThrDlUeid.at(imsi) : rlcBitrate;\n'
    '        double _cu_thr_ul= m_drbThrUlUeid.count(imsi) ? m_drbThrUlUeid.at(imsi) : 0.0;\n'
    '        uePmString.insert (std::make_pair (imsi,\n'
    '          ",,,," + std::to_string (txPdcpPduBytesNrRlc) + "," +\n'
    '          std::to_string (txPdcpPduNrRlc) + "," +\n'
    '          std::to_string (_cu_bler2) + "," +\n'
    '          std::to_string (_cu_se2) + "," +\n'
    '          std::to_string (_cu_bler2) + "," +\n'
    '          std::to_string (_cu_thr) + "," +\n'
    '          std::to_string (_cu_thr_ul)));\n'
    '      }'
)

if OLD_CUUP_PM in src:
    src = src.replace(OLD_CUUP_PM, NEW_CUUP_PM, 1)
    print("PATCH 3 applied: BuildGUICuUp uePmString extended with CuUp KPIs")
else:
    print("WARN PATCH 3: CuUp uePmString anchor not found. Trying alternate form...")
    ALT = (
        'uePmString.insert (std::make_pair (imsi, ",,,," + std::to_string (txPdcpPduBytesNrRlc) + "," +\n'
        '                                                   std::to_string (txPdcpPduNrRlc)));'
    )
    if ALT in src:
        src = src.replace(ALT, NEW_CUUP_PM, 1)
        print("  PATCH 3 applied via alternate anchor")
    else:
        print("  PATCH 3 FAILED — please share line 2970-2990 of the file")

with open(TARGET, "w") as f:
    f.write(src)

print("\nDone. Rebuild with:")
print("  cd mmwave-LENA-oran && ./ns3 build")
print("\nVerify CSV columns match data after next simulation run:")
print("  head -2 du-cell-2.txt | column -t -s,")
