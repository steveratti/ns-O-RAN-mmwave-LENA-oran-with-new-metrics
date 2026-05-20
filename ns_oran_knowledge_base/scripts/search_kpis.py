#!/usr/bin/env python3
"""
search_kpis.py — Search the NS-O-RAN KPI database.

Usage:
    python3 search_kpis.py "throughput"
    python3 search_kpis.py "sinr" --category L1M
    python3 search_kpis.py --category DRB
    python3 search_kpis.py --granularity ue
    python3 search_kpis.py --interface DU
    python3 search_kpis.py --all
    python3 search_kpis.py --list-tags "sinr"   ← show exact InfluxDB tag names
"""

import json
import sys
import argparse
from pathlib import Path

DB = Path(__file__).parent.parent / "kpi" / "kpi_database.json"


def search(query=None, category=None, granularity=None, interface=None,
           show_all=False, list_tags=False):
    with open(DB) as f:
        kpis = json.load(f)

    results = kpis

    if category:
        results = [k for k in results if k["category"].lower() == category.lower()]
    if granularity:
        results = [k for k in results if granularity.lower() in k.get("granularity", [])]
    if interface:
        results = [k for k in results if (k.get("interface") or "").lower() == interface.lower()]
    if query and not show_all:
        q = query.lower()
        results = [k for k in results
                   if q in k["id"].lower()
                   or q in k["description"].lower()
                   or q in k.get("subcategory", "").lower()
                   or q in k.get("unit", "").lower()
                   or q in (k.get("formula") or "").lower()]

    print(f"\n{'═'*72}")
    print(f"  NS-O-RAN KPI Search")
    print(f"  Query: {query or '(all)'}  |  Category: {category or 'any'}  |  Results: {len(results)}")
    print(f"{'═'*72}\n")

    if list_tags:
        print("  InfluxDB tag patterns:\n")
        for k in results:
            print(f"  {k['id']}")
            print(f"    {k['influxdb_tag_pattern']}")
            print()
        return

    for k in results:
        print(f"  ┌─ [{k['category']}] {k['id']}")
        print(f"  │  {k['description']}")
        print(f"  │  Unit: {k['unit']}  |  Granularity: {', '.join(k.get('granularity',[]))}  |  Interface: {k.get('interface','—')}")
        if k.get("formula"):
            print(f"  │  Formula: {k['formula']}")
        if k.get("influxdb_tag_pattern"):
            print(f"  │  Tag: {k['influxdb_tag_pattern']}")
        if k.get("3gpp_ref"):
            print(f"  │  3GPP ref: {k['3gpp_ref']}")
        print()

    if not results:
        print("  No KPIs found.\n")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Search NS-O-RAN KPI catalog")
    parser.add_argument("query",        nargs="?",  help="Search term")
    parser.add_argument("--category",  "-c",       help="Filter by category (CARR|DRB|L1M|L3|QosFlow|RRU|TB|PDCP|Meta)")
    parser.add_argument("--granularity","-g",      help="Filter by granularity (ue|cell)")
    parser.add_argument("--interface", "-i",       help="Filter by interface (DU|UP|CP)")
    parser.add_argument("--all",       "-a", action="store_true", dest="show_all", help="Show all KPIs")
    parser.add_argument("--list-tags", "-t", action="store_true", dest="list_tags", help="Show InfluxDB tag patterns only")
    args = parser.parse_args()

    if not any([args.query, args.category, args.granularity, args.interface, args.show_all]):
        parser.print_help()
        sys.exit(0)

    search(args.query, args.category, args.granularity, args.interface,
           args.show_all, args.list_tags)
