/* io.h - Strict C89 Header */
#ifndef POSIX_CORE_IO_H
#define POSIX_CORE_IO_H

/**
 * @file io.h
 * @brief Low-level descriptor I/O header wrapper ensuring safe include order.
 */

/* clang-format off */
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
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <io.h>
#else
#include <io.h>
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
