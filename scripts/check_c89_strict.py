"""Verify strict ISO C89/C90 syntax across repository C translation units."""

import os
import subprocess
import sys


def discover_c_files(repo_root: str) -> list[str]:
    """Collect all non-build C source files under repo_root."""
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
            if fname.endswith(".c"):
                found.append(os.path.join(root, fname))
    return found


def check_file(filepath: str) -> bool:
    """Syntax-check a single C source file with gcc in strict ISO C90 pedantic mode."""
    dir_name = os.path.dirname(filepath)
    module_dir = (
        os.path.dirname(dir_name) if os.path.basename(dir_name) == "src" else dir_name
    )

    repo_root = "."
    mod_inc = os.path.join(module_dir, "include")
    include_dirs = [f"-I{mod_inc}", "-Iinclude", "-I."]
    for root, dirs, _files in os.walk(repo_root):
        dirs[:] = [
            d
            for d in dirs
            if not d.startswith("build")
            and d not in ("downstream_test", "_deps", "rewritten_src", "valkey_src")
            and not d.startswith(".")
        ]
        if (
            "include" in root.split(os.sep)
            and os.path.basename(root) == "include"
            and root != mod_inc
        ):
            include_dirs.append(f"-I{root}")

    cmd = [
        "gcc",
        "-std=c90",
        "-pedantic",
        "-Werror",
        "-fsyntax-only",
        "-D_POSIX_C_SOURCE=200809L",
        "-D_XOPEN_SOURCE=700",
    ]
    if sys.platform == "darwin":
        cmd.append("-D_DARWIN_C_SOURCE")
    cmd.append(filepath)
    cmd.extend(include_dirs)

    try:
        result = subprocess.run(cmd, capture_output=True, text=True, check=False)
        if result.returncode != 0:
            print(f"Error checking {filepath}:\n{result.stderr}")
            return False
        return True
    except OSError as exc:
        print(f"Failed to execute gcc on {filepath}: {exc}")
        return False


def main() -> None:
    """Validate CLI-supplied C files or scan all repository C source files."""
    targets = sys.argv[1:] if len(sys.argv) > 1 else discover_c_files(".")
    all_ok = True
    checked = 0
    for fpath in targets:
        if (
            fpath.endswith(".c")
            and "tests" not in fpath.split(os.sep)
            and not os.path.basename(fpath).startswith("test_")
        ):
            checked += 1
            if not check_file(fpath):
                all_ok = False
    if len(sys.argv) <= 1:
        print(f"Checked {checked} C source files for strict ISO C89 syntax.")
    if not all_ok:
        sys.exit(1)


if __name__ == "__main__":
    main()
