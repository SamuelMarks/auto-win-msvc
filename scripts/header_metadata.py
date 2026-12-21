"""Shared header discovery, include-closure, upstream provenance, and ABI footgun helpers."""

from __future__ import annotations

import os
import re
from typing import NamedTuple

SKIP_DIRS = frozenset({".git", "third_party"})
INTERNAL_MODULE_HEADER_PREFIXES = (
    "auto-win-msvc",
    "posix-",
    "bsd-",
    "linux-",
    "solaris-",
)


def is_internal_module_header(header_name: str) -> bool:
    """Return True if header_name is an auto-win-msvc internal module-prefixed header."""
    norm = header_name.replace("\\", "/").lstrip("./")
    return norm.startswith(INTERNAL_MODULE_HEADER_PREFIXES)


ALLOWED_ABI_CATEGORIES = frozenset(
    {
        "STRUCT_PACKING",
        "STRUCT_LAYOUT",
        "LLP64_WIDTH",
        "SYMBOL_LINKAGE",
        "CALLING_CONVENTION",
        "CONSTANT_VALUE",
    }
)
UPSTREAM_REFERENCE_RE = re.compile(r"/\*\s*UPSTREAM_REFERENCE:\s*([\s\S]*?)\*/")
ABI_MARKER_RE = re.compile(r"/\*\s*ABI_INCOMPATIBLE\(([^)]*)\):\s*([\s\S]*?)\*/")
INCLUDE_DIRECTIVE_RE = re.compile(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]', re.MULTILINE)


class AbiFootgun(NamedTuple):
    """Single grep-able ABI_INCOMPATIBLE marker extracted from a C header."""

    filepath: str
    line: int
    category: str
    summary: str


class HeaderProvenanceContext(NamedTuple):
    """Inputs for validating a single header's UPSTREAM_REFERENCE and ABI waivers."""

    spec_path: str
    header_name: str
    hdr_file: str
    header_spec: dict[str, object]
    include_dirs: list[str]


def parse_upstream_reference(text: str) -> tuple[str, str, str] | None:
    """Extract (ecosystem, version, header) from a single- or multi-line UPSTREAM_REFERENCE."""
    match = UPSTREAM_REFERENCE_RE.search(text)
    if match is None:
        return None
    flat = re.sub(r"\s*\n[ \t]*\*?[ \t]*", " ", match.group(1)).strip()
    parts = [part.strip() for part in flat.split("|")]
    if len(parts) != 3 or not all(parts):
        return None
    return parts[0], parts[1], parts[2]


def is_skipped_dir(dirname: str) -> bool:
    """Return True if dirname should be ignored when scanning module trees."""
    return dirname in SKIP_DIRS or dirname.startswith(("build", "downstream"))


def discover_include_dirs(repo_root: str) -> list[str]:
    """Return ordered -I directories for root include/ and all module */include trees."""
    dirs: list[str] = []
    root_inc = os.path.join(repo_root, "include")
    if os.path.isdir(root_inc):
        dirs.append(root_inc)
    for entry in sorted(os.listdir(repo_root)):
        if is_skipped_dir(entry):
            continue
        mod_inc = os.path.join(repo_root, entry, "include")
        if os.path.isdir(mod_inc):
            dirs.append(mod_inc)
    return dirs


def find_repo_header(include_dirs: list[str], header_name: str) -> str | None:
    """Locate header_name inside the discovered module include directories."""
    rel_norm = header_name.replace("\\", "/")
    for inc in include_dirs:
        candidate = os.path.join(inc, *rel_norm.split("/"))
        if os.path.isfile(candidate):
            return candidate
    return None


def read_repo_header_closure(include_dirs: list[str], header_path: str) -> str:
    """Read header_path plus any transitively included in-repo headers."""
    start = os.path.abspath(header_path)
    enqueued: set[str] = {start}
    queue = [start]
    chunks: list[str] = []

    while queue:
        cur = queue.pop(0)
        with open(cur, "r", encoding="utf-8") as handle:
            text = handle.read()
        chunks.append(text)
        cur_dir = os.path.dirname(cur)
        for delim, rel in INCLUDE_DIRECTIVE_RE.findall(text):
            local_cand = os.path.abspath(os.path.join(cur_dir, rel))
            found = find_repo_header(include_dirs, rel)
            inc_cand = os.path.abspath(found) if found is not None else None
            if delim == '"' and os.path.isfile(local_cand) and local_cand != cur:
                target: str | None = local_cand
            elif inc_cand is not None and inc_cand != cur:
                target = inc_cand
            elif os.path.isfile(local_cand) and local_cand != cur:
                target = local_cand
            else:
                target = None
            if target is not None and target not in enqueued:
                enqueued.add(target)
                queue.append(target)
    return "\n".join(chunks)


