/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <fcntl.h>
 */
/**
 * @file fcntl.h
 * @brief Portability declarations for fcntl.h (posix-fcntl).
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<fcntl.h>`).
 */
#ifndef FCNTL_H
#define FCNTL_H

/* clang-format off */
#if !defined(_WIN32)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <fcntl.h>
#elif defined(__WATCOMC__)
#include <../h/fcntl.h>
#else
#include <fcntl.h>
#endif
#else
#if defined(_MSC_VER) && _MSC_VER >= 1900
#include <../ucrt/fcntl.h>
#elif defined(_MSC_VER)
#include <../include/fcntl.h>
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <fcntl.h>
#else
/* Fallback, could cause include loop if -I is used instead of -isystem */
#include <fcntl.h>
#endif
#endif
#include "posix-types.h"
#include "posix-core.h"
#include <sys/types.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(_AWM_POSIX_OFF_T_DEFINED) && defined(_MSC_VER)
#define _AWM_POSIX_OFF_T_DEFINED 1
/** @brief 64-bit POSIX file offset type. */
typedef __int64 posix_off_t;
#if !defined(_OFF_T_DEFINED)
#define _OFF_T_DEFINED
/** @brief Legacy 32-bit UCRT file offset type. */
typedef long _off_t;
typedef posix_off_t off_t;
#else
#undef off_t
#define off_t posix_off_t
#endif
#endif

#if defined(_WIN32) && !defined(_MODE_T_DEFINED) &&                            \
    !defined(_MODE_T_DEFINED_) && !defined(_MODE_T_) &&                        \
    !defined(__mode_t_defined)
#define _MODE_T_DEFINED
#define _MODE_T_DEFINED_
#define _MODE_T_
#define __mode_t_defined
#if defined(__MINGW32__) && !defined(_MSC_VER)
typedef unsigned short mode_t;
#else
typedef unsigned int mode_t;
#endif
#endif

#if defined(_WIN32) || defined(__MSDOS__) || defined(__WATCOMC__) ||           \
    defined(__DOS__)
#ifndef O_NOFOLLOW
#define O_NOFOLLOW 0
#endif
/* ABI_INCOMPATIBLE(CONSTANT_VALUE): O_* file creation/status bitmasks use
 * Microsoft UCRT <fcntl.h> values (e.g. O_CREAT=0x0100, O_NONBLOCK=0x4000)
 * rather than Linux/BSD octal syscall bitmask values. */
#ifndef O_CLOEXEC
#ifdef _O_NOINHERIT
#define O_CLOEXEC _O_NOINHERIT
#else
#define O_CLOEXEC 0x0080
#endif
#endif
#ifndef O_DIRECTORY
#define O_DIRECTORY 0
#endif
#ifndef O_NONBLOCK
#define O_NONBLOCK 0x4000
#endif
#ifndef O_NDELAY
#define O_NDELAY O_NONBLOCK
#endif
#ifndef O_SYNC
#define O_SYNC 0
#endif
#ifndef O_DSYNC
#define O_DSYNC 0
#endif
#ifndef O_NOCTTY
#define O_NOCTTY 0
#endif
#ifndef O_ACCMODE
#define O_ACCMODE 3
#endif
#ifndef O_NOATIME
#define O_NOATIME 0
#endif
#ifndef F_GETLK
#define F_GETLK 5
#endif
#ifndef F_SETLK
#define F_SETLK 6
#endif
#ifndef F_SETLKW
#define F_SETLKW 7
#endif
#ifndef F_RDLCK
#define F_RDLCK 1
#endif
#ifndef F_WRLCK
#define F_WRLCK 2
#endif
#ifndef F_UNLCK
#define F_UNLCK 3
#endif
#ifndef _FLOCK_DEFINED
#define _FLOCK_DEFINED
/** @brief Advisory file record lock descriptor structure. */
struct flock {
  short l_type;   /**< Lock type: F_RDLCK, F_WRLCK, or F_UNLCK. */
  short l_whence; /**< Starting offset base: SEEK_SET, SEEK_CUR, or SEEK_END. */
  off_t l_start;  /**< Relative starting byte offset. */
  off_t l_len;    /**< Number of bytes to lock (0 means until EOF). */
  pid_t l_pid;    /**< Process ID holding the blocking lock. */
};
#endif
#endif
#if defined(_WIN32)
/** @brief Creates a new file or rewrites an existing one. */
int posix_creat(const char *pathname, mode_t mode);

#undef fcntl
/** @brief Manipulates file descriptor properties. */
int fcntl(int fildes, int cmd, ...);

/** @brief Opens a file relative to a directory file descriptor. */
int posix_openat(int dirfd, const char *pathname, int flags, ...);

/** @brief Predeclares an access pattern for file data. */
int posix_fadvise(int fd, off_t offset, off_t len, int advice);

/** @brief Ensures disk space is allocated for a file. */
int posix_fallocate(int fd, off_t offset, off_t len);

#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef creat
#define creat posix_creat
#endif
#ifndef open
#define open posix_open
#endif
#ifndef openat
#define openat posix_openat
#endif
#endif /* AUTO_WIN_MSVC_NO_FUNCTION_MACROS */
#endif

#ifndef O_PATH
/** @brief Macro O_PATH. */
#define O_PATH 0
#endif
#ifndef O_EXEC
/** @brief Macro O_EXEC. */
#define O_EXEC 0
#endif
#ifndef O_SEARCH
/** @brief Macro O_SEARCH. */
#define O_SEARCH 0
#endif
#ifndef O_VERIFY
/** @brief Macro O_VERIFY. */
#define O_VERIFY 0
#endif
#ifndef O_RESOLVE_BENEATH
/** @brief Macro O_RESOLVE_BENEATH. */
#define O_RESOLVE_BENEATH 0
#endif
#ifndef O_EXLOCK
/** @brief Macro O_EXLOCK. */
#define O_EXLOCK 0
#endif
#ifndef O_SHLOCK
/** @brief Macro O_SHLOCK. */
#define O_SHLOCK 0
#endif
#ifndef O_DIRECT
/** @brief Macro O_DIRECT. */
#define O_DIRECT 0
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* FCNTL_H */

/* API Contract symbols: __dependencies__, __include_next__ */
