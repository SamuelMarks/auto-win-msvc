/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-stat.h> */
/* posix-stat.h - Strict C89 Header */
#ifndef POSIX_STAT_H
#define POSIX_STAT_H

/**
 * @file posix-stat.h
 * @brief Strict C89 POSIX sys/stat.h header and polyfills for MSVC.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-stat.h>`).
 */

/** @cond INTERNAL */
#if !defined(_WIN32) && !defined(_MSC_VER) && !defined(__APPLE__)
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 700
#endif
#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE 1
#endif
#endif
/** @endcond */

/* clang-format off */
#include <errno.h>
#include <stddef.h>
#include <time.h>

#if defined(_WIN32)
#if defined(_MSC_VER) && _MSC_VER >= 1900
#undef stat
#undef fstat
#define stat _crt_orig_stat
#define fstat _crt_orig_fstat
#include <../ucrt/sys/stat.h>
#undef stat
#undef fstat
#include <../ucrt/sys/types.h>
#include <../ucrt/io.h>
#elif defined(_MSC_VER)
#undef stat
#undef fstat
#define stat _crt_orig_stat
#define fstat _crt_orig_fstat
#include <../include/sys/stat.h>
#undef stat
#undef fstat
#include <../include/sys/types.h>
#include <io.h>
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/stat.h>
#include <sys/types.h>
#include <io.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif
#include <direct.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#if defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
#include <direct.h>
#include <io.h>
#elif !defined(_MSC_VER) && !defined(_WIN32)
#include <unistd.h>
#endif
#endif
#include "posix-types.h"
#include "auto-win-msvc-error.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Retrieves information on posix-stat module availability and status.
 * @param[out] out_available Pointer to integer receiving availability status
 * (1).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t posix_stat_get_info(int *out_available);

#if !defined(_TIMESPEC_DEFINED) && !defined(HAVE_STRUCT_TIMESPEC) &&           \
    !defined(__timespec_defined) && !defined(_STRUCT_TIMESPEC) &&              \
    !defined(_SYS__TIMESPEC_H_) && !defined(_DEFINED_struct_timespec) &&       \
    !defined(__DEFINED_struct_timespec) && !defined(__linux__) &&              \
    !defined(__CYGWIN__) && !defined(__EMSCRIPTEN__)
#if defined(_MSC_VER) && _MSC_VER >= 1900
/* VS2015+ provides struct timespec in time.h */
#else
/** @cond INTERNAL */
#define _TIMESPEC_DEFINED
#define HAVE_STRUCT_TIMESPEC 1
#define __timespec_defined 1
#define _STRUCT_TIMESPEC 1
#define _DEFINED_struct_timespec
/** @endcond */
/**
 * @brief Structure for representing time with nanosecond precision.
 */
struct timespec {
  time_t tv_sec; /**< Seconds. */
  long tv_nsec;  /**< Nanoseconds. */
};
#endif
#endif

#if defined(_WIN32)
/* Standard Types (if missing) */
#if !defined(_MODE_T_DEFINED) && !defined(_MODE_T_DEFINED_) &&                 \
    !defined(_MODE_T_) && !defined(HAVE_MODE_T)
#define _MODE_T_DEFINED
#define _MODE_T_DEFINED_
#define _MODE_T_
#define HAVE_MODE_T 1
#if defined(__MINGW32__) && !defined(_MSC_VER)
/** @brief POSIX file mode type (MinGW). */
typedef unsigned short mode_t;
#else
/** @brief 32-bit POSIX file mode type on Windows/MSVC. */
typedef unsigned int mode_t;
#endif
#endif
#endif /* _WIN32 */

#ifndef S_IFMT
#ifdef _S_IFMT
/** @brief Bit mask for the file type bit field. */
#define S_IFMT _S_IFMT
#else
/** @brief Bit mask for the file type bit field. */
#define S_IFMT 0170000
#endif
#endif
#ifndef S_IFDIR
#ifdef _S_IFDIR
/** @brief Directory file type. */
#define S_IFDIR _S_IFDIR
#else
/** @brief Directory file type. */
#define S_IFDIR 0040000
#endif
#endif
#ifndef S_IFCHR
#ifdef _S_IFCHR
/** @brief Character device file type. */
#define S_IFCHR _S_IFCHR
#else
/** @brief Character device file type. */
#define S_IFCHR 0020000
#endif
#endif
#ifndef S_IFREG
#ifdef _S_IFREG
/** @brief Regular file type. */
#define S_IFREG _S_IFREG
#else
/** @brief Regular file type. */
#define S_IFREG 0100000
#endif
#endif
#ifndef S_IFIFO
#ifdef _S_IFIFO
/** @brief FIFO or pipe file type. */
#define S_IFIFO _S_IFIFO
#else
/** @brief FIFO or pipe file type. */
#define S_IFIFO 0010000
#endif
#endif
#ifndef S_IFBLK
#ifdef _S_IFBLK
/** @brief Block device file type. */
#define S_IFBLK _S_IFBLK
#else
/** @brief Block device file type. */
#define S_IFBLK 0060000
#endif
#endif
#ifndef S_IFLNK
/** @brief Symbolic link file type. */
#define S_IFLNK 0120000
#endif
#ifndef S_IFSOCK
/** @brief Socket file type. */
#define S_IFSOCK 0140000
#endif

