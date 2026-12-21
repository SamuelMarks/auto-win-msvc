"""Strict ISO C89 AST probe generators and synthetic Win32/UCRT sysroot builder."""

from __future__ import annotations

import json
import os
import re
from typing import Any, NamedTuple

_C_TYPE_KEYWORDS = frozenset(
    {
        "void",
        "char",
        "short",
        "int",
        "long",
        "float",
        "double",
        "signed",
        "unsigned",
        "const",
        "volatile",
    }
)
_AGGREGATE_TYPEDEF_NAMES = frozenset(
    {
        "epoll_data_t",
        "time_value_t",
        "Elf32_Nhdr",
        "Elf64_Nhdr",
        "siginfo_t",
        "bdaddr_t",
        "RPCB",
        "rpcb",
        "rpcb_entry",
        "rpcbs_proc",
    }
)
_SYSROOT_JSON_PATH = os.path.join(
    os.path.dirname(os.path.abspath(__file__)), "win32_synth_sysroot.json"
)


class ParsedPrototype(NamedTuple):
    """Decomposed C function prototype extracted from a specification entry."""

    name: str
    return_type: str
    params_raw: str
    param_decls: tuple[str, ...]
    param_names: tuple[str, ...]
    is_variadic: bool
    pointer_probe_decl: str
    has_unnamed_params: bool = False


class StructOrderRequest(NamedTuple):
    """Parameters controlling struct field-order and positional completeness probes."""

    st_name: str
    fields_obj: dict[str, object]
    for_win32: bool
    check_order: bool
    is_complete: bool
    tag_prefix: str
    is_union: bool = False
    skip_positional_init: bool = False


def _wrap_guard(guard: str, body: str) -> str:
    """Wrap synthetic C header source in an idempotent #ifndef/#define/#endif guard."""
    return f"#ifndef {guard}\n#define {guard}\n{body}\n#endif\n"


def _guard_for_relpath(prefix: str, rel_path: str) -> str:
    """Derive a valid C preprocessor guard macro from a relative header path."""
    if rel_path == "winsock2.h":
        return "_WINSOCK2API_"
    sanitized = re.sub(r"[^A-Za-z0-9]", "_", rel_path).upper()
    return f"{prefix}_{sanitized}_"


def build_synthetic_win32_sysroot(base_dir: str) -> tuple[str, str]:
    """Materialize a minimal self-contained Win32/UCRT C89 header sysroot in base_dir."""
    with open(_SYSROOT_JSON_PATH, "r", encoding="utf-8") as handle:
        data: dict[str, Any] = json.load(handle)

    vc_dir = os.path.join(base_dir, "vc")
    ucrt_dir = os.path.join(base_dir, "ucrt")
    os.makedirs(vc_dir, exist_ok=True)
    os.makedirs(os.path.join(ucrt_dir, "sys"), exist_ok=True)

    synth_base = str(data["synth_base"])
    ucrt_map: dict[str, str] = data["ucrt"]
    vc_map: dict[str, str] = data["vc"]

    with open(os.path.join(ucrt_dir, "_synth_base.h"), "w", encoding="utf-8") as handle:
        handle.write(_wrap_guard("_AWM_SYNTH_BASE_H", synth_base))

    for rel, body in ucrt_map.items():
        guard = _guard_for_relpath("_AWM_UCRT", rel)
        with open(os.path.join(ucrt_dir, rel), "w", encoding="utf-8") as handle:
            handle.write(_wrap_guard(guard, body))

    for rel, body in vc_map.items():
        guard = _guard_for_relpath("_AWM_VC", rel)
        with open(os.path.join(vc_dir, rel), "w", encoding="utf-8") as handle:
            handle.write(_wrap_guard(guard, body))

    return vc_dir, ucrt_dir


def split_top_level_params(params_raw: str) -> list[str]:
    """Split a C parameter list string at top-level commas, respecting nested parentheses."""
    stripped = params_raw.strip()
    if not stripped or stripped == "void":
        return []
    parts: list[str] = []
    depth = 0
    current: list[str] = []
    for ch in stripped:
        if ch == "(":
            depth += 1
            current.append(ch)
        elif ch == ")":
            depth -= 1
            current.append(ch)
        elif ch == "," and depth == 0:
            parts.append("".join(current).strip())
            current = []
        else:
            current.append(ch)
    parts.append("".join(current).strip())
    return parts


