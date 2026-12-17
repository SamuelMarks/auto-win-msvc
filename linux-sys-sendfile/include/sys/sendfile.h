#ifndef SYS_SENDFILE_H_
#define SYS_SENDFILE_H_

/**
 * @file sendfile.h
 * @brief Portability declarations for sendfile.h (linux-sys-sendfile).
 */

/* clang-format off */
#include <stddef.h>
#ifndef DEFINED_MSC_VER_FOR_TEST
#include "posix-types.h"
#endif
/* clang-format on */

#if defined(_WIN32) && !defined(__CYGWIN__)
#if !defined(_OFF_T) && !defined(_OFF_T_DEFINED) &&                            \
    !defined(_OFF_T_DECLARED) && !defined(__off_t_defined) &&                  \
    !defined(__DEFINED_off_t) && !defined(__WATCOMC__)
/** @brief File offset type when not provided by platform headers. */
typedef long off_t;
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

#if !defined(__APPLE__) || defined(_POSIX_C_SOURCE) || defined(_WIN32) ||      \
    defined(_MSC_VER) || defined(DEFINED_MSC_VER_FOR_TEST)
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