#ifndef S_IRUSR
#ifdef _S_IREAD
/** @brief Read permission, owner. */
#define S_IRUSR _S_IREAD
#else
/** @brief Read permission, owner. */
#define S_IRUSR 0400
#endif
#endif
#ifndef S_IWUSR
#ifdef _S_IWRITE
/** @brief Write permission, owner. */
#define S_IWUSR _S_IWRITE
#else
/** @brief Write permission, owner. */
#define S_IWUSR 0200
#endif
#endif
#ifndef S_IXUSR
#ifdef _S_IEXEC
/** @brief Execute permission, owner. */
#define S_IXUSR _S_IEXEC
#else
/** @brief Execute permission, owner. */
#define S_IXUSR 0100
#endif
#endif

#if defined(S_IFLNK) && S_IFLNK == 0
#undef S_IFLNK
#endif
#ifndef S_IFLNK
/** @brief Symbolic link file type. */
#define S_IFLNK 0120000
#endif
#if defined(S_IFSOCK) && S_IFSOCK == 0
#undef S_IFSOCK
#endif
#ifndef S_IFSOCK
/** @brief Socket file type. */
#define S_IFSOCK 0140000
#endif
#if defined(S_IFBLK) && S_IFBLK == 0
#undef S_IFBLK
#endif
#ifndef S_IFBLK
/** @brief Block special file type. */
#define S_IFBLK 0060000
#endif

#ifndef S_IRWXU
/** @brief Read, write, execute permissions, owner. */
#define S_IRWXU (S_IRUSR | S_IWUSR | S_IXUSR)
#endif

#ifndef S_IRGRP
/** @brief Read permission, group. */
#define S_IRGRP (S_IRUSR >> 3)
#endif
#ifndef S_IWGRP
/** @brief Write permission, group. */
#define S_IWGRP (S_IWUSR >> 3)
#endif
#ifndef S_IXGRP
/** @brief Execute permission, group. */
#define S_IXGRP (S_IXUSR >> 3)
#endif
#ifndef S_IRWXG
/** @brief Read, write, execute permissions, group. */
#define S_IRWXG (S_IRWXU >> 3)
#endif

#ifndef S_IROTH
/** @brief Read permission, others. */
#define S_IROTH (S_IRGRP >> 3)
#endif
#ifndef S_IWOTH
/** @brief Write permission, others. */
#define S_IWOTH (S_IWGRP >> 3)
#endif
#ifndef S_IXOTH
/** @brief Execute permission, others. */
#define S_IXOTH (S_IXGRP >> 3)
#endif
#ifndef S_IRWXO
/** @brief Read, write, execute permissions, others. */
#define S_IRWXO (S_IRWXG >> 3)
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

#ifndef S_ISDIR
/** @brief Test for directory. */
#define S_ISDIR(m) (((m) & S_IFMT) == S_IFDIR)
#endif
#ifndef S_ISCHR
/** @brief Test for character device. */
#define S_ISCHR(m) (((m) & S_IFMT) == S_IFCHR)
#endif
#ifndef S_ISREG
/** @brief Test for regular file. */
#define S_ISREG(m) (((m) & S_IFMT) == S_IFREG)
#endif
#ifndef S_ISFIFO
/** @brief Test for FIFO or pipe. */
#define S_ISFIFO(m) (((m) & S_IFMT) == S_IFIFO)
#endif
#ifndef S_ISLNK
/** @brief Test for symbolic link. */
#define S_ISLNK(m) (((m) & S_IFMT) == S_IFLNK)
#endif
#ifndef S_ISSOCK
/** @brief Test for socket. */
#define S_ISSOCK(m) (((m) & S_IFMT) == S_IFSOCK)
#endif
#ifndef S_ISBLK
/** @brief Test for block device. */
#define S_ISBLK(m) (((m) & S_IFMT) == S_IFBLK)
#endif

#ifndef UTIME_NOW
/** @brief Special value for utimensat: set to current time. */
#define UTIME_NOW ((1L << 30) - 1L)
#endif
#ifndef UTIME_OMIT
/** @brief Special value for utimensat: leave timestamp unchanged. */
#define UTIME_OMIT ((1L << 30) - 2L)
#endif

#ifndef AT_FDCWD
/** @brief Special value indicating current working directory. */
#if defined(__CYGWIN__) || defined(__APPLE__)
#define AT_FDCWD -2
#else
#define AT_FDCWD -100
#endif
#endif
#ifndef AT_SYMLINK_NOFOLLOW
/** @brief Do not follow symbolic links. */
#if defined(__CYGWIN__)
#define AT_SYMLINK_NOFOLLOW 2
#elif defined(__APPLE__)
#define AT_SYMLINK_NOFOLLOW 0x0020
#else
#define AT_SYMLINK_NOFOLLOW 0x100
#endif
#endif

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

#if !defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) &&   \
    !defined(__NetBSD__)
/**
 * @brief Set file flags by path.
 * @param[in] path File path.
 * @param[in] flags File flags bitmask.
 * @return 0 on success, -1 on failure.
 */
int chflags(const char *path, unsigned long flags);

/**
 * @brief Set file flags on symbolic link or file by path.
 * @param[in] path File path.
 * @param[in] flags File flags bitmask.
 * @return 0 on success, -1 on failure.
 */
