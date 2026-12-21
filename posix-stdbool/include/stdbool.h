/* UPSTREAM_REFERENCE: ISO-C | ISO/IEC 9899:1999 (C99) / IEEE Std 1003.1-2017 |
 * <stdbool.h> */
#ifndef STDBOOL_WRAPPER_H
#define STDBOOL_WRAPPER_H

/**
 * @file stdbool.h
 * @brief Standard boolean definitions polyfill for older compilers.
 * @par Upstream Standard:
 * ISO-C: ISO/IEC 9899:1999 (C99) / IEEE Std 1003.1-2017 (`<stdbool.h>`).
 */

/* clang-format off */
#include "posix-stdbool.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* STDBOOL_WRAPPER_H */
