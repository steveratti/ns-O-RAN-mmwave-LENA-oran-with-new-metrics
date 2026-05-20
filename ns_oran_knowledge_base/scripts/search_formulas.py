#!/usr/bin/env python3
"""
search_formulas.py — CLI tool to search the formula catalog.

Usage:
    python3 search_formulas.py "pathloss"
    python3 search_formulas.py "delay spread" --section "7.4"
    python3 search_formulas.py --page 35

This is designed so Gemini Code Assist can be prompted:
  "Run search_formulas.py 'path loss urban' and show me the results,
   then find where this formula is used in the NS-O-RAN channel model."
"""

import json
import sys
import re
import argparse
from pathlib import Path

CATALOG = Path(__file__).parent.parent / "formulas" / "formula_catalog.json"


def search(query: str = None, section_filter: str = None,
           page_filter: int = None, show_all: bool = False):
    with open(CATALOG, encoding="utf-8") as f:
        formulas = json.load(f)

    results = formulas

    if page_filter is not None:
        results = [eq for eq in results if eq["page"] == page_filter]

    if section_filter:
        results = [eq for eq in results if section_filter.lower() in eq["section"].lower()]

    if query and not show_all:
        q = query.lower()
        results = [eq for eq in results
                   if q in eq["text"].lower() or q in eq["section"].lower()]

    print(f"\n{'─'*70}")
    print(f"  Formula Search — 3GPP TR 38.901")
    print(f"  Query: {query or '(all)'}  |  Results: {len(results)}")
    print(f"{'─'*70}\n")

    for eq in results:
        print(f"  [{eq['id']}]  Page {eq['page']}  |  {eq['section']}")
        print(f"  {eq['text']}")
        print()

    if not results:
        print("  No results found.\n")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Search extracted formula catalog")
    parser.add_argument("query", nargs="?", help="Search term")
    parser.add_argument("--section", help="Filter by section number or name")
    parser.add_argument("--page", type=int, help="Filter by page number")
    parser.add_argument("--all", action="store_true", dest="show_all", help="Show all formulas")
    args = parser.parse_args()

    if not any([args.query, args.section, args.page, args.show_all]):
        parser.print_help()
        sys.exit(0)

    search(args.query, args.section, args.page, args.show_all)