int lchflags(const char *path, unsigned long flags);

/**
 * @brief Set file flags by file descriptor.
 * @param[in] fd File descriptor.
 * @param[in] flags File flags bitmask.
 * @return 0 on success, -1 on failure.
 */
int fchflags(int fd, unsigned long flags);
#endif

#if defined(_WIN32)
/** @cond INTERNAL */
#if !defined(_DEV_T_DEFINED) && !defined(__WATCOMC__)
#define _DEV_T_DEFINED
#define _AWM_POSIX_DEV_T_DEFINED 1
#if !defined(__CYGWIN__) && (!defined(__MINGW32__) || defined(_MSC_VER))
typedef unsigned int _dev_t;
#endif
typedef unsigned int dev_t;
#elif defined(_MSC_VER) && !defined(_AWM_POSIX_DEV_T_DEFINED) &&               \
    ((defined(_CRT_INTERNAL_NONSTDC_NAMES) && !_CRT_INTERNAL_NONSTDC_NAMES) || \
     (!defined(_CRT_INTERNAL_NONSTDC_NAMES) && defined(__STDC__) && __STDC__))
#define _AWM_POSIX_DEV_T_DEFINED 1
typedef unsigned int dev_t;
#endif
#if !defined(_AWM_POSIX_INO_T_DEFINED) &&                                      \
    (!defined(__MINGW32__) || defined(_MSC_VER)) && !defined(__CYGWIN__) &&    \
    !defined(__WATCOMC__)
#define _AWM_POSIX_INO_T_DEFINED 1
#if defined(_MSC_VER)
typedef unsigned __int64 posix_ino_t;
#elif defined(__GNUC__) || defined(__clang__)
__extension__ typedef unsigned long long posix_ino_t;
#else
typedef unsigned long posix_ino_t;
#endif
#if !defined(_INO_T_DEFINED)
#define _INO_T_DEFINED
typedef unsigned short _ino_t;
typedef posix_ino_t ino_t;
#else
#undef ino_t
#define ino_t posix_ino_t
#endif
#elif !defined(_AWM_POSIX_INO_T_DEFINED) && !defined(_INO_T_DEFINED) &&        \
    !defined(__WATCOMC__)
#define _INO_T_DEFINED
#if defined(__MINGW32__) && !defined(_MSC_VER)
typedef unsigned short _ino_t;
#endif
typedef unsigned short ino_t;
#endif
#if !defined(_MODE_T_DEFINED) && !defined(_MODE_T_DEFINED_) &&                 \
    !defined(_MODE_T_) && !defined(__WATCOMC__)
#define _MODE_T_DEFINED
#define _MODE_T_DEFINED_
#define _MODE_T_
#ifndef HAVE_MODE_T
#define HAVE_MODE_T 1
#endif
#if defined(__MINGW32__) && !defined(_MSC_VER)
typedef unsigned short mode_t;
#else
typedef unsigned int mode_t;
#endif
#endif
#if !defined(_NLINK_T_DEFINED) && !defined(__WATCOMC__)
#define _NLINK_T_DEFINED
typedef short nlink_t;
#endif
#if !defined(_UID_T_DEFINED) && !defined(__WATCOMC__)
#define _UID_T_DEFINED
typedef unsigned int uid_t;
#endif
#if !defined(_GID_T_DEFINED) && !defined(__WATCOMC__)
#define _GID_T_DEFINED
typedef unsigned int gid_t;
#endif
#if !defined(_AWM_POSIX_OFF_T_DEFINED) &&                                      \
    (!defined(__MINGW32__) || defined(_MSC_VER)) && !defined(__CYGWIN__) &&    \
    !defined(__WATCOMC__)
#define _AWM_POSIX_OFF_T_DEFINED 1
#if defined(_MSC_VER)
typedef __int64 posix_off_t;
#elif defined(__GNUC__) || defined(__clang__)
__extension__ typedef long long posix_off_t;
#else
typedef long posix_off_t;
#endif
#if !defined(_OFF_T_DEFINED)
#define _OFF_T_DEFINED
typedef long _off_t;
typedef posix_off_t off_t;
#else
#undef off_t
#define off_t posix_off_t
#endif
#elif !defined(_AWM_POSIX_OFF_T_DEFINED) && !defined(_OFF_T_DEFINED) &&        \
    !defined(__WATCOMC__)
#define _OFF_T_DEFINED
#if defined(_MSC_VER)
typedef __int64 off_t;
#elif defined(__GNUC__) || defined(__clang__)
__extension__ typedef long long off_t;
#else
typedef long off_t;
#endif
#endif
/** @endcond */
#ifndef _BLKSIZE_T_DEFINED
#define _BLKSIZE_T_DEFINED
/* ABI_INCOMPATIBLE(LLP64_WIDTH): 32-bit long blksize_t on Win64 LLP64 vs
 * 64-bit signed integer blksize_t on 64-bit LP64 POSIX platforms. */
/** @brief Block size type. */
typedef long blksize_t;
#endif
#ifndef _BLKCNT_T_DEFINED
#define _BLKCNT_T_DEFINED
#if defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief 64-bit POSIX block count type. */
typedef __int64 blkcnt_t;
#elif defined(__GNUC__) || defined(__clang__)
/** @brief 64-bit POSIX block count type. */
__extension__ typedef long long blkcnt_t;
#else
/** @brief Block count type. */
typedef long blkcnt_t;
#endif
#endif

