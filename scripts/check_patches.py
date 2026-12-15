"""Verify zero patch files, PATCH_COMMAND hooks, or CMake C-source string(REPLACE) mutations exist."""

import os
import re
import sys

_BRACKET_COMMENT_RE = re.compile(r"#\[(=*)\[.*?#\]\1\]", re.DOTALL)
_LINE_COMMENT_RE = re.compile(r"(?m)^\s*#.*$")


def strip_cmake_comments(text: str) -> str:
    """Remove CMake bracket comments and full-line comments before directive scanning."""
    no_brackets = _BRACKET_COMMENT_RE.sub("", text)
    return _LINE_COMMENT_RE.sub("", no_brackets)


def main() -> None:
    """Scan the repository and fail if patch files, PATCH_COMMAND, or CMake C-source string(REPLACE) remain."""
    repo_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    cmake_dir = os.path.join(repo_root, "cmake")
    errors = []
    checked = 0
    patch_cmd_re = re.compile(r"\bPATCH_COMMAND\b")
    cmake_str_replace_re = re.compile(
        r"\bstring\s*\(\s*(?:REGEX\s+)?REPLACE\b", re.IGNORECASE
    )

    for root, dirs, files in os.walk(repo_root):
        dirs[:] = [
            d
            for d in dirs
            if d
            not in (".git", "_deps", "downstream_test", "rewritten_src", "valkey_src")
            and not d.startswith("build")
        ]
        in_cmake_dir = root == cmake_dir or root.startswith(cmake_dir + os.sep)
        for f in files:
            full_path = os.path.join(root, f)
            checked += 1
            if f.endswith((".patch", ".diff")) or f.startswith("patch_wepoll"):
                errors.append(f"Forbidden patch artifact present: {full_path}")
            if f == "CMakeLists.txt" or f.endswith(".cmake"):
                with open(full_path, "r", encoding="utf-8", errors="ignore") as fh:
                    content = strip_cmake_comments(fh.read())
                if patch_cmd_re.search(content):
                    errors.append(f"Forbidden PATCH_COMMAND in CMake file: {full_path}")
                if (
                    in_cmake_dir
                    and f.endswith(".cmake")
                    and cmake_str_replace_re.search(content)
                ):
                    errors.append(
                        f"Forbidden string(REPLACE/REGEX REPLACE) on C/header sources in cmake module: {full_path}"
                    )

    print(f"Checked {checked} repository files for zero-patch hygiene.")
    if errors:
        for err in errors:
            print(f"ERROR: {err}", file=sys.stderr)
        sys.exit(1)
    print("Zero patch files or PATCH_COMMAND hooks detected.")
    sys.exit(0)


if __name__ == "__main__":
    main()