def _has_preceding_type_noun(prefix: str) -> bool:
    """Return True if prefix contains at least one non-qualifier, non-pointer type token."""
    tokens = re.findall(r"[A-Za-z_]\w*", prefix)
    return any(
        tok not in ("const", "volatile", "struct", "union", "enum") for tok in tokens
    )


def extract_c_param_name(param: str) -> str | None:
    """Return parameter identifier, '' if anonymous, or None for void / ellipsis."""
    stripped = re.sub(r"\b__restrict(?:__)?\b|\brestrict\b", "", param).strip()
    if not stripped or stripped == "void" or stripped == "...":
        return None
    fn_ptr = re.match(r"^[^()]*\(\s*\*\s*([A-Za-z_]\w*)?\s*\)\s*\([\s\S]*\)$", stripped)
    if fn_ptr:
        return fn_ptr.group(1) or ""
    arr_match = re.match(r"^(.*?)([A-Za-z_]\w*)?\s*(\[[^\]]*\].*)$", stripped)
    if arr_match:
        cand = arr_match.group(2) or ""
        if not cand or cand in _C_TYPE_KEYWORDS:
            return ""
        if cand.endswith("_t") and not _has_preceding_type_noun(arr_match.group(1)):
            return ""
        return cand
    ident_match = re.match(r"^(.+?[\s\*])([A-Za-z_]\w*)$", stripped)
    if ident_match:
        cand = ident_match.group(2)
        if cand in _C_TYPE_KEYWORDS:
            return ""
        if cand.endswith("_t") and not _has_preceding_type_noun(ident_match.group(1)):
            return ""
        return cand
    return ""


def _normalize_param_decl(param: str, idx: int) -> tuple[str, str, bool]:
    """Ensure a C parameter declaration has an identifier and return (decl, ident, was_unnamed)."""
    fn_ptr = re.match(
        r"^([^()]*\(\s*\*\s*)([A-Za-z_]\w*)?(\s*\)\s*\([\s\S]*\))$", param
    )
    if fn_ptr:
        raw_name = fn_ptr.group(2)
        pname = raw_name or f"_p{idx}"
        return f"{fn_ptr.group(1)}{pname}{fn_ptr.group(3)}", pname, not bool(raw_name)

    arr_match = re.match(r"^(.*?)([A-Za-z_]\w*)?\s*(\[[^\]]*\].*)$", param)
    if arr_match:
        prefix = arr_match.group(1).strip()
        cand = arr_match.group(2)
        if (
            cand
            and cand not in _C_TYPE_KEYWORDS
            and (not cand.endswith("_t") or _has_preceding_type_noun(prefix))
        ):
            return f"{prefix} {cand}{arr_match.group(3)}", cand, False
        base_prefix = f"{prefix} {cand}".strip() if cand else prefix
        pname = f"_p{idx}"
        return f"{base_prefix} {pname}{arr_match.group(3)}", pname, True

    extracted = extract_c_param_name(param)
    if extracted:
        return param, extracted, False

    pname = f"_p{idx}"
    return f"{param} {pname}", pname, True


def parse_c_prototype(symbol: str, prototype: str) -> ParsedPrototype:
    """Parse a C function prototype into return type, parameters, and pointer probe C89 code."""
    cleaned = re.sub(r"\b__restrict(?:__)?\b|\brestrict\b", "", prototype).strip()
    pattern = r"^(.*?(?:[\s\*]|^))" + re.escape(symbol) + r"\s*\((.*)\)\s*;$"
    match = re.match(pattern, cleaned)
    if not match:
        raise ValueError(f"Unable to parse C prototype for '{symbol}': {prototype}")
    return_type = " ".join(match.group(1).split())
    params_raw = match.group(2).strip() or "void"

    is_variadic = False
    has_unnamed = False
    param_decls: list[str] = []
    param_names: list[str] = []
    for idx, item in enumerate(split_top_level_params(params_raw)):
        if item == "...":
            is_variadic = True
            continue
        decl, pname, was_unnamed = _normalize_param_decl(item, idx)
        if was_unnamed:
            has_unnamed = True
        param_decls.append(decl)
        param_names.append(pname)

    return ParsedPrototype(
        name=symbol,
        return_type=return_type,
        params_raw=params_raw,
        param_decls=tuple(param_decls),
        param_names=tuple(param_names),
        is_variadic=is_variadic,
        pointer_probe_decl=f"{return_type} (*{{probe_name}})({params_raw})",
        has_unnamed_params=has_unnamed,
    )