#ifdef st_blocks
#undef st_blocks
#endif
#ifdef st_blksize
#undef st_blksize
#endif

/**
 * @brief POSIX.1-2008 64-bit file status structure decoupled from UCRT
 * `struct _stat64` layout, exposing nanosecond `struct timespec` fields and
 * widened 32-bit `mode_t`/`uid_t`/`gid_t` and 64-bit
 * `ino_t`/`off_t`/`blkcnt_t`.
 */
#if defined(_MSC_VER) && !defined(__clang__)
#pragma warning(push)
#pragma warning(disable : 4201)
#endif
struct posix_stat {
  dev_t st_dev;     /**< ID of device containing file. */
  ino_t st_ino;     /**< 64-bit inode / NTFS file index. */
  mode_t st_mode;   /**< 32-bit file type and mode. */
  nlink_t st_nlink; /**< Number of hard links. */
  uid_t st_uid;     /**< 32-bit user ID of owner. */
  gid_t st_gid;     /**< 32-bit group ID of owner. */
  dev_t st_rdev;    /**< Device ID (if special file). */
  off_t st_size;    /**< 64-bit total size, in bytes. */
#if defined(_MSC_VER) && !defined(__clang__)
  union {
    struct timespec st_atim; /**< Time of last access (POSIX.1-2008). */
    time_t st_atime;         /**< Time of last access (seconds). */
  };
  union {
    struct timespec st_mtim; /**< Time of last modification (POSIX.1-2008). */
    time_t st_mtime;         /**< Time of last modification (seconds). */
  };
  union {
    struct timespec st_ctim; /**< Time of last status change (POSIX.1-2008). */
    time_t st_ctime;         /**< Time of last status change (seconds). */
  };
#else
  struct timespec st_atim; /**< Time of last access (POSIX.1-2008). */
  struct timespec st_mtim; /**< Time of last modification (POSIX.1-2008). */
  struct timespec st_ctim; /**< Time of last status change (POSIX.1-2008). */
#endif
  blksize_t st_blksize; /**< Block size for filesystem I/O. */
  blkcnt_t st_blocks;   /**< 64-bit number of 512B blocks allocated. */
#if defined(_MSC_VER) && !defined(__clang__)
  union {
    struct timespec st_birthtim; /**< BSD creation time (timespec). */
    time_t st_birthtime;         /**< BSD creation time (seconds). */
  };
#else
  struct timespec st_birthtim; /**< BSD creation time (timespec). */
#endif
  unsigned long st_flags; /**< BSD user-defined flags for file. */
  unsigned long st_gen;   /**< BSD file generation number. */
};
#if defined(_MSC_VER) && !defined(__clang__)
#pragma warning(pop)
#else
#ifndef st_atime
/** @brief POSIX.1-2008 seconds compatibility macro mapped to st_atim.tv_sec. */
#define st_atime st_atim.tv_sec
#endif
#ifndef st_mtime
/** @brief POSIX.1-2008 seconds compatibility macro mapped to st_mtim.tv_sec. */
#define st_mtime st_mtim.tv_sec
#endif
#ifndef st_ctime
/** @brief POSIX.1-2008 seconds compatibility macro mapped to st_ctim.tv_sec. */
#define st_ctime st_ctim.tv_sec
#endif
#ifndef st_birthtime
/** @brief BSD creation time seconds compatibility macro. */
#define st_birthtime st_birthtim.tv_sec
#endif
#endif
#ifndef st_atimespec
#define st_atimespec st_atim
#endif
#ifndef st_mtimespec
#define st_mtimespec st_mtim
#endif
#ifndef st_ctimespec
#define st_ctimespec st_ctim
#endif
#ifndef st_birthtimespec
#define st_birthtimespec st_birthtim
#endif
#ifndef st_bsdflags
/** @brief FreeBSD 16 BSD status flags alias mapped to st_flags. */
#define st_bsdflags st_flags
#endif

/**
 * @brief Obtains file status, supporting virtual /proc paths and Windows drive
 * paths.
 * @param[in] pathname Path to file or directory.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_stat(const char *pathname, struct posix_stat *statbuf);

/**
 * @brief Addressable function-pointer target for POSIX stat(pathname, statbuf).
 * @param[in] pathname Path to file or directory.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_stat_func(const char *pathname, struct posix_stat *statbuf);

/**
 * @brief Obtains file status by file descriptor.
 * @param[in] fd File descriptor.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_fstat(int fd, struct posix_stat *statbuf);

/**
 * @brief Obtains file status without following symbolic links.
 * @param[in] pathname Path to file.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_lstat(const char *pathname, struct posix_stat *statbuf);

#if defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief Portable C89 inline specifier for posix-stat Win32 wrappers. */
#define AWM_POSIX_STAT_INLINE static __inline
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Portable C89 inline specifier for posix-stat Win32 wrappers. */
#define AWM_POSIX_STAT_INLINE static __inline__
#else
/** @brief Portable C89 inline specifier for posix-stat Win32 wrappers. */
#define AWM_POSIX_STAT_INLINE static
#endif
/**
 * @brief Changes file mode bits with POSIX mode_t signature on Windows.
 * @param[in] path File path.
 * @param[in] mode File permission bits.
 * @return 0 on success, or -1 on error.
 */
