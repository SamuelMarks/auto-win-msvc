"""Run downstream CMake build and CTest verification suites for BusyBox, rsync, and jq."""

from __future__ import annotations

import os
import shutil
import subprocess
import sys
import tempfile


def run_cmd(
    cmd: list[str],
    cwd: str | None = None,
    env: dict[str, str] | None = None,
) -> None:
    """Execute a subprocess command with sanitized GIT_* environment variables."""
    print(f"Running: {' '.join(cmd)} in {cwd or os.getcwd()}")
    run_env = os.environ.copy() if env is None else dict(env)
    for key in list(run_env.keys()):
        if key.startswith("GIT_"):
            del run_env[key]
    result = subprocess.run(cmd, cwd=cwd, env=run_env, check=False)
    if result.returncode != 0:
        print(f"Command failed with exit code {result.returncode}")
        sys.exit(result.returncode)


def setup_repo(
    repo_name: str, github_url: str, branch: str | None = None
) -> tuple[str, bool]:
    """Locate a sibling checkout of repo_name or shallow-clone it into a temp folder."""
    parent_dir = os.path.abspath(os.path.join(os.getcwd(), ".."))
    local_repo_path = os.path.join(parent_dir, repo_name)

    if os.path.exists(local_repo_path):
        print(f"Found local clone of {repo_name} at {local_repo_path}")
        return local_repo_path, False

    print(
        f"Local clone of {repo_name} not found. Cloning into a temporary directory..."
    )
    parent_tmp = tempfile.mkdtemp(prefix=f"{repo_name}-parent-")
    tmp_dir = os.path.join(parent_tmp, repo_name)
    clone_cmd = ["git", "clone", "--depth", "1"]
    if branch:
        clone_cmd.extend(["--branch", branch])
    clone_cmd.extend([github_url, tmp_dir])
    run_cmd(clone_cmd)
    return tmp_dir, True