def resolve_bitfield_spec(raw_spec: object, for_win32: bool) -> tuple[str, int]:
    """Extract (c_type, bit_width) from a bitfield specification dictionary."""
    if not isinstance(raw_spec, dict):
        raise ValueError(f"Bitfield spec must be an object, got: {raw_spec!r}")
    width = raw_spec.get("width")
    if not isinstance(width, int) or isinstance(width, bool) or width <= 0:
        raise ValueError(
            f"Bitfield spec requires positive integer 'width', got: {width!r}"
        )
    c_type = resolve_field_type(raw_spec.get("type", "unsigned int"), for_win32)
    return c_type, width


def build_struct_bitfield_probe(
    field_name: str, expected_type: str, tag_id: str
) -> list[str]:
    """Generate strict C89 value assignability/rvalue conversion probes for a bitfield."""
    return [
        f"typedef {expected_type} _awm_bft_{tag_id};",
        f"_awm_bft_{tag_id} _awm_bfv_{tag_id} = _s->{field_name};",
        f"_s->{field_name} = (_awm_bft_{tag_id})0;",
        f"(void)_awm_bfv_{tag_id};",
    ]


def resolve_field_type(raw_spec: object, for_win32: bool) -> str:
    """Select the Win32 or upstream expected field C type from a string or [host, win32] pair."""
    if isinstance(raw_spec, list) and len(raw_spec) >= 2:
        return str(raw_spec[1] if for_win32 else raw_spec[0])
    return str(raw_spec)


def _const_init_for_field_type(
    expected_type: str, tag_id: str
) -> tuple[list[str], str]:
    """Return (helper_typedefs, c89_const_initializer_expr) for a positional field slot."""
    stripped = expected_type.strip()
    if (
        stripped.endswith("]")
        or (stripped.startswith(("struct ", "union ")) and not stripped.endswith("*"))
        or stripped in _AGGREGATE_TYPEDEF_NAMES
    ):
        return [], "{ 0 }"
    fn_ptr = re.match(r"^(.*\(\s*\*)(\s*\)\s*\(.*\))$", stripped)
    td_name = f"_awm_pft_{tag_id}"
    if fn_ptr:
        return [
            f"typedef {fn_ptr.group(1)}{td_name}{fn_ptr.group(2)};"
        ], f"({td_name})0"
    return [f"typedef {stripped} {td_name};"], f"({td_name})0"


def build_struct_field_probe(
    field_name: str, expected_type: str, tag_id: str
) -> list[str]:
    """Generate strict C89 statements checking that _s->field_name has expected_type."""
    unsized_arr = re.match(r"^(.*)\[\s*\]$", expected_type.strip())
    if unsized_arr:
        elem_t = unsized_arr.group(1).strip()
        return [
            f"typedef {elem_t} _awm_el_{tag_id};",
            f"_awm_el_{tag_id} (*_awm_ap_{tag_id})[sizeof(_s->{field_name}) / sizeof(_awm_el_{tag_id})] = &(_s->{field_name});",
            f"(void)_awm_ap_{tag_id};",
        ]

    sized_arr = re.match(r"^(.*)\[\s*([^\]]+?)\s*\]$", expected_type.strip())
    if sized_arr:
        elem_t = sized_arr.group(1).strip()
        arr_len = sized_arr.group(2).strip()
        return [
            f"typedef {elem_t} _awm_el_{tag_id};",
            f"_awm_el_{tag_id} (*_awm_ap_{tag_id})[{arr_len}] = &(_s->{field_name});",
            f"(void)_awm_ap_{tag_id};",
        ]

    fn_ptr = re.match(r"^(.*\(\s*\*)(\s*\)\s*\(.*\))$", expected_type.strip())
    if fn_ptr:
        td_decl = f"typedef {fn_ptr.group(1)}_awm_ft_{tag_id}{fn_ptr.group(2)};"
        return [
            td_decl,
            f"_awm_ft_{tag_id} *_awm_fp_{tag_id} = &(_s->{field_name});",
            f"(void)_awm_fp_{tag_id};",
        ]

    return [
        f"typedef {expected_type} _awm_ft_{tag_id};",
        f"_awm_ft_{tag_id} *_awm_fp_{tag_id} = &(_s->{field_name});",
        f"(void)_awm_fp_{tag_id};",
    ]


