"""Comprehensive unit tests for standalone Python utility scripts."""

from __future__ import annotations

import importlib.util
import io
import json
import os
import runpy
import shutil
import subprocess
import sys
import tempfile
import unittest
from types import ModuleType
from unittest import mock

REPO_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NL = chr(10)
BS = chr(92)
DQ = chr(34)
SQ = chr(39)


def _load_module(name: str, rel_path: str) -> tuple[ModuleType, str]:
    """Dynamically import a Python module by repository-relative file path."""
    abs_path = os.path.join(REPO_ROOT, rel_path)
    spec = importlib.util.spec_from_file_location(name, abs_path)
    if spec is None or spec.loader is None:  # pragma: no cover
        raise RuntimeError(f"Unable to load {rel_path}")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod, abs_path


class TestStandalonePythonScripts(unittest.TestCase):
    """Tests covering jq_headers.py and scripts/*.py helpers."""

    def test_jq_headers(self) -> None:
        """Verify jq_headers.py generates version.h, config.h, config_opts.inc, and builtin.inc."""
        mod, abs_path = _load_module("jq_headers_mod", "cmake/jq-port/jq_headers.py")
        self.assertTrue(callable(mod.main))

        with tempfile.TemporaryDirectory() as tmp:
            builtin_jq = os.path.join(tmp, "builtin.jq")
            gen_dir = os.path.join(tmp, "gen")
            with open(builtin_jq, "wb") as bf:
                bf.write(
                    ("def foo: .bar;" + NL + "def baz: .qux;" + NL).encode("utf-8")
                )

            with mock.patch.object(sys, "argv", [abs_path, builtin_jq, gen_dir]):
                runpy.run_path(abs_path, run_name="__main__")

            self.assertTrue(os.path.isfile(os.path.join(gen_dir, "version.h")))
            self.assertTrue(os.path.isfile(os.path.join(gen_dir, "src", "version.h")))
            self.assertTrue(os.path.isfile(os.path.join(gen_dir, "config.h")))
            self.assertTrue(os.path.isfile(os.path.join(gen_dir, "builtin.inc")))
            self.assertTrue(os.path.isfile(os.path.join(gen_dir, "src", "builtin.inc")))

            empty_jq = os.path.join(tmp, "empty.jq")
            with open(empty_jq, "wb") as ef:
                ef.write(b"")
            with mock.patch.object(sys, "argv", [abs_path, empty_jq, gen_dir]):
                mod.main()

    def test_check_c89_strict(self) -> None:
        """Verify check_c89_strict.py discovers and validates C89 translation units."""
        mod, abs_path = _load_module(
            "check_c89_strict_mod", "scripts/check_c89_strict.py"
        )

        with tempfile.TemporaryDirectory() as tmp:
            os.makedirs(os.path.join(tmp, "mod_a", "src"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "mod_a", "include"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "mod_b", "include", "sub"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "build_tmp", "include"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "downstream_test", "include"), exist_ok=True)
            os.makedirs(os.path.join(tmp, ".git", "include"), exist_ok=True)

            src_c = os.path.join(".", "mod_a", "src", "ok.c")
            root_c = "root.c"
            with open(
                os.path.join(tmp, "mod_a", "src", "ok.c"), "w", encoding="utf-8"
            ) as f:
                f.write("int x;" + NL)
            with open(os.path.join(tmp, "root.c"), "w", encoding="utf-8") as f:
                f.write("int y;" + NL)
            with open(os.path.join(tmp, "notes.txt"), "w", encoding="utf-8") as f:
                f.write("skip" + NL)

            orig_cwd = os.getcwd()
            try:
                os.chdir(tmp)
                ok_res: subprocess.CompletedProcess[str] = subprocess.CompletedProcess(
                    args=[], returncode=0, stdout="", stderr=""
                )
                fail_res: subprocess.CompletedProcess[str] = (
                    subprocess.CompletedProcess(
                        args=[], returncode=1, stdout="", stderr="c89 error"
                    )
                )

                with (
                    mock.patch("subprocess.run", return_value=ok_res),
                    mock.patch.object(sys, "platform", "darwin"),
                ):
                    self.assertTrue(mod.check_file(src_c))
                with (
                    mock.patch("subprocess.run", return_value=ok_res),
                    mock.patch.object(sys, "platform", "linux"),
                ):
                    self.assertTrue(mod.check_file(root_c))

                with mock.patch("subprocess.run", return_value=fail_res):
                    self.assertFalse(mod.check_file(src_c))

                with mock.patch("subprocess.run", side_effect=OSError("no gcc")):
                    self.assertFalse(mod.check_file(src_c))

                with (
                    mock.patch("subprocess.run", return_value=ok_res),
                    mock.patch.object(
                        sys,
                        "argv",
                        [
                            abs_path,
                            "hdr.h",
                            os.path.join("mod_a", "tests", "t.c"),
                            "test_skip.c",
                            src_c,
                        ],
                    ),
                ):
                    runpy.run_path(abs_path, run_name="__main__")

                with (
                    mock.patch("subprocess.run", return_value=ok_res),
                    mock.patch.object(sys, "argv", [abs_path]),
                ):
                    runpy.run_path(abs_path, run_name="__main__")

                with (
                    mock.patch("subprocess.run", return_value=fail_res),
                    mock.patch.object(sys, "argv", [abs_path, src_c]),
                ):
                    with self.assertRaises(SystemExit) as ctx:
                        runpy.run_path(abs_path, run_name="__main__")
                    self.assertEqual(ctx.exception.code, 1)
            finally:
                os.chdir(orig_cwd)

    def test_check_c99_comments(self) -> None:
        """Verify check_c99_comments.py detects // outside strings, chars, and block comments."""
        mod, abs_path = _load_module(
            "check_c99_comments_mod", "scripts/check_c99_comments.py"
        )

        with tempfile.TemporaryDirectory() as tmp:
            missing = os.path.join(tmp, "missing.c")
            self.assertFalse(mod.check_file(missing))

            valid = os.path.join(tmp, "valid.c")
            with open(valid, "w", encoding="utf-8") as f:
                f.write(
                    NL.join(
                        [
                            "/* block // ok */",
                            f"const char *s = {DQ}http://example.com {BS}{DQ}escaped{BS}{DQ}{DQ};",
                            f"char c1 = {SQ}a{SQ};",
                            f"char c2 = {SQ}{BS}{SQ}{SQ};",
                            "",
                        ]
                    )
                )
            self.assertTrue(mod.check_file(valid))

            with open(os.path.join(tmp, "ignore.txt"), "w", encoding="utf-8") as f:
                f.write("skip" + NL)

            orig_cwd = os.getcwd()
            try:
                os.chdir(tmp)
                with mock.patch.object(sys, "argv", [abs_path]):
                    runpy.run_path(abs_path, run_name="__main__")
            finally:
                os.chdir(orig_cwd)

            invalid = os.path.join(tmp, "invalid.c")
            with open(invalid, "w", encoding="utf-8") as f:
                f.write("int a = 1; // bad comment" + NL)
            self.assertFalse(mod.check_file(invalid))

            with mock.patch.object(sys, "argv", [abs_path, valid]):
                runpy.run_path(abs_path, run_name="__main__")

            with mock.patch.object(sys, "argv", [abs_path, invalid]):
                with self.assertRaises(SystemExit) as ctx:
                    runpy.run_path(abs_path, run_name="__main__")
                self.assertEqual(ctx.exception.code, 1)

    def test_check_guards(self) -> None:
        """Verify check_guards.py validates extern C and clang-format block pairing."""
        mod, abs_path = _load_module("check_guards_mod", "scripts/check_guards.py")

        with tempfile.TemporaryDirectory() as tmp:
            self.assertFalse(mod.check_file(os.path.join(tmp, "missing.h")))

            good_h = os.path.join(tmp, "good.h")
            with open(good_h, "w", encoding="utf-8") as f:
                f.write(
                    NL.join(
                        [
                            "/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 |",
                            " * <good.h> */",
                            "/* ABI_INCOMPATIBLE(LLP64_WIDTH): demo valid category. */",
                            "/* clang-format off */",
                            "#include <stddef.h>",
                            "/* clang-format on */",
                            "#ifdef __cplusplus",
                            f"extern {DQ}C{DQ} {{",
                            "#endif",
                            "int foo(void);",
                            "#ifdef __cplusplus",
                            "}",
                            "#endif",
                            "",
                        ]
                    )
                )
            self.assertTrue(mod.check_file(good_h))

            good_c = os.path.join(tmp, "good.c")
            with open(good_c, "w", encoding="utf-8") as f:
                f.write(
                    NL.join(
                        [
                            "/* clang-format off */",
                            "/* clang-format on */",
                            "int x;",
                            "",
                        ]
                    )
                )
            self.assertTrue(mod.check_file(good_c))

            orig_cwd = os.getcwd()
            try:
                os.chdir(tmp)
                with mock.patch.object(sys, "argv", [abs_path]):
                    runpy.run_path(abs_path, run_name="__main__")
            finally:
                os.chdir(orig_cwd)

            bad_h = os.path.join(tmp, "bad.h")
            with open(bad_h, "w", encoding="utf-8") as f:
                f.write(
                    NL.join(
                        [
                            "/* UPSTREAM_REFERENCE: IncompleteOnlyOnePart */",
                            "/* ABI_INCOMPATIBLE(UNKNOWN_CAT): bad category. */",
                            "/* clang-format off */",
                            "/* clang-format on */",
                            "/* clang-format off */",
                            "int anon_fn(int);",
                            "",
                        ]
                    )
                )
            self.assertFalse(mod.check_file(bad_h))

            plain_txt = os.path.join(tmp, "notes.txt")
            with open(plain_txt, "w", encoding="utf-8") as f:
                f.write("plain text" + NL)
            self.assertTrue(mod.check_file(plain_txt))

            with mock.patch.object(sys, "argv", [abs_path, good_h, good_c, plain_txt]):
                runpy.run_path(abs_path, run_name="__main__")

            os.remove(bad_h)
            os.makedirs(os.path.join(tmp, "m", "include"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "m", "src"), exist_ok=True)
            with open(
                os.path.join(tmp, "m", "include", "m.h"), "w", encoding="utf-8"
            ) as f:
                f.write(
                    NL.join(
                        [
                            "/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 | <m.h> */",
                            "#ifdef __cplusplus",
                            f"extern {DQ}C{DQ} {{",
                            "#endif",
                            "int parity_fn(int expected_a);",
                            "#ifdef __cplusplus",
                            "}",
                            "#endif",
                            "",
                        ]
                    )
                )
            with open(os.path.join(tmp, "m", "src", "m.c"), "w", encoding="utf-8") as f:
                f.write("int parity_fn(int wrong_b) { return wrong_b; }" + NL)
            try:
                os.chdir(tmp)
                with mock.patch.object(sys, "argv", [abs_path]):
                    with self.assertRaises(SystemExit) as parity_ctx:
                        runpy.run_path(abs_path, run_name="__main__")
                    self.assertEqual(parity_ctx.exception.code, 1)
            finally:
                os.chdir(orig_cwd)

            with open(bad_h, "w", encoding="utf-8") as f:
                f.write("int bad_only(int);" + NL)
            with mock.patch.object(sys, "argv", [abs_path, bad_h]):
                with self.assertRaises(SystemExit) as ctx:
                    runpy.run_path(abs_path, run_name="__main__")
                self.assertEqual(ctx.exception.code, 1)

    def test_check_patches(self) -> None:
        """Verify check_patches.py rejects .patch/.diff, patch_wepoll*, PATCH_COMMAND, and cmake/*.cmake string(REPLACE)."""
        mod, abs_path = _load_module("check_patches_mod", "scripts/check_patches.py")

        with tempfile.TemporaryDirectory() as tmp:
            os.makedirs(os.path.join(tmp, ".git"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "build_tmp"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "_deps"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "scripts"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "cmake"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "mod1"), exist_ok=True)

            bad_p = os.path.join(tmp, "mod1", "legacy.patch")
            bad_w = os.path.join(tmp, "mod1", "patch_wepoll.cmake")
            bad_cm = os.path.join(tmp, "cmake", "MutateSource.cmake")
            clean_cm = os.path.join(tmp, "cmake", "CleanHelper.cmake")
            with open(bad_p, "w", encoding="utf-8") as f:
                f.write("--- a" + NL + "+++ b" + NL)
            with open(bad_w, "w", encoding="utf-8") as f:
                f.write("# forbidden" + NL)
            with open(bad_cm, "w", encoding="utf-8") as f:
                f.write(
                    'file(READ "foo.c" _c)'
                    + NL
                    + 'string(REGEX REPLACE "a" "b" _c "${_c}")'
                    + NL
                )
            with open(clean_cm, "w", encoding="utf-8") as f:
                f.write('string(FIND "${_p}" "/" _idx)' + NL)
            with open(
                os.path.join(tmp, "mod1", "notes.txt"), "w", encoding="utf-8"
            ) as f:
                f.write("ignore" + NL)

            cmake_path = os.path.join(tmp, "mod1", "CMakeLists.txt")
            with open(cmake_path, "w", encoding="utf-8") as f:
                f.write("PATCH_COMMAND git apply foo" + NL)

            fake_script = os.path.join(tmp, "scripts", "check_patches.py")

            with mock.patch.object(mod, "__file__", fake_script):
                with self.assertRaises(SystemExit) as ctx:
                    mod.main()
                self.assertEqual(ctx.exception.code, 1)

            os.remove(bad_p)
            os.remove(bad_w)
            os.remove(bad_cm)
            with open(cmake_path, "w", encoding="utf-8") as f:
                f.write("project(clean_mod LANGUAGES C)" + NL)
            with open(abs_path, "r", encoding="utf-8") as src_f:
                code_text = src_f.read()

            with mock.patch("os.path.abspath", return_value=fake_script):
                with self.assertRaises(SystemExit) as ctx2:
                    exec(  # noqa: S102
                        compile(code_text, abs_path, "exec"),
                        {"__name__": "__main__", "__file__": fake_script},
                    )
                self.assertEqual(ctx2.exception.code, 0)

    def test_scrape_manpages(self) -> None:
        """Verify scrape_manpages.py parses HTML synopses and writes JSON specs."""
        mod, abs_path = _load_module(
            "scrape_manpages_mod", "scripts/scrape_manpages.py"
        )

        self.assertEqual(mod.strip_html("<b>int   foo</b>"), "int foo")

        with mock.patch("urllib.request.urlopen", side_effect=OSError("offline")):
            self.assertIsNone(mod.scrape_function("foo", "foo.h"))

        html_ok = NL.join(
            [
                f"<a id={DQ}SYNOPSIS{DQ}></a><h2>SYNOPSIS</h2>",
                "<pre>#include &lt;foo.h&gt;",
                "int <b>foo</b>(int a,",
                "            const char *b,",
                "            int c);",
                "int other(void);</pre>",
                f"<a id={DQ}DESCRIPTION{DQ}></a><h2>DESCRIPTION</h2>",
                "<pre><b>foo</b>() does",
                "something useful.",
                "",
                "Second para.</pre>",
            ]
        )
        html_single = NL.join(
            [
                f"<a id={DQ}SYNOPSIS{DQ}></a><h2>SYNOPSIS</h2>",
                "<pre>int bar(void);</pre>",
                f"<a id={DQ}DESCRIPTION{DQ}></a><h2>DESCRIPTION</h2>",
                "<pre>bar desc.</pre>",
            ]
        )
        html_incomplete = NL.join(
            [
                f"<a id={DQ}SYNOPSIS{DQ}></a><h2>SYNOPSIS</h2>",
                "<pre>int baz(",
                "int x</pre>",
            ]
        )
        html_none = "<html><body>No sections</body></html>"

        calls = {"n": 0}

        def fake_urlopen(url: str) -> io.BytesIO:
            """Return simulated HTML payload after one initial 404 failure."""
            _ = url
            calls["n"] += 1
            if calls["n"] == 1:
                raise OSError("404")
            return io.BytesIO(html_ok.encode("utf-8"))

        with mock.patch("urllib.request.urlopen", side_effect=fake_urlopen):
            res = mod.scrape_function("foo", "sys/foo.h")
            self.assertIsNotNone(res)
            self.assertIn("foo(", res["prototype"])

        with mock.patch(
            "urllib.request.urlopen",
            return_value=io.BytesIO(html_single.encode("utf-8")),
        ):
            res2 = mod.scrape_function("bar", "bar.h")
            self.assertIsNotNone(res2)

        with mock.patch(
            "urllib.request.urlopen",
            return_value=io.BytesIO(html_incomplete.encode("utf-8")),
        ):
            self.assertIsNone(mod.scrape_function("baz", "baz.h"))

        with mock.patch(
            "urllib.request.urlopen",
            return_value=io.BytesIO(html_none.encode("utf-8")),
        ):
            self.assertIsNone(mod.scrape_function("qux", "qux.h"))

        with tempfile.TemporaryDirectory() as tmp:
            orig_cwd = os.getcwd()
            try:
                os.chdir(tmp)
                with mock.patch.object(sys, "argv", [abs_path]):
                    with self.assertRaises(SystemExit) as ctx:
                        mod.main()
                    self.assertEqual(ctx.exception.code, 1)

                def urlopen_seq(url: str) -> io.BytesIO:
                    """Return HTML for bar and raise OSError for unknown symbols."""
                    if "bar." in url:
                        return io.BytesIO(html_single.encode("utf-8"))
                    raise OSError("missing")

                with mock.patch("urllib.request.urlopen", side_effect=urlopen_seq):
                    with mock.patch.object(
                        sys, "argv", [abs_path, "sys/bar.h", "bar", "missing_fn"]
                    ):
                        mod.main()
                    with mock.patch.object(sys, "argv", [abs_path, "sys/bar.h", "bar"]):
                        runpy.run_path(abs_path, run_name="__main__")

                bad_list_spec = os.path.join("specs", "list_hdr.json")
                with open(bad_list_spec, "w", encoding="utf-8") as lf:
                    json.dump(["not", "a", "dict"], lf)
                with (
                    mock.patch("urllib.request.urlopen", side_effect=urlopen_seq),
                    mock.patch.object(sys, "argv", [abs_path, "list_hdr.h", "bar"]),
                ):
                    mod.main()
            finally:
                os.chdir(orig_cwd)

    def test_transform_crt(self) -> None:
        """Verify transform_crt.py reads and conditionally updates source files."""
        mod, abs_path = _load_module("transform_crt_mod", "scripts/transform_crt.py")

        with tempfile.TemporaryDirectory() as tmp:
            missing = os.path.join(tmp, "nope.c")
            self.assertFalse(mod.process_file(missing))

            sample = os.path.join(tmp, "sample.c")
            with open(sample, "w", encoding="utf-8") as f:
                f.write("int x = 0;" + NL)

            self.assertFalse(mod.process_file(sample))

            with mock.patch.object(
                mod, "transform_crt_content", return_value="int x = 1;" + NL
            ):
                self.assertTrue(mod.process_file(sample))

            with mock.patch.object(sys, "argv", [abs_path, sample]):
                runpy.run_path(abs_path, run_name="__main__")

    def test_update_shields(self) -> None:
        """Verify update_shields.py calculates doc/test coverage and updates README.md."""
        mod, abs_path = _load_module("update_shields_mod", "scripts/update_shields.py")

        with tempfile.TemporaryDirectory() as tmp:
            orig_cwd = os.getcwd()
            try:
                os.chdir(tmp)
                mod.update_readme()

                for d in [
                    "build/include",
                    "include",
                    "posix-fcntl/include",
                    "posix-fcntl/tests",
                    "posix-semaphore/include",
                    "posix-mqueue/include",
                    "posix-libproc/include",
                    "posix-libproc/tests",
                    "posix-arpa/include",
                    "posix-arpa/tests",
                    "custom-mod/include",
                    "custom-mod/tests",
                    "empty-mod/include",
                    "posix-pthread/tests",
                    "posix-ipc/tests",
                ]:
                    os.makedirs(os.path.join(tmp, d), exist_ok=True)

                with open(
                    os.path.join(tmp, "build/include/ign.h"), "w", encoding="utf-8"
                ) as f:
                    f.write("int ignored_fn(void);" + NL)
                with open(
                    os.path.join(tmp, "include/root_ign.h"), "w", encoding="utf-8"
                ) as f:
                    f.write("int root_ignored(void);" + NL)
                with open(
                    os.path.join(tmp, "empty-mod/include/empty.h"),
                    "w",
                    encoding="utf-8",
                ) as f:
                    f.write("/* no functions */" + NL)

                with open(
                    os.path.join(tmp, "posix-fcntl/include/fcntl.h"),
                    "w",
                    encoding="utf-8",
                ) as f:
                    f.write(
                        NL.join(
                            [
                                "return ignored_ret(x);",
                                "int return (void);",
                                "int int(void);",
                                "int split/*c*/name(int a);",
                                "/** @brief Doc for posix_open */",
                                "int posix_open(const char *p);",
                                "int posix_open(const char *p);",
                                "",
                            ]
                        )
                    )
                with open(
                    os.path.join(tmp, "posix-fcntl/tests/t.c"), "w", encoding="utf-8"
                ) as f:
                    f.write("void test_open(void) {}" + NL)

                with open(
                    os.path.join(tmp, "posix-semaphore/include/sem.h"),
                    "w",
                    encoding="utf-8",
                ) as f:
                    f.write(
                        NL.join(
                            [
                                "int /*mid*/ sem_nodoc(int *s);",
                                "/** @brief Sem wait */",
                                "int /*mid*/ sem_wait(int *s);",
                                "int prev_stmt;",
                                "int /*mid*/ sem_post(int *s);",
                                "",
                            ]
                        )
                    )
                with open(
                    os.path.join(tmp, "posix-pthread/tests/t.c"), "w", encoding="utf-8"
                ) as f:
                    f.write("void test_stub(void) {}" + NL)

                with open(
                    os.path.join(tmp, "posix-mqueue/include/a_mq.h"),
                    "w",
                    encoding="utf-8",
                ) as f:
                    f.write(
                        NL.join(
                            [
                                "#define REF_MQ mq_open_x",
                                "int prev;",
                                "/** @brief Second-occurrence doc */",
                                "int /*x*/ mq_open_x(int a);",
                                "int /*x*/ mq_undoc_two(int a);",
                                "",
                            ]
                        )
                    )
                with open(
                    os.path.join(tmp, "posix-mqueue/include/b_mq.h"),
                    "w",
                    encoding="utf-8",
                ) as f:
                    f.write("int /*x*/ mq_undoc_two(int a);" + NL)
                with open(
                    os.path.join(tmp, "posix-ipc/tests/t.c"), "w", encoding="utf-8"
                ) as f:
                    f.write("void test_ipc(void) {}" + NL)

                with open(
                    os.path.join(tmp, "posix-libproc/include/proc.h"),
                    "w",
                    encoding="utf-8",
                ) as f:
                    f.write("int proc_info(int pid);" + NL)
                with open(
                    os.path.join(tmp, "posix-libproc/tests/t.c"), "w", encoding="utf-8"
                ) as f:
                    f.write("void f(void) { SKIP(); }" + NL)

                with open(
                    os.path.join(tmp, "posix-arpa/include/inet.h"),
                    "w",
                    encoding="utf-8",
                ) as f:
                    f.write(
                        "/** @brief Doc */"
                        + NL
                        + "int inet_aton_x(const char *cp);"
                        + NL
                    )
                with open(
                    os.path.join(tmp, "posix-arpa/tests/t.c"), "w", encoding="utf-8"
                ) as f:
                    f.write("void test_arpa(void) {}" + NL)

                with open(
                    os.path.join(tmp, "custom-mod/include/cust.h"),
                    "w",
                    encoding="utf-8",
                ) as f:
                    f.write("/** old doc */;" + NL + "int cust_untested(int a);" + NL)
                with open(
                    os.path.join(tmp, "custom-mod/tests/t.c"), "w", encoding="utf-8"
                ) as f:
                    f.write("void nothing(void) {}" + NL)

                with open(os.path.join(tmp, "README.md"), "w", encoding="utf-8") as f:
                    f.write("plain text without heading" + NL)
                mod.update_readme()

                with open(os.path.join(tmp, "README.md"), "w", encoding="utf-8") as f:
                    f.write(
                        NL.join(
                            [
                                "# Project Title",
                                "![Doc Coverage](https://img.shields.io/badge/doc__coverage-10%25-red)",
                                "![Test Coverage](https://img.shields.io/badge/test__coverage-10%25-red)",
                                "",
                                "",
                                "",
                                "Body",
                                "",
                            ]
                        )
                    )
                runpy.run_path(abs_path, run_name="__main__")
                with open(os.path.join(tmp, "README.md"), "r", encoding="utf-8") as f:
                    updated = f.read()
                self.assertIn("doc__coverage", updated)
                self.assertIn("test__coverage", updated)
            finally:
                os.chdir(orig_cwd)

    def test_verify_api_contract(self) -> None:
        """Verify verify_api_contract.py checks JSON symbol lists against public headers."""
        mod, abs_path = _load_module(
            "verify_api_contract_mod", "scripts/verify_api_contract.py"
        )

        with tempfile.TemporaryDirectory() as tmp:
            os.makedirs(os.path.join(tmp, "mod", "include", "sys"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "mod", "src"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "specs"), exist_ok=True)

            with open(
                os.path.join(tmp, "mod", "include", "sys", "wait.h"),
                "w",
                encoding="utf-8",
            ) as f:
                f.write(
                    '#include "../posix-detail.h"'
                    + NL
                    + "#include <plain.h>"
                    + NL
                    + "#include <nonexistent_sys.h>"
                    + NL
                    + "int waitpid(int pid, int *st, int opt);"
                    + NL
                )
            with open(
                os.path.join(tmp, "mod", "include", "posix-detail.h"),
                "w",
                encoding="utf-8",
            ) as f:
                f.write(
                    '#include "sys/wait.h"'
                    + NL
                    + "struct wait_info { int w; }; typedef int wait_td_t;"
                    + NL
                )
            with open(
                os.path.join(tmp, "mod", "include", "readme.txt"),
                "w",
                encoding="utf-8",
            ) as f:
                f.write("skip non-header" + NL)
            with open(
                os.path.join(tmp, "mod", "include", "plain.h"), "w", encoding="utf-8"
            ) as f:
                f.write(
                    '#include "posix-detail.h"'
                    + NL
                    + '#include "posix-detail.h"'
                    + NL
                    + "int plain_fn(void);"
                    + NL
                )

            self.assertIsNotNone(mod.find_header(tmp, "sys/wait.h"))
            self.assertIsNotNone(mod.find_header(tmp, "plain.h"))
            self.assertIsNone(mod.find_header(tmp, "nonexistent.h"))
            self.assertEqual(
                "", mod._read_header_closure(tmp, os.path.join(tmp, "no_such.h"))
            )

            bad_json = os.path.join("specs", "bad.json")
            with open(os.path.join(tmp, bad_json), "w", encoding="utf-8") as f:
                f.write("{broken json")

            ok_spec = os.path.join("specs", "ok.json")
            with open(os.path.join(tmp, ok_spec), "w", encoding="utf-8") as f:
                json.dump(
                    {
                        "sys/wait.h": {
                            "__upstream__": "posix",
                            "__structs__": {
                                "struct wait_info": {"fields": {"w": "int"}}
                            },
                            "__typedefs__": {"wait_td_t": "int"},
                            "waitpid": {},
                        },
                        "plain.h": {
                            "__structs__": "not-a-dict",
                            "__typedefs__": "not-a-dict",
                            "plain_fn": {},
                        },
                    },
                    f,
                )

            fail_spec = os.path.join("specs", "fail.json")
            with open(os.path.join(tmp, fail_spec), "w", encoding="utf-8") as f:
                json.dump(
                    {
                        "missing.h": {"foo": {}},
                        "plain.h": {"missing_sym": {}},
                    },
                    f,
                )

            orig_cwd = os.getcwd()
            try:
                os.chdir(tmp)
                self.assertFalse(mod.verify_contract(tmp, bad_json))

                with mock.patch.object(sys, "argv", [abs_path, "ignored.txt", ok_spec]):
                    runpy.run_path(abs_path, run_name="__main__")

                with mock.patch.object(sys, "argv", [abs_path]):
                    with self.assertRaises(SystemExit) as ctx_auto:
                        runpy.run_path(abs_path, run_name="__main__")
                    self.assertEqual(ctx_auto.exception.code, 1)

                os.remove(os.path.join(tmp, bad_json))
                os.remove(os.path.join(tmp, fail_spec))
                with mock.patch.object(sys, "argv", [abs_path]):
                    runpy.run_path(abs_path, run_name="__main__")

                list_json = os.path.join("specs", "list_non_dict.json")
                with open(os.path.join(tmp, list_json), "w", encoding="utf-8") as f:
                    json.dump(["not", "a", "dict"], f)
                uncov_h = os.path.join(tmp, "mod", "include", "uncovered_pub.h")
                with open(uncov_h, "w", encoding="utf-8") as f:
                    f.write("int uncov_fn(void);" + NL)
                self.assertFalse(
                    mod.verify_public_header_completeness(
                        tmp,
                        [
                            os.path.join(tmp, "specs", "missing_spec.json"),
                            os.path.join(tmp, list_json),
                            os.path.join(tmp, ok_spec),
                        ],
                    )
                )
                os.remove(os.path.join(tmp, list_json))
                with mock.patch.object(sys, "argv", [abs_path]):
                    with self.assertRaises(SystemExit) as ctx_uncov:
                        runpy.run_path(abs_path, run_name="__main__")
                    self.assertEqual(ctx_uncov.exception.code, 1)
                os.remove(uncov_h)

                with open(os.path.join(tmp, fail_spec), "w", encoding="utf-8") as f:
                    json.dump({"plain.h": {"missing_sym": {}}}, f)
                with mock.patch.object(sys, "argv", [abs_path, fail_spec]):
                    with self.assertRaises(SystemExit) as ctx:
                        runpy.run_path(abs_path, run_name="__main__")
                    self.assertEqual(ctx.exception.code, 1)
            finally:
                os.chdir(orig_cwd)

    def test_downstream_script(self) -> None:
        """Verify test_downstream.py orchestrates BusyBox, rsync, and jq CMake runs."""
        mod, abs_path = _load_module(
            "test_downstream_mod", "scripts/test_downstream.py"
        )

        class Res:
            """Mock subprocess completion result carrying returncode."""

            def __init__(self, rc: int) -> None:
                """Initialize mock result with returncode rc."""
                self.returncode = rc

        with mock.patch("subprocess.run", return_value=Res(0)) as m_run:
            mod.run_cmd(["echo", "ok"], env={"GIT_DIR": ".git", "KEEP": "1"})
            called_env = m_run.call_args[1]["env"]
            self.assertNotIn("GIT_DIR", called_env)
            self.assertEqual("1", called_env["KEEP"])

        with mock.patch("subprocess.run", return_value=Res(5)):
            with self.assertRaises(SystemExit) as ctx:
                mod.run_cmd(["false"])
            self.assertEqual(ctx.exception.code, 5)

        with tempfile.TemporaryDirectory() as tmp:
            orig_cwd = os.getcwd()
            try:
                awm_dir = os.path.join(tmp, "auto-win-msvc")
                os.makedirs(os.path.join(awm_dir, "cmake", "jq-port"), exist_ok=True)
                os.chdir(awm_dir)

                with mock.patch("subprocess.run", return_value=Res(0)):
                    cloned_no_branch, is_tmp = mod.setup_repo(
                        "missing-repo", "https://example.com/r.git", branch=None
                    )
                    self.assertTrue(is_tmp)
                    shutil.rmtree(os.path.dirname(cloned_no_branch), ignore_errors=True)

                    cloned_branch, is_tmp2 = mod.setup_repo(
                        "missing-repo2",
                        "https://example.com/r2.git",
                        branch="master",
                    )
                    self.assertTrue(is_tmp2)
                    shutil.rmtree(os.path.dirname(cloned_branch), ignore_errors=True)

                bb_win = os.path.join(tmp, "busybox-windows")
                bb_src = os.path.join(tmp, "busybox")
                os.makedirs(os.path.join(bb_win, "build_downstream"), exist_ok=True)
                os.makedirs(bb_src, exist_ok=True)

                with (
                    mock.patch("subprocess.run", return_value=Res(0)),
                    mock.patch.dict(os.environ, {"GIT_FAKE": "1"}, clear=False),
                    mock.patch.object(mod.os, "name", "posix"),
                    mock.patch.object(tempfile, "gettempdir", return_value=tmp),
                ):
                    mod.main()
                    self.assertFalse(
                        os.path.exists(os.path.join(bb_win, "build_downstream"))
                    )

                vcpkg_dir = os.path.join(tmp, "vcpkg")
                os.makedirs(vcpkg_dir, exist_ok=True)
                rsync_sib = os.path.join(tmp, "rsync")
                os.makedirs(rsync_sib, exist_ok=True)
                with open(
                    os.path.join(rsync_sib, "CMakeLists.txt"), "w", encoding="utf-8"
                ) as f:
                    f.write("cmake_minimum_required(VERSION 3.14)\n")

                shutil.rmtree(os.path.join(awm_dir, "cmake"))

                with (
                    mock.patch("subprocess.run", return_value=Res(0)),
                    mock.patch.dict(os.environ, {"VCPKG_ROOT": vcpkg_dir}, clear=False),
                    mock.patch.object(mod.os, "name", "nt"),
                    mock.patch.object(tempfile, "gettempdir", return_value=tmp),
                ):
                    mod.main()
                    with open(
                        os.path.join(rsync_sib, "CMakeLists.txt"),
                        "r",
                        encoding="utf-8",
                    ) as rf:
                        self.assertIn("RSYNC_GITOBJ", rf.read())

                shutil.rmtree(rsync_sib)
                ext_parent = os.path.join(tmp, "ext_rsync_parent")
                ext_rsync = os.path.join(ext_parent, "rsync")
                ext_awm = os.path.join(ext_parent, "auto-win-msvc")
                os.makedirs(ext_rsync, exist_ok=True)
                os.makedirs(ext_awm, exist_ok=True)
                with open(
                    os.path.join(ext_rsync, "CMakeLists.txt"), "w", encoding="utf-8"
                ) as f:
                    f.write("# RSYNC_GITOBJ already present\n")

                orig_setup = mod.setup_repo

                def fake_setup(
                    name: str, url: str, branch: str | None = None
                ) -> tuple[str, bool]:
                    """Redirect rsync setup to external sibling temp directory."""
                    if name == "rsync":
                        return ext_rsync, True
                    res_path: str
                    res_tmp: bool
                    res_path, res_tmp = orig_setup(name, url, branch=branch)
                    return res_path, res_tmp

                with (
                    mock.patch("subprocess.run", return_value=Res(0)),
                    mock.patch.dict(os.environ, {"VCPKG_ROOT": vcpkg_dir}, clear=False),
                    mock.patch.object(mod.os, "name", "nt"),
                    mock.patch.object(mod, "setup_repo", side_effect=fake_setup),
                    mock.patch.object(tempfile, "gettempdir", return_value=tmp),
                ):
                    mod.main()
                    shutil.rmtree(ext_awm)
                    mod.main()

                with (
                    mock.patch("subprocess.run", return_value=Res(0)),
                    mock.patch("os.name", "posix"),
                    mock.patch.object(tempfile, "gettempdir", return_value=tmp),
                ):
                    runpy.run_path(abs_path, run_name="__main__")
            finally:
                os.chdir(orig_cwd)

    def test_check_signature_alignment(self) -> None:
        """Verify check_signature_alignment.py enforces prototypes, structs, fields, typedefs, host SDK, libclang, and cdd-c."""
        mod, abs_path = _load_module(
            "check_signature_alignment_mod", "scripts/check_signature_alignment.py"
        )

        # 1. Prototype splitter & normalizer unit cases
        self.assertEqual([], mod.split_top_level_params(""))
        self.assertEqual([], mod.split_top_level_params("void"))
        p_fp = mod.parse_c_prototype(
            "q_fn",
            "int q_fn(void (*)(int), int (*cmp)(const void *, const void *), int[], char arr[4], int, unsigned int, size_t, const char *restrict s, ...);",
        )
        self.assertTrue(p_fp.is_variadic)
        self.assertEqual(8, len(p_fp.param_decls))
        p_empty = mod.parse_c_prototype("empty_fn", "void empty_fn();")
        self.assertEqual("void", p_empty.params_raw)
        self.assertIn("empty_fn();", mod.build_function_probe(p_empty, True, "m0")[0])
        p_ret_macro = mod.parse_c_prototype("add_m", "int add_m(int a, int b);")
        self.assertIn(
            "return add_m(a, b);", mod.build_function_probe(p_ret_macro, True, "m1")[0]
        )
        with self.assertRaises(ValueError):
            mod.build_function_probe(p_fp, True, "m_var_bad")
        v_int_probes = mod.build_function_probe(p_fp, False, "v0", [["int"]])
        self.assertEqual(2, len(v_int_probes))
        p_vvoid = mod.parse_c_prototype(
            "vlog_fn", "void vlog_fn(const char *fmt, ...);"
        )
        v_void_probes = mod.build_function_probe(p_vvoid, False, "v1", [["int"]])
        self.assertIn("vlog_fn(fmt, (int)0);", v_void_probes[1])
        p_vonly = mod.parse_c_prototype("vonly_fn", "void vonly_fn(...);")
        self.assertIn("(void)", mod.build_function_probe(p_vonly, False, "v2")[1])
        self.assertEqual(
            (["int"],),
            tuple(
                mod._extract_variadic_probes(
                    {"variadic_call_probes": [["int"], "skip"]}
                )
            ),
        )
        self.assertEqual(
            ["#include <stddef.h>"],
            mod._header_include_lines("stddef.h", {"__dependencies__": ["stddef.h"]}),
        )
        with self.assertRaises(ValueError):
            mod.parse_c_prototype("bad_fn", "not a valid prototype")

        # 1a. Parameter-name extractor, macro-pointer/zero-arg probes, and header_metadata parity helpers
        cap = mod.c89_ast_probes
        self.assertIsNone(cap.extract_c_param_name(""))
        self.assertIsNone(cap.extract_c_param_name("void"))
        self.assertIsNone(cap.extract_c_param_name("..."))
        self.assertEqual("", cap.extract_c_param_name("void (*)(int)"))
        self.assertEqual("cb", cap.extract_c_param_name("void (*cb)(int)"))
        self.assertEqual("", cap.extract_c_param_name("int[]"))
        self.assertEqual("", cap.extract_c_param_name("unsigned int[4]"))
        self.assertEqual("", cap.extract_c_param_name("size_t[2]"))
        self.assertEqual("mode_t", cap.extract_c_param_name("int mode_t[2]"))
        self.assertEqual("arr", cap.extract_c_param_name("size_t arr[2]"))
        self.assertEqual("", cap.extract_c_param_name("const size_t"))
        self.assertEqual("count_t", cap.extract_c_param_name("int count_t"))

        p_zero_mac = mod.parse_c_prototype("zero_mac", "int zero_mac(void);")
        self.assertIn(
            "_awm_mrsz_", mod.build_function_probe(p_zero_mac, True, "mz0")[0]
        )
        p_ptr_mac = mod.parse_c_prototype("ptr_mac", "char *ptr_mac(char *p);")
        self.assertIn("_awm_mptr_", mod.build_function_probe(p_ptr_mac, True, "mp0")[0])
        p_vptr_mac = mod.parse_c_prototype("vptr_mac", "const void *vptr_mac(void *p);")
        self.assertNotIn(
            "_awm_mptr_", mod.build_function_probe(p_vptr_mac, True, "mvp0")[0]
        )
        self.assertFalse(cap._is_non_void_object_pointer("int (*)(void)"))

        hm = mod.header_metadata
        self.assertTrue(hm.param_name_matches_spec("fd", "__fd"))
        self.assertTrue(
            hm.param_name_matches_spec("max_events", "max", {"max_events": ["max"]})
        )
        self.assertFalse(
            hm.param_name_matches_spec("max_events", "nope", {"max_events": ["max"]})
        )
        self.assertFalse(
            hm.param_name_matches_spec("max_events", "nope", {"max_events": "bad"})
        )
        self.assertTrue(hm.param_name_matches_spec("fildes", "sock"))
        self.assertEqual(-1, hm._find_matching_paren("int f(int a", 5))

        sample_c = NL.join(
            [
                "/** @param[in] x first @param ... rest */",
                "int doc_vfn(void (*cb)(int), int x, ...);",
                "/** @param wrong_doc */",
                "int mismatch_doc(int actual_p) { { int inner = 0; } return actual_p; }",
                "int tox_hdr(int near, int);",
                "typedef int td_skip_fn(int a);",
                "int sizeof(int a);",
                "(paren_skip)(int a);",
                "int unclosed_fn(int a;",
                "int odd_comma(int a, );",
                "int g_init = 3;",
                "trailing_without_semi",
            ]
        )
        scanned_all = hm.scan_c_function_signatures(sample_c, definitions_only=False)
        self.assertTrue(any(s.name == "doc_vfn" for s in scanned_all))
        hyg_h = hm.validate_file_param_hygiene("demo.h", sample_c)
        self.assertTrue(any("anonymous parameter" in e for e in hyg_h))
        self.assertTrue(any("toxic Win32" in e for e in hyg_h))
        self.assertTrue(any("Doxygen @param list" in e for e in hyg_h))
        hyg_c = hm.validate_file_param_hygiene("demo.c", sample_c)
        self.assertEqual(1, len(hyg_c))

        self.assertEqual("linux", mod._normalize_host_platform_key("linux-gnu"))
        self.assertEqual("freebsd", mod._normalize_host_platform_key("freebsd14"))
        self.assertEqual("darwin", mod._normalize_host_platform_key("darwin"))
        self.assertEqual(
            "int ioctl(int fildes, unsigned long request, ...);",
            mod._resolve_host_prototype(
                "darwin",
                {
                    "prototype": "int ioctl(int fildes, int request, ...);",
                    "host_prototypes": {
                        "darwin": "int ioctl(int fildes, unsigned long request, ...);"
                    },
                },
            ),
        )

        # 1b. Bitfield, union, and nested-member probe unit cases
        with self.assertRaises(ValueError):
            mod.resolve_bitfield_spec("not-a-dict", True)
        with self.assertRaises(ValueError):
            mod.resolve_bitfield_spec({"type": "unsigned int", "width": 0}, True)
        with self.assertRaises(ValueError):
            mod.resolve_bitfield_spec({"type": "unsigned int", "width": True}, True)
        self.assertEqual(
            ("unsigned short", 4),
            mod.resolve_bitfield_spec(
                {"type": ["unsigned int", "unsigned short"], "width": 4}, True
            ),
        )
        bf_probe = mod.build_struct_bitfield_probe("ihl", "unsigned int", "bf0")
        self.assertTrue(any("_s->ihl = (_awm_bft_bf0)0;" in line for line in bf_probe))
        union_tags: dict[str, str] = {}
        union_complete_lines = mod.build_struct_order_and_completeness_probes(
            mod.StructOrderRequest(
                st_name="union demo_u",
                fields_obj={"i": "int", "p": "void *"},
                for_win32=True,
                check_order=True,
                is_complete=True,
                tag_prefix="u0",
                is_union=True,
            ),
            union_tags,
        )
        self.assertTrue(any("== 0 ? 1 : -1" in line for line in union_complete_lines))
        self.assertTrue(any("_awm_cmp_u0" in line for line in union_complete_lines))
        union_skip_lines = mod.build_struct_order_and_completeness_probes(
            mod.StructOrderRequest(
                st_name="union demo_u",
                fields_obj={"i": "int"},
                for_win32=True,
                check_order=True,
                is_complete=True,
                tag_prefix="u1",
                is_union=True,
                skip_positional_init=True,
            ),
            union_tags,
        )
        self.assertFalse(any("_awm_cmp_u1" in line for line in union_skip_lines))

        # 2. Host clang resolver unit cases
        with mock.patch("shutil.which", return_value=None):
            self.assertEqual((None, []), mod.resolve_host_clang("no-clang", "darwin"))
        with mock.patch("shutil.which", return_value="/usr/bin/clang-custom"):
            self.assertEqual(
                ("/usr/bin/clang-custom", []),
                mod.resolve_host_clang("clang-custom", "linux"),
            )
        with mock.patch("shutil.which", side_effect=["/usr/bin/clang", None]):
            self.assertEqual(
                ("/usr/bin/clang", []), mod.resolve_host_clang("clang", "darwin")
            )
        bad_cc = subprocess.CompletedProcess(
            args=[], returncode=1, stdout="", stderr=""
        )
        with (
            mock.patch(
                "shutil.which", side_effect=["/usr/bin/clang", "/usr/bin/xcrun"]
            ),
            mock.patch("subprocess.run", return_value=bad_cc),
        ):
            self.assertEqual(
                ("/usr/bin/clang", []), mod.resolve_host_clang("clang", "darwin")
            )
        ok_cc = subprocess.CompletedProcess(
            args=[], returncode=0, stdout=sys.executable + NL, stderr=""
        )
        empty_sdk = subprocess.CompletedProcess(
            args=[], returncode=1, stdout="", stderr=""
        )
        with (
            mock.patch(
                "shutil.which", side_effect=["/usr/bin/clang", "/usr/bin/xcrun"]
            ),
            mock.patch("subprocess.run", side_effect=[ok_cc, empty_sdk]),
        ):
            self.assertEqual(
                (sys.executable, []), mod.resolve_host_clang("clang", "darwin")
            )

        # 3. Host platform support matrix
        self.assertEqual((True, True), mod._host_supports_upstream("darwin", "mach"))
        self.assertEqual((True, False), mod._host_supports_upstream("darwin", "posix"))
        self.assertEqual((False, False), mod._host_supports_upstream("darwin", "linux"))
        self.assertEqual((True, True), mod._host_supports_upstream("linux", "linux"))
        self.assertEqual((True, True), mod._host_supports_upstream("freebsd14", "bsd"))
        self.assertEqual((False, False), mod._host_supports_upstream("win32", "posix"))

        # 4. cdd-c binary discovery & CST verification branches
        with tempfile.TemporaryDirectory() as tmp_cdd:
            self.assertEqual([], mod.verify_prototypes_with_cdd_c("cdd", [], tmp_cdd))
            with mock.patch(
                "subprocess.run",
                return_value=subprocess.CompletedProcess([], 0, "", ""),
            ):
                self.assertEqual(
                    [],
                    mod.verify_prototypes_with_cdd_c(
                        "cdd", ["int f(const char *restrict p);"], tmp_cdd
                    ),
                )
            with mock.patch(
                "subprocess.run",
                return_value=subprocess.CompletedProcess([], 1, "", "cst syntax err"),
            ):
                cdd_errs = mod.verify_prototypes_with_cdd_c(
                    "cdd", ["int f(void);"], tmp_cdd
                )
                self.assertEqual(1, len(cdd_errs))

            with mock.patch(
                "shutil.which", return_value="/usr/local/bin/cdd-c-transform"
            ):
                self.assertEqual(
                    "/usr/local/bin/cdd-c-transform",
                    mod.discover_cdd_c_binary(tmp_cdd),
                )
            sib_repo = os.path.join(tmp_cdd, "awm")
            os.makedirs(sib_repo, exist_ok=True)
            with mock.patch("shutil.which", return_value=None):
                self.assertIsNone(mod.discover_cdd_c_binary(sib_repo))
                sib_bin = os.path.join(tmp_cdd, "cdd-c", "build", "cdd-c-transform")
                os.makedirs(os.path.dirname(sib_bin), exist_ok=True)
                with open(sib_bin, "w", encoding="utf-8") as bf:
                    bf.write("#!/bin/sh\nexit 0\n")
                os.chmod(sib_bin, 0o755)
                self.assertEqual(sib_bin, mod.discover_cdd_c_binary(sib_repo))

        # 5. libclang diagnostic & FIELD_DECL ordering pass and fail branches
        class FakeDiag:
            """Mock libclang diagnostic record."""

            def __init__(self, severity: int) -> None:
                """Initialize diagnostic with severity level."""
                self.severity = severity

        class FakePointeeType:
            """Mock libclang Type wrapper returning pointee canonical declaration."""

            def __init__(self, decl: FakeCursor) -> None:
                """Initialize mock type resolving to decl."""
                self._decl = decl

            def get_pointee(self) -> FakePointeeType:
                """Return self as pointee type."""
                return self

            def get_canonical(self) -> FakePointeeType:
                """Return self as canonical type."""
                return self

            def get_declaration(self) -> FakeCursor:
                """Return target record declaration cursor."""
                return self._decl

        class FakeLocFile:
            """Mock libclang file location node."""

            def __init__(self, name: str) -> None:
                """Store file path name."""
                self.name = name

        class FakeLoc:
            """Mock libclang source location wrapper."""

            def __init__(self, file_name: str) -> None:
                """Initialize optional file wrapper."""
                self.file = FakeLocFile(file_name) if file_name else None

        class FakeCursor:
            """Mock libclang AST cursor node."""

            def __init__(
                self,
                kind: int,
                spelling: str,
                children: tuple[FakeCursor, ...] = (),
                bf_width: int = -1,
                var_type: FakePointeeType | None = None,
                fn_args: tuple[FakeCursor, ...] = (),
                file_name: str = "",
            ) -> None:
                """Initialize cursor with kind, spelling, children, bitfield width, and optional type."""
                self.kind = kind
                self.spelling = spelling
                self._children = children
                self._bf_width = bf_width
                self.type = var_type
                self._fn_args = fn_args
                self.location = FakeLoc(file_name) if file_name else None

            def get_children(self) -> tuple[FakeCursor, ...]:
                """Return child cursors."""
                return self._children

            def get_arguments(self) -> tuple[FakeCursor, ...]:
                """Return function parameter cursors."""
                return self._fn_args

            def get_bitfield_width(self) -> int:
                """Return bitfield width or -1 if not a bitfield."""
                return self._bf_width

        class FakeTU:
            """Mock libclang translation unit."""

            def __init__(
                self,
                diags: tuple[FakeDiag, ...],
                cursor: FakeCursor | None = None,
            ) -> None:
                """Initialize translation unit with diagnostics and optional root cursor."""
                self.diagnostics = diags
                self.cursor = cursor

        class FakeIndex:
            """Mock libclang index wrapper."""

            def __init__(
                self,
                diags: tuple[FakeDiag, ...],
                cursor: FakeCursor | None = None,
            ) -> None:
                """Initialize index returning FakeTU with diags and cursor."""
                self._diags = diags
                self._cursor = cursor

            def parse(
                self,
                _path: str,
                args: list[str],
                unsaved_files: list[tuple[str, str]],
            ) -> FakeTU:
                """Simulate parsing an unsaved C probe buffer with compiler args."""
                assert "-std=c89" in args and len(unsaved_files) == 1
                return FakeTU(self._diags, self._cursor)

        class FakeCindex:
            """Mock clang.cindex module namespace."""

            class CursorKind:
                """Mock libclang CursorKind enumeration values."""

                STRUCT_DECL = 2
                UNION_DECL = 3
                FIELD_DECL = 6
                FUNCTION_DECL = 8
                VAR_DECL = 9
                PARM_DECL = 10
                TYPEDEF_DECL = 20

            class Config:
                """Mock libclang Config loader."""

                loaded = False
                lib_file = ""

                @classmethod
                def set_library_file(cls, path: str) -> None:
                    """Record configured library path and mark Config loaded."""
                    cls.lib_file = path
                    cls.loaded = True

            class Diagnostic:
                """Mock diagnostic severity constants."""

                Error = 3

            class Index:
                """Mock Index factory."""

                diags: tuple[FakeDiag, ...] = ()
                cursor: FakeCursor | None = None

                @classmethod
                def create(cls) -> FakeIndex:
                    """Create a FakeIndex configured with cls.diags and cls.cursor."""
                    return FakeIndex(cls.diags, cls.cursor)

        class BareCindexNoKinds:
            """Mock cindex module lacking STRUCT_DECL/FIELD_DECL CursorKind attributes."""

            class CursorKind:
                """Empty CursorKind stub."""

        self.assertEqual(
            {},
            mod._collect_libclang_struct_fields(
                BareCindexNoKinds, FakeCursor(0, "root")
            ),
        )
        self.assertEqual(
            {},
            mod._collect_libclang_functions(BareCindexNoKinds, FakeCursor(0, "root")),
        )
        self.assertTrue(mod._check_libclang_field_order({}, {}, "allow_win32_reorder"))

        fn_root = FakeCursor(
            0,
            "tu_fns",
            (
                FakeCursor(
                    FakeCindex.CursorKind.FUNCTION_DECL,
                    "sys_skip",
                    fn_args=(FakeCursor(FakeCindex.CursorKind.PARM_DECL, ""),),
                    file_name="/tmp/ucrt/stdio.h",
                ),
                FakeCursor(
                    FakeCindex.CursorKind.FUNCTION_DECL,
                    "real_fn",
                    fn_args=(FakeCursor(FakeCindex.CursorKind.PARM_DECL, ""),),
                    file_name="/repo/inc/a.h",
                ),
                FakeCursor(
                    FakeCindex.CursorKind.FUNCTION_DECL,
                    "real_fn",
                    fn_args=(FakeCursor(FakeCindex.CursorKind.PARM_DECL, "good_p"),),
                    file_name="/repo/inc/a.h",
                ),
                FakeCursor(
                    FakeCindex.CursorKind.FUNCTION_DECL,
                    "real_fn",
                    fn_args=(FakeCursor(FakeCindex.CursorKind.PARM_DECL, ""),),
                    file_name="/repo/inc/a.h",
                ),
                FakeCursor(
                    FakeCindex.CursorKind.FUNCTION_DECL,
                    "anon_ast_fn",
                    fn_args=(FakeCursor(FakeCindex.CursorKind.PARM_DECL, ""),),
                ),
                FakeCursor(
                    FakeCindex.CursorKind.FUNCTION_DECL,
                    "tox_ast_fn",
                    fn_args=(FakeCursor(FakeCindex.CursorKind.PARM_DECL, "near"),),
                ),
                FakeCursor(
                    FakeCindex.CursorKind.FUNCTION_DECL,
                    "wrong_ast_fn",
                    fn_args=(FakeCursor(FakeCindex.CursorKind.PARM_DECL, "unrelated"),),
                ),
            ),
        )
        FakeCindex.Index.diags = ()
        FakeCindex.Index.cursor = fn_root
        param_only_errs = mod._libclang_parse_and_check_errors(
            FakeCindex,
            FakeCindex.Index.create(),
            mod.LibclangParseRequest(
                src="int x;",
                args=["-std=c89"],
                header_spec={
                    "__meta__": "skip",
                    "mac_skip": {
                        "prototype": "int mac_skip(int x);",
                        "allow_function_macro": True,
                    },
                    "bad_proto": {"prototype": "invalid"},
                    "absent_fn": {"prototype": "int absent_fn(int a);"},
                    "aliased_fn": {"prototype": "int aliased_fn(int good_p);"},
                    "anon_ast_fn": {"prototype": "int anon_ast_fn(int a);"},
                    "tox_ast_fn": {"prototype": "int tox_ast_fn(int a);"},
                    "wrong_ast_fn": {"prototype": "int wrong_ast_fn(int expected_p);"},
                },
                anchor_names=(),
                check_order=False,
                reorder_flag_key="",
                check_completeness=False,
                check_param_names=True,
                macro_redirects={"aliased_fn": "real_fn"},
            ),
        )
        self.assertEqual(3, len(param_only_errs))
        self.assertTrue(any("anonymous in AST" in e for e in param_only_errs))
        self.assertTrue(any("toxic Win32 macro" in e for e in param_only_errs))
        self.assertTrue(any("disagrees with canonical" in e for e in param_only_errs))
        _, empty_anchors = mod._build_libclang_probe_source(
            "a.h", {"__structs__": {"empty_s": {}, "non_dict": 1}}
        )
        self.assertEqual((), empty_anchors)

        aliased_rec = FakeCursor(
            FakeCindex.CursorKind.STRUCT_DECL,
            "aliased_impl",
            (
                FakeCursor(FakeCindex.CursorKind.FIELD_DECL, "ihl", (), bf_width=4),
                FakeCursor(FakeCindex.CursorKind.FIELD_DECL, "plain"),
                FakeCursor(
                    FakeCindex.CursorKind.UNION_DECL,
                    "",
                    (
                        FakeCursor(
                            FakeCindex.CursorKind.FIELD_DECL, "anon_bf", (), bf_width=3
                        ),
                        FakeCursor(FakeCindex.CursorKind.FIELD_DECL, "anon_v"),
                    ),
                ),
                FakeCursor(
                    FakeCindex.CursorKind.UNION_DECL,
                    "",
                    (FakeCursor(FakeCindex.CursorKind.FIELD_DECL, "sub_x"),),
                ),
                FakeCursor(
                    FakeCindex.CursorKind.FIELD_DECL,
                    "u",
                    (
                        FakeCursor(FakeCindex.CursorKind.VAR_DECL, "ign"),
                        FakeCursor(
                            FakeCindex.CursorKind.UNION_DECL,
                            "",
                            (FakeCursor(FakeCindex.CursorKind.FIELD_DECL, "sub_x"),),
                        ),
                    ),
                ),
                FakeCursor(FakeCindex.CursorKind.UNION_DECL, "", ()),
            ),
        )
        empty_rec = FakeCursor(FakeCindex.CursorKind.STRUCT_DECL, "empty_impl", ())
        non_rec_decl = FakeCursor(FakeCindex.CursorKind.VAR_DECL, "not_rec", ())

        root_ast = FakeCursor(
            0,
            "tu",
            (
                FakeCursor(
                    FakeCindex.CursorKind.STRUCT_DECL,
                    "pair",
                    (
                        FakeCursor(FakeCindex.CursorKind.FIELD_DECL, ""),
                        FakeCursor(FakeCindex.CursorKind.FIELD_DECL, "first"),
                        FakeCursor(FakeCindex.CursorKind.FIELD_DECL, "second"),
                    ),
                ),
                FakeCursor(
                    FakeCindex.CursorKind.UNION_DECL,
                    "u_val",
                    (
                        FakeCursor(FakeCindex.CursorKind.FIELD_DECL, "i"),
                        FakeCursor(FakeCindex.CursorKind.FIELD_DECL, "p"),
                    ),
                ),
                FakeCursor(FakeCindex.CursorKind.STRUCT_DECL, "", ()),
                FakeCursor(FakeCindex.CursorKind.STRUCT_DECL, "empty_named", ()),
                FakeCursor(
                    FakeCindex.CursorKind.TYPEDEF_DECL,
                    "td_pair_t",
                    (
                        FakeCursor(FakeCindex.CursorKind.VAR_DECL, "ignore"),
                        FakeCursor(FakeCindex.CursorKind.STRUCT_DECL, "", ()),
                        FakeCursor(
                            FakeCindex.CursorKind.STRUCT_DECL,
                            "",
                            (
                                FakeCursor(FakeCindex.CursorKind.FIELD_DECL, "a"),
                                FakeCursor(FakeCindex.CursorKind.FIELD_DECL, "b"),
                            ),
                        ),
                    ),
                ),
                FakeCursor(FakeCindex.CursorKind.VAR_DECL, "g_x"),
                FakeCursor(FakeCindex.CursorKind.VAR_DECL, "_awm_lc_s0"),
                FakeCursor(
                    FakeCindex.CursorKind.VAR_DECL,
                    "_awm_lc_s99",
                    var_type=FakePointeeType(aliased_rec),
                ),
                FakeCursor(
                    FakeCindex.CursorKind.VAR_DECL,
                    "_awm_lc_s1",
                    var_type=FakePointeeType(non_rec_decl),
                ),
                FakeCursor(
                    FakeCindex.CursorKind.VAR_DECL,
                    "_awm_lc_s2",
                    var_type=FakePointeeType(empty_rec),
                ),
                FakeCursor(
                    FakeCindex.CursorKind.VAR_DECL,
                    "_awm_lc_s3",
                    var_type=FakePointeeType(aliased_rec),
                ),
            ),
        )

        class FakeCindexNoUnion(FakeCindex):
            """Mock clang.cindex namespace without UNION_DECL on CursorKind."""

            class CursorKind:
                """CursorKind without UNION_DECL."""

                STRUCT_DECL = 2
                FIELD_DECL = 6
                TYPEDEF_DECL = 20
                VAR_DECL = 9

        no_union_recs = mod._collect_libclang_records(
            FakeCindexNoUnion,
            root_ast,
            ("s0", "s1", "s2", "struct aliased"),
        )
        self.assertIn("struct aliased", no_union_recs)
        full_recs = mod._collect_libclang_records(
            FakeCindex,
            root_ast,
            ("s0", "s1", "s2", "struct aliased"),
        )
        self.assertIn("union u_val", full_recs)
        self.assertIn("u.sub_x", full_recs["struct aliased"].nested_paths)
        self.assertIn("anon_v", full_recs["struct aliased"].nested_paths)
        self.assertEqual(3, full_recs["struct aliased"].bitfield_widths["anon_bf"])

        # Bitfield width mismatch, non-bitfield mismatch, missing & extra complete=true errors
        bf_and_complete_errs = mod._check_libclang_records(
            full_recs,
            mod.LibclangParseRequest(
                src="",
                args=[],
                header_spec={
                    "__structs__": {
                        "skip_non_dict": "x",
                        "union u_val": {
                            "is_union": True,
                            "complete": True,
                            "fields": {"i": "int", "p": "void *"},
                        },
                        "struct aliased": {
                            "complete": True,
                            "fields": {"plain": "int", "missing_f": "int"},
                            "bitfields": {
                                "ihl": {"type": "unsigned int", "width": 8},
                                "plain": {"type": "unsigned int", "width": 4},
                                "anon_bf": {"type": "unsigned int", "width": 3},
                            },
                        },
                    }
                },
                anchor_names=(),
                check_order=True,
                reorder_flag_key="allow_win32_reorder",
                check_completeness=True,
            ),
        )
        self.assertTrue(any("width 4 != expected 8" in e for e in bf_and_complete_errs))
        self.assertTrue(any("is not a bitfield" in e for e in bf_and_complete_errs))
        self.assertTrue(
            any(
                "missing upstream field(s): missing_f" in e
                for e in bf_and_complete_errs
            )
        )
        self.assertTrue(
            any("undocumented extra field(s)" in e for e in bf_and_complete_errs)
        )
        self.assertEqual(
            [],
            mod._check_libclang_records(
                full_recs,
                mod.LibclangParseRequest(
                    src="",
                    args=[],
                    header_spec={"__structs__": "none"},
                    anchor_names=(),
                    check_order=True,
                    reorder_flag_key="allow_win32_reorder",
                ),
            ),
        )

        with tempfile.TemporaryDirectory() as tmp_lc:
            os.makedirs(os.path.join(tmp_lc, "bin"), exist_ok=True)
            os.makedirs(os.path.join(tmp_lc, "lib"), exist_ok=True)
            fake_clang = os.path.join(tmp_lc, "bin", "clang")
            fake_dylib = os.path.join(tmp_lc, "lib", "libclang.dylib")
            with open(fake_dylib, "w", encoding="utf-8") as dlf:
                dlf.write("")
            lc_opts_miss = mod.VerificationOptions(clang_bin="/nonexistent/bin/clang")
            lc_opts_hit = mod.VerificationOptions(clang_bin=fake_clang)
            with (
                mock.patch("importlib.import_module", return_value=FakeCindex),
                mock.patch.object(
                    mod,
                    "_query_defined_macros",
                    return_value=(True, set(), {"aliased_fn": "real_fn"}, ""),
                ),
            ):
                FakeCindex.Config.loaded = False
                FakeCindex.Index.diags = (FakeDiag(1),)
                FakeCindex.Index.cursor = None
                self.assertTrue(
                    mod.verify_with_libclang("a.h", {}, ["inc"], lc_opts_miss)
                )
                FakeCindex.Index.cursor = root_ast
                spec_ordered: dict[str, object] = {
                    "__upstream__": "mach",
                    "__structs__": {
                        "struct pair": {"fields": {"first": "int", "second": "int"}},
                        "td_pair_t": {"fields": {"a": "int", "b": "int"}},
                        "struct absent_ast": {"fields": {"x": "int"}},
                    },
                }
                spec_reversed: dict[str, object] = {
                    "__upstream__": "mach",
                    "__structs__": {
                        "struct pair": {"fields": {"second": "int", "first": "int"}},
                    },
                }
                self.assertTrue(
                    mod.verify_with_libclang(
                        "a.h", spec_ordered, ["inc"], lc_opts_hit, ("-D_WIN32",)
                    )
                )
                self.assertEqual(fake_dylib, FakeCindex.Config.lib_file)
                with mock.patch.object(sys, "platform", "darwin"):
                    self.assertFalse(
                        mod.verify_with_libclang(
                            "a.h", spec_reversed, ["inc"], lc_opts_hit
                        )
                    )
                self.assertFalse(
                    mod.verify_with_libclang(
                        "a.h",
                        {"__upstream__": "posix", **spec_reversed},
                        ["inc"],
                        lc_opts_hit,
                        ("-D_WIN32",),
                    )
                )
                FakeCindex.Index.diags = (FakeDiag(3),)
                self.assertFalse(
                    mod.verify_with_libclang("a.h", {}, ["inc"], lc_opts_hit)
                )
                self.assertTrue(mod.has_working_libclang(fake_clang))
            with mock.patch(
                "importlib.import_module", side_effect=ImportError("no libclang")
            ):
                self.assertFalse(mod.has_working_libclang(fake_clang))

        # 6. End-to-end real Clang AST positive & negative tests in temporary workspace
        with tempfile.TemporaryDirectory() as tmp:
            os.makedirs(os.path.join(tmp, "include"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "mod_a", "include", "demo"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "mod_empty"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "build_skip", "include"), exist_ok=True)
            os.makedirs(os.path.join(tmp, "specs"), exist_ok=True)

            sub_hdr = os.path.join(tmp, "mod_a", "include", "demo", "sub.h")
            with open(sub_hdr, "w", encoding="utf-8") as subf:
                subf.write(
                    "/* UPSTREAM_REFERENCE: Solaris | Solaris 11.4 | <demo/sub.h> */"
                    + NL
                    + "/* ABI_INCOMPATIBLE(LLP64_WIDTH): count uses int on Win32. */"
                    + NL
                    + "typedef int sub_td_t;"
                    + NL
                )

            root_extra = os.path.join(tmp, "include", "extra_dep.h")
            with open(root_extra, "w", encoding="utf-8") as exf:
                exf.write(
                    "/* UPSTREAM_REFERENCE: Solaris | Solaris 11.4 | <extra_dep.h> */"
                    + NL
                    + '#include "demo/sub.h"'
                    + NL
                    + "struct nested_s { int v; };"
                    + NL
                )

            hdr_path = os.path.join(tmp, "mod_a", "include", "demo", "api.h")
            with open(hdr_path, "w", encoding="utf-8") as hf:
                hf.write(
                    "/* UPSTREAM_REFERENCE: Solaris | Solaris 11.4 | <demo/api.h> */"
                    + NL
                    + "#ifndef DEMO_API_H"
                    + NL
                    + "#define DEMO_API_H"
                    + NL
                    + "#include <stddef.h>"
                    + NL
                    + "#include <stdint.h>"
                    + NL
                    + '#include "sub.h"'
                    + NL
                    + "#include <extra_dep.h>"
                    + NL
                    + "typedef struct _opaque_h opaque_h_t;"
                    + NL
                    + "typedef int exact_td_t;"
                    + NL
                    + "typedef struct { int x; } any_td_t;"
                    + NL
                    + "#define DEMO_TAG_LEN 8"
                    + NL
                    + "struct demo_rec {"
                    + NL
                    + "  int count;"
                    + NL
                    + "  char tag[8];"
                    + NL
                    + "  char dyn[16];"
                    + NL
                    + "  struct nested_s nest;"
                    + NL
                    + "  int (*cb)(int);"
                    + NL
                    + "};"
                    + NL
                    + "int demo_add(int a, int b);"
                    + NL
                    + "#define demo_mac(x) ((x) + 1)"
                    + NL
                    + "#endif"
                    + NL
                )

            nomacro_broken_hdr = os.path.join(
                tmp, "mod_a", "include", "demo", "nomacro_broken.h"
            )
            with open(nomacro_broken_hdr, "w", encoding="utf-8") as nbf:
                nbf.write(
                    "/* UPSTREAM_REFERENCE: Solaris | Solaris 11.4 | <demo/nomacro_broken.h> */"
                    + NL
                    + "#ifdef AUTO_WIN_MSVC_NO_FUNCTION_MACROS"
                    + NL
                    + "#include <missing_under_nomacro_xyz.h>"
                    + NL
                    + "#endif"
                    + NL
                    + "int nm_ok(int a);"
                    + NL
                )

            leak_hdr = os.path.join(tmp, "mod_a", "include", "demo", "leak_macro.h")
            with open(leak_hdr, "w", encoding="utf-8") as lkf:
                lkf.write(
                    "/* UPSTREAM_REFERENCE: Solaris | Solaris 11.4 | <demo/leak_macro.h> */"
                    + NL
                    + "int my_close_impl(int fildes);"
                    + NL
                    + "#define close my_close_impl"
                    + NL
                )

            os.makedirs(os.path.join(tmp, "mod_a", "src"), exist_ok=True)
            with open(
                os.path.join(tmp, "mod_a", "src", "api.c"), "w", encoding="utf-8"
            ) as cf:
                cf.write(
                    "int demo_add(int a, int b) { return a + b; }"
                    + NL
                    + "static int local_only(int z) { return z; }"
                    + NL
                )

            broken_hdr = os.path.join(tmp, "mod_a", "include", "demo", "broken.h")
            with open(broken_hdr, "w", encoding="utf-8") as bhf:
                bhf.write("#include <nonexistent_xyz_header.h>" + NL)

            syntax_hdr = os.path.join(tmp, "mod_a", "include", "demo", "syntax_err.h")
            with open(syntax_hdr, "w", encoding="utf-8") as shf:
                shf.write(
                    "/* ABI_INCOMPATIBLE(BAD_CAT): invalid category. */"
                    + NL
                    + "int @syntax_err;"
                    + NL
                )

            good_spec = os.path.join(tmp, "specs", "good.json")
            good_payload = {
                "demo/api.h": {
                    "__upstream__": "solaris",
                    "__upstream_version__": "Solaris 11.4",
                    "__dependencies__": ["stddef.h"],
                    "__typedefs__": {
                        "opaque_h_t": "opaque",
                        "any_td_t": "any",
                        "exact_td_t": {
                            "type": "int",
                            "min_bits": 32,
                            "exact_bits": 32,
                            "signed": True,
                        },
                        "uintptr_t": {
                            "type": "any",
                            "pointer_bits": True,
                            "signed": False,
                        },
                        "sub_td_t": {},
                    },
                    "__structs__": {
                        "ignored_non_dict": "skip",
                        "no_fields_dict": {},
                        "struct demo_rec": {
                            "complete": True,
                            "fields": {
                                "count": ["long", "int"],
                                "tag": "char[DEMO_TAG_LEN]",
                                "dyn": "char[]",
                                "nest": "struct nested_s",
                                "cb": "int (*)(int)",
                            },
                        },
                    },
                    "ignored_meta": "skip",
                    "demo_add": {"prototype": "int demo_add(int a, int b);"},
                    "demo_mac": {
                        "prototype": "int demo_mac(int x);",
                        "allow_function_macro": True,
                    },
                }
            }
            with open(good_spec, "w", encoding="utf-8") as gf:
                json.dump(good_payload, gf)

            # Test header_metadata closure resolution for same-basename angle vs quote includes
            os.makedirs(os.path.join(tmp, "mod_a", "include", "machine"), exist_ok=True)
            top_same = os.path.join(tmp, "mod_a", "include", "same.h")
            sub_same = os.path.join(tmp, "mod_a", "include", "machine", "same.h")
            sib_quote = os.path.join(tmp, "mod_a", "include", "machine", "sib.h")
            with open(top_same, "w", encoding="utf-8") as tsf:
                tsf.write("typedef int top_same_td;" + NL)
            with open(sib_quote, "w", encoding="utf-8") as sqf:
                sqf.write("typedef int sib_quote_td;" + NL)
            with open(sub_same, "w", encoding="utf-8") as ssf:
                ssf.write(
                    "#include <same.h>"
                    + NL
                    + '#include "sib.h"'
                    + NL
                    + "#include <sib.h>"
                    + NL
                    + '#include "nonexistent_local.h"'
                    + NL
                )
            closure_txt = mod.header_metadata.read_repo_header_closure(
                mod.discover_include_dirs(tmp), sub_same
            )
            self.assertIn("top_same_td", closure_txt)
            self.assertIn("sib_quote_td", closure_txt)

            # Test bitfield, union, extra-field, nested-member, and invalid bitfield probes
            probe_errs: list[str] = []
            probe_tags: dict[str, str] = {}
            w32_probe_lines = mod._emit_win32_struct_probes(
                {
                    "__structs__": {
                        "struct bf_demo": {
                            "bitfields": {
                                "ok_bf": {
                                    "type": ["unsigned int", "unsigned short"],
                                    "width": 4,
                                },
                                "bad_bf": {"type": "unsigned int", "width": 0},
                            },
                            "win32_extra_fields": {"ext": "int"},
                            "nested_members": {"u.sub": "int"},
                        }
                    }
                },
                probe_tags,
                "demo/api.h",
                probe_errs,
            )
            self.assertEqual(1, len(probe_errs))
            self.assertTrue(any("_s->ok_bf" in l for l in w32_probe_lines))
            host_strict_bf = mod._emit_host_struct_probes(
                "linux",
                {
                    "__structs__": {
                        "empty_st": {},
                        "struct bf_demo": {
                            "bitfields": {
                                "ok_bf": {"type": "unsigned int", "width": 4}
                            },
                            "nested_members": {"u.sub": "int"},
                        },
                    }
                },
                True,
            )
            self.assertTrue(any("_s->ok_bf = (" in l for l in host_strict_bf))
            host_loose_bf = mod._emit_host_struct_probes(
                "darwin",
                {
                    "__structs__": {
                        "struct bf_demo": {
                            "bitfields": {
                                "ok_bf": {"type": "unsigned int", "width": 4}
                            },
                            "nested_members": {"u.sub": "int"},
                        }
                    }
                },
                False,
            )
            self.assertTrue(any("_s->ok_bf = 0;" in l for l in host_loose_bf))

            # Positive run via main() and --list-abi-footguns
            self.assertEqual(
                0,
                mod.main(["--repo-root", tmp, "--list-abi-footguns"]),
            )
            self.assertEqual(
                0,
                mod.main(
                    ["--repo-root", tmp, "--no-host-check", "--no-libclang", good_spec]
                ),
            )

            # Negative runs: wrong signature, invalid proto, broken include, missing header, bad json, libclang failure, provenance/waiver errors
            dup_anon_hdr = os.path.join(tmp, "mod_a", "include", "demo", "dup_anon.h")
            with open(dup_anon_hdr, "w", encoding="utf-8") as dahf:
                dahf.write(
                    "/* UPSTREAM_REFERENCE: Solaris | Solaris 11.4 | <demo/dup_anon.h> */"
                    + NL
                    + "int dup_decl(int x);"
                    + NL
                    + "int dup_decl(int);"
                    + NL
                )
            bad_spec = os.path.join(tmp, "specs", "bad.json")
            with open(bad_spec, "w", encoding="utf-8") as bf:
                json.dump(
                    {
                        "demo/missing.h": {},
                        "demo/dup_anon.h": {
                            "__upstream_version__": "Solaris 11.4",
                            "dup_decl": {"prototype": "int dup_decl(int wrong_spec);"},
                        },
                        "demo/broken.h": {
                            "__upstream_version__": "Solaris 11.4",
                            "__dependencies__": "not-a-list",
                            "__structs__": {
                                "struct s": {"allow_win32_reorder": True, "fields": {}}
                            },
                            "w_fn": {
                                "prototype": "int w_fn(int a);",
                                "win32_prototype": "int w_fn(long a);",
                            },
                        },
                        "demo/syntax_err.h": {},
                        "demo/nomacro_broken.h": {
                            "__upstream_version__": "Solaris 11.4",
                            "nm_ok": {"prototype": "int nm_ok(int a);"},
                        },
                        "demo/leak_macro.h": {
                            "__upstream_version__": "Solaris 11.4",
                            "my_close_impl": {
                                "prototype": "int my_close_impl(int fildes);"
                            },
                        },
                        "demo/api.h": {
                            "__upstream_version__": "WrongVersion 9.9",
                            "__typedefs__": {"exact_td_t": "void *"},
                            "__structs__": {
                                "struct demo_rec": {"fields": {"count": "char *"}},
                                "struct demo_arr_w": {
                                    "fields": {"tag": ["char[4]", "char[8]"]},
                                    "bitfields": {
                                        "bf_w": {
                                            "type": ["unsigned int", "unsigned long"],
                                            "width": 4,
                                        },
                                        "bf_same": {"type": "unsigned int", "width": 2},
                                    },
                                    "win32_extra_fields": {"extra_f": "int"},
                                },
                            },
                            "demo_add": {"prototype": "void *demo_add(char *a);"},
                            "demo_mac": {"prototype": "int demo_mac(int x);"},
                            "unnamed_spec_fn": {
                                "prototype": "int unnamed_spec_fn(int);"
                            },
                            "toxic_spec_fn": {
                                "prototype": "int toxic_spec_fn(int max);"
                            },
                            "unparseable_fn": {"prototype": "garbage"},
                        },
                    },
                    bf,
                )
            invalid_json = os.path.join(tmp, "specs", "invalid.json")
            with open(invalid_json, "w", encoding="utf-8") as ijf:
                ijf.write("{invalid")

            with mock.patch.object(
                mod,
                "collect_libclang_errors",
                return_value=["libclang reported parse/field-order errors"],
            ):
                errs = mod.verify_all_specs(
                    tmp,
                    [good_spec, bad_spec, invalid_json],
                    mod.VerificationOptions(
                        clang_bin="clang",
                        check_host=False,
                        use_libclang=True,
                        cdd_c_bin=None,
                    ),
                )
            os.remove(dup_anon_hdr)
            self.assertTrue(any("failed to parse JSON" in e for e in errs))
            self.assertTrue(any("not found in repository" in e for e in errs))
            self.assertTrue(
                any("libclang reported parse/field-order errors" in e for e in errs)
            )
            self.assertTrue(
                any("missing UPSTREAM_REFERENCE comment" in e for e in errs)
            )
            self.assertTrue(any("disagrees with spec" in e for e in errs))
            self.assertTrue(any("invalid ABI_INCOMPATIBLE category" in e for e in errs))
            self.assertTrue(any("declares Win32 waiver(s)" in e for e in errs))
            self.assertTrue(
                any(
                    "widens/alters fixed array bound(s)" in e
                    and "ABI_INCOMPATIBLE(STRUCT_LAYOUT)" in e
                    for e in errs
                )
            )
            self.assertEqual(
                [],
                mod.header_metadata.collect_array_bound_layout_waivers(
                    {"__structs__": "none"}
                ),
            )
            self.assertEqual(
                [],
                mod.header_metadata.collect_extra_field_layout_waivers(
                    {"__structs__": "none"}
                ),
            )
            self.assertTrue(
                any(
                    "declares win32_extra_fields" in e
                    and "ABI_INCOMPATIBLE(STRUCT_LAYOUT)" in e
                    for e in errs
                )
            )
            layout_hdr = os.path.join(tmp, "mod_a", "include", "demo", "layout_ok.h")
            with open(layout_hdr, "w", encoding="utf-8") as lhf:
                lhf.write(
                    "/* UPSTREAM_REFERENCE: Solaris | Solaris 11.4 | <demo/layout_ok.h> */"
                    + NL
                    + "/* ABI_INCOMPATIBLE(STRUCT_LAYOUT): MAX_PATH widened buffer. */"
                    + NL
                    + "struct lay_s { char p[260]; };"
                    + NL
                )
            self.assertEqual(
                [],
                mod.header_metadata.validate_header_provenance_and_waivers(
                    mod.header_metadata.HeaderProvenanceContext(
                        spec_path=good_spec,
                        header_name="demo/layout_ok.h",
                        hdr_file=layout_hdr,
                        header_spec={
                            "__upstream_version__": "Solaris 11.4",
                            "__structs__": {
                                "struct lay_s": {
                                    "fields": {"p": ["char[32]", "char[260]"]}
                                }
                            },
                        },
                        include_dirs=mod.discover_include_dirs(tmp),
                    )
                ),
            )
            self.assertTrue(any("failed preprocessing" in e for e in errs))
            self.assertTrue(any("AST compilation failure" in e for e in errs))
            self.assertTrue(any("Unable to parse C prototype" in e for e in errs))
            self.assertTrue(any("signature/struct mismatch" in e for e in errs))

            # Live host SDK branches (strict mach pass/fail, non-strict posix, absent posix header, missing strict header)
            host_ctx = mod.CompilerContext(
                clang_bin="clang",
                win32_flags=(),
                host_sysroot_flags=(),
                platform_name="linux",
                work_dir=tmp,
                check_host=True,
            )
            self.assertEqual(
                [],
                mod._verify_header_on_live_host_sdk(
                    host_ctx,
                    "absent_optional_posix.h",
                    {"__upstream__": "posix"},
                    90,
                ),
            )
            missing_native = mod._verify_header_on_live_host_sdk(
                host_ctx,
                "absent_required_linux.h",
                {"__upstream__": "linux"},
                91,
            )
            self.assertEqual(1, len(missing_native))
            self.assertEqual(
                [],
                mod._verify_header_on_live_host_sdk(
                    host_ctx,
                    "linux-internal-shim.h",
                    {"__upstream__": "linux"},
                    910,
                ),
            )

            # Strict host probe emission + host compile pass & fail on <stdint.h> / <stdlib.h>
            darwin_ctx = mod.CompilerContext(
                clang_bin="clang",
                win32_flags=(),
                host_sysroot_flags=(),
                platform_name="darwin",
                work_dir=tmp,
                check_host=True,
            )
            posix_stdlib_spec: dict[str, object] = {
                "__upstream__": "posix",
                "__typedefs__": {"size_t": "any"},
                "__structs__": {
                    "skip_non_dict": 1,
                    "div_t": {"fields": {"quot": "int", "rem": "int"}},
                },
                "skip_meta": "x",
                "fdatasync": {"prototype": "int fdatasync(int fd);"},
                "bad_proto": {"prototype": "invalid"},
                "atoi": {"prototype": "int atoi(const char *s);"},
            }
            self.assertEqual(
                [],
                mod._verify_header_on_live_host_sdk(
                    darwin_ctx, "stdlib.h", posix_stdlib_spec, 92
                ),
            )
            self.assertTrue(
                any(
                    "quot" in line
                    for line in mod._emit_host_struct_probes(
                        "linux", posix_stdlib_spec, False
                    )
                )
            )
            strict_linux_stdlib: dict[str, object] = {
                "__upstream__": "linux",
                "__typedefs__": {"div_t": "any"},
                "__structs__": {
                    "div_t": {"fields": {"quot": ["int", "long"], "rem": "int"}}
                },
                "atoi": {"prototype": "int atoi(const char *s);"},
            }
            self.assertEqual(
                [],
                mod._verify_header_on_live_host_sdk(
                    host_ctx, "stdlib.h", strict_linux_stdlib, 93
                ),
            )
            strict_fail_stdlib: dict[str, object] = {
                "__upstream__": "linux",
                "no_such_host_symbol_xyz": {
                    "prototype": "int no_such_host_symbol_xyz(void);"
                },
            }
            host_fail_errs = mod._verify_header_on_live_host_sdk(
                host_ctx, "stdlib.h", strict_fail_stdlib, 94
            )
            self.assertEqual(1, len(host_fail_errs))
            # Typed macro probe emitted in host function probe
            macro_probes = mod._emit_host_function_probes(
                "linux",
                {"mac_fn": {"prototype": "int mac_fn(int x);"}},
                {"mac_fn"},
                False,
            )
            self.assertEqual(1, len(macro_probes))
            self.assertIn("mac_fn(x)", macro_probes[0])
            # Non-dict __structs__ in _emit_win32_struct_probes & _emit_host_struct_probes
            self.assertEqual(
                [], mod._emit_win32_struct_probes({"__structs__": "none"}, {})
            )
            self.assertEqual(
                [],
                mod._emit_host_struct_probes("linux", {"__structs__": "none"}, False),
            )
            # Execute header job with check_host=True
            synth_sub = os.path.join(tmp, "_synth")
            os.makedirs(synth_sub, exist_ok=True)
            exec_errs = mod._execute_header_job(
                darwin_ctx._replace(
                    win32_flags=mod._build_win32_flags(
                        mod.discover_include_dirs(tmp),
                        *mod.build_synthetic_win32_sysroot(synth_sub),
                    )
                ),
                (95, "demo/api.h", good_payload["demo/api.h"]),
            )
            self.assertEqual([], exec_errs)
            # Default options=None in verify_all_specs & cdd_c_bin branch
            with mock.patch(
                "subprocess.run",
                return_value=subprocess.CompletedProcess([], 0, "", ""),
            ):
                self.assertEqual(
                    [],
                    mod.verify_all_specs(
                        tmp,
                        [good_spec],
                        mod.VerificationOptions(
                            clang_bin="clang", check_host=False, cdd_c_bin="fake-cdd"
                        ),
                    ),
                )
            self.assertEqual([], mod.verify_all_specs(tmp, [good_spec]))

            # CLI failure exit paths & __main__ execution
            empty_repo = os.path.join(tmp, "empty_repo")
            os.makedirs(empty_repo, exist_ok=True)
            self.assertEqual([], mod.discover_include_dirs(empty_repo))
            self.assertEqual(1, mod.main(["--repo-root", empty_repo]))
            self.assertEqual(
                1,
                mod.main(
                    ["--repo-root", tmp, "--clang", "no-such-clang-xyz", good_spec]
                ),
            )
            self.assertEqual(
                1, mod.main(["--repo-root", tmp, "--no-host-check", bad_spec])
            )
            with mock.patch.object(
                sys,
                "argv",
                [abs_path, "--repo-root", tmp, "--no-host-check", good_spec],
            ):
                with self.assertRaises(SystemExit) as main_ok:
                    runpy.run_path(abs_path, run_name="__main__")
                self.assertEqual(0, main_ok.exception.code)


if __name__ == "__main__":  # pragma: no cover
    unittest.main()
