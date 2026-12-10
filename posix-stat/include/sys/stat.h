/* sys/stat.h - Strict C89 Header */
#ifndef SYS_STAT_WRAPPER_H
#if defined(__GNUC__)
#endif
#define SYS_STAT_WRAPPER_H

/**
 * @file stat.h
 * @brief Standard POSIX sys/stat.h header wrapper for MSVC.
 */

/* clang-format off */
#if !defined(_WIN32)
#if (defined(__GLIBC__) || defined(__linux__)) && defined(__unused)
#pragma push_macro("__unused")
#undef __unused
#pragma GCC system_header
#include_next <sys/stat.h>
#pragma pop_macro("__unused")
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/stat.h>
#elif defined(__WATCOMC__)
#include <../h/sys/stat.h>
#if !defined(_IO_H_INCLUDED) || defined(_A_NORMAL)
#include "posix-stat.h"
#else
#undef SYS_STAT_WRAPPER_H
#endif
#else
#include <sys/stat.h>
#endif
#if defined(BB_VER) || defined(AUTO_WIN_MSVC_EMULATE_PROCFS)
#include "posix-stat.h"
#endif
#else
#if !defined(POSIX_STAT_H)
#if defined(_MSC_VER) && _MSC_VER >= 1900
#undef stat
#undef fstat
#define stat _crt_orig_stat
#define fstat _crt_orig_fstat
#include <../ucrt/sys/stat.h>
#undef stat
#undef fstat
#elif defined(_MSC_VER)
#undef stat
#undef fstat
#define stat _crt_orig_stat
#define fstat _crt_orig_fstat
#include <../include/sys/stat.h>
#undef stat
#undef fstat
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/stat.h>
#else
#include <sys/stat.h>
#endif
#endif /* !POSIX_STAT_H */

#include "posix-stat.h"

#if (defined(_MSC_VER) || defined(__MINGW32__) || defined(__MINGW64__)) &&     \
    !defined(AUTO_WIN_MSVC_NO_STAT_MACROS)
#ifndef stat
#define stat posix_stat
#endif
#ifndef fstat
#define fstat posix_fstat
#endif
#ifndef lstat
#define lstat posix_lstat
#endif
#endif
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(_MSC_VER)

#ifndef S_IRUSR
/** @brief Read permission, owner. */
#define S_IRUSR 0400
#endif
#ifndef S_IWUSR
/** @brief Write permission, owner. */
#define S_IWUSR 0200
#endif
#ifndef S_IXUSR
/** @brief Execute permission, owner. */
#define S_IXUSR 0100
#endif
#ifndef S_IRWXU
/** @brief Read, write, execute permissions, owner. */
#define S_IRWXU 0700
#endif

#ifndef S_IRGRP
/** @brief Read permission, group. */
#define S_IRGRP 0040
#endif
#ifndef S_IWGRP
/** @brief Write permission, group. */
#define S_IWGRP 0020
#endif
#ifndef S_IXGRP
/** @brief Execute permission, group. */
#define S_IXGRP 0010
#endif
#ifndef S_IRWXG
/** @brief Read, write, execute permissions, group. */
#define S_IRWXG 0070
#endif

#ifndef S_IROTH
/** @brief Read permission, others. */
#define S_IROTH 0004
#endif
#ifndef S_IWOTH
/** @brief Write permission, others. */
#define S_IWOTH 0002
#endif
#ifndef S_IXOTH
/** @brief Execute permission, others. */
#define S_IXOTH 0001
#endif
#ifndef S_IRWXO
/** @brief Read, write, execute permissions, others. */
#define S_IRWXO 0007
#endif
#ifndef S_ISUID
/** @brief Set user ID on execution. */
#define S_ISUID 04000
#endif
#ifndef S_ISGID
/** @brief Set group ID on execution. */
#define S_ISGID 02000
#endif
#ifndef S_ISVTX
/** @brief Save swapped text after use (sticky bit). */
#define S_ISVTX 01000
#endif

#endif /* defined(_WIN32) || defined(_MSC_VER) */

#ifndef S_TYPEISMQ
/**
 * @brief Test whether a stat buffer represents a message queue.
 * @param[in] buf Pointer to a stat structure.
 */
#define S_TYPEISMQ(buf) ((int)((buf)->st_mode - (buf)->st_mode))
#endif
#ifndef S_TYPEISSEM
/**
 * @brief Test whether a stat buffer represents a semaphore.
 * @param[in] buf Pointer to a stat structure.
 */
#define S_TYPEISSEM(buf) ((int)((buf)->st_mode - (buf)->st_mode))
#endif
#ifndef S_TYPEISSHM
/**
 * @brief Test whether a stat buffer represents a shared memory object.
 * @param[in] buf Pointer to a stat structure.
 */
#define S_TYPEISSHM(buf) ((int)((buf)->st_mode - (buf)->st_mode))
#endif
#ifndef S_TYPEISTMO
/**
 * @brief Test whether a stat buffer represents a typed memory object.
 * @param[in] buf Pointer to a stat structure.
 */
#define S_TYPEISTMO(buf) ((int)((buf)->st_mode - (buf)->st_mode))
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_STAT_WRAPPER_H */

/* API Contract symbols: chmod, fchmod, fchmodat, fstat, fstatat, futimens,
 * lstat, mkdir, mkdirat, mkfifo, mkfifoat, mknod, mknodat, umask, utimensat,
 * __dependencies__, __include_next__ */