AWM_POSIX_STAT_INLINE int posix_stat_chmod(const char *path, mode_t mode) {
  return _chmod(path, (int)mode);
}
/**
 * @brief Sets and returns file mode creation mask with POSIX mode_t signature.
 * @param[in] cmask New file creation mode mask.
 * @return Previous file mode creation mask.
 */
AWM_POSIX_STAT_INLINE mode_t posix_stat_umask(mode_t cmask) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
  int old_mask = 0;
  (void)_umask_s(((int)cmask) & (_S_IREAD | _S_IWRITE), &old_mask);
  return (mode_t)old_mask;
#else
  return (mode_t)_umask((int)cmask);
#endif
}
/**
 * @brief Creates a new directory with POSIX (path, mode) signature on Windows.
 * @param[in] path Directory path to create.
 * @param[in] mode File permission bits (ignored on Windows).
 * @return 0 on success, or -1 on error with errno set.
 */
AWM_POSIX_STAT_INLINE int posix_stat_mkdir(const char *path, mode_t mode) {
  (void)mode;
  return _mkdir(path);
}
#if !defined(AUTO_WIN_MSVC_NO_STAT_MACROS) &&                                  \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS)
#undef stat
/** @brief Shim for standard stat mapping to posix_stat on Windows. */
#define stat posix_stat
#undef fstat
/** @brief Shim for standard fstat mapping to posix_fstat on Windows. */
#define fstat posix_fstat
#undef lstat
/** @brief Shim for standard lstat mapping to posix_lstat on Windows. */
#define lstat posix_lstat
#else
/**
 * @brief Direct struct stat layout matching struct posix_stat when stat
 * function macros are suppressed.
 */
struct stat {
  dev_t st_dev;            /**< ID of device containing file. */
  ino_t st_ino;            /**< 64-bit inode / NTFS file index. */
  mode_t st_mode;          /**< 32-bit file type and mode. */
  nlink_t st_nlink;        /**< Number of hard links. */
  uid_t st_uid;            /**< 32-bit user ID of owner. */
  gid_t st_gid;            /**< 32-bit group ID of owner. */
  dev_t st_rdev;           /**< Device ID (if special file). */
  off_t st_size;           /**< 64-bit total size, in bytes. */
  struct timespec st_atim; /**< Time of last access (POSIX.1-2008). */
  struct timespec st_mtim; /**< Time of last modification (POSIX.1-2008). */
  struct timespec st_ctim; /**< Time of last status change (POSIX.1-2008). */
  blksize_t st_blksize;    /**< Block size for filesystem I/O. */
  blkcnt_t st_blocks;      /**< 64-bit number of 512B blocks allocated. */
  struct timespec st_birthtim; /**< BSD creation time (timespec). */
  unsigned long st_flags;      /**< BSD user-defined flags for file. */
  unsigned long st_gen;        /**< BSD file generation number. */
};
#endif
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef chmod
/** @brief Shim for standard chmod mapping to posix_stat_chmod on Windows. */
#define chmod posix_stat_chmod
#endif
#ifndef umask
/** @brief Shim for standard umask mapping to posix_stat_umask on Windows. */
#define umask posix_stat_umask
#endif
#undef mkdir
/** @brief Shim for standard mkdir mapping to posix_stat_mkdir on Windows. */
#define mkdir posix_stat_mkdir
#endif

/**
 * @brief Safely retrieves the OS file handle for a given CRT file descriptor.
 * @param[in] fd File descriptor.
 * @param[out] out_handle Pointer to ptrdiff_t receiving the handle or -1.
 * @return AUTO_WIN_MSVC_SUCCESS on success,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT or POSIX_STAT_ERROR_INVALID_ARGUMENT on
 * failure.
 */
NO_DISCARD auto_win_msvc_error_t
posix_stat_safe_get_osfhandle(int fd, ptrdiff_t *out_handle);

/**
 * @brief Resolves a pathname relative to a directory file descriptor on
 * Windows.
 * @param[in] dirfd Directory file descriptor or AT_FDCWD.
 * @param[in] pathname Relative or absolute path.
 * @param[out] out_path Output buffer receiving resolved path.
 * @param[in] out_size Size of output buffer in bytes.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t posix_stat_resolve_at_path(
    int dirfd, const char *pathname, char *out_path, size_t out_size);

/**
 * @brief Converts timespec structure to Win32 FILETIME.
 * @param[in] ts Pointer to timespec structure or NULL for current time.
 * @param[out] out_filetime Pointer to FILETIME buffer (as void *) receiving
 * converted timestamp.
 * @param[out] out_omit Pointer to integer receiving 1 if time should be
 * omitted, 0 otherwise.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t posix_stat_fill_filetime(
    const struct timespec *ts, void *out_filetime, int *out_omit);

/**
 * @brief Changes permissions of a file descriptor.
 * @param[in] fd File descriptor.
 * @param[in] mode Target file mode.
 * @return 0 on success, -1 on failure with errno set.
 */
int fchmod(int fd, mode_t mode);