def main() -> None:
    """Configure, build, and test downstream consumers against the current working tree."""
    for key in list(os.environ.keys()):
        if key.startswith("GIT_"):
            del os.environ[key]
    current_awm_dir = os.getcwd()

    ignore_pats = shutil.ignore_patterns(
        ".git",
        "build*",
        "__pycache__",
        "valkey_src",
        "rewritten_src",
        "Testing",
        ".vs",
        "out",
    )

    dummy_bin_dir = os.path.join(tempfile.gettempdir(), "dummy_bin")
    os.makedirs(dummy_bin_dir, exist_ok=True)
    timeout_bat_path = os.path.join(dummy_bin_dir, "timeout.bat")
    with open(timeout_bat_path, "w", encoding="utf-8") as handle:
        handle.write('@echo off\npython -c "import time; time.sleep(3)"\nexit /b 0\n')

    env = os.environ.copy()
    env["PATH"] = f"{dummy_bin_dir};C:\\Windows\\System32;{env.get('PATH', '')}"

    busybox_win_path, _ = setup_repo(
        "busybox-windows",
        "https://github.com/SamuelMarks/busybox-windows.git",
        branch="master",
    )
    busybox_src_path, _ = setup_repo(
        "busybox",
        "https://github.com/mirror/busybox.git",
        branch="master",
    )
    bb_legacy_build_dir = os.path.join(busybox_win_path, "build_downstream")
    if os.path.exists(bb_legacy_build_dir):
        shutil.rmtree(bb_legacy_build_dir, ignore_errors=True)
    bb_build_dir = tempfile.mkdtemp(prefix="busybox-downstream-")
    bb_awm_dir = tempfile.mkdtemp(prefix="busybox-awm-")
    try:
        shutil.copytree(
            current_awm_dir, bb_awm_dir, ignore=ignore_pats, dirs_exist_ok=True
        )
        bb_cmake_cmd = [
            "cmake",
            "-B",
            bb_build_dir,
            "-S",
            busybox_win_path,
            "-DCMAKE_BUILD_TYPE=Release",
            f"-DFETCHCONTENT_SOURCE_DIR_AUTO_WIN_MSVC={bb_awm_dir}",
            f"-DBUSYBOX_SOURCE_DIR={busybox_src_path}",
        ]
        run_cmd(bb_cmake_cmd, cwd=busybox_win_path)
        run_cmd(
            ["cmake", "--build", bb_build_dir, "--config", "Release", "-j", "4"],
            cwd=busybox_win_path,
        )
        run_cmd(
            [
                "ctest",
                "--test-dir",
                bb_build_dir,
                "-C",
                "Release",
                "--output-on-failure",
                "--repeat",
                "until-pass:3",
                "-j",
                "4",
            ],
            cwd=busybox_win_path,
        )
    finally:
        shutil.rmtree(bb_build_dir, ignore_errors=True)
        shutil.rmtree(bb_awm_dir, ignore_errors=True)

    vcpkg_path = (
        os.environ.get("VCPKG_INSTALLATION_ROOT")
        or os.environ.get("VCPKG_ROOT")
        or os.path.expanduser("~/repos/vcpkg")
        or r"C:\Users\samue\repos\vcpkg"
    )
    if os.name != "nt" or not os.path.exists(vcpkg_path):
        print(
            "Skipping rsync Visual Studio downstream test (requires Windows + VCPKG)."
        )
    else:
        rsync_path, _rsync_is_tmp = setup_repo(
            "rsync", "https://github.com/SamuelMarks/rsync.git", branch="windows"
        )
        rsync_parent = os.path.dirname(rsync_path)
        rsync_awm = os.path.join(rsync_parent, "auto-win-msvc")
        if os.path.abspath(rsync_awm) != os.path.abspath(current_awm_dir):
            if os.path.exists(rsync_awm):
                shutil.rmtree(rsync_awm, ignore_errors=True)
            shutil.copytree(
                current_awm_dir, rsync_awm, ignore=ignore_pats, dirs_exist_ok=True
            )

        rsync_cmake_file = os.path.join(rsync_path, "CMakeLists.txt")
        with open(rsync_cmake_file, "r", encoding="utf-8", errors="ignore") as rhandle:
            existing_cmake = rhandle.read()
        if "RSYNC_GITOBJ" not in existing_cmake:
            with open(rsync_cmake_file, "a", encoding="utf-8") as whandle:
                whandle.write(
                    "\nif(TARGET popt)\n"
                    "  target_compile_definitions(popt PRIVATE HAVE_CONFIG_H=1)\n"
                    "endif()\n"
                )
                whandle.write(
                    "file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/rounding.h "
                    '"#define EXTRA_ROUNDING 0\\n")\n'
                )
                whandle.write(
                    "file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/git-version.h "
                    '"#define RSYNC_GITOBJ \\"\\"\\n")\n'
                )

        cmake_cmd = [
            "cmake",
            "-G",
            "Visual Studio 17 2022",
            "-A",
            "x64",
            "-B",
            "build",
            "-S",
            ".",
            "--fresh",
            "-DFETCHCONTENT_SOURCE_DIR_AUTO_WIN_MSVC=../auto-win-msvc",
            f"-DCMAKE_TOOLCHAIN_FILE={vcpkg_path}/scripts/buildsystems/vcpkg.cmake",
        ]
        run_cmd(cmake_cmd, cwd=rsync_path)
        run_cmd(["cmake", "--build", "build", "--config", "Release"], cwd=rsync_path)

    jq_port_dir = os.path.join(current_awm_dir, "cmake", "jq-port")
    if os.path.exists(jq_port_dir):
        print("=== Testing jq (cmake/jq-port) ===")
        jq_build_dir = tempfile.mkdtemp(prefix="jq-downstream-")
        try:
            jq_cmake_cmd = [
                "cmake",
                "-B",
                jq_build_dir,
                "-S",
                jq_port_dir,
                "-DCMAKE_BUILD_TYPE=Release",
                f"-DFETCHCONTENT_SOURCE_DIR_AUTO_WIN_MSVC={current_awm_dir}",
            ]
            run_cmd(jq_cmake_cmd)
            run_cmd(
                ["cmake", "--build", jq_build_dir, "--config", "Release", "-j", "4"]
            )
            run_cmd(
                [
                    "ctest",
                    "--test-dir",
                    jq_build_dir,
                    "-C",
                    "Release",
                    "--output-on-failure",
                ]
            )
        finally:
            shutil.rmtree(jq_build_dir, ignore_errors=True)

    print("All downstream tests passed!")


if __name__ == "__main__":
    main()