def scan_abi_footguns(repo_root: str) -> list[AbiFootgun]:
    """Scan all repository .h files and return sorted ABI_INCOMPATIBLE markers."""
    records: list[AbiFootgun] = []
    for root, dirs, files in os.walk(repo_root):
        dirs[:] = sorted(
            d for d in dirs if not is_skipped_dir(d) and not d.startswith((".", "_"))
        )
        for fname in sorted(files):
            if fname.endswith(".h"):
                full_path = os.path.join(root, fname)
                rel_path = os.path.relpath(full_path, repo_root).replace("\\", "/")
                with open(full_path, "r", encoding="utf-8") as handle:
                    content = handle.read()
                for match in ABI_MARKER_RE.finditer(content):
                    line_no = content.count("\n", 0, match.start()) + 1
                    cat = match.group(1).strip()
                    clean_body = re.sub(r"\n[ \t]*\*[ \t]?", " ", match.group(2))
                    records.append(
                        AbiFootgun(rel_path, line_no, cat, " ".join(clean_body.split()))
                    )
    return records


def format_abi_footguns_markdown(records: list[AbiFootgun]) -> str:
    """Format extracted AbiFootgun records as a deterministic Markdown table."""
    lines = [
        f"# ABI Incompatibility Footguns ({len(records)} annotated sites)",
        "",
        "| Header | Line | Category | Summary |",
        "| :--- | ---: | :--- | :--- |",
    ]
    for item in records:
        lines.append(
            f"| `{item.filepath}` | {item.line} | `{item.category}` | {item.summary} |"
        )
    return "\n".join(lines)


def _collect_struct_waivers(st_name: str, st_info: dict[str, object]) -> list[str]:
    """Collect field-type, bitfield-type, extra-field, and reorder Win32 waiver labels."""
    waivers: list[str] = []
    if st_info.get("allow_win32_reorder") is True:
        waivers.append(f"{st_name} (allow_win32_reorder)")
    extra_obj = st_info.get("win32_extra_fields")
    if isinstance(extra_obj, dict) and extra_obj:
        waivers.append(f"{st_name} (win32_extra_fields)")
    fields_obj = st_info.get("fields")
    if isinstance(fields_obj, dict):
        for fld_name, fld_spec in fields_obj.items():
            if (
                isinstance(fld_spec, list)
                and len(fld_spec) >= 2
                and fld_spec[0] != fld_spec[1]
            ):
                waivers.append(f"{st_name}.{fld_name}")
    bitfields_obj = st_info.get("bitfields")
    if isinstance(bitfields_obj, dict):
        for bf_name, bf_spec in bitfields_obj.items():
            bf_type = bf_spec.get("type") if isinstance(bf_spec, dict) else None
            if (
                isinstance(bf_type, list)
                and len(bf_type) >= 2
                and bf_type[0] != bf_type[1]
            ):
                waivers.append(f"{st_name}.{bf_name}")
    return waivers


def collect_spec_waiver_descriptions(header_spec: dict[str, object]) -> list[str]:
    """Collect descriptions of all Win32 prototype, field-type, or reorder waivers."""
    waivers: list[str] = []
    structs_obj = header_spec.get("__structs__")
    if isinstance(structs_obj, dict):
        for st_name, st_info in structs_obj.items():
            if isinstance(st_info, dict):
                waivers.extend(_collect_struct_waivers(str(st_name), st_info))
    for sym, sym_info in header_spec.items():
        if (
            not (sym.startswith("__") and sym.endswith("__"))
            and isinstance(sym_info, dict)
            and "win32_prototype" in sym_info
        ):
            waivers.append(sym)
    return waivers


