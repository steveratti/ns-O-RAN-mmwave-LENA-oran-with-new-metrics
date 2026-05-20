#!/usr/bin/env python3
"""
extract_pdf.py — Convert any 3GPP/technical PDF to Markdown + formula catalog.

Usage:
    python3 extract_pdf.py <path_to_pdf> [--output-dir <dir>]

Requirements:
    pip install pymupdf

Output:
    <output_dir>/<pdf_name>_full.md         — Full text as Markdown
    <output_dir>/formulas/formula_catalog.json  — All equations with page/section tags
    <output_dir>/formulas/FORMULAS_EXTRACTED.md — Human + AI readable formula reference
    <output_dir>/sections/<topic>.md            — Split by detected topic area
"""

import fitz
import re
import json
import os
import sys
import argparse
from pathlib import Path


# ── Topic keyword map — extend for your specific spec ──────────────────────────
TOPIC_KEYWORDS = {
    "pathloss":           ["pathloss", "path loss", "pl =", "propagation loss"],
    "fast_fading":        ["fast fading", "channel coefficient", "fading model"],
    "antenna":            ["antenna model", "antenna pattern", "ftx", "frx", "beam"],
    "channel_coeff":      ["channel coefficient", "cluster", "multipath", "h_u,s,n"],
    "cdl_tdl":            ["cdl", "tdl", "clustered delay", "tapped delay"],
    "los_probability":    ["los probability", "nlos", "plos", "pr{los}"],
    "delay_spread":       ["delay spread", "rms delay", "angular spread"],
    "oxygen_absorption":  ["oxygen", "gaseous absorption"],
    "coordinate_system":  ["coordinate", "lcs", "gcs", "elevation", "azimuth"],
    "scheduler":          ["scheduler", "scheduling", "prb allocation", "resource block"],
    "kpi":                ["kpi", "throughput", "latency", "rsrp", "sinr", "bler"],
    "xapp":               ["xapp", "e2 interface", "ric", "ran intelligent"],
}

EQ_CHARS = re.compile(r'[=≈≤≥≠∑∏∫∂√∞±×÷→←αβγδεζηθλμνξπρστυφχψωΔΩΓΛΣΨΩ₀₁₂₃₄₅₆₇₈₉]')
SECTION_RE = re.compile(r'^(\d+(?:\.\d+)*)\s+(.+)$')
TABLE_RE   = re.compile(r'^Table\s+(\S+):\s*(.+)$', re.IGNORECASE)


