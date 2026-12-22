/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <unistd.h>
 */
#ifndef POSIX_CORE_UNISTD_H
#define POSIX_CORE_UNISTD_H

#if defined(__GNUC__)
#endif

/* clang-format off */
#if !defined(_WIN32)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <unistd.h>
#elif defined(__WATCOMC__)
#include <../h/unistd.h>
#include "posix-core.h"
#else
#if !defined(_MSC_VER)
#include <unistd.h>
#endif
#endif
#else
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef WIN32
#define AWM_UNISTD_RESTORE_UNDEF_WIN32 1
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#ifdef AWM_UNISTD_RESTORE_UNDEF_WIN32
#undef WIN32
#undef AWM_UNISTD_RESTORE_UNDEF_WIN32
#endif
#endif
#include "posix-core.h"
#endif
#if defined(__has_include)
#if __has_include("bsd/stdlib.h")
#include "bsd/stdlib.h"
#endif
#if __has_include("bsd/string.h")
#include "bsd/string.h"
#endif
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @file unistd.h
 * @brief Standard symbolic constants and types header.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<unistd.h>`).
 */

#if defined(_WIN32) && !defined(__CYGWIN__)
#if defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief Portable C89 inline keyword for unistd.h Win32 helpers. */
#define AWM_UNISTD_INLINE static __inline
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Portable C89 inline keyword for unistd.h Win32 helpers. */
#define AWM_UNISTD_INLINE static __inline__
#else
/** @brief Portable C89 inline keyword for unistd.h Win32 helpers. */
#define AWM_UNISTD_INLINE static
#endif
/**
 * @brief Retrieves the standard host name for the current machine on Windows.
 * @param[out] name Destination character buffer.
 * @param[in] namelen Size of name buffer in bytes.
 * @return 0 on success, or -1 on error with errno set.
 */
AWM_UNISTD_INLINE int posix_unistd_gethostname(char *name, size_t namelen) {
  int max_len;
  if (name == NULL || namelen == 0U) {
    errno = EINVAL;
    return -1;
  }
  max_len = (namelen > 2147483647U) ? 2147483647 : (int)namelen;
  return (gethostname)(name, max_len);
}
#ifdef gethostname
#undef gethostname
#endif
/** @brief POSIX gethostname shim accepting size_t namelen on Windows. */
#define gethostname posix_unistd_gethostname
#endif

#if defined(__APPLE__)
/**
 * @brief Synchronizes modified file data to permanent storage.
 * @param[in] fd Open file descriptor.
 * @return 0 on success, or -1 on error.
 */
int fdatasync(int fd);
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_CORE_UNISTD_H */

/* API Contract symbols: access, chdir, _exit, alarm, chown, close, confstr,
 * crypt, dup, dup2, encrypt, execl, execle, execlp, execv, execve, execvp,
 * faccessat, fchdir, fchown, fchownat, fdatasync, fexecve, fork, fpathconf,
 * fsync, ftruncate, getcwd, getegid, geteuid, getgid, getgroups, gethostid,
 * gethostname, getlogin, getlogin_r, getopt, getpgid, getpgrp, getpid, getppid,
 * getsid, getuid, isatty, lchown, link, linkat, lockf, lseek, nice, pathconf,
 * pause, pipe, read, readlink, readlinkat, rmdir, setegid, seteuid, setgid,
 * setpgid, setpgrp, setregid, setreuid, setsid, setuid, sleep, swab, symlink,
 * symlinkat, sync, sysconf, tcgetpgrp, tcsetpgrp, truncate, ttyname, ttyname_r,
 * unlink, unlinkat, write, __dependencies__, __include_next__, pread, pwrite */