def build_struct_order_and_completeness_probes(
    req: StructOrderRequest, tag_map: dict[str, str]
) -> list[str]:
    """Emit compile-time offsetof monotonicity and C89 positional initializer probes."""
    lines: list[str] = []
    items = list(req.fields_obj.items())
    if req.is_union:
        for idx, (fld_name, _) in enumerate(items):
            uid = f"uoff_{req.tag_prefix}_{idx}"
            tag_map[uid] = f"union offset '{req.st_name}.{fld_name} == 0'"
            lines.append(
                f"typedef char _awm_{uid}"
                f"[offsetof({req.st_name}, {fld_name}) == 0 ? 1 : -1];"
            )
        if req.is_complete and not req.skip_positional_init and items:
            tds, expr = _const_init_for_field_type(
                resolve_field_type(items[0][1], for_win32=req.for_win32),
                f"{req.tag_prefix}_0",
            )
            lines.extend(tds)
            cid = f"cmp_{req.tag_prefix}"
            tag_map[cid] = f"positional completeness '{req.st_name}'"
            lines.append(f"static {req.st_name} _awm_{cid} = {{ {expr} }};")
        return lines

    if req.check_order and len(items) >= 2:
        for idx in range(len(items) - 1):
            oid = f"ord_{req.tag_prefix}_{idx}"
            tag_map[oid] = (
                f"field order '{req.st_name}: {items[idx][0]} < {items[idx + 1][0]}'"
            )
            lines.append(
                f"typedef char _awm_{oid}[offsetof({req.st_name}, {items[idx][0]}) "
                f"< offsetof({req.st_name}, {items[idx + 1][0]}) ? 1 : -1];"
            )
    if req.check_order and req.is_complete and not req.skip_positional_init and items:
        inits: list[str] = []
        for idx, (_, raw_ft) in enumerate(items):
            tds, expr = _const_init_for_field_type(
                resolve_field_type(raw_ft, for_win32=req.for_win32),
                f"{req.tag_prefix}_{idx}",
            )
            lines.extend(tds)
            inits.append(expr)
        cid = f"cmp_{req.tag_prefix}"
        tag_map[cid] = f"positional completeness '{req.st_name}'"
        lines.append(f"static {req.st_name} _awm_{cid} = {{ {', '.join(inits)} }};")
    return lines


def _append_typedef_constraints(
    typedef_name: str, spec: dict[str, object], tag_id: str, out: list[str]
) -> None:
    """Append C89 static size and signedness assertions from a typedef constraint dict."""
    min_bits = spec.get("min_bits")
    if isinstance(min_bits, int) and not isinstance(min_bits, bool):
        out.append(
            f"typedef char _awm_td_min_{tag_id}"
            f"[(sizeof({typedef_name}) * 8 >= {min_bits}) ? 1 : -1];"
        )
    exact_bits = spec.get("exact_bits")
    if isinstance(exact_bits, int) and not isinstance(exact_bits, bool):
        out.append(
            f"typedef char _awm_td_ex_{tag_id}"
            f"[(sizeof({typedef_name}) * 8 == {exact_bits}) ? 1 : -1];"
        )
    if spec.get("pointer_bits") is True:
        out.append(
            f"typedef char _awm_td_ptr_{tag_id}"
            f"[(sizeof({typedef_name}) == sizeof(void *)) ? 1 : -1];"
        )
    signed_flag = spec.get("signed")
    if isinstance(signed_flag, bool):
        op = "<" if signed_flag else ">"
        out.append(
            f"typedef char _awm_td_sgn_{tag_id}"
            f"[((({typedef_name})-1) {op} (({typedef_name})0)) ? 1 : -1];"
        )


def build_typedef_probe(typedef_name: str, expected: object, tag_id: str) -> list[str]:
    """Generate strict C89 declarations checking typedef_name existence, width, and sign."""
    base = (
        str(expected.get("type", "any"))
        if isinstance(expected, dict)
        else str(expected)
    )
    if base == "opaque":
        out = [f"static {typedef_name} *_awm_td_{tag_id} = ({typedef_name} *)0;"]
    elif base == "any":
        out = [
            f"static {typedef_name} *_awm_td_{tag_id} = ({typedef_name} *)0;",
            f"typedef char _awm_td_sz_{tag_id}[sizeof({typedef_name}) > 0 ? 1 : -1];",
        ]
    else:
        out = [f"static {typedef_name} *_awm_td_{tag_id} = ({base} *)0;"]
    if isinstance(expected, dict):
        _append_typedef_constraints(typedef_name, expected, tag_id, out)
    return out


