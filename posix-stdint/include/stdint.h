/* UPSTREAM_REFERENCE: ISO-C | ISO/IEC 9899:1999 (C99) / IEEE Std 1003.1-2017 |
 * <stdint.h> */
#ifndef STDINT_WRAPPER_H

/**
 * @file stdint.h
 * @brief Standard integer types polyfill for older compilers.
 * @par Upstream Standard:
 * ISO-C: ISO/IEC 9899:1999 (C99) / IEEE Std 1003.1-2017 (`<stdint.h>`).
 */

/* clang-format off */
#if defined(__EMSCRIPTEN__) ||                                                 \
    (!defined(_WIN32) && !defined(_MSC_VER) && !defined(__WATCOMC__) &&        \
     !defined(__MSDOS__) && !defined(__DOS__) &&                               \
     (defined(__GNUC__) || defined(__clang__)))
#pragma GCC system_header
#include_next <stdint.h>
#else
#include "posix-stdint.h"
#endif
/* clang-format on */

#ifndef STDINT_WRAPPER_H
#define STDINT_WRAPPER_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* STDINT_WRAPPER_H */
#endif /* STDINT_WRAPPER_H */
