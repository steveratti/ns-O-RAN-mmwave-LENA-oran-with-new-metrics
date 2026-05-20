#!/usr/bin/env python3
"""
annotate_cpp.py — Scan NS-3/FlexRIC C/C++ files and insert 3GPP TR 38.901
reference comments next to detected formula patterns.

Usage:
    python3 annotate_cpp.py <path_to_cpp_file> [--dry-run]
    python3 annotate_cpp.py ~/ns-o-ran/src/spectrum/model/three-gpp-propagation-loss-model.cc

This helps Gemini Code Assist understand which lines correspond to spec equations.
"""

import re
import sys
import os
import argparse
from pathlib import Path

# Map of regex patterns → (TR 38.901 section, formula description)
FORMULA_ANNOTATIONS = [
    # Path loss patterns
    (r'28\.0\s*\+\s*(?:22|40)',      "TR38.901 §7.4.1 UMa-LOS path loss: PL=28+{22|40}·log10(d3D)+20·log10(fc)"),
    (r'32\.4\s*\+\s*(?:21|40)',      "TR38.901 §7.4.1 UMi-LOS path loss: PL=32.4+{21|40}·log10(d3D)+20·log10(fc)"),
    (r'13\.54\s*\+\s*39\.08',        "TR38.901 §7.4.1 UMa-NLOS path loss: PL=13.54+39.08·log10(d3D)"),
    (r'36\.7\s*\+\s*30',             "TR38.901 §7.4.1 UMi-NLOS path loss: PL=36.7+30·log10(d3D)"),
    (r'h_BS.*1\.0|h_UT.*1\.0',       "TR38.901 §7.4.1 Breakpoint: h_BS'=h_BS-1.0, h_UT'=h_UT-1.0"),
    (r'd_BP|breakpoint',              "TR38.901 §7.4.1 Breakpoint distance: d_BP'=4·h_BS'·h_UT'·fc/c"),
    (r'0\.5.*d_2D_in|d2d_in',        "TR38.901 §7.4.3 O2I penetration loss indoor distance term"),
    (r'PLtw|pl_tw|penetration_loss',  "TR38.901 §7.4.3 O2I transmission loss PLtw"),

    # Shadow fading
    (r'sigma_sf|shadowFading|m_shadowFading',
                                      "TR38.901 §7.4.1 Shadow fading X_σ~N(0,σ_SF²); UMa-LOS:4dB, NLOS:6dB"),

    # LOS probability
    (r'18.*d_2D|d2d.*18|LosProb',    "TR38.901 §7.4.2 LOS probability P_LOS=min(18/d2D,1)·(1-exp(-d/63))+exp(-d/63)"),
    (r'exp.*63|1\/63',               "TR38.901 §7.4.2 UMa LOS probability decay constant 63m"),
    (r'exp.*36|1\/36',               "TR38.901 §7.4.2 UMi LOS probability decay constant 36m"),

    # Antenna patterns
    (r'12.*phi.*phi_3dB|SLA_V',      "TR38.901 §7.3 Antenna horizontal pattern: A_H=-min[12·(φ/φ3dB)²,SLA_V]"),
    (r'A_max|Amax|8.*dBi',           "TR38.901 §7.3 Antenna: G_E,max=8dBi, A_max=30dB"),
    (r'65.*deg|phi_3dB.*65',         "TR38.901 §7.3 3dB beamwidth φ_3dB=θ_3dB=65°"),

    # Channel coefficients / fast fading
    (r'mu_lgDS|muDS|mean.*delay',    "TR38.901 §7.5 Table 7.5-6 Mean log delay spread μ_lgDS"),
    (r'sigma_lgDS|sigDS',            "TR38.901 §7.5 Table 7.5-6 Std dev log delay spread σ_lgDS"),
    (r'r_tau|rTau|2\.5|2\.3',        "TR38.901 §7.5 Delay scaling factor r_τ: 2.5(LOS) 2.3(NLOS)"),
    (r'crossCorr|corrMatrix|R_sf',   "TR38.901 §7.5 Table 7.5-6 Cross-correlation matrix parameters"),
    (r'cDS|c_DS|6\.5622',            "TR38.901 §7.5 Cluster delay spread c_DS=max(0.25,6.5622-3.4084·log10(fc))"),
    (r'oxygen|O2.*absorb|alpha_oxy', "TR38.901 §7.6.1 Oxygen absorption coefficient [dB/km]"),
    (r'K_factor|KFactor|ricean',     "TR38.901 §7.5 Ricean K-factor for LOS channel"),
]


def annotate_file(filepath: str, dry_run: bool = False):
    with open(filepath, encoding="utf-8", errors="replace") as f:
        lines = f.readlines()

    new_lines = []
    annotations_added = 0

    for i, line in enumerate(lines):
        new_lines.append(line)
        stripped = line.strip()

        # Skip blank lines, existing comments, include lines
        if not stripped or stripped.startswith("//") or stripped.startswith("/*") or stripped.startswith("#"):
            continue

        for pattern, description in FORMULA_ANNOTATIONS:
            if re.search(pattern, line, re.IGNORECASE):
                indent = len(line) - len(line.lstrip())
                comment = " " * indent + f"// [3GPP] {description}\n"
                # Avoid duplicate annotations
                if i > 0 and "[3GPP]" not in lines[i - 1]:
                    new_lines.insert(-1, comment)
                    annotations_added += 1
                break

    if dry_run:
        print(f"DRY RUN — {annotations_added} annotations would be added to {filepath}")
        for j, l in enumerate(new_lines):
            if "[3GPP]" in l:
                print(f"  line ~{j}: {l.rstrip()}")
    else:
        backup = filepath + ".bak"
        os.rename(filepath, backup)
        with open(filepath, "w", encoding="utf-8") as f:
            f.writelines(new_lines)
        print(f"✓ {annotations_added} 3GPP annotations added to {filepath}")
        print(f"  Backup saved to {backup}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        description="Insert 3GPP TR 38.901 reference comments into C/C++ source files")
    parser.add_argument("file", help="C/C++ file to annotate")
    parser.add_argument("--dry-run", action="store_true",
                        help="Preview changes without modifying the file")
    args = parser.parse_args()

    if not os.path.exists(args.file):
        print(f"Error: file not found: {args.file}")
        sys.exit(1)

    annotate_file(args.file, dry_run=args.dry_run)
