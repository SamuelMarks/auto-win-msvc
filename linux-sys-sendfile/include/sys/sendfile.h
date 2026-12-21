/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <sys/sendfile.h>
 */
/**
 * @file sendfile.h
 * @brief Portability declarations for sendfile.h (linux-sys-sendfile).
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<sys/sendfile.h>`).
 */

/* clang-format off */
#if !defined(SYS_SENDFILE_H_) && !defined(_WIN32) &&                           \
    !defined(DEFINED_WIN32_FOR_TEST) && !defined(DEFINED_MSC_VER_FOR_TEST)
#if defined(__has_include_next)
#if __has_include_next(<sys/sendfile.h>)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#endif
#include_next <sys/sendfile.h>
#ifndef SYS_SENDFILE_H_
/** @brief Indicates the host provides a native <sys/sendfile.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_SENDFILE_H 1
#endif
#endif
#elif defined(__linux__) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC system_header
#include_next <sys/sendfile.h>
#ifndef SYS_SENDFILE_H_
/** @brief Indicates the host provides a native <sys/sendfile.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_SENDFILE_H 1
#endif
#endif
#endif

#ifndef SYS_SENDFILE_H_
/** @brief Header guard for <sys/sendfile.h>. */
#define SYS_SENDFILE_H_

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_SENDFILE_H)
#include <stddef.h>
#ifndef DEFINED_MSC_VER_FOR_TEST
#include "posix-types.h"
#endif
#endif
/* clang-format on */

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_SENDFILE_H) && defined(_WIN32) &&          \
    !defined(__CYGWIN__)
#if !defined(_OFF_T) && !defined(_OFF_T_DEFINED) &&                            \
    !defined(_OFF_T_DECLARED) && !defined(__off_t_defined) &&                  \
    !defined(__DEFINED_off_t) && !defined(__WATCOMC__)
/** @brief File offset type when not provided by platform headers. */
#if defined(_MSC_VER)
typedef __int64 off_t;
#else
typedef long off_t;
#endif
#endif
#if !defined(_SSIZE_T) && !defined(_SSIZE_T_DEFINED) &&                        \
    !defined(_SSIZE_T_DECLARED) && !defined(__ssize_t_defined) &&              \
    !defined(_SSIZE_T_) && !defined(__DEFINED_ssize_t) &&                      \
    !defined(__WATCOMC__)
/** @brief Signed byte count type when not provided by platform headers. */
typedef long ssize_t;
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_SENDFILE_H) &&                             \
    ((!defined(__APPLE__) && !defined(__FreeBSD__) &&                          \
      !defined(__DragonFly__)) ||                                              \
     defined(_WIN32) || defined(_MSC_VER) ||                                   \
     defined(DEFINED_WIN32_FOR_TEST) || defined(DEFINED_MSC_VER_FOR_TEST))
/**
 * @brief Copies data between one file descriptor and another.
 * @param[in] out_fd Destination file descriptor opened for writing.
 * @param[in] in_fd Source file descriptor opened for reading.
 * @param[in,out] offset Optional pointer to input file offset.
 * @param[in] count Number of bytes to copy between descriptors.
 * @return Number of bytes written to out_fd, or -1 on error with errno set.
 */
ssize_t sendfile(int out_fd, int in_fd, off_t *offset, size_t count);
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_SENDFILE_H_ */

/* API Contract symbols: __dependencies__ */