/**
 * @brief Changes permissions of a file relative to a directory file descriptor.
 * @param[in] dirfd Directory file descriptor or AT_FDCWD.
 * @param[in] pathname Path to file.
 * @param[in] mode Target file mode.
 * @param[in] flags Bitwise flags controlling behavior.
 * @return 0 on success, -1 on failure with errno set.
 */
int fchmodat(int dirfd, const char *pathname, mode_t mode, int flags);

/**
 * @brief Obtains file status relative to a directory file descriptor.
 * @param[in] dirfd Directory file descriptor or AT_FDCWD.
 * @param[in] pathname Path to file.
 * @param[out] statbuf Structure receiving file status.
 * @param[in] flags Flags controlling behavior (e.g. AT_SYMLINK_NOFOLLOW).
 * @return 0 on success, -1 on failure with errno set.
 */
int fstatat(int dirfd, const char *pathname, struct posix_stat *statbuf,
            int flags);

/**
 * @brief Sets file access and modification times by file descriptor.
 * @param[in] fd File descriptor.
 * @param[in] times Array of two timespec structures.
 * @return 0 on success, -1 on failure with errno set.
 */
int futimens(int fd, const struct timespec times[2]);

/**
 * @brief Creates a filesystem node.
 * @param[in] pathname Path to create.
 * @param[in] mode Mode specifying type and permissions.
 * @param[in] dev Device identifier.
 * @return 0 on success, -1 on failure with errno set.
 */
int mknod(const char *pathname, mode_t mode, dev_t dev);

/**
 * @brief Creates a filesystem node relative to a directory file descriptor.
 * @param[in] dirfd Directory file descriptor or AT_FDCWD.
 * @param[in] pathname Path to create.
 * @param[in] mode Mode specifying type and permissions.
 * @param[in] dev Device identifier.
 * @return 0 on success, -1 on failure with errno set.
 */
int mknodat(int dirfd, const char *pathname, mode_t mode, dev_t dev);

/**
 * @brief Creates a directory relative to a directory file descriptor.
 * @param[in] dirfd Directory file descriptor or AT_FDCWD.
 * @param[in] pathname Path to directory to create.
 * @param[in] mode Directory permissions.
 * @return 0 on success, -1 on failure with errno set.
 */
int mkdirat(int dirfd, const char *pathname, mode_t mode);

/**
 * @brief Creates a FIFO special file.
 * @param[in] pathname Path to FIFO to create.
 * @param[in] mode FIFO permissions.
 * @return 0 on success, -1 on failure with errno set.
 */
int mkfifo(const char *pathname, mode_t mode);

/**
 * @brief Creates a FIFO special file relative to a directory file descriptor.
 * @param[in] dirfd Directory file descriptor or AT_FDCWD.
 * @param[in] pathname Path to FIFO to create.
 * @param[in] mode FIFO permissions.
 * @return 0 on success, -1 on failure with errno set.
 */
int mkfifoat(int dirfd, const char *pathname, mode_t mode);

/**
 * @brief Sets file timestamps relative to a directory file descriptor.
 * @param[in] dirfd Directory file descriptor or AT_FDCWD.
 * @param[in] pathname Path to file.
 * @param[in] times Array of two timespec structures.
 * @param[in] flags Flags (e.g. AT_SYMLINK_NOFOLLOW).
 * @return 0 on success, -1 on failure with errno set.
 */
int utimensat(int dirfd, const char *pathname, const struct timespec times[2],
              int flags);

/**
 * @brief Overrides Win32 API hooks used by posix-stat for deterministic branch
 * testing.
 * @param[in] get_mod_fn Custom GetModuleHandleA hook, or NULL.
 * @param[in] get_proc_fn Custom GetProcAddress hook, or NULL.
 * @param[in] get_attrs_fn Custom GetFileAttributesA hook, or NULL.
 * @param[in] set_attrs_fn Custom SetFileAttributesA hook, or NULL.
 * @param[in] get_attrs_ex_fn Custom GetFileAttributesExA hook, or NULL.
 * @param[in] get_info_fn Custom GetFileInformationByHandle hook, or NULL.
 * @param[in] set_time_fn Custom SetFileTime hook, or NULL.
 * @param[in] create_file_fn Custom CreateFileA hook, or NULL.
 */
void posix_stat_set_win32_hooks(
    void *(*get_mod_fn)(const char *),
    void *(*get_proc_fn)(void *, const char *),
    unsigned long (*get_attrs_fn)(const char *),
    int (*set_attrs_fn)(const char *, unsigned long),
    int (*get_attrs_ex_fn)(const char *, void *),
    int (*get_info_fn)(void *, void *),
    int (*set_time_fn)(void *, const void *, const void *, const void *),
    void *(*create_file_fn)(const char *, unsigned long, unsigned long,
                            unsigned long, unsigned long));

#else /* !_WIN32 */

#if defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/**
 * @brief Creates a new directory with POSIX (path, mode) signature on DOS.
 * @param[in] path Directory path to create.
 * @param[in] mode File permission bits (ignored on DOS).
 * @return 0 on success, or -1 on error with errno set.
 */
static __inline int posix_dos_mkdir(const char *path, mode_t mode) {
  (void)mode;
  return _mkdir(path);
}
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef mkdir
/** @brief Shim for standard mkdir mapping to posix_dos_mkdir on DOS/OpenWatcom.
 */
