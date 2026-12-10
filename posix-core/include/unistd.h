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
 */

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
