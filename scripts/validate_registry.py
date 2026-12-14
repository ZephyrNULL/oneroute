#!/usr/bin/env python3
"""Validate the OmniAgent provider registry and count entries."""

import json
import sys
from pathlib import Path

REQUIRED_FIELDS = ["id", "display_name", "base_url", "auth", "api_format", "pricing_tier"]
VALID_AUTH = {"bearer", "header", "query", "none", "oauth"}
VALID_FORMAT = {"openai-compatible", "anthropic", "gemini", "cohere", "ollama", "azure-openai", "bedrock", "custom"}
VALID_TIER = {"free", "freemium", "paid", "local"}
VALID_SENSITIVITY = {"local-only", "trusted", "any"}
VALID_CAPS = {"chat", "vision", "tools", "embeddings", "streaming", "json-mode"}


def validate_entry(entry, filepath):
    errors = []
    for f in REQUIRED_FIELDS:
        if f not in entry:
            errors.append(f"missing required field: {f}")
    if "auth" in entry and entry["auth"] not in VALID_AUTH:
        errors.append(f"invalid auth: {entry['auth']}")
    if "api_format" in entry and entry["api_format"] not in VALID_FORMAT:
        errors.append(f"invalid api_format: {entry['api_format']}")
    if "pricing_tier" in entry and entry["pricing_tier"] not in VALID_TIER:
        errors.append(f"invalid pricing_tier: {entry['pricing_tier']}")
    if "data_sensitivity" in entry and entry["data_sensitivity"] not in VALID_SENSITIVITY:
        errors.append(f"invalid data_sensitivity: {entry['data_sensitivity']}")
    if "capabilities" in entry:
        for c in entry["capabilities"]:
            if c not in VALID_CAPS:
                errors.append(f"invalid capability: {c}")
    # Must have at least one model source
    if not entry.get("models") and not entry.get("static_models") and not entry.get("models_endpoint"):
        errors.append("no model source defined")
    return errors


def main():
    registry_dir = Path("providers")
    if not registry_dir.exists():
        print(f"Directory {registry_dir} not found", file=sys.stderr)
        sys.exit(1)

    total = 0
    errors = 0
    for jf in sorted(registry_dir.glob("*.json")):
        try:
            with open(jf) as f:
                data = json.load(f)
        except Exception as e:
            print(f"{jf}: JSON parse error: {e}", file=sys.stderr)
            errors += 1
            continue

        entries = data if isinstance(data, list) else [data]
        for entry in entries:
            total += 1
            entry_errors = validate_entry(entry, jf)
            if entry_errors:
                errors += 1
                print(f"{jf}: {entry.get('id', '?')}: {'; '.join(entry_errors)}", file=sys.stderr)

    print(f"Validated {total} provider entries, {errors} errors")
    if errors:
        sys.exit(1)


if __name__ == "__main__":
    main()