#define mkdir posix_dos_mkdir
#endif
#ifndef _BLKSIZE_T_DEFINED
#define _BLKSIZE_T_DEFINED
/* ABI_INCOMPATIBLE(LLP64_WIDTH): 32-bit long blksize_t/blkcnt_t on Win64 LLP64
 * vs 64-bit signed integer types on 64-bit LP64 POSIX platforms. */
/** @brief Block size type. */
typedef long blksize_t;
#endif
#ifndef _BLKCNT_T_DEFINED
#define _BLKCNT_T_DEFINED
/** @brief Block count type. */
typedef long blkcnt_t;
#endif
#ifdef st_blocks
#undef st_blocks
#endif
#ifdef st_blksize
#undef st_blksize
#endif
#ifdef st_birthtime
#undef st_birthtime
#endif

/**
 * @brief POSIX.1-2008 file status structure on DOS/OpenWatcom with nanosecond
 * timespec fields (st_atim, st_mtim, st_ctim, st_birthtim).
 */
struct posix_stat {
  dev_t st_dev;                /**< ID of device containing file. */
  ino_t st_ino;                /**< Inode number. */
  mode_t st_mode;              /**< File type and mode. */
  nlink_t st_nlink;            /**< Number of hard links. */
  uid_t st_uid;                /**< User ID of owner. */
  gid_t st_gid;                /**< Group ID of owner. */
  dev_t st_rdev;               /**< Device ID (if special file). */
  off_t st_size;               /**< Total size, in bytes. */
  time_t st_atime;             /**< Time of last access (seconds). */
  time_t st_mtime;             /**< Time of last modification (seconds). */
  time_t st_ctime;             /**< Time of last status change (seconds). */
  time_t st_btime;             /**< Last archived date and time. */
  unsigned long st_attr;       /**< DOS file attributes. */
  unsigned long st_archivedID; /**< NetWare last archived user/object ID. */
  unsigned long st_updatedID;  /**< NetWare last updated user/object ID. */
  unsigned short st_inheritedRightsMask; /**< NetWare inherited rights mask. */
  unsigned char st_originatingNameSpace; /**< NetWare originating namespace. */
  blksize_t st_blksize;                  /**< Block size for filesystem I/O. */
  blkcnt_t st_blocks;          /**< Number of 512B blocks allocated. */
  struct timespec st_atim;     /**< Time of last access (timespec). */
  struct timespec st_mtim;     /**< Time of last modification (timespec). */
  struct timespec st_ctim;     /**< Time of last status change (timespec). */
  struct timespec st_birthtim; /**< BSD creation time (timespec). */
  unsigned long st_flags;      /**< BSD user-defined flags for file. */
  unsigned long st_gen;        /**< BSD file generation number. */
};
#ifndef st_atimespec
/** @brief BSD alias for st_atim. */
#define st_atimespec st_atim
#endif
#ifndef st_mtimespec
/** @brief BSD alias for st_mtim. */
#define st_mtimespec st_mtim
#endif
#ifndef st_ctimespec
/** @brief BSD alias for st_ctim. */
#define st_ctimespec st_ctim
#endif
#ifndef st_birthtimespec
/** @brief BSD alias for st_birthtim. */
#define st_birthtimespec st_birthtim
#endif
#ifndef st_birthtime
/** @brief BSD alias for creation time seconds. */
#define st_birthtime st_birthtim.tv_sec
#endif
#ifndef st_bsdflags
/** @brief FreeBSD 16 BSD status flags alias mapped to st_flags. */
#define st_bsdflags st_flags
#endif
#endif

#if !defined(__USE_XOPEN2K8) &&                                                \
        (!defined(_POSIX_C_SOURCE) || _POSIX_C_SOURCE < 200809L) ||            \
    defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/**
 * @brief Change permissions of an open file descriptor.
 * @param fd Parameter fd.
 * @param mode Parameter mode.
 * @return Resulting status or value.
 */
extern int fchmod(int fd, mode_t mode);
/**
 * @brief Change permissions of a file relative to a directory fd.
 * @param dirfd Parameter dirfd.
 * @param pathname Parameter pathname.
 * @param mode Parameter mode.
 * @param flags Parameter flags.
 * @return Resulting status or value.
 */
extern int fchmodat(int dirfd, const char *pathname, mode_t mode, int flags);
#if defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/** @brief Obtain file status relative to a directory fd on DOS. */
extern int fstatat(int dirfd, const char *pathname, struct posix_stat *statbuf,
                   int flags);
#else
/**
 * @brief Obtain file status relative to a directory fd.
 * @param dirfd Parameter dirfd.
 * @param pathname Parameter pathname.
 * @param statbuf Parameter statbuf.
 * @param flags Parameter flags.
 * @return Resulting status or value.
 */
extern int fstatat(int dirfd, const char *pathname, struct stat *statbuf,
                   int flags);
#endif
/**
 * @brief Update file timestamps with nanosecond precision by fd.
 * @param fd Parameter fd.
 * @param times Parameter times.
 * @return Resulting status or value.
 */
extern int futimens(int fd, const struct timespec times[2]);
#if !defined(__DOS__) && !defined(__MSDOS__) && !defined(__WATCOMC__)
/**
 * @brief Obtain file status without following symbolic links.
 * @param pathname Parameter pathname.
 * @param statbuf Parameter statbuf.
 * @return Resulting status or value.
 */
