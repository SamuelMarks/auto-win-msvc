"""Enforce C AST signature, prototype, provenance, ABI-waiver, and struct alignment.

Validates that auto-win-msvc public headers align semantically with upstream
POSIX, BSD (FreeBSD/OpenBSD/NetBSD), macOS Mach, Linux, and Solaris headers across:
- Top-of-header UPSTREAM_REFERENCE version provenance vs specs/*.json
- Bidirectional ABI_INCOMPATIBLE(<CATEGORY>) waiver governance and reporting
- Function names, function-like macro restrictions, and strict prototypes
- Function arity (including multi-arity variadic call probes and K&R rejection)
- Function prototypes and exact parameter/return C types
- Struct names, typedef names, field names, field C types, and field ordering
  (via offsetof monotonicity, positional aggregate initializers, and libclang AST)
"""

from __future__ import annotations

import argparse
import glob
import importlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from typing import Any, NamedTuple

from scripts import c89_ast_probes, header_metadata

discover_include_dirs = header_metadata.discover_include_dirs
find_repo_header = header_metadata.find_repo_header
scan_abi_footguns = header_metadata.scan_abi_footguns
format_abi_footguns_markdown = header_metadata.format_abi_footguns_markdown

ParsedPrototype = c89_ast_probes.ParsedPrototype
StructOrderRequest = c89_ast_probes.StructOrderRequest
build_synthetic_win32_sysroot = c89_ast_probes.build_synthetic_win32_sysroot
split_top_level_params = c89_ast_probes.split_top_level_params
parse_c_prototype = c89_ast_probes.parse_c_prototype
build_struct_field_probe = c89_ast_probes.build_struct_field_probe
build_struct_bitfield_probe = c89_ast_probes.build_struct_bitfield_probe
resolve_bitfield_spec = c89_ast_probes.resolve_bitfield_spec
build_struct_order_and_completeness_probes = (
    c89_ast_probes.build_struct_order_and_completeness_probes
)
build_typedef_probe = c89_ast_probes.build_typedef_probe
build_function_probe = c89_ast_probes.build_function_probe

_DARWIN_POSIX_FIELD_ALIASES = {
    "st_atim": "st_atimespec",
    "st_mtim": "st_mtimespec",
    "st_ctim": "st_ctimespec",
}

_DARWIN_ABSENT_POSIX_SYMBOLS = frozenset(
    {
        "fdatasync",
        "fexecve",
        "posix_fadvise",
        "posix_fallocate",
        "pthread_condattr_setclock",
        "pthread_getcpuclockid",
        "pthread_mutex_consistent",
        "pthread_mutexattr_setrobust",
        "pthread_setschedprio",
        "sem_timedwait",
    }
)

_PROTECTED_MEMBER_MACRO_NAMES = frozenset(
    {
        "accept",
        "access",
        "bind",
        "chdir",
        "close",
        "connect",
        "dup",
        "dup2",
        "fstat",
        "getcwd",
        "listen",
        "lstat",
        "open",
        "poll",
        "read",
        "recv",
        "rmdir",
        "select",
        "send",
        "shutdown",
        "sleep",
        "stat",
        "unlink",
        "write",
    }
)

_MEMBER_COLLISION_PROBE_DECL = (
    "struct _awm_member_collision_probe { "
    "int close; int read; int write; int open; int poll; int stat; "
    "};"
)


class AstRecordInfo(NamedTuple):
    """Extracted direct/anonymous fields, bitfield widths, and nested paths of a C record."""

    fields: list[str]
    bitfield_widths: dict[str, int]
    nested_paths: set[str]


class LibclangParseRequest(NamedTuple):
    """Parameters for a single libclang parse, bitfield-width, completeness, and param check."""

    src: str
    args: list[str]
    header_spec: dict[str, object]
    anchor_names: tuple[str, ...]
    check_order: bool
    reorder_flag_key: str
    check_completeness: bool = False
    check_param_names: bool = False
    macro_redirects: dict[str, str] | None = None


class CompilerContext(NamedTuple):
    """Shared compiler settings and temporary directory for header verification jobs."""

    clang_bin: str
    win32_flags: tuple[str, ...]
    host_sysroot_flags: tuple[str, ...]
    platform_name: str
    work_dir: str
    check_host: bool = True


class VerificationOptions(NamedTuple):
    """Configuration options controlling a full spec verification run."""

    clang_bin: str = "clang"
    host_sysroot_flags: tuple[str, ...] = ()
    check_host: bool = True
    use_libclang: bool = False
    cdd_c_bin: str | None = None


def resolve_host_clang(
    clang_arg: str, platform_name: str
) -> tuple[str | None, list[str]]:
    """Resolve the direct Clang binary and optional macOS SDK -isysroot flags."""
    found = shutil.which(clang_arg)
    if found is None:
        return None, []
    if platform_name == "darwin" and os.path.basename(found) == "clang":
        xcrun_bin = shutil.which("xcrun")
        if xcrun_bin:
            cc_res = subprocess.run(
                [xcrun_bin, "-f", "clang"], capture_output=True, text=True, check=False
            )
            sdk_res = subprocess.run(
                [xcrun_bin, "--show-sdk-path"],
                capture_output=True,
                text=True,
                check=False,
            )
            direct_cc = cc_res.stdout.strip()
            sdk_path = sdk_res.stdout.strip()
            if cc_res.returncode == 0 and os.path.isfile(direct_cc):
                extra = (
                    ["-isysroot", sdk_path]
                    if sdk_res.returncode == 0 and sdk_path
                    else []
                )
                return direct_cc, extra
    return found, []


def _query_defined_macros(
    clang_bin: str,
    base_flags: tuple[str, ...],
    include_lines: list[str],
    probe_file: str,
) -> tuple[bool, set[str], dict[str, str], str]:
    """Run clang -E -dM and return (ok, fn_like_macros, object_like_ident_redirects, stderr)."""
    with open(probe_file, "w", encoding="utf-8") as handle:
        handle.write("\n".join(include_lines) + "\n")
    res = subprocess.run(
        [clang_bin, *base_flags, "-E", "-dM", probe_file],
        capture_output=True,
        text=True,
        check=False,
    )
    if res.returncode != 0:
        return False, set(), {}, res.stderr
    fn_macros = set(
        re.findall(r"^#define\s+([A-Za-z_]\w*)\(", res.stdout, re.MULTILINE)
    )
    obj_redirects = dict(
        re.findall(
            r"^#define\s+([A-Za-z_]\w*)\s+([A-Za-z_]\w*)\s*$",
            res.stdout,
            re.MULTILINE,
        )
    )
    return True, fn_macros, obj_redirects, ""