def _is_array_bound_divergence(host_type: object, win32_type: object) -> bool:
    """Return True if host_type and win32_type differ and at least one is a sized array."""
    ht = str(host_type).strip()
    wt = str(win32_type).strip()
    return ht != wt and ("[" in ht or "[" in wt)


def _collect_struct_array_layout_waivers(
    st_name: str, st_info: dict[str, object]
) -> list[str]:
    """Collect field labels whose Win32 waiver diverges on fixed array bounds."""
    fields_obj = st_info.get("fields")
    if not isinstance(fields_obj, dict):
        return []
    return [
        f"{st_name}.{fld_name}"
        for fld_name, fld_spec in fields_obj.items()
        if isinstance(fld_spec, list)
        and len(fld_spec) >= 2
        and _is_array_bound_divergence(fld_spec[0], fld_spec[1])
    ]


def collect_array_bound_layout_waivers(header_spec: dict[str, object]) -> list[str]:
    """Collect struct fields whose Win32 waiver widens or alters a fixed array bound."""
    waivers: list[str] = []
    structs_obj = header_spec.get("__structs__")
    if isinstance(structs_obj, dict):
        for st_name, st_info in structs_obj.items():
            if isinstance(st_info, dict):
                waivers.extend(
                    _collect_struct_array_layout_waivers(str(st_name), st_info)
                )
    return waivers


def collect_extra_field_layout_waivers(
    header_spec: dict[str, object],
) -> list[str]:
    """Collect struct.field labels declared in win32_extra_fields across header_spec."""
    waivers: list[str] = []
    structs_obj = header_spec.get("__structs__")
    if isinstance(structs_obj, dict):
        for st_name, st_info in structs_obj.items():
            extra_obj = (
                st_info.get("win32_extra_fields") if isinstance(st_info, dict) else None
            )
            if isinstance(extra_obj, dict):
                waivers.extend(f"{st_name}.{fld}" for fld in extra_obj)
    return waivers


def validate_header_provenance_and_waivers(ctx: HeaderProvenanceContext) -> list[str]:
    """Validate UPSTREAM_REFERENCE version parity and ABI_INCOMPATIBLE waiver markers."""
    errors: list[str] = []
    with open(ctx.hdr_file, "r", encoding="utf-8") as handle:
        direct_text = handle.read()

    expected_ver = ctx.header_spec.get("__upstream_version__")
    if isinstance(expected_ver, str):
        parsed_ref = parse_upstream_reference(direct_text)
        if parsed_ref is None:
            errors.append(
                f"{ctx.spec_path}: <{ctx.header_name}> ({ctx.hdr_file}) "
                "missing UPSTREAM_REFERENCE comment"
            )
        elif parsed_ref[1] != expected_ver:
            actual_ver = parsed_ref[1]
            errors.append(
                f"{ctx.spec_path}: <{ctx.header_name}> UPSTREAM_REFERENCE version "
                f"'{actual_ver}' disagrees with spec __upstream_version__ '{expected_ver}'"
            )

    closure_text = read_repo_header_closure(ctx.include_dirs, ctx.hdr_file)
    markers = ABI_MARKER_RE.findall(closure_text)
    categories = {cat.strip() for cat, _ in markers}
    for cat in sorted(categories - ALLOWED_ABI_CATEGORIES):
        errors.append(
            f"{ctx.spec_path}: <{ctx.header_name}> uses invalid "
            f"ABI_INCOMPATIBLE category '{cat}'"
        )

    waivers = collect_spec_waiver_descriptions(ctx.header_spec)
    if waivers and not markers:
        errors.append(
            f"{ctx.spec_path}: <{ctx.header_name}> declares Win32 waiver(s) "
            f"[{', '.join(waivers)}] without a matching "
            "/* ABI_INCOMPATIBLE(<CATEGORY>): ... */ header comment"
        )
    arr_waivers = collect_array_bound_layout_waivers(ctx.header_spec)
    if arr_waivers and "STRUCT_LAYOUT" not in categories:
        errors.append(
            f"{ctx.spec_path}: <{ctx.header_name}> widens/alters fixed array bound(s) "
            f"[{', '.join(arr_waivers)}] without ABI_INCOMPATIBLE(STRUCT_LAYOUT)"
        )
    extra_waivers = collect_extra_field_layout_waivers(ctx.header_spec)
    if extra_waivers and "STRUCT_LAYOUT" not in categories:
        errors.append(
            f"{ctx.spec_path}: <{ctx.header_name}> declares win32_extra_fields "
            f"[{', '.join(extra_waivers)}] without ABI_INCOMPATIBLE(STRUCT_LAYOUT)"
        )
    return errors