def _format_call_stmt(ret_type: str, call_expr: str, var_idx: int) -> str:
    """Format a C89 call statement preserving non-void return-value assignment checking."""
    if ret_type == "void":
        return f"  {call_expr};"
    return f"  {{ {ret_type} _vr{var_idx} = {call_expr}; (void)_vr{var_idx}; }}"


def _build_variadic_call_helper(
    parsed: ParsedPrototype, tag_id: str, variadic_probes: list[list[str]]
) -> str:
    """Generate a strict C89 function exercising 0-extra and N-extra variadic calls."""
    sig_args = ", ".join(parsed.param_decls) if parsed.param_decls else "void"
    calls = [
        _format_call_stmt(
            parsed.return_type, f"{parsed.name}({', '.join(parsed.param_names)})", 0
        )
    ]
    for v_idx, extra_types in enumerate(variadic_probes):
        all_args = [*parsed.param_names, *(f"({et})0" for et in extra_types)]
        calls.append(
            _format_call_stmt(
                parsed.return_type, f"{parsed.name}({', '.join(all_args)})", v_idx + 1
            )
        )
    return (
        f"static void _awm_vcall_{tag_id}({sig_args}) {{\n" + "\n".join(calls) + "\n}"
    )


def _is_non_void_object_pointer(c_type: str) -> bool:
    """Return True if c_type is a non-void, non-function object pointer type."""
    stripped = c_type.strip()
    if not stripped.endswith("*") or "(*" in stripped:
        return False
    pointee = stripped[:-1].strip()
    base_tokens = [tok for tok in pointee.split() if tok not in ("const", "volatile")]
    return base_tokens != ["void"]


def _all_params_scalar_arithmetic(param_decls: tuple[str, ...]) -> bool:
    """Return True if param_decls is non-empty and contains only non-pointer scalar types."""
    if not param_decls:
        return False
    return all(
        "*" not in decl
        and "[" not in decl
        and not decl.strip().startswith(("struct ", "union "))
        for decl in param_decls
    )


def build_function_probe(
    parsed: ParsedPrototype,
    is_fn_macro: bool,
    tag_id: str,
    variadic_call_probes: list[list[str]] | None = None,
) -> list[str]:
    """Generate strict C89 declarations checking a function or function-like macro signature."""
    if parsed.is_variadic and is_fn_macro:
        raise ValueError(
            f"Variadic symbol '{parsed.name}' cannot be implemented as a fixed-arity C89 function-like macro"
        )

    if not is_fn_macro:
        decl = parsed.pointer_probe_decl.format(probe_name=f"_awm_fn_{tag_id}")
        out = [f"static {decl} = &{parsed.name};"]
        if parsed.is_variadic:
            out.append(
                _build_variadic_call_helper(parsed, tag_id, variadic_call_probes or [])
            )
        return out

    sig_args = ", ".join(parsed.param_decls) if parsed.param_decls else "void"
    call_expr = f"{parsed.name}({', '.join(parsed.param_names)})"
    if parsed.return_type == "void":
        return [f"static void _awm_fn_{tag_id}({sig_args}) {{ {call_expr}; }}"]

    checks = [
        f"typedef char _awm_mrsz_{tag_id}"
        f"[(sizeof({call_expr}) == sizeof({parsed.return_type})) ? 1 : -1];"
    ]
    if _is_non_void_object_pointer(parsed.return_type):
        checks.append(
            f"typedef char _awm_mptr_{tag_id}"
            f"[(sizeof(*({call_expr})) == sizeof(*(({parsed.return_type})0))) ? 1 : -1];"
        )
    if _all_params_scalar_arithmetic(parsed.param_decls):
        zero_call = f"{parsed.name}({', '.join('0' for _ in parsed.param_decls)})"
        checks.append(
            f"typedef char _awm_mlit_{tag_id}"
            f"[(sizeof({zero_call}) == sizeof({parsed.return_type})) ? 1 : -1];"
        )
    body = " ".join([*checks, f"return {call_expr};"])
    return [f"static {parsed.return_type} _awm_fn_{tag_id}({sig_args}) {{ {body} }}"]
