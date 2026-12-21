/* UPSTREAM_REFERENCE: ISO-C | ISO/IEC 9899:1999 (C99) / IEEE Std 1003.1-2017 |
 * <inttypes.h> */
/* inttypes.h - Strict C89 Header */
#ifndef INTTYPES_WRAPPER_H
#if defined(__GNUC__)
#endif
#define INTTYPES_WRAPPER_H

/**
 * @file inttypes.h
 * @brief Standard POSIX inttypes.h header wrapper for MSVC.
 * @par Upstream Standard:
 * ISO-C: ISO/IEC 9899:1999 (C99) / IEEE Std 1003.1-2017 (`<inttypes.h>`).
 */

/* clang-format off */
#if !defined(_MSC_VER)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <inttypes.h>
#elif defined(__WATCOMC__)
#include <../h/inttypes.h>
#include "posix-inttypes.h"
#else
#include <inttypes.h>
#endif
#else
#include "posix-inttypes.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* INTTYPES_WRAPPER_H */
