/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <io.h> */
/* io.h - Strict C89 Header */
/**
 * @file io.h
 * @brief Low-level descriptor I/O header wrapper ensuring safe include order.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<io.h>`).
 */

/* clang-format off */
#if !defined(POSIX_CORE_IO_H) && !defined(__WATCOMC__) && !defined(_MSC_VER)
#if defined(__has_include_next)
#if __has_include_next(<io.h>)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#endif
#include_next <io.h>
#ifndef POSIX_CORE_IO_H
/** @brief Indicates the host provides a native <io.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_IO_H 1
#endif
#endif
#elif defined(_WIN32) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC system_header
#include_next <io.h>
#ifndef POSIX_CORE_IO_H
/** @brief Indicates the host provides a native <io.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_IO_H 1
#endif
#endif
#endif

#ifndef POSIX_CORE_IO_H
/** @brief Header guard for <io.h>. */
#define POSIX_CORE_IO_H

#if defined(__WATCOMC__)
#include <../h/sys/types.h>
#include <../h/sys/stat.h>
#include <../h/io.h>
#include <sys/stat.h>
#include "posix-core.h"
#elif defined(_MSC_VER) && _MSC_VER >= 1900
#include <../ucrt/io.h>
#elif defined(_MSC_VER)
#include <../include/io.h>
#elif !defined(AUTO_WIN_MSVC_HAS_NEXT_IO_H)
#include "posix-core.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Sentinel typedef preventing empty C89 declaration blocks. */
typedef int posix_core_io_wrapper_guard_t;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_CORE_IO_H */
