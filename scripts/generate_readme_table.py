#!/usr/bin/env python3
"""Generate the supported-provider table for README.md from the registry."""

import json
import sys
from pathlib import Path

REGISTRY_DIR = Path("providers")
README_PATH = Path("README.md")

TIER_LABEL = {
    "free": "Free",
    "freemium": "Freemium",
    "paid": "Paid",
    "local": "Local",
    "unknown": "Unknown",
}

MARKER_START = "<!-- PROVIDER_TABLE_START -->"
MARKER_END = "<!-- PROVIDER_TABLE_END -->"


def load_entries():
    entries = []
    for jf in sorted(REGISTRY_DIR.glob("*.json")):
        with open(jf, encoding="utf-8") as f:
            data = json.load(f)
        if isinstance(data, list):
            entries.extend(data)
        else:
            entries.append(data)
    return entries


def generate_table(entries):
    lines = []
    lines.append("| ID | Name | Format | Tier | Capabilities | Verified |")
    lines.append("|---|---|---|---|---|---|")
    for e in sorted(entries, key=lambda x: x.get("id", "")):
        tier = e.get("pricing_tier", "unknown")
        tier_label = TIER_LABEL.get(tier, tier)
        caps = ", ".join(e.get("capabilities", []))
        verified = "yes" if e.get("verified") else "no"
        lines.append(
            f"| `{e.get('id','')}` | {e.get('display_name','')} | "
            f"{e.get('api_format','')} | {tier_label} | {caps} | {verified} |"
        )
    return "\n".join(lines)


def update_readme(table_md, entry_count):
    content = README_PATH.read_text(encoding="utf-8")
    if MARKER_START not in content or MARKER_END not in content:
        print("Provider table markers not found in README.md", file=sys.stderr)
        sys.exit(1)
    before = content.split(MARKER_START)[0]
    after = content.split(MARKER_END)[1]
    new_content = (
        before + MARKER_START + "\n" + table_md + "\n" + MARKER_END + after
    )
    README_PATH.write_text(new_content, encoding="utf-8")
    print(f"README.md updated with {entry_count} providers")


def main():
    entries = load_entries()
    table_md = generate_table(entries)
    update_readme(table_md, len(entries))


if __name__ == "__main__":
    main()
