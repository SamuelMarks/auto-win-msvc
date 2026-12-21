/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <utime.h>
 */
#ifndef POSIX_TIME_UTIME_H
#define POSIX_TIME_UTIME_H

/**
 * @file utime.h
 * @brief POSIX <utime.h> wrapper header.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<utime.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <utime.h>
#else
#include <utime.h>
#endif
#elif defined(_MSC_VER)
#include <sys/utime.h>
#elif defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
#include <sys/utime.h>
#else
#include <sys/utime.h>
#endif
#include "posix-time.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(__WATCOMC__) || defined(__MSDOS__) ||           \
    defined(__DOS__)
/* ABI_INCOMPATIBLE(SYMBOL_LINKAGE): utime redirects via #define macro to
 * posix_win_utime on Windows/DOS so const struct utimbuf * matches POSIX. */
#if defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief Portable C89 inline keyword for utime.h POSIX const shim. */
#define AWM_UTIME_INLINE static __inline
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Portable C89 inline keyword for utime.h POSIX const shim. */
#define AWM_UTIME_INLINE static __inline__
#else
/** @brief Portable C89 inline keyword for utime.h POSIX const shim. */
#define AWM_UTIME_INLINE static
#endif

/**
 * @brief Sets file access and modification times accepting POSIX const utimbuf.
 * @param[in] path Pathname of the file to update.
 * @param[in] times Optional pointer to desired access and modification times.
 * @return 0 on success, or -1 on error with errno set.
 */
AWM_UTIME_INLINE int posix_win_utime(const char *path,
                                     const struct utimbuf *times) {
#if defined(_MSC_VER) || defined(_WIN32)
  return _utime(path, (struct _utimbuf *)times);
#else
  return (utime)(path, (struct utimbuf *)times);
#endif
}

#if !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS) && !defined(__cplusplus)
#undef utime
/** @brief Maps utime to POSIX const-correct posix_win_utime wrapper. */
#define utime posix_win_utime
#endif
#endif /* _WIN32 || __WATCOMC__ || __MSDOS__ || __DOS__ */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_TIME_UTIME_H */
