"""Verify C++ extern guards, clang-format pairing, upstream provenance, and ABI tags."""

from __future__ import annotations

import os
import re
import sys

from scripts import header_metadata


def discover_header_files(repo_root: str) -> list[str]:
    """Collect all non-build .h header files under repo_root."""
    found: list[str] = []
    for root, dirs, files in os.walk(repo_root):
        dirs[:] = [
            d
            for d in dirs
            if not d.startswith("build")
            and d not in ("downstream_test", "_deps", "rewritten_src", "valkey_src")
            and not d.startswith(".")
        ]
        for fname in sorted(files):
            if fname.endswith(".h"):
                found.append(os.path.join(root, fname))
    return found


def check_file(filepath: str) -> bool:
    """Validate extern C guards, clang-format blocks, provenance, and ABI tags in filepath."""
    try:
        with open(filepath, "r", encoding="utf-8") as handle:
            content = handle.read()
    except OSError as exc:
        print(f"Error reading {filepath}: {exc}")
        return False

    ok = True

    if filepath.endswith(".h"):
        cplusplus_blocks = len(re.findall(r"#ifdef\s+__cplusplus", content))
        if cplusplus_blocks != 2:
            print(
                f"{filepath}: Found {cplusplus_blocks} `#ifdef __cplusplus` blocks. "
                "Expected exactly 2 (one opening, one closing)."
            )
            ok = False

        if header_metadata.parse_upstream_reference(content) is None:
            print(
                f"{filepath}: Missing top-of-header "
                "`/* UPSTREAM_REFERENCE: <Ecosystem> | <Version> | <Header> */` comment."
            )
            ok = False

    for category, _ in header_metadata.ABI_MARKER_RE.findall(content):
        if category.strip() not in header_metadata.ALLOWED_ABI_CATEGORIES:
            print(
                f"{filepath}: Invalid ABI_INCOMPATIBLE category '{category}'. "
                f"Allowed: {sorted(header_metadata.ALLOWED_ABI_CATEGORIES)}"
            )
            ok = False

    clang_format_off = content.count("/* clang-format off */")
    clang_format_on = content.count("/* clang-format on */")

    if clang_format_off > 1 or clang_format_on > 1:
        print(
            f"{filepath}: Found {clang_format_off} `/* clang-format off */` blocks. "
            "Expected maximum 1."
        )
        ok = False

    if clang_format_off != clang_format_on:
        print(
            f"{filepath}: Mismatched `/* clang-format off */` ({clang_format_off}) "
            f"and `/* clang-format on */` ({clang_format_on}) blocks."
        )
        ok = False

    if filepath.endswith((".h", ".c")):
        for param_err in header_metadata.validate_file_param_hygiene(filepath, content):
            print(param_err)
            ok = False

    return ok


def main() -> None:
    """Check CLI-supplied files or scan all repository header files and .h/.c parameter parity."""
    targets = sys.argv[1:] if len(sys.argv) > 1 else discover_header_files(".")
    all_ok = True
    for fpath in targets:
        if not check_file(fpath):
            all_ok = False
    if len(sys.argv) <= 1:
        for parity_err in header_metadata.validate_repo_h_c_param_parity("."):
            print(parity_err)
            all_ok = False
        print(f"Checked {len(targets)} header files for guard hygiene.")
    if not all_ok:
        sys.exit(1)


if __name__ == "__main__":
    main()
