/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <sys/types.h> */
/* sys/types.h - Strict C89 Header */
#ifndef SYS_TYPES_WRAPPER_H
#if defined(__GNUC__)
#endif
#define SYS_TYPES_WRAPPER_H

/**
 * @file types.h
 * @brief Standard POSIX sys/types.h header wrapper for MSVC.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<sys/types.h>`).
 */

/* clang-format off */
#if !defined(_WIN32)
#if (defined(__GLIBC__) || defined(__linux__)) && defined(__unused)
#pragma push_macro("__unused")
#undef __unused
#pragma GCC system_header
#include_next <sys/types.h>
#pragma pop_macro("__unused")
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/types.h>
#elif defined(__WATCOMC__)
#include <../h/sys/types.h>
#include <../h/sys/stat.h>
#undef gid_t
#define gid_t uid_t
#else
#include <sys/types.h>
#endif
#include "posix-types.h"
#else
#if defined(_MSC_VER) && _MSC_VER >= 1900
#include <../ucrt/sys/types.h>
#elif defined(_MSC_VER)
#include <../include/sys/types.h>
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/types.h>
#else
#include <sys/types.h>
#endif
#include "posix-types.h"
#endif
#if defined(__has_include)
#if __has_include(<sys/cdefs.h>)
#include <sys/cdefs.h>
#endif
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_TYPES_WRAPPER_H */
