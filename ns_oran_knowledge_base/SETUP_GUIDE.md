# Complete Setup Guide
# Using 3GPP TR 38.901 with Gemini Code Assist in NS-O-RAN / FlexRIC

---

## What's in This Knowledge Base

```
ns_oran_knowledge_base/
├── GEMINI.md                        ← PRIMARY CONTEXT FILE — always open in VS Code
├── SETUP_GUIDE.md                   ← This file
├── 3GPP_TR38901_full.md             ← Full spec as Markdown (241 KB)
├── formulas/
│   ├── FORMULAS_EXTRACTED.md        ← All 375 equations, searchable
│   └── formula_catalog.json         ← Machine-readable equation database
├── sections/                        ← Split by topic for focused context
│   ├── pathloss.md                  ← Path loss formulas (UMa, UMi, RMa, InH)
│   ├── fast_fading.md               ← Fast fading channel model steps
│   ├── antenna.md                   ← Antenna pattern & polarization
│   ├── channel_coefficients.md      ← Channel coefficient generation
│   ├── cdl_tdl.md                   ← CDL/TDL link-level models
│   ├── los_probability.md           ← LOS/NLOS probability
│   ├── delay_spread.md              ← Delay & angular spread
│   ├── coordinate_system.md         ← LCS↔GCS transformation
│   └── oxygen_absorption.md         ← High-frequency absorption
├── code_context/
│   ├── ns3_channel_files.md         ← NS-3 file map + formula cross-refs
│   └── flexric_kpi_files.md         ← FlexRIC xApp file map + examples
└── scripts/
    ├── extract_pdf.py               ← Convert any new PDF to Markdown
    ├── search_formulas.py           ← CLI formula search
    ├── annotate_cpp.py              ← Add 3GPP comments to C++ files
    └── setup_vscode_workspace.py    ← Create VS Code multi-root workspace
```

---

## Step 1 — Install Dependencies

In your WSL/Ubuntu terminal:

```bash
# Python PDF extraction library
pip install pymupdf

# Optional: better equation rendering in terminal
pip install rich
```

---

## Step 2 — Copy Knowledge Base to Your Project

```bash
# Copy the knowledge base next to your NS-O-RAN and FlexRIC folders
cp -r ns_oran_knowledge_base ~/ns_oran_knowledge_base

# Verify
ls ~/ns_oran_knowledge_base
```

---

## Step 3 — Create the VS Code Multi-Root Workspace

This links your knowledge base, NS-O-RAN, and FlexRIC into one VS Code window.

```bash
cd ~/ns_oran_knowledge_base/scripts

python3 setup_vscode_workspace.py \
  --ns3-path ~/ns-o-ran \
  --flexric-path ~/flexric \
  --kb-path ~/ns_oran_knowledge_base \
  --output ~/nso_ran_project.code-workspace

# Open in VS Code
code ~/nso_ran_project.code-workspace
```

> **Adjust the paths** to match where your NS-O-RAN and FlexRIC are installed.
> Common paths: `~/ns3-mmwave-oran`, `~/openairinterface5g`, `~/osc-flexric`

---

## Step 4 — Enable Gemini Code Assist

1. In VS Code, open **Extensions** (Ctrl+Shift+X)
2. Search for **"Gemini Code Assist"** → Install
3. Sign in with your Google account
4. The extension will index all files in your workspace automatically

---

## Step 5 — Set Up Context for Gemini

The most important step: **always keep GEMINI.md open** in VS Code.

Gemini Code Assist reads open files as context. When GEMINI.md is open,
every prompt automatically has access to:
- All critical formulas with exact references
- File maps for NS-3 and FlexRIC
- Section references and page numbers

```bash
# Open the workspace and pin GEMINI.md
code ~/nso_ran_project.code-workspace
# Then open GEMINI.md and right-click the tab → "Pin"
```

---

## Step 6 — Add 3GPP Annotations to Your C++ Files (Optional)

This script scans your NS-3 source files and inserts reference comments
next to formula implementations, making Gemini's context even richer:

```bash
# Preview what would be annotated (dry run first)
python3 ~/ns_oran_knowledge_base/scripts/annotate_cpp.py \
  ~/ns-o-ran/src/spectrum/model/three-gpp-propagation-loss-model.cc \
  --dry-run

# Apply the annotations
python3 ~/ns_oran_knowledge_base/scripts/annotate_cpp.py \
  ~/ns-o-ran/src/spectrum/model/three-gpp-propagation-loss-model.cc

python3 ~/ns_oran_knowledge_base/scripts/annotate_cpp.py \
  ~/ns-o-ran/src/spectrum/model/three-gpp-channel-model.cc
```

---

## Step 7 — Convert Additional PDFs

When you have another spec PDF (e.g., TR 38.211, TR 38.214):

```bash
python3 ~/ns_oran_knowledge_base/scripts/extract_pdf.py \
  ~/Downloads/tr_38214.pdf \
  --output-dir ~/ns_oran_knowledge_base
```

This produces the same structure: full markdown, formula catalog, and topic sections.

---

## Recommended File Formats — Answer to Your Question