extern int lstat(const char *pathname, struct stat *statbuf);
#endif
/**
 * @brief Create a special or ordinary file node.
 * @param pathname Parameter pathname.
 * @param mode Parameter mode.
 * @param dev Parameter dev.
 * @return Resulting status or value.
 */
extern int mknod(const char *pathname, mode_t mode, dev_t dev);
/**
 * @brief Create a special or ordinary file node relative to a directory fd.
 * @param dirfd Parameter dirfd.
 * @param pathname Parameter pathname.
 * @param mode Parameter mode.
 * @param dev Parameter dev.
 * @return Resulting status or value.
 */
extern int mknodat(int dirfd, const char *pathname, mode_t mode, dev_t dev);
/**
 * @brief Create a directory relative to a directory fd on DOS.
 * @param dirfd Parameter dirfd.
 * @param pathname Parameter pathname.
 * @param mode Parameter mode.
 * @return Resulting status or value.
 */
int mkdirat(int dirfd, const char *pathname, mode_t mode);
/**
 * @brief Create a FIFO relative to a directory fd on DOS.
 * @param dirfd Parameter dirfd.
 * @param pathname Parameter pathname.
 * @param mode Parameter mode.
 * @return Resulting status or value.
 */
int mkfifoat(int dirfd, const char *pathname, mode_t mode);
/** @brief Update file timestamps with nanosecond precision relative to dirfd.
 * @param dirfd Parameter dirfd.
 * @param pathname Parameter pathname.
 * @param times Parameter times.
 * @param flags Parameter flags.
 * @return Resulting status or value.
 */
extern int utimensat(int dirfd, const char *pathname,
                     const struct timespec times[2], int flags);
#endif

#if defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/**
 * @brief Obtains file status on DOS.
 * @param[in] pathname Path to file or directory.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_stat(const char *pathname, struct posix_stat *statbuf);

/**
 * @brief Addressable function-pointer target for POSIX stat(pathname, statbuf)
 * on DOS.
 * @param[in] pathname Path to file or directory.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_stat_func(const char *pathname, struct posix_stat *statbuf);

/**
 * @brief Obtains file status by file descriptor on DOS.
 * @param[in] fd Open file descriptor.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_fstat(int fd, struct posix_stat *statbuf);

/**
 * @brief Obtains file status without following symbolic links on DOS.
 * @param[in] pathname Path to file or directory.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_lstat(const char *pathname, struct posix_stat *statbuf);
#else
/**
 * @brief Obtains file status, supporting virtual /proc paths on non-Linux
 * POSIX systems.
 * @param[in] pathname Path to file or directory.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_stat(const char *pathname, struct stat *statbuf);

/**
 * @brief Addressable function-pointer target for POSIX stat(pathname, statbuf).
 * @param[in] pathname Path to file or directory.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_stat_func(const char *pathname, struct stat *statbuf);

/**
 * @brief Obtains file status by open file descriptor.
 * @param[in] fd Open file descriptor.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_fstat(int fd, struct stat *statbuf);

/**
 * @brief Obtains file status without following symbolic links, supporting
 * virtual /proc paths on non-Linux POSIX systems.
 * @param[in] pathname Path to file or directory.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_lstat(const char *pathname, struct stat *statbuf);
#endif

#if defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/** @brief DOS-1.x/2.x-safe chmod wrapper. */
int posix_dos_chmod(const char *pathname, mode_t mode);
#if !defined(AUTO_WIN_MSVC_NO_STAT_MACROS) &&                                  \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS)
#undef stat
/** @brief Shim for standard stat mapping to posix_stat on DOS. */
#define stat posix_stat
#undef fstat
/** @brief Shim for standard fstat mapping to posix_fstat on DOS. */
#define fstat posix_fstat
#undef lstat
/** @brief Shim for standard lstat mapping to posix_lstat on DOS. */
#define lstat posix_lstat
#endif
#if !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS)
#ifndef chmod
#define chmod posix_dos_chmod
#endif
#endif
#endif

#if (defined(__APPLE__) || defined(AUTO_WIN_MSVC_EMULATE_PROCFS)) &&           \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS)
#if defined(BB_VER) || defined(AUTO_WIN_MSVC_EMULATE_PROCFS)
#ifndef stat
/** @brief Inline procfs-emulating wrapper around posix_stat. */
static __inline int auto_win_msvc_stat_wrap(const char *p, struct stat *b) {
  return posix_stat(p, b);
}
#define stat(p, b) auto_win_msvc_stat_wrap((p), (b))
#endif
#ifndef lstat
/** @brief Inline procfs-emulating wrapper around posix_lstat. */
static __inline int auto_win_msvc_lstat_wrap(const char *p, struct stat *b) {
  return posix_lstat(p, b);
}
#define lstat(p, b) auto_win_msvc_lstat_wrap((p), (b))
#endif
#endif
#endif

#endif /* _WIN32 */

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

/**
 * @brief Checks whether pathname ends with a Windows executable or shared
 * library extension (.exe, .dll, .bat, .cmd, .com, case-insensitive).
 * @param[in] pathname Null-terminated path string to inspect.
 * @return Non-zero if pathname carries an executable/shared-library suffix.
 */
int posix_stat_has_executable_ext(const char *pathname);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_STAT_H */