TOXIC_WIN32_PARAM_NAMES = frozenset(
    {
        "near",
        "far",
        "small",
        "hyper",
        "interface",
        "min",
        "max",
        "IN",
        "OUT",
        "OPTIONAL",
        "VOID",
        "BOOL",
        "BOOLEAN",
        "BYTE",
        "WORD",
        "DWORD",
        "CHAR",
        "UCHAR",
        "SHORT",
        "USHORT",
        "LONG",
        "ULONG",
        "INT",
        "UINT",
        "FLOAT",
        "ERROR",
        "DELETE",
        "INPUT",
        "IGNORE",
        "STRICT",
        "DIFFERENCE",
        "TRANSPARENT",
        "environ",
        "errno",
    }
)

CANONICAL_PARAM_SYNONYM_GROUPS: tuple[frozenset[str], ...] = (
    frozenset({"fildes", "fd", "filedes", "s", "sock", "socket", "dirfd", "newdirfd"}),
    frozenset({"fildes2", "newfd"}),
    frozenset({"oldfd", "fildes"}),
    frozenset({"path", "pathname", "filename", "file", "dirname", "name", "buf"}),
    frozenset({"oldpath", "old", "path1", "target"}),
    frozenset({"newpath", "new", "path2", "linkpath"}),
    frozenset({"olddirfd", "fd1"}),
    frozenset({"newdirfd", "fd2"}),
    frozenset({"flag", "flags", "oflag", "amode", "mode"}),
    frozenset(
        {
            "len",
            "length",
            "n",
            "nbyte",
            "nbytes",
            "count",
            "size",
            "gidsetsize",
            "buflen",
            "bufsize",
            "bufsiz",
            "namesize",
            "namelen",
            "salen",
            "address_len",
            "option_len",
            "lenp",
        }
    ),
    frozenset({"off", "offset"}),
    frozenset({"buf", "buffer", "statbuf", "bp", "p", "dst", "dest"}),
    frozenset({"grouplist", "list"}),
    frozenset({"tp", "tv"}),
    frozenset({"tzp", "tz"}),
    frozenset({"abstime", "abs_timeout", "timeout", "rqtp", "tmo_p"}),
    frozenset({"rmtp", "rem"}),
    frozenset({"streamp", "stream", "fp", "file"}),
    frozenset({"logopt", "option"}),
    frozenset({"maskpri", "mask", "sigmask"}),
    frozenset({"message", "format", "fmt", "msg"}),
    frozenset({"d1", "a"}),
    frozenset({"d2", "b"}),
    frozenset({"s", "haystack", "s1", "str"}),
    frozenset({"find", "needle", "s2"}),
    frozenset({"nmemb", "newnmemb", "nelem"}),
    frozenset({"delim", "str"}),
    frozenset({"set", "bbox", "sigmask"}),
    frozenset({"mode", "omode", "cmask"}),
    frozenset({"dom", "indomain"}),
    frozenset({"domp", "outdomain"}),
    frozenset({"xs", "xss"}),
    frozenset({"pp", "sp"}),
    frozenset({"stat_loc", "status", "wstatus"}),
    frozenset({"sig", "signum", "signo"}),
    frozenset({"oact", "oldact"}),
    frozenset({"oset", "oldset"}),
    frozenset({"cmd", "request", "function", "operation"}),
    frozenset({"value_ptr", "retval"}),
    frozenset({"thread", "thread_id"}),
    frozenset({"addr", "address", "name", "sa", "raddr", "svcaddr", "dest_addr"}),
    frozenset({"addrlen", "address_len", "namelen", "salen", "dest_len"}),
    frozenset({"optname", "option_name"}),
    frozenset({"optval", "option_value"}),
    frozenset({"optlen", "option_len"}),
    frozenset({"backlog", "n"}),
    frozenset({"sv", "socket_vector", "fildes", "pipefd"}),
    frozenset({"template", "tmpl", "template_str"}),
    frozenset({"r_usage", "usage"}),
    frozenset({"value", "prio"}),
    frozenset({"incr", "inc"}),
    frozenset({"uid", "euid"}),
    frozenset({"gid", "egid"}),
)

