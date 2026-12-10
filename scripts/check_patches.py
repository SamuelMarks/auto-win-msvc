"""Verify zero patch files, wepoll patch scripts, or PATCH_COMMAND hooks exist."""

import os
import re
import sys


def main() -> None:
    """Scan the repository and fail if any patch files or PATCH_COMMAND directives remain."""
    repo_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    errors = []
    checked = 0
    patch_cmd_re = re.compile(r"\bPATCH_COMMAND\b")

    for root, dirs, files in os.walk(repo_root):
        dirs[:] = [
            d
            for d in dirs
            if d != ".git" and not d.startswith("build") and d != "_deps"
        ]
        for f in files:
            full_path = os.path.join(root, f)
            checked += 1
            if f.endswith((".patch", ".diff")) or f.startswith("patch_wepoll"):
                errors.append(f"Forbidden patch artifact present: {full_path}")
            if f == "CMakeLists.txt" or f.endswith(".cmake"):
                with open(full_path, "r", encoding="utf-8", errors="ignore") as fh:
                    content = fh.read()
                if patch_cmd_re.search(content):
                    errors.append(f"Forbidden PATCH_COMMAND in CMake file: {full_path}")

    print(f"Checked {checked} repository files for zero-patch hygiene.")
    if errors:
        for err in errors:
            print(f"ERROR: {err}", file=sys.stderr)
        sys.exit(1)
    print("Zero patch files or PATCH_COMMAND hooks detected.")
    sys.exit(0)


if __name__ == "__main__":
    main()
