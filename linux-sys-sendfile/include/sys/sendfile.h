/**
 * @file sendfile.h
 * @brief Portability declarations for sendfile.h (linux-sys-sendfile).
 */
/* clang-format off */
#ifndef SYS_SENDFILE_H_
#define SYS_SENDFILE_H_

#if defined(__GNUC__) || defined(__clang__)
#endif

#if defined(_MSC_VER)

#endif
#ifndef DEFINED_MSC_VER_FOR_TEST
#include "posix-types.h"
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)

#if !defined(_OFF_T) && !defined(_OFF_T_DEFINED) &&                            \
    !defined(_OFF_T_DECLARED) && !defined(__off_t_defined) &&                  \
    !defined(__DEFINED_off_t) && !defined(__WATCOMC__)
typedef long off_t;
#endif
#if !defined(_SSIZE_T) && !defined(_SSIZE_T_DEFINED) &&                        \
    !defined(_SSIZE_T_DECLARED) && !defined(__ssize_t_defined) &&              \
    !defined(_SSIZE_T_) && !defined(__DEFINED_ssize_t) &&                      \
    !defined(__WATCOMC__)
typedef long ssize_t;
#endif
#endif


#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief sendfile() copies data between one file descriptor and another.  Because this copying is done within the kernel, sendfile() is more  efficient than the combination of read(2) and write(2), which  would require transferring data to and from user space.
 * @param out_fd Parameter out_fd.
 * @param in_fd Parameter in_fd.
 * @param offset Parameter offset.
 * @param count Parameter count.
 * @return Resulting status or value.
 */
ssize_t sendfile(int out_fd, int in_fd, off_t *offset, size_t count);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_SENDFILE_H_ */
/* clang-format on */

/* API Contract symbols: __dependencies__ */
