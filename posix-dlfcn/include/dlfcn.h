/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <dlfcn.h>
 */
#ifndef POSIX_DLFCN_DLFCN_H
#if defined(__GNUC__)
#endif
#define POSIX_DLFCN_DLFCN_H

/**
 * @file dlfcn.h
 * @brief Standard POSIX dlfcn.h header wrapper.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<dlfcn.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <dlfcn.h>
#else
#include <dlfcn.h>
#endif
#else
#include "posix-dlfcn.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_DLFCN_DLFCN_H */