def _query_defined_function_macros(
    clang_bin: str,
    base_flags: tuple[str, ...],
    include_lines: list[str],
    probe_file: str,
) -> tuple[bool, set[str], str]:
    """Run clang -E -dM on include_lines and return (ok, set_of_fn_like_macros, stderr)."""
    ok, fn_macros, _, err = _query_defined_macros(
        clang_bin, base_flags, include_lines, probe_file
    )
    return ok, fn_macros, err


def _header_include_lines(
    header_name: str, header_spec: dict[str, object]
) -> list[str]:
    """Construct ordered #include lines for <stddef.h>, __dependencies__, and header_name."""
    deps_obj = header_spec.get("__dependencies__", [])
    deps = [str(dep) for dep in deps_obj] if isinstance(deps_obj, list) else []
    ordered = ["stddef.h", *[d for d in deps if d != "stddef.h"]]
    lines = [f"#include <{dep}>" for dep in ordered]
    if header_name != "stddef.h":
        lines.append(f"#include <{header_name}>")
    return lines


def _emit_win32_typedef_probes(
    header_spec: dict[str, object], tag_map: dict[str, str]
) -> list[str]:
    """Emit typedef C89 verification statements for Win32 polyfill checks."""
    lines: list[str] = []
    typedefs_obj = header_spec.get("__typedefs__")
    if isinstance(typedefs_obj, dict):
        for idx, (td_name, td_expected) in enumerate(typedefs_obj.items()):
            tid = f"t{idx}"
            tag_map[tid] = f"typedef '{td_name}' (expected {td_expected})"
            lines.extend(build_typedef_probe(str(td_name), td_expected, tid))
    return lines


def _is_union_spec(st_name: str, st_info: dict[str, object]) -> bool:
    """Return True if st_name or st_info denotes a C union type."""
    return st_info.get("is_union") is True or st_name.strip().startswith("union ")


def _as_member_dict(st_info: dict[str, object], key: str) -> dict[str, object]:
    """Return st_info[key] when it is a dictionary, otherwise an empty dictionary."""
    val = st_info.get(key)
    return val if isinstance(val, dict) else {}


def _has_spec_members(st_info: dict[str, object]) -> bool:
    """Return True if st_info declares fields, bitfields, extra fields, or nested members."""
    return any(
        _as_member_dict(st_info, key)
        for key in ("fields", "bitfields", "win32_extra_fields", "nested_members")
    )


def _emit_win32_struct_member_body(
    header_name: str,
    st_name: str,
    st_info: dict[str, object],
    s_idx: int,
    tag_map: dict[str, str],
    errors: list[str],
) -> list[str]:
    """Emit function-scoped member, extra-field, bitfield, and nested-member probes."""
    body: list[str] = []
    for prefix, src_map in (
        ("f", _as_member_dict(st_info, "fields")),
        ("x", _as_member_dict(st_info, "win32_extra_fields")),
        ("n", _as_member_dict(st_info, "nested_members")),
    ):
        for f_idx, (fld_name, fld_spec) in enumerate(src_map.items()):
            fid = f"{prefix}{s_idx}_{f_idx}"
            exp_ft = c89_ast_probes.resolve_field_type(fld_spec, for_win32=True)
            tag_map[fid] = f"field '{st_name}.{fld_name}' (expected '{exp_ft}')"
            body.extend(
                f"  {s}" for s in build_struct_field_probe(str(fld_name), exp_ft, fid)
            )
    for b_idx, (bf_name, bf_spec) in enumerate(
        _as_member_dict(st_info, "bitfields").items()
    ):
        bid = f"b{s_idx}_{b_idx}"
        try:
            bf_type, bf_width = resolve_bitfield_spec(bf_spec, for_win32=True)
        except ValueError as exc:
            errors.append(f"<{header_name}> {st_name}.{bf_name}: {exc}")
            continue
        tag_map[bid] = (
            f"bitfield '{st_name}.{bf_name}' (expected '{bf_type} : {bf_width}')"
        )
        body.extend(
            f"  {s}" for s in build_struct_bitfield_probe(str(bf_name), bf_type, bid)
        )
    return body


def _emit_win32_struct_probes(
    header_spec: dict[str, object],
    tag_map: dict[str, str],
    header_name: str = "",
    errors: list[str] | None = None,
) -> list[str]:
    """Emit struct, field-type, bitfield, nested-member, order, and completeness probes."""
    lines: list[str] = []
    err_sink = errors if errors is not None else []
    structs_obj = header_spec.get("__structs__")
    if not isinstance(structs_obj, dict):
        return lines
    for s_idx, (st_name, st_info) in enumerate(structs_obj.items()):
        if not isinstance(st_info, dict):
            continue
        fields_obj = _as_member_dict(st_info, "fields")
        bitfields_obj = _as_member_dict(st_info, "bitfields")
        extra_obj = _as_member_dict(st_info, "win32_extra_fields")
        if not _has_spec_members(st_info):
            continue
        tag_map[f"s{s_idx}"] = f"struct '{st_name}'"
        req = StructOrderRequest(
            st_name=str(st_name),
            fields_obj=fields_obj,
            for_win32=True,
            check_order=st_info.get("allow_win32_reorder") is not True,
            is_complete=st_info.get("complete") is True,
            tag_prefix=f"w{s_idx}",
            is_union=_is_union_spec(str(st_name), st_info),
            skip_positional_init=bool(bitfields_obj or extra_obj),
        )
        lines.extend(build_struct_order_and_completeness_probes(req, tag_map))
        lines.append(f"static void _awm_st_s{s_idx}({st_name} *_s) {{")
        lines.extend(
            _emit_win32_struct_member_body(
                header_name, str(st_name), st_info, s_idx, tag_map, err_sink
            )
        )
        lines.extend(["  (void)_s;", "}"])
    return lines


def _extract_variadic_probes(sym_info: dict[str, object]) -> list[list[str]]:
    """Extract optional variadic_call_probes lists of C argument types from sym_info."""
    raw = sym_info.get("variadic_call_probes")
    if not isinstance(raw, list):
        return []
    return [
        [str(arg_t) for arg_t in call_list]
        for call_list in raw
        if isinstance(call_list, list)
    ]


def _emit_single_win32_fn_probe(
    header_name: str,
    sym: str,
    sym_info: dict[str, object],
    is_macro: bool,
    kid: str,
) -> tuple[str, list[str], str | None]:
    """Build C89 probe lines for one Win32 function entry, returning (desc, lines, err)."""
    if is_macro and sym_info.get("allow_function_macro") is not True:
        return (
            "",
            [],
            f"<{header_name}>: symbol '{sym}' is implemented as a function-like "
            "#define macro without 'allow_function_macro: true' "
            "(true C functions must be addressable via &fn)",
        )
    proto_str = str(sym_info.get("win32_prototype", sym_info["prototype"]))
    try:
        parsed = parse_c_prototype(sym, proto_str)
        if parsed.has_unnamed_params:
            return (
                "",
                [],
                f"<{header_name}>: spec prototype for '{sym}' contains unnamed "
                f"parameter(s) (canonical upstream parameter names required): {proto_str}",
            )
        for p_name in parsed.param_names:
            if p_name in header_metadata.TOXIC_WIN32_PARAM_NAMES:
                return (
                    "",
                    [],
                    f"<{header_name}>: spec prototype for '{sym}' uses toxic Win32 "
                    f"macro parameter name '{p_name}': {proto_str}",
                )
        probes = build_function_probe(
            parsed, is_macro, kid, _extract_variadic_probes(sym_info)
        )
    except ValueError as exc:
        return "", [], f"<{header_name}>: {exc}"
    return f"function '{sym}' (expected '{proto_str}')", probes, None


