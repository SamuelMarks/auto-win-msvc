"""Generate version.h, config.h, config_opts.inc, and builtin.inc for jq CMake builds."""

import os
import sys


def main() -> None:
    """Generate jq build headers and byte-encoded builtin.inc in the target directory."""
    builtin_jq = sys.argv[1]
    gen_dir = sys.argv[2]
    os.makedirs(gen_dir, exist_ok=True)

    dq = chr(34)
    nl = chr(10)

    os.makedirs(os.path.join(gen_dir, "src"), exist_ok=True)
    for ver_rel in ("version.h", os.path.join("src", "version.h")):
        with open(os.path.join(gen_dir, ver_rel), "w", encoding="utf-8") as vf:
            vf.write(f"#define JQ_VERSION {dq}1.8.2{dq}{nl}")

    for cfg_rel in ("config_opts.inc", os.path.join("src", "config_opts.inc")):
        with open(os.path.join(gen_dir, cfg_rel), "w", encoding="utf-8") as of:
            of.write(f"#define JQ_CONFIG {dq}--with-oniguruma=builtin{dq}{nl}")

    with open(os.path.join(gen_dir, "config.h"), "w", encoding="utf-8") as cf:
        cf.write(
            nl.join(
                [
                    "/* Generated config.h for jq via auto-win-msvc */",
                    "#ifndef JQ_AUTO_WIN_MSVC_CONFIG_H",
                    "#define JQ_AUTO_WIN_MSVC_CONFIG_H",
                    "#if defined(_MSC_VER)",
                    "#ifndef WIN32_LEAN_AND_MEAN",
                    "#define WIN32_LEAN_AND_MEAN",
                    "#endif",
                    "#include <winsock2.h>",
                    "#ifdef WIN32",
                    "#undef WIN32",
                    "#endif",
                    "#endif",
                    f"#define JQ_VERSION {dq}1.8.2{dq}",
                    "#undef HAVE_MEMMEM",
                    "#define HAVE_TIMEGM 1",
                    "#define HAVE_STRPTIME 1",
                    "#define HAVE_STRFTIME 1",
                    "#define HAVE_GMTIME 1",
                    "#define HAVE_GMTIME_R 1",
                    "#define HAVE_LOCALTIME 1",
                    "#define HAVE_LOCALTIME_R 1",
                    "#define HAVE_GETTIMEOFDAY 1",
                    "#define HAVE_ISATTY 1",
                    "#define HAVE_SETENV 1",
                    "#define HAVE_SETLOCALE 1",
                    "#define HAVE_ATEXIT 1",
                    "#define HAVE_PTHREAD_KEY_CREATE 1",
                    "#define HAVE_PTHREAD_ONCE 1",
                    "#define HAVE_LIBONIG 1",
                    "#define HAVE_ONIGURUMA 1",
                    "#define USE_DECNUM 1",
                    "#define IEEE_8087 1",
                    "#define ONIG_STATIC 1",
                    "#define HAVE_ACOS 1",
                    "#define HAVE_ACOSH 1",
                    "#define HAVE_ASIN 1",
                    "#define HAVE_ASINH 1",
                    "#define HAVE_ATAN 1",
                    "#define HAVE_ATAN2 1",
                    "#define HAVE_ATANH 1",
                    "#define HAVE_CBRT 1",
                    "#define HAVE_CEIL 1",
                    "#define HAVE_COPYSIGN 1",
                    "#define HAVE_COS 1",
                    "#define HAVE_COSH 1",
                    "#define HAVE_ERF 1",
                    "#define HAVE_ERFC 1",
                    "#define HAVE_EXP 1",
                    "#define HAVE_EXP2 1",
                    "#define HAVE_EXPM1 1",
                    "#define HAVE_FABS 1",
                    "#define HAVE_FDIM 1",
                    "#define HAVE_FLOOR 1",
                    "#define HAVE_FMA 1",
                    "#define HAVE_FMAX 1",
                    "#define HAVE_FMIN 1",
                    "#define HAVE_FMOD 1",
                    "#define HAVE_FREXP 1",
                    "#define HAVE_HYPOT 1",
                    "#define HAVE_ILOGB 1",
                    "#define HAVE_LDEXP 1",
                    "#define HAVE_LGAMMA 1",
                    "#define HAVE_LOG 1",
                    "#define HAVE_LOG10 1",
                    "#define HAVE_LOG1P 1",
                    "#define HAVE_LOG2 1",
                    "#define HAVE_LOGB 1",
                    "#define HAVE_MODF 1",
                    "#define HAVE_NEARBYINT 1",
                    "#define HAVE_NEXTAFTER 1",
                    "#ifndef __WATCOMC__",
                    "#define HAVE_NEXTTOWARD 1",
                    "#define HAVE_SCALBLN 1",
                    "#endif",
                    "#define HAVE_POW 1",
                    "#define HAVE_REMAINDER 1",
                    "#define HAVE_RINT 1",
                    "#define HAVE_ROUND 1",
                    "#define HAVE_SCALBN 1",
                    "#define HAVE_SIN 1",
                    "#define HAVE_SINH 1",
                    "#define HAVE_SQRT 1",
                    "#define HAVE_TAN 1",
                    "#define HAVE_TANH 1",
                    "#define HAVE_TGAMMA 1",
                    "#define HAVE_TRUNC 1",
                    "#endif",
                    "",
                ]
            )
        )

    with open(builtin_jq, "rb") as src_f:
        raw_bytes = src_f.read()

    hex_chunks = []
    for i in range(0, len(raw_bytes), 16):
        chunk = raw_bytes[i : i + 16]
        hex_chunks.append(", ".join(f"0x{b:02x}" for b in chunk) + ",")
    inc_text = nl.join(hex_chunks) + nl

    for out_rel in ("builtin.inc", os.path.join("src", "builtin.inc")):
        with open(os.path.join(gen_dir, out_rel), "w", encoding="utf-8") as inc_f:
            inc_f.write(inc_text)


if __name__ == "__main__":
    main()
