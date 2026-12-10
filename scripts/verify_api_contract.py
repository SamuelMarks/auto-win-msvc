"""Verify public C headers declare all symbols required by JSON API contracts."""

from __future__ import annotations

import json
import os
import re
import sys


def find_header(repo_root: str, header_name: str) -> str | None:
    """Locate header_name inside any module include/ directory under repo_root."""
    for root, _dirs, files in os.walk(repo_root):
        if "include" in root.split(os.sep):
            for fname in files:
                full_path = os.path.join(root, fname)
                if (
                    full_path.replace("\\", "/").endswith("/" + header_name)
                    or fname == header_name
                ):
                    return full_path
    return None


def verify_contract(repo_root: str, json_spec_path: str) -> bool:
    """Validate that every symbol in json_spec_path appears in its target header."""
    try:
        with open(json_spec_path, "r", encoding="utf-8") as handle:
            spec: dict[str, dict[str, object]] = json.load(handle)
    except (OSError, ValueError) as exc:
        print(f"Failed to read {json_spec_path}: {exc}")
        return False

    all_ok = True

    for header_name, symbols in spec.items():
        header_path = find_header(repo_root, header_name)
        if not header_path:
            print(f"Error: Header {header_name} not found in the repository.")
            all_ok = False
            continue

        with open(header_path, "r", encoding="utf-8") as handle:
            content = handle.read()

        for symbol in symbols:
            if not re.search(r"\b" + re.escape(symbol) + r"\b", content):
                print(f"Error: Symbol '{symbol}' not found in {header_path}")
                all_ok = False

    return all_ok


def main() -> None:
    """Verify every specs/*.json contract passed on the command line."""
    all_ok = True
    repo_root = "."
    for arg in sys.argv[1:]:
        if (
            arg.endswith(".json")
            and "specs" in arg.split(os.sep)
            and not verify_contract(repo_root, arg)
        ):
            all_ok = False
    if not all_ok:
        sys.exit(1)


if __name__ == "__main__":
    main()
