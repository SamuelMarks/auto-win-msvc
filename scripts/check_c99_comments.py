"""Verify zero C99-style single-line // comments exist in C headers and sources."""

import os
import sys


def discover_c_and_h_files(repo_root: str) -> list[str]:
    """Collect all non-build .c and .h files under repo_root."""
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
            if fname.endswith((".c", ".h")):
                found.append(os.path.join(root, fname))
    return found


def check_file(filepath: str) -> bool:
    """Scan filepath and return False if any C99 // comment appears outside literals."""
    try:
        with open(filepath, "r", encoding="utf-8") as handle:
            content = handle.read()
    except OSError as exc:
        print(f"Error reading {filepath}: {exc}")
        return False

    in_string = False
    in_char = False
    in_block = False
    escape = False
    i = 0
    while i < len(content):
        if escape:
            escape = False
            i += 1
            continue
        if content[i] == "\\":
            escape = True
            i += 1
            continue

        if not in_string and not in_char and not in_block:
            if content[i : i + 2] == "/*":
                in_block = True
                i += 2
                continue
            if content[i : i + 2] == "//":
                line_no = content[:i].count("\n") + 1
                print(f"{filepath}:{line_no}: C99-style comment `//` found.")
                return False
            if content[i] == '"':
                in_string = True
                i += 1
                continue
            if content[i] == "'":
                in_char = True
                i += 1
                continue
        elif in_block:
            if content[i : i + 2] == "*/":
                in_block = False
                i += 2
                continue
        elif in_string:
            if content[i] == '"':
                in_string = False
        elif content[i] == "'":
            in_char = False

        i += 1

    return True


def main() -> None:
    """Check CLI-supplied C/header files or scan the full repository."""
    targets = sys.argv[1:] if len(sys.argv) > 1 else discover_c_and_h_files(".")
    all_ok = True
    for fpath in targets:
        if not check_file(fpath):
            all_ok = False
    if len(sys.argv) <= 1:
        print(f"Checked {len(targets)} C/header files for C99 comments.")
    if not all_ok:
        sys.exit(1)


if __name__ == "__main__":
    main()