| Format | Best For | Gemini Reads It? |
|--------|----------|-----------------|
| **Markdown (.md)** | Full spec, formulas, guides | ✅ Best |
| **JSON (.json)** | Formula catalog, parameter tables | ✅ Best |
| **Plain text (.txt)** | Simple extraction fallback | ✅ Good |
| **LaTeX (.tex)** | Equations only | ⚠️ Readable but verbose |
| **PDF** | Original source only | ❌ Not directly |

**Recommendation: Markdown for everything.** It renders in VS Code, Gemini reads it
natively, and equations display cleanly using fenced code blocks.

---

## Recommended Folder Structure

```
~/
├── ns_oran_knowledge_base/          ← This package (AI context)
│   ├── GEMINI.md
│   ├── formulas/
│   ├── sections/
│   └── scripts/
├── ns-o-ran/                        ← NS-3 + NS-O-RAN source
│   ├── src/spectrum/model/
│   │   ├── three-gpp-channel-model.cc
│   │   └── three-gpp-propagation-loss-model.cc
│   └── contrib/nr/model/
├── flexric/                         ← FlexRIC source
│   ├── src/sm/kpm_sm/
│   └── examples/xApp/c/
└── nso_ran_project.code-workspace   ← VS Code workspace (links all above)
```

---

## Effective Gemini Prompt Patterns

### Pattern 1: Formula Verification
```
GEMINI.md is open. Look at three-gpp-propagation-loss-model.cc.
Compare the UMa LOS path loss implementation with the formula
on page 24-26 of sections/pathloss.md.
Tell me if there are any differences and show a corrected diff.
```

### Pattern 2: Implement a Formula
```
Read sections/pathloss.md. The UMi-Street Canyon NLOS path loss formula is:
  PL = 36.7 + 30·log10(d_3D) + 18.5·log10(f_c)   [Table 7.4-1]

Find where this is implemented in three-gpp-propagation-loss-model.cc
and verify the coefficients match exactly (36.7, 30.0, 18.5).
```

### Pattern 3: KPI / xApp Logic
```
GEMINI.md is open. In flexric_kpi_files.md I need to add path-loss-based
distance estimation to the KPM xApp.

Using EQ-0041 from formulas/FORMULAS_EXTRACTED.md (UMa LOS):
  d_3D = 10^((RSRP_ref - RSRP) / 22.0)   [rearranged from TR38.901 §7.4.1]

Modify xapp_kpm_moni.c to compute and log this per UE.
Show the change as a unified diff.
```

### Pattern 4: Scheduler Modification
```
GEMINI.md is open. I want to modify the NR MAC scheduler in NS-O-RAN.

According to sections/delay_spread.md (TR 38.901 §7.5 Table 7.5-6),
UMa NLOS has a higher delay spread than LOS:
  μ_lgDS(NLOS) = -6.44 + 0.39·log10(1+fc)   vs   -7.03 (LOS)

In nr-mac-scheduler-ofdma.cc, find the channel quality calculation.
Add logic that reduces the allocated MCS by 1 step when the estimated
delay spread exceeds 100ns (NLOS condition).
Show the implementation.
```

### Pattern 5: Cross-referencing multiple files
```
I have GEMINI.md, sections/channel_coefficients.md, and
code_context/ns3_channel_files.md open.

Trace how Step 11 of TR 38.901 Section 7.5 (channel coefficient generation)
is implemented across three-gpp-channel-model.cc and
three-gpp-propagation-loss-model.cc.
Identify any missing or incorrect terms.
```

---

## Formula Search from Terminal

```bash
# Search by keyword
python3 ~/ns_oran_knowledge_base/scripts/search_formulas.py "path loss"
python3 ~/ns_oran_knowledge_base/scripts/search_formulas.py "delay spread"
python3 ~/ns_oran_knowledge_base/scripts/search_formulas.py "oxygen"

# Search by section
python3 ~/ns_oran_knowledge_base/scripts/search_formulas.py --section "7.4"

# Search by page number
python3 ~/ns_oran_knowledge_base/scripts/search_formulas.py --page 35

# Show all formulas
python3 ~/ns_oran_knowledge_base/scripts/search_formulas.py --all | less
```

---

## Troubleshooting

**Gemini doesn't seem to know about the spec:**
→ Make sure `GEMINI.md` is open in VS Code (not just in the file explorer)
→ Also open the relevant section file (e.g. `sections/pathloss.md`)
→ Gemini reads open editor tabs as context

**Formula extraction looks wrong (garbled characters):**
→ The PDF uses embedded fonts; mathematical symbols may not extract perfectly
→ Use `formulas/FORMULAS_EXTRACTED.md` and correct any garbled symbols manually
→ For critical formulas, always cross-check with the original PDF

**NS-3 paths don't match:**
→ Update `code_context/ns3_channel_files.md` with your actual file paths
→ Common variations: `ns-3-dev/`, `ns3/`, `ns-o-ran/`, `ns3-mmwave-oran/`

**Gemini suggests wrong formula coefficients:**
→ Include the exact section file in your prompt context
→ Quote the formula explicitly in the prompt using the EQ-XXXX reference
→ Ask Gemini to "verify dimensionally" before writing code
