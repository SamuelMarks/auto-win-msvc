"""Verify public C headers declare all symbols required by JSON API contracts."""

from __future__ import annotations

import glob
import json
import os
import re
import sys

from scripts import header_metadata


def find_header(repo_root: str, header_name: str) -> str | None:
    """Locate header_name inside any module include/ directory under repo_root."""
    norm_target = "/include/" + header_name.replace("\\", "/")
    for root, dirs, files in os.walk(repo_root):
        dirs[:] = sorted(d for d in dirs if not header_metadata.is_skipped_dir(d))
        if "include" in root.split(os.sep):
            for fname in sorted(files):
                full_path = os.path.join(root, fname)
                if full_path.replace("\\", "/").endswith(norm_target):
                    return full_path
    return None


def discover_public_headers(repo_root: str) -> set[str]:
    """Return all non-internal public header relative paths under include/ and */include/**."""
    public_headers: set[str] = set()
    for inc_dir in header_metadata.discover_include_dirs(repo_root):
        for root, _, files in os.walk(inc_dir):
            for fname in sorted(files):
                if fname.endswith(".h"):
                    rel = os.path.relpath(os.path.join(root, fname), inc_dir).replace(
                        "\\", "/"
                    )
                    if not header_metadata.is_internal_module_header(rel):
                        public_headers.add(rel)
    return public_headers


def verify_public_header_completeness(repo_root: str, spec_paths: list[str]) -> bool:
    """Ensure every non-internal public header in repo_root is covered by spec_paths."""
    covered: set[str] = set()
    for spec_path in spec_paths:
        try:
            with open(spec_path, "r", encoding="utf-8") as handle:
                spec_obj = json.load(handle)
        except (OSError, ValueError):
            continue
        if isinstance(spec_obj, dict):
            covered.update(str(k) for k in spec_obj)

    uncovered = sorted(discover_public_headers(repo_root) - covered)
    for hdr in uncovered:
        print(
            f"Error: Public header <{hdr}> is not covered by any specs/*.json contract."
        )
    return not uncovered


def _read_header_closure(repo_root: str, header_path: str) -> str:
    """Read header_path plus any transitively included in-repo headers."""
    if not os.path.isfile(header_path):
        return ""
    inc_dirs = header_metadata.discover_include_dirs(repo_root)
    return header_metadata.read_repo_header_closure(inc_dirs, header_path)


def _extract_struct_symbol(struct_key: str) -> str:
    """Extract the bare identifier from a struct tag ('struct foo') or typedef name."""
    return struct_key.strip().split()[-1]


def _collect_required_symbols(symbols: dict[str, object]) -> list[str]:
    """Collect function, struct, and typedef names declared in a header spec dictionary."""
    names = [
        sym for sym in symbols if not (sym.startswith("__") and sym.endswith("__"))
    ]
    structs_obj = symbols.get("__structs__")
    if isinstance(structs_obj, dict):
        for skey in structs_obj:
            names.append(_extract_struct_symbol(str(skey)))
    typedefs_obj = symbols.get("__typedefs__")
    if isinstance(typedefs_obj, dict):
        for tkey in typedefs_obj:
            names.append(str(tkey))
    return names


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

        content = _read_header_closure(repo_root, header_path)
        for symbol in _collect_required_symbols(symbols):
            if not re.search(r"\b" + re.escape(symbol) + r"\b", content):
                print(f"Error: Symbol '{symbol}' not found in {header_path}")
                all_ok = False

    return all_ok


def main() -> None:
    """Verify specs/*.json contracts passed on the command line (or all specs + completeness if omitted)."""
    all_ok = True
    repo_root = "."
    raw_args = sys.argv[1:]
    if not raw_args:
        spec_args = sorted(glob.glob(os.path.join(repo_root, "specs", "*.json")))
    else:
        spec_args = [
            arg
            for arg in raw_args
            if arg.endswith(".json") and "specs" in arg.replace("\\", "/").split("/")
        ]
    for arg in spec_args:
        if not verify_contract(repo_root, arg):
            all_ok = False
    if not raw_args and not verify_public_header_completeness(repo_root, spec_args):
        all_ok = False
    if not all_ok:
        sys.exit(1)


if __name__ == "__main__":
    main()