def _emit_win32_function_probes(
    header_name: str,
    header_spec: dict[str, object],
    fn_macros: set[str],
    tag_map: dict[str, str],
    errors: list[str],
) -> list[str]:
    """Emit function and function-like macro C89 signature probes for Win32 polyfill checks."""
    lines: list[str] = []
    for k_idx, (sym, sym_info) in enumerate(header_spec.items()):
        is_fn = (
            not (sym.startswith("__") and sym.endswith("__"))
            and isinstance(sym_info, dict)
            and "prototype" in sym_info
        )
        if is_fn and isinstance(sym_info, dict):
            kid = f"k{k_idx}"
            desc, probe_lines, err = _emit_single_win32_fn_probe(
                header_name, sym, sym_info, sym in fn_macros, kid
            )
            if err is not None:
                errors.append(err)
            else:
                tag_map[kid] = desc
                lines.extend(probe_lines)
    return lines


def _run_clang_check(
    clang_bin: str, flags: list[str], tu_path: str
) -> subprocess.CompletedProcess[str]:
    """Compile tu_path in syntax-only mode with strict prototype, initializer, and pointer checks."""
    return subprocess.run(
        [
            clang_bin,
            *flags,
            "-fsyntax-only",
            "-Wstrict-prototypes",
            "-Werror=strict-prototypes",
            "-Wold-style-definition",
            "-Werror=old-style-definition",
            "-Wmissing-field-initializers",
            "-Werror=missing-field-initializers",
            "-Werror=excess-initializers",
            "-Werror=incompatible-pointer-types",
            "-Werror=implicit-function-declaration",
            "-Wno-unused-function",
            "-Wno-unused-variable",
            tu_path,
        ],
        capture_output=True,
        text=True,
        check=False,
    )


def _format_compile_failure(
    header_name: str, stderr: str, tag_map: dict[str, str]
) -> str:
    """Format a Clang compilation failure against tag_map probe identifiers."""
    matched = [desc for tid, desc in tag_map.items() if f"_{tid}" in stderr]
    diag = "\n  ".join(line.strip() for line in stderr.splitlines() if "error:" in line)
    summary = "; ".join(dict.fromkeys(matched)) or "AST compilation failure"
    return f"<{header_name}> signature/struct mismatch [{summary}]:\n  {diag}"


