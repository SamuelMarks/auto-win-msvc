/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <sys/stat.h> */
/* sys/stat.h - Strict C89 Header */
#ifndef SYS_STAT_WRAPPER_H
#if defined(__GNUC__)
#endif
/** @brief Macro SYS_STAT_WRAPPER_H. */
#define SYS_STAT_WRAPPER_H

/**
 * @file stat.h
 * @brief Standard POSIX sys/stat.h header wrapper for MSVC.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<sys/stat.h>`).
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
    !defined(AUTO_WIN_MSVC_NO_STAT_MACROS) &&                                  \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS)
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

#if defined(__APPLE__)
#ifndef st_atim
/** @brief POSIX.1-2008 timespec alias mapped to Darwin st_atimespec. */
#define st_atim st_atimespec
#endif
#ifndef st_mtim
/** @brief POSIX.1-2008 timespec alias mapped to Darwin st_mtimespec. */
#define st_mtim st_mtimespec
#endif
#ifndef st_ctim
/** @brief POSIX.1-2008 timespec alias mapped to Darwin st_ctimespec. */
#define st_ctim st_ctimespec
#endif
#endif

#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__) && !defined(__APPLE__) && !defined(__FreeBSD__) &&       \
    !defined(__OpenBSD__) && !defined(__NetBSD__)
#ifndef UF_NODUMP
/** @brief Do not dump file. */
#define UF_NODUMP 0x00000001UL
#endif
#ifndef UF_IMMUTABLE
/** @brief File may not be changed. */
#define UF_IMMUTABLE 0x00000002UL
#endif
#ifndef UF_APPEND
/** @brief Writes to file may only append. */
#define UF_APPEND 0x00000004UL
#endif
#ifndef UF_OPAQUE
/** @brief Directory is opaque wrt. union. */
#define UF_OPAQUE 0x00000008UL
#endif
#ifndef UF_NOUNLINK
/** @brief File may not be removed or renamed. */
#define UF_NOUNLINK 0x00000010UL
#endif
#ifndef SF_ARCHIVED
/** @brief File is archived. */
#define SF_ARCHIVED 0x00010000UL
#endif
#ifndef SF_IMMUTABLE
/** @brief Superuser: file may not be changed. */
#define SF_IMMUTABLE 0x00020000UL
#endif
#ifndef SF_APPEND
/** @brief Superuser: writes to file may only append. */
#define SF_APPEND 0x00040000UL
#endif
#ifndef SF_NOUNLINK
/** @brief Superuser: file may not be removed or renamed. */
#define SF_NOUNLINK 0x00100000UL
#endif
#ifndef SF_SNAPSHOT
/** @brief Snapshot inode. */
#define SF_SNAPSHOT 0x00200000UL
#endif
#ifndef SFBSD_MNTPOINT
/** @brief FreeBSD mount-point directory status flag. */
#define SFBSD_MNTPOINT 0x00000001U
#endif
#ifndef st_atimespec
/** @brief BSD timespec alias for st_atim on POSIX/Linux struct stat. */
#define st_atimespec st_atim
#endif
#ifndef st_mtimespec
/** @brief BSD timespec alias for st_mtim on POSIX/Linux struct stat. */
#define st_mtimespec st_mtim
#endif
#ifndef st_ctimespec
/** @brief BSD timespec alias for st_ctim on POSIX/Linux struct stat. */
#define st_ctimespec st_ctim
#endif
#ifndef st_birthtim
/** @brief BSD creation timespec fallback mapped to st_ctim on Linux. */
#define st_birthtim st_ctim
#endif
#ifndef st_birthtimespec
/** @brief BSD creation timespec alias mapped to st_ctim on Linux. */
#define st_birthtimespec st_ctim
#endif
#ifndef st_birthtime
/** @brief BSD creation time seconds alias mapped to st_ctim.tv_sec on Linux. */
#define st_birthtime st_ctim.tv_sec
#endif
#if defined(__GLIBC__)
#if defined(__i386__)
#ifndef st_flags
/** @brief BSD file flags mapped to zero-initialized glibc i386 stat slot. */
#define st_flags __glibc_reserved4
#endif
#ifndef st_gen
/** @brief BSD inode generation mapped to zero-initialized glibc i386 slot. */
#define st_gen __glibc_reserved5
#endif
#else
#ifndef st_flags
/** @brief BSD file flags mapped to zero-initialized glibc stat slot. */
#define st_flags __glibc_reserved[0]
#endif
#ifndef st_gen
/** @brief BSD inode generation mapped to zero-initialized glibc stat slot. */
#define st_gen __glibc_reserved[1]
#endif
#endif
#ifndef st_bsdflags
/** @brief FreeBSD 16 BSD status flags alias mapped to st_flags on glibc. */
#define st_bsdflags st_flags
#endif
#endif /* defined(__GLIBC__) */
#endif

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