_SKIP_DECL_KEYWORDS = frozenset(
    {
        "if",
        "while",
        "for",
        "switch",
        "return",
        "sizeof",
        "typedef",
        "__attribute__",
        "__declspec",
        "defined",
    }
)


class ScannedFunctionSig(NamedTuple):
    """Top-level C function declaration/definition parameter and Doxygen @param metadata."""

    name: str
    param_names: tuple[str, ...]
    doxygen_params: tuple[str, ...]
    is_definition: bool


def param_name_matches_spec(
    expected: str, actual: str, param_aliases: object = None
) -> bool:
    """Return True if actual C parameter identifier matches expected spec parameter name."""
    if expected == actual or actual.strip("_") == expected.strip("_"):
        return True
    if isinstance(param_aliases, dict):
        allowed = param_aliases.get(expected)
        if isinstance(allowed, list) and actual in allowed:
            return True
    return any(
        expected in grp and actual in grp for grp in CANONICAL_PARAM_SYNONYM_GROUPS
    )


def _find_matching_paren(text: str, open_idx: int) -> int:
    """Return index of ')' matching '(' at open_idx, or -1 if unbalanced."""
    depth = 0
    for idx in range(open_idx, len(text)):
        if text[idx] == "(":
            depth += 1
        elif text[idx] == ")":
            depth -= 1
            if depth == 0:
                return idx
    return -1


def _collapse_top_level_c(raw: str) -> tuple[str, list[str]]:
    """Strip preprocessor/non-doc comments, mask Doxygen blocks, and collapse { ... } bodies."""
    docs: list[str] = []

    def _mask_comment(match: re.Match[str]) -> str:
        tok = match.group(0)
        if tok.startswith("/**"):
            idx = len(docs)
            docs.append(tok)
            return f" __AWM_DOC_{idx}__ "
        return " "

    masked = re.sub(r"/\*[\s\S]*?\*/", _mask_comment, raw)
    no_pp = re.sub(r"^[ \t]*#.*(?:\\\n.*)*", "", masked, flags=re.MULTILINE)
    no_ext = re.sub(r'extern\s+"C"\s*\{', " ", no_pp)
    out: list[str] = []
    depth = 0
    for ch in no_ext:
        if ch == "{":
            if depth == 0:
                out.append("{}")
            depth += 1
        elif ch == "}":
            depth = max(0, depth - 1)
        elif depth == 0:
            out.append(ch)
    return "".join(out), docs


def _parse_single_top_stmt(
    stmt: str, docs: list[str], extract_param_fn: object, split_params_fn: object
) -> ScannedFunctionSig | None:
    """Parse one top-level C statement into a ScannedFunctionSig if it is a function."""
    stripped = stmt.strip()
    if not stripped or not (stripped.endswith(";") or stripped.endswith("{}")):
        return None
    is_def = stripped.endswith("{}")
    body = stripped[:-2].strip() if is_def else stripped[:-1].strip()
    doc_ids = [int(x) for x in re.findall(r"__AWM_DOC_(\d+)__", body)]
    last_doc = docs[doc_ids[-1]] if doc_ids else ""
    decl_str = re.sub(r"__AWM_DOC_\d+__", " ", body).strip()
    if not decl_str or "=" in decl_str or "{" in decl_str:
        return None
    lp = decl_str.find("(")
    rp = _find_matching_paren(decl_str, lp) if lp != -1 else -1
    if lp == -1 or rp == -1:
        return None
    head_match = re.match(r"^([\s\S]*?[\s\*])([A-Za-z_]\w*)$", decl_str[:lp].strip())
    if head_match is None:
        return None
    prefix, fn_name = head_match.group(1).strip(), head_match.group(2)
    if fn_name in _SKIP_DECL_KEYWORDS or "typedef" in prefix.split():
        return None
    pnames: list[str] = []
    for raw_p in split_params_fn(decl_str[lp + 1 : rp].strip()):  # type: ignore[operator]
        if raw_p != "...":
            extracted = extract_param_fn(raw_p)  # type: ignore[operator]
            if extracted is not None:
                pnames.append(str(extracted))
    doc_params = tuple(
        dp
        for dp in re.findall(
            r"[@\\]param(?:\s*\[[^\]]*\])?\s+([A-Za-z_]\w*|\.\.\.)", last_doc
        )
        if dp != "..."
    )
    return ScannedFunctionSig(fn_name, tuple(pnames), doc_params, is_def)