def _verify_no_function_macros_hygiene(
    ctx: CompilerContext,
    header_name: str,
    include_lines: list[str],
    slot_id: int,
) -> list[str]:
    """Verify AUTO_WIN_MSVC_NO_FUNCTION_MACROS=1 suppresses protected member-clobbering macros."""
    probe_file = os.path.join(ctx.work_dir, f"_w32_nomacro_{slot_id}.c")
    with open(probe_file, "w", encoding="utf-8") as handle:
        handle.write("\n".join([*include_lines, _MEMBER_COLLISION_PROBE_DECL, ""]))
    res = subprocess.run(
        [
            ctx.clang_bin,
            *ctx.win32_flags,
            "-DAUTO_WIN_MSVC_NO_FUNCTION_MACROS=1",
            "-E",
            "-dM",
            probe_file,
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    if res.returncode != 0:
        return [
            f"<{header_name}> failed preprocessing under AUTO_WIN_MSVC_NO_FUNCTION_MACROS=1:\n"
            f"{res.stderr.strip()}"
        ]
    defined_macros = set(
        re.findall(r"^#define\s+([A-Za-z_]\w*)\b", res.stdout, re.MULTILINE)
    )
    leaked = sorted(_PROTECTED_MEMBER_MACRO_NAMES & defined_macros)
    if leaked:
        return [
            f"<{header_name}> leaks struct-member-clobbering #define macro(s) "
            f"under AUTO_WIN_MSVC_NO_FUNCTION_MACROS=1: {', '.join(leaked)}"
        ]
    return []


def _extract_non_sysroot_preprocessed_c(preprocessed: str) -> str:
    """Keep only preprocessed C lines originating outside synthetic /vc/ and /ucrt/."""
    out: list[str] = []
    in_sysroot = False
    for line in preprocessed.splitlines():
        if line.startswith("# "):
            norm = line.replace("\\", "/")
            in_sysroot = "/vc/" in norm or "/ucrt/" in norm
        elif not in_sysroot:
            out.append(line)
    return "\n".join(out)


def _check_preprocessed_win32_param_names(
    ctx: CompilerContext,
    header_name: str,
    header_spec: dict[str, object],
    redirects: dict[str, str],
    probe_file: str,
) -> list[str]:
    """Verify preprocessed Win32 in-repo function parameter names match spec canonical names."""
    res = subprocess.run(
        [ctx.clang_bin, *ctx.win32_flags, "-E", probe_file],
        capture_output=True,
        text=True,
        check=False,
    )
    filtered = _extract_non_sysroot_preprocessed_c(res.stdout)
    sigs: dict[str, tuple[str, ...]] = {}
    for sig in header_metadata.scan_c_function_signatures(
        filtered, definitions_only=False
    ):
        if sig.name not in sigs or all(sig.param_names):
            sigs[sig.name] = sig.param_names
    req = LibclangParseRequest(
        src="",
        args=[],
        header_spec=header_spec,
        anchor_names=(),
        check_order=False,
        reorder_flag_key="",
        macro_redirects=redirects,
    )
    return [
        f"<{header_name}>: {err}" for err in _check_libclang_function_params(sigs, req)
    ]


def _verify_header_on_win32_polyfill(
    ctx: CompilerContext, header_name: str, header_spec: dict[str, object], slot_id: int
) -> list[str]:
    """Verify a single header contract against auto-win-msvc's Win32/MSVC polyfill AST."""
    include_lines = _header_include_lines(header_name, header_spec)
    macro_probe = os.path.join(ctx.work_dir, f"_w32_macro_{slot_id}.c")
    ok_macros, fn_macros, redirects, macro_err = _query_defined_macros(
        ctx.clang_bin,
        ctx.win32_flags,
        include_lines,
        macro_probe,
    )
    if not ok_macros:
        return [f"<{header_name}> failed preprocessing:\n{macro_err.strip()}"]

    errors = _verify_no_function_macros_hygiene(
        ctx, header_name, include_lines, slot_id
    )
    errors.extend(
        _check_preprocessed_win32_param_names(
            ctx, header_name, header_spec, redirects, macro_probe
        )
    )
    tag_map: dict[str, str] = {"mc": "struct member collision safety probe"}
    tu_path = os.path.join(ctx.work_dir, f"_polyfill_probe_{slot_id}.c")
    with open(tu_path, "w", encoding="utf-8") as handle:
        handle.write(
            "\n".join(
                [
                    *include_lines,
                    _MEMBER_COLLISION_PROBE_DECL,
                    *_emit_win32_typedef_probes(header_spec, tag_map),
                    *_emit_win32_struct_probes(
                        header_spec, tag_map, header_name, errors
                    ),
                    *_emit_win32_function_probes(
                        header_name, header_spec, fn_macros, tag_map, errors
                    ),
                    "int _awm_alignment_tu_anchor;\n",
                ]
            )
        )
    extra = [
        *ctx.win32_flags,
        "-std=c89",
        "-ferror-limit=0",
        "-Werror=int-conversion",
        "-Werror=return-type",
    ]
    res = _run_clang_check(ctx.clang_bin, extra, tu_path)
    if res.returncode != 0:
        errors.append(_format_compile_failure(header_name, res.stderr, tag_map))
    return errors


def _host_supports_upstream(platform_name: str, upstream: str) -> tuple[bool, bool]:
    """Return (should_check_host, strict_exact_types) for upstream on platform_name."""
    strict_map = {
        "darwin": "mach",
        "linux": "linux",
        "freebsd": "bsd",
    }
    norm_plat = (
        "linux"
        if platform_name.startswith("linux")
        else ("freebsd" if platform_name.startswith("freebsd") else platform_name)
    )
    native_upstream = strict_map.get(norm_plat)
    if native_upstream is None:
        return False, False
    if upstream == native_upstream:
        return True, True
    return upstream == "posix", False


def _emit_host_typedef_probes(
    header_spec: dict[str, object], strict_types: bool
) -> list[str]:
    """Emit typedef C probes for live host OS SDK checking."""
    lines: list[str] = []
    typedefs_obj = header_spec.get("__typedefs__")
    if isinstance(typedefs_obj, dict):
        for t_idx, (td_name, td_expected) in enumerate(typedefs_obj.items()):
            exp: object = td_expected if strict_types else "opaque"
            lines.extend(build_typedef_probe(str(td_name), exp, f"ht{t_idx}"))
    return lines


def _emit_host_struct_probes(
    platform_name: str, header_spec: dict[str, object], strict_types: bool
) -> list[str]:
    """Emit struct-field, bitfield, nested-member, and field-order C probes for host SDK."""
    lines = _emit_host_typedef_probes(header_spec, strict_types)
    structs_obj = header_spec.get("__structs__")
    if not isinstance(structs_obj, dict):
        return lines
    unused_tags: dict[str, str] = {}
    for s_idx, (st_name, st_info) in enumerate(structs_obj.items()):
        if not isinstance(st_info, dict):
            continue
        fields_obj = _as_member_dict(st_info, "fields")
        bitfields_obj = _as_member_dict(st_info, "bitfields")
        nested_obj = _as_member_dict(st_info, "nested_members")
        if not (fields_obj or bitfields_obj or nested_obj):
            continue
        if strict_types:
            req = StructOrderRequest(
                st_name=str(st_name),
                fields_obj=fields_obj,
                for_win32=False,
                check_order=st_info.get("allow_host_reorder") is not True,
                is_complete=False,
                tag_prefix=f"h{s_idx}",
                is_union=_is_union_spec(str(st_name), st_info),
                skip_positional_init=True,
            )
            lines.extend(build_struct_order_and_completeness_probes(req, unused_tags))
        lines.append(f"static void _awm_hst_{s_idx}({st_name} *_s) {{")
        for prefix, src_map in (("hf", fields_obj), ("hn", nested_obj)):
            for f_idx, (fld_name, fld_spec) in enumerate(src_map.items()):
                if strict_types:
                    exp = c89_ast_probes.resolve_field_type(fld_spec, for_win32=False)
                    lines.extend(
                        f"  {s}"
                        for s in build_struct_field_probe(
                            str(fld_name), exp, f"{prefix}{s_idx}_{f_idx}"
                        )
                    )
                else:
                    host_fld = (
                        _DARWIN_POSIX_FIELD_ALIASES.get(str(fld_name), str(fld_name))
                        if platform_name == "darwin"
                        else str(fld_name)
                    )
                    lines.append(f"  (void)sizeof(_s->{host_fld});")
        for b_idx, (bf_name, bf_spec) in enumerate(bitfields_obj.items()):
            if strict_types:
                bf_t, _ = resolve_bitfield_spec(bf_spec, for_win32=False)
                lines.extend(
                    f"  {s}"
                    for s in build_struct_bitfield_probe(
                        str(bf_name), bf_t, f"hb{s_idx}_{b_idx}"
                    )
                )
            else:
                lines.append(f"  _s->{bf_name} = 0;")
        lines.extend(["  (void)_s;", "}"])
    return lines


def _normalize_host_platform_key(platform_name: str) -> str:
    """Normalize sys.platform to 'linux', 'freebsd', or 'darwin' (or raw platform_name)."""
    if platform_name.startswith("linux"):
        return "linux"
    if platform_name.startswith("freebsd"):
        return "freebsd"
    return platform_name


def _resolve_host_prototype(platform_name: str, sym_info: dict[str, object]) -> str:
    """Select an OS-specific host_prototypes override when present, else prototype."""
    host_map = sym_info.get("host_prototypes")
    plat_key = _normalize_host_platform_key(platform_name)
    if isinstance(host_map, dict) and isinstance(host_map.get(plat_key), str):
        return str(host_map[plat_key])
    return str(sym_info["prototype"])


def _emit_host_function_probes(
    platform_name: str,
    header_spec: dict[str, object],
    fn_macros: set[str],
    strict_types: bool,
) -> list[str]:
    """Emit strict typed function signature C probes for live host OS SDK checking."""
    _ = strict_types
    lines: list[str] = []
    for k_idx, (sym, sym_info) in enumerate(header_spec.items()):
        is_active = (
            not (sym.startswith("__") and sym.endswith("__"))
            and isinstance(sym_info, dict)
            and "prototype" in sym_info
            and not (platform_name == "darwin" and sym in _DARWIN_ABSENT_POSIX_SYMBOLS)
        )
        if is_active and isinstance(sym_info, dict):
            v_probes = _extract_variadic_probes(sym_info)
            try:
                parsed = parse_c_prototype(
                    sym, _resolve_host_prototype(platform_name, sym_info)
                )
            except ValueError:
                parsed = None
            if parsed is not None:
                lines.extend(
                    build_function_probe(
                        parsed, sym in fn_macros, f"hk{k_idx}", v_probes
                    )
                )
    return lines


def _verify_header_on_live_host_sdk(
    ctx: CompilerContext,
    header_name: str,
    header_spec: dict[str, object],
    slot_id: int,
) -> list[str]:
    """Cross-check a header contract against the live host OS SDK when natively present."""
    if header_metadata.is_internal_module_header(header_name):
        return []
    upstream = str(header_spec.get("__upstream__", "posix"))
    should_check, strict_types = _host_supports_upstream(ctx.platform_name, upstream)
    if not should_check:
        return []

    host_flags = (
        *ctx.host_sysroot_flags,
        "-D_POSIX_C_SOURCE=200809L",
        "-D_XOPEN_SOURCE=700",
        "-D_DEFAULT_SOURCE",
        "-D_DARWIN_C_SOURCE",
        "-D_BSD_SOURCE",
        "-D_GNU_SOURCE",
    )
    include_lines = _header_include_lines(header_name, header_spec)
    ok_macros, fn_macros, _ = _query_defined_function_macros(
        ctx.clang_bin,
        host_flags,
        include_lines,
        os.path.join(ctx.work_dir, f"_host_macro_{slot_id}.c"),
    )
    if not ok_macros:
        return (
            []
            if upstream == "posix"
            else [
                f"<{header_name}> missing or unparseable in native {ctx.platform_name} SDK"
            ]
        )

    tu_path = os.path.join(ctx.work_dir, f"_host_probe_{slot_id}.c")
    with open(tu_path, "w", encoding="utf-8") as handle:
        handle.write(
            "\n".join(
                [
                    *include_lines,
                    *_emit_host_struct_probes(
                        ctx.platform_name, header_spec, strict_types
                    ),
                    *_emit_host_function_probes(
                        ctx.platform_name, header_spec, fn_macros, strict_types
                    ),
                    "int _awm_host_tu_anchor;\n",
                ]
            )
        )

    res = _run_clang_check(
        ctx.clang_bin, [*host_flags, "-Wno-deprecated-declarations"], tu_path
    )
    if res.returncode != 0:
        diag = "\n  ".join(l.strip() for l in res.stderr.splitlines() if "error:" in l)
        return [
            f"<{header_name}> failed live {ctx.platform_name} SDK cross-check:\n  {diag}"
        ]
    return []


def _configure_libclang_library(cindex: Any, clang_bin: str) -> None:
    """Point clang.cindex.Config at the toolchain libclang shared library if not yet loaded."""
    if getattr(cindex.Config, "loaded", False):
        return
    lib_dir = os.path.join(os.path.dirname(os.path.dirname(clang_bin)), "lib")
    for lib_name in ("libclang.dylib", "libclang.so", "libclang.dll"):
        candidate = os.path.join(lib_dir, lib_name)
        if os.path.isfile(candidate):
            cindex.Config.set_library_file(candidate)
            return


def _extract_record_info(
    rec_cursor: Any, field_kind: Any, rec_kinds: tuple[Any, ...]
) -> AstRecordInfo:
    """Extract direct/anonymous fields, bitfield widths, and nested paths from a record cursor."""
    children = list(rec_cursor.get_children())
    direct_fields: list[str] = []
    bitfield_widths: dict[str, int] = {}
    nested_paths: set[str] = set()
    named_inline_sets: list[tuple[str, ...]] = []

    for ch in children:
        if ch.kind == field_kind and ch.spelling:
            direct_fields.append(ch.spelling)
            bf_w = getattr(ch, "get_bitfield_width", lambda: -1)()
            if bf_w >= 0:
                bitfield_widths[ch.spelling] = bf_w
            for sub in ch.get_children():
                if sub.kind in rec_kinds:
                    sfs = tuple(
                        nf.spelling
                        for nf in sub.get_children()
                        if nf.kind == field_kind and nf.spelling
                    )
                    named_inline_sets.append(sfs)
                    nested_paths.update(f"{ch.spelling}.{sf}" for sf in sfs)

    for ch in children:
        if ch.kind in rec_kinds:
            anon_fields = [
                nf for nf in ch.get_children() if nf.kind == field_kind and nf.spelling
            ]
            anon_names = tuple(nf.spelling for nf in anon_fields)
            if anon_names and anon_names not in named_inline_sets:
                for nf in anon_fields:
                    direct_fields.append(nf.spelling)
                    nested_paths.add(nf.spelling)
                    bf_w = getattr(nf, "get_bitfield_width", lambda: -1)()
                    if bf_w >= 0:
                        bitfield_widths[nf.spelling] = bf_w

    return AstRecordInfo(direct_fields, bitfield_widths, nested_paths)


def _resolve_anchor_var_decl(
    child: Any, anchor_names: tuple[str, ...], rec_kinds: tuple[Any, ...]
) -> tuple[str, Any] | None:
    """Resolve _awm_lc_s<idx> pointer variable declaration back to (spec_name, record_cursor)."""
    if not child.spelling.startswith("_awm_lc_s"):
        return None
    idx = int(child.spelling[len("_awm_lc_s") :])
    var_type = getattr(child, "type", None)
    if var_type is None or idx >= len(anchor_names):
        return None
    decl = var_type.get_pointee().get_canonical().get_declaration()
    return (anchor_names[idx], decl) if decl.kind in rec_kinds else None


def _collect_libclang_records(
    cindex: Any, root_cursor: Any, anchor_names: tuple[str, ...] = ()
) -> dict[str, AstRecordInfo]:
    """Extract struct/union/typedef -> AstRecordInfo mapping from a libclang TU cursor."""
    record_map: dict[str, AstRecordInfo] = {}
    struct_kind = getattr(cindex.CursorKind, "STRUCT_DECL", None)
    union_kind = getattr(cindex.CursorKind, "UNION_DECL", None)
    typedef_kind = getattr(cindex.CursorKind, "TYPEDEF_DECL", None)
    var_kind = getattr(cindex.CursorKind, "VAR_DECL", None)
    field_kind = getattr(cindex.CursorKind, "FIELD_DECL", None)
    if struct_kind is None or field_kind is None:
        return record_map
    rec_kinds = (struct_kind, union_kind) if union_kind is not None else (struct_kind,)

    for child in root_cursor.get_children():
        if child.kind in rec_kinds and child.spelling:
            info = _extract_record_info(child, field_kind, rec_kinds)
            if info.fields:
                kw = "union" if child.kind == union_kind else "struct"
                record_map[f"{kw} {child.spelling}"] = info
                record_map[child.spelling] = info
        elif child.kind == typedef_kind and child.spelling:
            for sub in child.get_children():
                if sub.kind in rec_kinds:
                    info = _extract_record_info(sub, field_kind, rec_kinds)
                    if info.fields:
                        record_map[child.spelling] = info
        elif var_kind is not None and child.kind == var_kind:
            resolved = _resolve_anchor_var_decl(child, anchor_names, rec_kinds)
            if resolved is not None:
                st_key, decl = resolved
                info = _extract_record_info(decl, field_kind, rec_kinds)
                if info.fields:
                    record_map[st_key] = info
    return record_map


def _collect_libclang_struct_fields(
    cindex: Any, root_cursor: Any
) -> dict[str, list[str]]:
    """Extract struct/union/typedef -> ordered FIELD_DECL names from a libclang TU cursor."""
    return {
        name: rec.fields
        for name, rec in _collect_libclang_records(cindex, root_cursor).items()
    }


def _check_single_record_libclang(
    st_name: str,
    st_info: dict[str, object],
    rec: AstRecordInfo,
    req: LibclangParseRequest,
) -> list[str]:
    """Check field ordering, bitfield widths, and complete=true parity on one AST record."""
    errs: list[str] = []
    fields_obj = _as_member_dict(st_info, "fields")
    bitfields_obj = _as_member_dict(st_info, "bitfields")
    extra_obj = _as_member_dict(st_info, "win32_extra_fields")
    is_union = _is_union_spec(st_name, st_info)
    allow_reorder = st_info.get(req.reorder_flag_key) is True

    if req.check_order and not allow_reorder and not is_union and fields_obj:
        indices = [rec.fields.index(f) for f in fields_obj if f in rec.fields]
        if indices != sorted(indices):
            errs.append(
                f"struct '{st_name}' field order mismatch in AST (got {rec.fields})"
            )

    for bf_name, bf_spec in bitfields_obj.items():
        exp_w = bf_spec.get("width") if isinstance(bf_spec, dict) else None
        actual_w = rec.bitfield_widths.get(bf_name)
        if actual_w is None:
            errs.append(f"struct '{st_name}' member '{bf_name}' is not a bitfield")
        elif isinstance(exp_w, int) and actual_w != exp_w:
            errs.append(
                f"struct '{st_name}' bitfield '{bf_name}' width {actual_w} != expected {exp_w}"
            )

    if req.check_completeness and st_info.get("complete") is True:
        spec_fields = set(fields_obj) | set(bitfields_obj)
        allowed_fields = spec_fields | set(extra_obj)
        actual_fields = set(rec.fields)
        missing = sorted(spec_fields - actual_fields)
        extra = sorted(actual_fields - allowed_fields)
        if missing:
            errs.append(
                f"struct '{st_name}' (complete=true) missing upstream field(s): "
                f"{', '.join(missing)}"
            )
        if extra:
            errs.append(
                f"struct '{st_name}' (complete=true) undocumented extra field(s): "
                f"{', '.join(extra)}"
            )
    return errs


def _check_libclang_records(
    ast_records: dict[str, AstRecordInfo], req: LibclangParseRequest
) -> list[str]:
    """Validate all spec structs present in ast_records against req rules."""
    structs_obj = req.header_spec.get("__structs__")
    if not isinstance(structs_obj, dict):
        return []
    errs: list[str] = []
    for st_name, st_info in structs_obj.items():
        if isinstance(st_info, dict) and st_name in ast_records:
            errs.extend(
                _check_single_record_libclang(
                    str(st_name), st_info, ast_records[st_name], req
                )
            )
    return errs


def _check_libclang_field_order(
    ast_structs: dict[str, list[str]],
    header_spec: dict[str, object],
    reorder_flag_key: str,
) -> bool:
    """Verify monotonic FIELD_DECL ordinal sequence for spec structs present in ast_structs."""
    wrapped = {k: AstRecordInfo(v, {}, set()) for k, v in ast_structs.items()}
    req = LibclangParseRequest(
        src="",
        args=[],
        header_spec=header_spec,
        anchor_names=(),
        check_order=True,
        reorder_flag_key=reorder_flag_key,
    )
    return not _check_libclang_records(wrapped, req)


def _is_sysroot_cursor_file(child: Any) -> bool:
    """Return True if child's source location belongs to the synthetic Win32 vc/ucrt sysroot."""
    loc = getattr(child, "location", None)
    loc_file = getattr(loc, "file", None) if loc is not None else None
    fname = str(getattr(loc_file, "name", "")).replace("\\", "/")
    return "/vc/" in fname or "/ucrt/" in fname


def _collect_libclang_functions(
    cindex: Any, root_cursor: Any
) -> dict[str, tuple[str, ...]]:
    """Collect in-repo top-level FUNCTION_DECL -> parameter spelling tuples from root_cursor."""
    fn_kind = getattr(cindex.CursorKind, "FUNCTION_DECL", None)
    if fn_kind is None:
        return {}
    fn_map: dict[str, tuple[str, ...]] = {}
    for child in root_cursor.get_children():
        if (
            child.kind == fn_kind
            and child.spelling
            and not _is_sysroot_cursor_file(child)
        ):
            args = tuple(arg.spelling for arg in child.get_arguments())
            if child.spelling not in fn_map or all(args):
                fn_map[child.spelling] = args
    return fn_map


def _check_libclang_function_params(
    ast_fns: dict[str, tuple[str, ...]], req: LibclangParseRequest
) -> list[str]:
    """Validate AST parameter identifiers against spec canonical names and Win32 macro hazards."""
    redirects = req.macro_redirects or {}
    errs: list[str] = []
    for sym, sym_info in req.header_spec.items():
        if (
            (sym.startswith("__") and sym.endswith("__"))
            or not isinstance(sym_info, dict)
            or "prototype" not in sym_info
            or sym_info.get("allow_function_macro") is True
        ):
            continue
        try:
            parsed = parse_c_prototype(sym, str(sym_info["prototype"]))
        except ValueError:
            continue
        target_name = redirects.get(sym, sym)
        actual_params = ast_fns.get(target_name)
        if actual_params is None:
            continue
        aliases = sym_info.get("param_aliases")
        for idx, actual in enumerate(actual_params):
            if not actual:
                errs.append(
                    f"function '{sym}' ('{target_name}') parameter #{idx + 1} is anonymous in AST"
                )
            elif actual in header_metadata.TOXIC_WIN32_PARAM_NAMES:
                errs.append(
                    f"function '{sym}' ('{target_name}') parameter '{actual}' collides "
                    "with toxic Win32 macro identifier"
                )
            elif idx < len(
                parsed.param_names
            ) and not header_metadata.param_name_matches_spec(
                parsed.param_names[idx], actual, aliases
            ):
                errs.append(
                    f"function '{sym}' ('{target_name}') parameter #{idx + 1} '{actual}' "
                    f"disagrees with canonical spec parameter '{parsed.param_names[idx]}'"
                )
    return errs


def _libclang_parse_and_check_errors(
    cindex: Any, index: Any, req: LibclangParseRequest
) -> list[str]:
    """Parse unsaved C89 buffer via libclang and return diagnostic/field/bitfield/param errors."""
    tu = index.parse(
        "_awm_lc_probe.c", args=req.args, unsaved_files=[("_awm_lc_probe.c", req.src)]
    )
    diag_errs = [
        str(diag) for diag in tu.diagnostics if diag.severity >= cindex.Diagnostic.Error
    ]
    if diag_errs:
        return [f"libclang parse error: {'; '.join(diag_errs)}"]
    cursor = getattr(tu, "cursor", None)
    if (
        not req.check_order and not req.check_completeness and not req.check_param_names
    ) or cursor is None:
        return []
    errs: list[str] = []
    if req.check_order or req.check_completeness:
        ast_records = _collect_libclang_records(cindex, cursor, req.anchor_names)
        errs.extend(_check_libclang_records(ast_records, req))
    if req.check_param_names:
        ast_fns = _collect_libclang_functions(cindex, cursor)
        errs.extend(_check_libclang_function_params(ast_fns, req))
    return errs


def _build_libclang_probe_source(
    header_name: str, header_spec: dict[str, object]
) -> tuple[str, tuple[str, ...]]:
    """Build C89 probe source with pointer anchor declarations for all spec structs."""
    lines = _header_include_lines(header_name, header_spec)
    anchors: list[str] = []
    structs_obj = header_spec.get("__structs__")
    if isinstance(structs_obj, dict):
        for st_name, st_info in structs_obj.items():
            if isinstance(st_info, dict) and _has_spec_members(st_info):
                idx = len(anchors)
                anchors.append(str(st_name))
                lines.append(f"static {st_name} *_awm_lc_s{idx};")
    lines.append("int _awm_lc_tu;\n")
    return "\n".join(lines), tuple(anchors)


def collect_libclang_errors(
    header_name: str,
    header_spec: dict[str, object],
    include_dirs: list[str],
    opts: VerificationOptions,
    win32_flags: tuple[str, ...] = (),
) -> list[str]:
    """Parse <header_name> via libclang in host and Win32 target modes and return errors."""
    cindex = importlib.import_module("clang.cindex")
    _configure_libclang_library(cindex, opts.clang_bin)
    index = cindex.Index.create()
    host_args = [*opts.host_sysroot_flags, "-std=c89"]
    for inc in include_dirs:
        host_args.extend(["-I", inc])
    src, anchors = _build_libclang_probe_source(header_name, header_spec)
    upstream = str(header_spec.get("__upstream__", "posix"))
    _, strict_host = _host_supports_upstream(sys.platform, upstream)
    host_req = LibclangParseRequest(
        src=src,
        args=host_args,
        header_spec=header_spec,
        anchor_names=anchors,
        check_order=strict_host,
        reorder_flag_key="allow_host_reorder",
        check_completeness=False,
    )
    host_errs = _libclang_parse_and_check_errors(cindex, index, host_req)
    if host_errs:
        return host_errs
    if win32_flags:
        redirects: dict[str, str] = {}
        with tempfile.TemporaryDirectory() as lc_tmp:
            _, _, redirects, _ = _query_defined_macros(
                opts.clang_bin,
                win32_flags,
                _header_include_lines(header_name, header_spec),
                os.path.join(lc_tmp, "_lc_m.c"),
            )
        win32_req = LibclangParseRequest(
            src=src,
            args=[*win32_flags, "-std=c89"],
            header_spec=header_spec,
            anchor_names=anchors,
            check_order=True,
            reorder_flag_key="allow_win32_reorder",
            check_completeness=True,
            check_param_names=True,
            macro_redirects=redirects,
        )
        return _libclang_parse_and_check_errors(cindex, index, win32_req)
    return []


def verify_with_libclang(
    header_name: str,
    header_spec: dict[str, object],
    include_dirs: list[str],
    opts: VerificationOptions,
    win32_flags: tuple[str, ...] = (),
) -> bool:
    """Return True if collect_libclang_errors reports zero errors for <header_name>."""
    return not collect_libclang_errors(
        header_name, header_spec, include_dirs, opts, win32_flags
    )


def has_working_libclang(clang_bin: str) -> bool:
    """Return True if clang.cindex and its native libclang library can be initialized."""
    try:
        cindex = importlib.import_module("clang.cindex")
        _configure_libclang_library(cindex, clang_bin)
        cindex.Index.create()
        return True
    except Exception:  # noqa: BLE001
        return False


def verify_prototypes_with_cdd_c(
    cdd_c_bin: str, prototypes: list[str], work_dir: str
) -> list[str]:
    """Validate spec C prototypes through SamuelMarks/cdd-c's C89 CST parser."""
    if not prototypes:
        return []
    src_path = os.path.join(work_dir, "_cdd_cst_check.h")
    out_path = os.path.join(work_dir, "_cdd_cst_out.h")
    cleaned = [
        re.sub(r"\b__restrict(?:__)?\b|\brestrict\b", "", proto) for proto in prototypes
    ]
    with open(src_path, "w", encoding="utf-8") as handle:
        handle.write("/* Strict C89 CST prototype validation */\n")
        handle.write("\n".join(cleaned) + "\n")
    res = subprocess.run(
        [cdd_c_bin, "transform", "--target-msvc=iso-c89", src_path, "-o", out_path],
        capture_output=True,
        text=True,
        check=False,
    )
    if res.returncode != 0:
        return [f"cdd-c CST prototype check failed: {res.stderr.strip()}"]
    return []


def discover_cdd_c_binary(repo_root: str) -> str | None:
    """Locate an optional cdd-c-transform binary in PATH or sibling ../cdd-c/build."""
    in_path = shutil.which("cdd-c-transform")
    if in_path:
        return in_path
    sibling = os.path.abspath(
        os.path.join(repo_root, "..", "cdd-c", "build", "cdd-c-transform")
    )
    if os.path.isfile(sibling) and os.access(sibling, os.X_OK):
        return sibling
    return None


def _collect_spec_prototypes(header_spec: dict[str, object]) -> list[str]:
    """Return all prototype strings declared in header_spec."""
    return [
        str(sym_info["prototype"])
        for sym, sym_info in header_spec.items()
        if not (sym.startswith("__") and sym.endswith("__"))
        and isinstance(sym_info, dict)
        and "prototype" in sym_info
    ]


def _collect_spec_jobs(
    spec_paths: list[str],
    include_dirs: list[str],
    opts: VerificationOptions,
    win32_flags: tuple[str, ...] = (),
) -> tuple[list[tuple[int, str, dict[str, object]]], list[str], list[str]]:
    """Load spec_paths and return (header_jobs, all_prototypes, load_errors)."""
    jobs: list[tuple[int, str, dict[str, object]]] = []
    prototypes: list[str] = []
    errors: list[str] = []

    for spec_path in spec_paths:
        try:
            with open(spec_path, "r", encoding="utf-8") as handle:
                spec_data: dict[str, dict[str, object]] = json.load(handle)
        except (OSError, ValueError) as exc:
            errors.append(f"{spec_path}: failed to parse JSON ({exc})")
            continue

        for header_name, header_spec in spec_data.items():
            hdr_file = find_repo_header(include_dirs, header_name)
            if hdr_file is None:
                errors.append(
                    f"{spec_path}: header <{header_name}> not found in repository"
                )
                continue
            prov_ctx = header_metadata.HeaderProvenanceContext(
                spec_path, header_name, hdr_file, header_spec, include_dirs
            )
            errors.extend(
                header_metadata.validate_header_provenance_and_waivers(prov_ctx)
            )
            if opts.use_libclang:
                lc_errs = collect_libclang_errors(
                    header_name, header_spec, include_dirs, opts, win32_flags
                )
                for lc_err in lc_errs:
                    errors.append(
                        f"{spec_path}: <{header_name}> ({hdr_file}): {lc_err}"
                    )
            prototypes.extend(_collect_spec_prototypes(header_spec))
            jobs.append((len(jobs), header_name, header_spec))

    return jobs, prototypes, errors


def _execute_header_job(
    ctx: CompilerContext, job: tuple[int, str, dict[str, object]]
) -> list[str]:
    """Run Win32 polyfill AST and optional live host SDK checks for a single header job."""
    slot_id, header_name, header_spec = job
    errs = _verify_header_on_win32_polyfill(ctx, header_name, header_spec, slot_id)
    if ctx.check_host:
        errs.extend(
            _verify_header_on_live_host_sdk(ctx, header_name, header_spec, slot_id)
        )
    return errs


def _build_win32_flags(
    include_dirs: list[str], vc_dir: str, ucrt_dir: str
) -> tuple[str, ...]:
    """Construct Clang Win32/MSVC target compile flags for include_dirs and sysroot."""
    flags: list[str] = [
        "-target",
        "x86_64-pc-windows-msvc",
        "-nostdinc",
        "-DAUTO_WIN_MSVC_EXPORT_LIB_STATIC_DEFINE",
        "-DPOSIX_CORE_LINKED=1",
        "-D_CRT_SECURE_NO_WARNINGS",
        "-Wno-pragma-pack",
        "-Wno-microsoft",
    ]
    for inc in include_dirs:
        flags.extend(["-I", inc])
    flags.extend(["-isystem", vc_dir, "-isystem", ucrt_dir])
    return tuple(flags)


def verify_all_specs(
    repo_root: str,
    spec_paths: list[str],
    options: VerificationOptions | None = None,
) -> list[str]:
    """Verify all JSON spec contracts in spec_paths and return a list of error messages."""
    opts = options if options is not None else VerificationOptions()
    inc_dirs = discover_include_dirs(repo_root)

    with tempfile.TemporaryDirectory() as tmp_dir:
        win32_flags = _build_win32_flags(
            inc_dirs, *build_synthetic_win32_sysroot(tmp_dir)
        )
        jobs, all_prototypes, errors = _collect_spec_jobs(
            spec_paths, inc_dirs, opts, win32_flags
        )
        errors.extend(header_metadata.validate_repo_h_c_param_parity(repo_root))
        ctx = CompilerContext(
            clang_bin=opts.clang_bin,
            win32_flags=win32_flags,
            host_sysroot_flags=opts.host_sysroot_flags,
            platform_name=sys.platform,
            work_dir=tmp_dir,
            check_host=opts.check_host,
        )
        with ThreadPoolExecutor(
            max_workers=min(len(jobs), os.cpu_count() or 4) if jobs else 1
        ) as pool:
            for job_errs in pool.map(lambda item: _execute_header_job(ctx, item), jobs):
                errors.extend(job_errs)

        if opts.cdd_c_bin:
            errors.extend(
                verify_prototypes_with_cdd_c(opts.cdd_c_bin, all_prototypes, tmp_dir)
            )
    return errors


def parse_cli_args(argv: list[str]) -> argparse.Namespace:
    """Parse command-line flags for scripts/check_signature_alignment.py."""
    parser = argparse.ArgumentParser(
        description="Enforce upstream POSIX/BSD/Mach/Linux/Solaris signature and struct alignment."
    )
    parser.add_argument(
        "specs", nargs="*", help="Optional specs/*.json files to verify."
    )
    parser.add_argument("--repo-root", default=".", help="Repository root directory.")
    parser.add_argument(
        "--clang", default="clang", help="Clang executable for AST checks."
    )
    parser.add_argument(
        "--no-host-check", action="store_true", help="Skip live host SDK check."
    )
    parser.add_argument(
        "--libclang",
        action="store_true",
        help="Force parsing headers via clang.cindex.",
    )
    parser.add_argument(
        "--no-libclang", action="store_true", help="Disable clang.cindex AST checks."
    )
    parser.add_argument(
        "--cdd-c-bin", default=None, help="Optional path to cdd-c-transform binary."
    )
    parser.add_argument(
        "--list-abi-footguns",
        action="store_true",
        help="List all /* ABI_INCOMPATIBLE(<CATEGORY>): ... */ markers as Markdown and exit.",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    """Entry point running full signature, prototype, provenance, and struct alignment checks."""
    args = parse_cli_args(sys.argv[1:] if argv is None else argv)
    if args.list_abi_footguns:
        print(format_abi_footguns_markdown(scan_abi_footguns(args.repo_root)))
        return 0

    spec_paths = [path for path in args.specs if path.endswith(".json")] or sorted(
        glob.glob(os.path.join(args.repo_root, "specs", "*.json"))
    )

    if not spec_paths:
        print("Error: No specs/*.json files found to verify.", file=sys.stderr)
        return 1

    clang_resolved, host_sysroot = resolve_host_clang(args.clang, sys.platform)
    if clang_resolved is None:
        print(
            f"Error: Clang compiler '{args.clang}' not found in PATH.",
            file=sys.stderr,
        )
        return 1

    enable_lc = (not args.no_libclang) and (
        args.libclang or has_working_libclang(clang_resolved)
    )
    opts = VerificationOptions(
        clang_bin=clang_resolved,
        host_sysroot_flags=tuple(host_sysroot),
        check_host=not args.no_host_check,
        use_libclang=enable_lc,
        cdd_c_bin=args.cdd_c_bin or discover_cdd_c_binary(args.repo_root),
    )
    errors = verify_all_specs(
        repo_root=args.repo_root, spec_paths=spec_paths, options=opts
    )
    if errors:
        for err in errors:
            print(f"ERROR: {err}", file=sys.stderr)
        print(
            f"Signature alignment check FAILED with {len(errors)} error(s).",
            file=sys.stderr,
        )
        return 1

    print(
        f"Signature alignment check PASSED across {len(spec_paths)} spec contract(s)."
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