def extract_pdf(pdf_path: str, output_dir: str):
    doc = fitz.open(pdf_path)
    base_name = Path(pdf_path).stem

    os.makedirs(output_dir, exist_ok=True)
    os.makedirs(f"{output_dir}/formulas", exist_ok=True)
    os.makedirs(f"{output_dir}/sections", exist_ok=True)

    md_lines = []
    md_lines.append(f"# {doc.metadata.get('title', base_name)}\n\n")
    md_lines.append(f"> Auto-converted from `{Path(pdf_path).name}` for Gemini Code Assist\n\n---\n\n")

    formula_catalog = []
    table_catalog   = []
    formula_id      = 0
    current_h1 = current_h2 = ""
    topic_pages: dict[str, list[dict]] = {k: [] for k in TOPIC_KEYWORDS}

    for page_num in range(len(doc)):
        page      = doc[page_num]
        page_text = page.get_text("text")
        page_low  = page_text.lower()
        blocks    = page.get_text("dict")["blocks"]

        # Topic routing
        for topic, kws in TOPIC_KEYWORDS.items():
            if any(kw in page_low for kw in kws):
                topic_pages[topic].append({"page": page_num + 1, "text": page_text})

        md_lines.append(f"\n<!-- ── PAGE {page_num + 1} ── -->\n")

        for block in blocks:
            if block.get("type") != 0:
                continue
            for line in block.get("lines", []):
                spans = line.get("spans", [])
                text  = " ".join(s["text"] for s in spans).strip()
                if not text:
                    md_lines.append("\n")
                    continue

                max_size = max((s.get("size", 0) for s in spans), default=0)

                # Section heading
                sm = SECTION_RE.match(text)
                if sm and max_size >= 9:
                    depth  = sm.group(1).count('.')
                    prefix = '#' * min(depth + 2, 5)
                    md_lines.append(f"{prefix} {text}\n\n")
                    if depth == 0: current_h1 = text
                    else:          current_h2 = text
                    continue

                # Table caption
                tm = TABLE_RE.match(text)
                if tm:
                    md_lines.append(f"\n**Table {tm.group(1)}: {tm.group(2)}**\n\n")
                    table_catalog.append({"id": tm.group(1), "title": tm.group(2),
                                          "page": page_num + 1, "section": current_h2})
                    continue

                # Formula detection
                if EQ_CHARS.search(text) and 4 < len(text) < 400:
                    formula_id += 1
                    eq = {"id": f"EQ-{formula_id:04d}", "text": text,
                          "page": page_num + 1, "section": current_h2 or current_h1}
                    formula_catalog.append(eq)
                    md_lines.append(f"\n```math\n{text}\n```\n"
                                    f"<!-- {eq['id']} | page {page_num+1} | {eq['section']} -->\n\n")
                else:
                    md_lines.append(text + "\n")

    # ── Write full markdown ────────────────────────────────────────────────────
    with open(f"{output_dir}/{base_name}_full.md", "w", encoding="utf-8") as f:
        f.writelines(md_lines)

    # ── Write formula catalog ──────────────────────────────────────────────────
    with open(f"{output_dir}/formulas/formula_catalog.json", "w", encoding="utf-8") as f:
        json.dump(formula_catalog, f, indent=2, ensure_ascii=False)

    # ── Write human/AI readable formula reference ──────────────────────────────
    by_sec: dict = {}
    for eq in formula_catalog:
        by_sec.setdefault(eq["section"] or "General", []).append(eq)

    fm_lines = [f"# Formula Catalog — {base_name}\n\n",
                f"> **Total equations:** {len(formula_catalog)}\n\n---\n\n"]
    for sec, eqs in by_sec.items():
        fm_lines.append(f"## {sec}\n\n")
        for eq in eqs:
            fm_lines.append(f"### `{eq['id']}` (page {eq['page']})\n\n```\n{eq['text']}\n```\n\n")
        fm_lines.append("---\n\n")

    with open(f"{output_dir}/formulas/FORMULAS_EXTRACTED.md", "w", encoding="utf-8") as f:
        f.writelines(fm_lines)

    # ── Write topic section files ──────────────────────────────────────────────
    for topic, pages in topic_pages.items():
        if not pages:
            continue
        seen = set()
        unique = [p for p in pages if p["page"] not in seen and not seen.add(p["page"])]
        with open(f"{output_dir}/sections/{topic}.md", "w", encoding="utf-8") as f:
            f.write(f"# {topic.replace('_', ' ').title()}\n\n")
            f.write(f"> Pages: {sorted(seen)}\n\n---\n\n")
            for p in unique:
                f.write(f"## Page {p['page']}\n\n{p['text']}\n\n---\n\n")

    print(f"✓  Full markdown   → {output_dir}/{base_name}_full.md")
    print(f"✓  Formulas JSON   → {output_dir}/formulas/formula_catalog.json")
    print(f"✓  Formula catalog → {output_dir}/formulas/FORMULAS_EXTRACTED.md")
    for topic in topic_pages:
        if topic_pages[topic]:
            print(f"✓  Section file    → {output_dir}/sections/{topic}.md")
    print(f"\nTotal equations  : {len(formula_catalog)}")
    print(f"Total tables     : {len(table_catalog)}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Convert technical PDF to AI-readable Markdown")
    parser.add_argument("pdf", help="Path to the PDF file")
    parser.add_argument("--output-dir", default="knowledge_base", help="Output directory")
    args = parser.parse_args()
    extract_pdf(args.pdf, args.output_dir)