def scan_c_function_signatures(
    content: str, definitions_only: bool = False
) -> list[ScannedFunctionSig]:
    """Extract top-level C function prototypes/definitions and Doxygen @param lists."""
    from scripts import c89_ast_probes

    top, docs = _collapse_top_level_c(content)
    found: list[ScannedFunctionSig] = []
    for stmt in re.split(r"(?<=;)|(?<=\{\})", top):
        sig = _parse_single_top_stmt(
            stmt,
            docs,
            c89_ast_probes.extract_c_param_name,
            c89_ast_probes.split_top_level_params,
        )
        if sig is not None and (not definitions_only or sig.is_definition):
            found.append(sig)
    return found


def validate_file_param_hygiene(filepath: str, content: str) -> list[str]:
    """Check anonymous params (.h), Win32 toxic param names (.h), and @param Doxygen sync."""
    is_hdr = filepath.endswith(".h")
    errors: list[str] = []
    for sig in scan_c_function_signatures(content, definitions_only=not is_hdr):
        if is_hdr:
            if any(pn == "" for pn in sig.param_names):
                errors.append(
                    f"{filepath}: function '{sig.name}' has anonymous parameter(s) in public header"
                )
            for pn in sig.param_names:
                if pn in TOXIC_WIN32_PARAM_NAMES:
                    errors.append(
                        f"{filepath}: function '{sig.name}' parameter '{pn}' collides with "
                        "toxic Win32/MSVC/RPC macro identifier"
                    )
        if sig.doxygen_params and sig.doxygen_params != sig.param_names:
            errors.append(
                f"{filepath}: function '{sig.name}' Doxygen @param list {list(sig.doxygen_params)} "
                f"disagrees with C parameter names {list(sig.param_names)}"
            )
    return errors


def validate_repo_h_c_param_parity(repo_root: str) -> list[str]:
    """Verify 1-to-1 parameter-name parity across public .h prototypes, .c definitions, and @param tags."""
    errors: list[str] = []
    hdr_sigs: dict[str, set[tuple[str, tuple[str, ...]]]] = {}
    c_files: list[str] = []

    for root, dirs, files in os.walk(repo_root):
        dirs[:] = sorted(
            d
            for d in dirs
            if not is_skipped_dir(d)
            and not d.startswith((".", "_"))
            and d not in ("tests", "rewritten_src", "valkey_src")
        )
        rel_parts = os.path.relpath(root, repo_root).replace("\\", "/").split("/")
        for fname in sorted(files):
            full = os.path.join(root, fname)
            if fname.endswith(".h"):
                with open(full, "r", encoding="utf-8") as handle:
                    txt = handle.read()
                errors.extend(validate_file_param_hygiene(full, txt))
                for sig in scan_c_function_signatures(txt, definitions_only=False):
                    if all(pn != "" for pn in sig.param_names):
                        hdr_sigs.setdefault(sig.name, set()).add(
                            (full, sig.param_names)
                        )
            elif fname.endswith(".c") and "src" in rel_parts:
                c_files.append(full)

    for c_path in c_files:
        with open(c_path, "r", encoding="utf-8") as handle:
            c_txt = handle.read()
        errors.extend(validate_file_param_hygiene(c_path, c_txt))
        for sig in scan_c_function_signatures(c_txt, definitions_only=True):
            candidates = [
                (hp, hp_names)
                for hp, hp_names in sorted(hdr_sigs.get(sig.name, ()))
                if len(hp_names) == len(sig.param_names)
            ]
            if candidates and not any(
                hp_names == sig.param_names for _, hp_names in candidates
            ):
                hp0, hp_names0 = candidates[0]
                errors.append(
                    f"{c_path}: definition of '{sig.name}' parameter names "
                    f"{list(sig.param_names)} disagree with header {hp0} "
                    f"{list(hp_names0)}"
                )
    return errors
