#!/usr/bin/env python3
"""
setup_vscode_workspace.py — Create a VS Code workspace file that links
the knowledge base, NS-O-RAN source, and FlexRIC into a single workspace.

Usage:
    python3 setup_vscode_workspace.py \
        --ns3-path ~/ns-o-ran \
        --flexric-path ~/flexric \
        --kb-path ~/ns_oran_knowledge_base \
        --output ~/nso_ran_project.code-workspace

Then open VS Code:  code ~/nso_ran_project.code-workspace
"""

import json
import argparse
import os
from pathlib import Path


def create_workspace(ns3_path: str, flexric_path: str, kb_path: str, output: str):
    workspace = {
        "folders": [
            {
                "name": "📖 3GPP Knowledge Base",
                "path": str(Path(kb_path).expanduser().resolve())
            },
            {
                "name": "📡 NS-O-RAN (NS-3)",
                "path": str(Path(ns3_path).expanduser().resolve())
            },
            {
                "name": "🧠 FlexRIC",
                "path": str(Path(flexric_path).expanduser().resolve())
            }
        ],
        "settings": {
            "editor.rulers": [100],
            "editor.tabSize": 2,
            "files.associations": {
                "*.md": "markdown",
                "*.h": "cpp",
                "*.cc": "cpp",
                "*.c": "c"
            },
            "search.exclude": {
                "**/build/**": True,
                "**/cmake-build*/**": True,
                "**/.git/**": True
            },
            # Gemini Code Assist: include knowledge base in context
            "cloudcode.duet.projectContext": True,
            "cloudcode.duet.codebaseAwareness": True,
            "files.watcherExclude": {
                "**/build/**": True
            },
            # Open GEMINI.md on workspace load
            "workbench.startupEditor": "none"
        },
        "extensions": {
            "recommendations": [
                "googlecloudtools.cloudcode",      # Gemini Code Assist
                "ms-vscode.cpptools",              # C/C++ IntelliSense
                "ms-vscode.cmake-tools",           # CMake support
                "yzhang.markdown-all-in-one",      # Markdown preview
                "bierner.markdown-mermaid",        # Diagram support in MD
                "formulahendry.code-runner",       # Run Python scripts inline
                "ms-python.python"                 # Python (for scripts)
            ]
        },
        "launch": {
            "version": "0.2.0",
            "configurations": [
                {
                    "name": "Search Formulas",
                    "type": "python",
                    "request": "launch",
                    "program": str(Path(kb_path).expanduser().resolve() / "scripts/search_formulas.py"),
                    "args": ["${input:searchQuery}"],
                    "console": "integratedTerminal"
                }
            ],
            "inputs": [
                {
                    "id": "searchQuery",
                    "type": "promptString",
                    "description": "Formula search term (e.g. 'path loss urban')"
                }
            ]
        },
        "tasks": {
            "version": "2.0.0",
            "tasks": [
                {
                    "label": "🔍 Search Formulas",
                    "type": "shell",
                    "command": f"python3 {kb_path}/scripts/search_formulas.py \"${{input:formulaQuery}}\"",
                    "presentation": {"reveal": "always", "panel": "shared"},
                    "inputs": [
                        {
                            "id": "formulaQuery",
                            "type": "promptString",
                            "description": "Search term"
                        }
                    ]
                },
                {
                    "label": "📄 Convert New PDF",
                    "type": "shell",
                    "command": f"python3 {kb_path}/scripts/extract_pdf.py \"${{input:pdfPath}}\" --output-dir {kb_path}",
                    "presentation": {"reveal": "always", "panel": "shared"},
                    "inputs": [
                        {
                            "id": "pdfPath",
                            "type": "promptString",
                            "description": "Path to PDF file"
                        }
                    ]
                },
                {
                    "label": "🏷️ Annotate C++ File",
                    "type": "shell",
                    "command": f"python3 {kb_path}/scripts/annotate_cpp.py \"${{file}}\" --dry-run",
                    "presentation": {"reveal": "always", "panel": "shared"}
                },
                {
                    "label": "🏗️ Build NS-3",
                    "type": "shell",
                    "command": "./ns3 build",
                    "options": {"cwd": str(Path(ns3_path).expanduser().resolve())},
                    "group": {"kind": "build", "isDefault": True},
                    "presentation": {"reveal": "always", "panel": "dedicated"}
                }
            ]
        }
    }

    out_path = Path(output).expanduser().resolve()
    with open(out_path, "w") as f:
        json.dump(workspace, f, indent=2)
    print(f"✓ VS Code workspace file created: {out_path}")
    print(f"\nTo open: code \"{out_path}\"")
    print("\nFolders included:")
    for folder in workspace["folders"]:
        print(f"  {folder['name']:35} → {folder['path']}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Create VS Code multi-root workspace")
    parser.add_argument("--ns3-path",     default="~/ns-o-ran",             help="NS-3/NS-O-RAN root")
    parser.add_argument("--flexric-path", default="~/flexric",              help="FlexRIC root")
    parser.add_argument("--kb-path",      default="~/ns_oran_knowledge_base", help="Knowledge base root")
    parser.add_argument("--output",       default="~/nso_ran_project.code-workspace", help="Output .code-workspace file")
    args = parser.parse_args()

    create_workspace(args.ns3_path, args.flexric_path, args.kb_path, args.output)
