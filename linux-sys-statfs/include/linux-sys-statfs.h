/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 |
 * <linux-sys-statfs.h> */
#ifndef LINUX_SYS_STATFS_H
#define LINUX_SYS_STATFS_H

/**
 * @file linux-sys-statfs.h
 * @brief Polyfill for Linux <sys/statfs.h> and POSIX <sys/statvfs.h> filesystem
 * statistics.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<linux-sys-statfs.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <stddef.h>
#if defined(__linux__) || defined(__CYGWIN__) || defined(__EMSCRIPTEN__)
#include <sys/statfs.h>
#elif defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) ||    \
    defined(__DragonFly__)
#include <sys/param.h>
#include <sys/mount.h>
#endif
#if defined(__APPLE__) || defined(__linux__) || defined(__unix__) || defined(__CYGWIN__) || defined(__EMSCRIPTEN__)
#include <sys/statvfs.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes and validates the linux-sys-statfs module.
 * @param[out] out_status Pointer to an integer receiving the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t linux_sys_statfs_init(int *out_status);

#if defined(_MSC_VER) || defined(_WIN32) || defined(__WATCOMC__) ||            \
    defined(__MSDOS__) || defined(__DOS__)

/* ABI_INCOMPATIBLE(STRUCT_LAYOUT): Win32 struct statfs provides a Linux +
 * FreeBSD superset layout including f_iosize, f_syncwrites, f_asyncwrites,
 * f_syncreads, f_asyncreads, f_owner, f_fstypename, f_mntfromname, and
 * f_mntonname alongside Linux statfs fields. */
/**
 * @brief Structure representing file system statistics.
 */
struct statfs {
  /** @brief Type of filesystem. */
  long f_type;
  /** @brief Optimal transfer block size. */
  long f_bsize;
  /** @brief Optimal transfer block size (FreeBSD). */
  long f_iosize;
  /** @brief Total data blocks in filesystem. */
  long f_blocks;
  /** @brief Free blocks in filesystem. */
  long f_bfree;
  /** @brief Free blocks available to unprivileged user. */
  long f_bavail;
  /** @brief Total file nodes in filesystem. */
  long f_files;
  /** @brief Free file nodes in filesystem. */
  long f_ffree;
  /** @brief Count of sync writes since mount. */
  long f_syncwrites;
  /** @brief Count of async writes since mount. */
  long f_asyncwrites;
  /** @brief Count of sync reads since mount. */
  long f_syncreads;
  /** @brief Count of async reads since mount. */
  long f_asyncreads;
  /** @brief User that mounted the filesystem. */
  unsigned int f_owner;
  /** @brief Filesystem ID. */
  long f_fsid[2];
  /** @brief Maximum length of filenames. */
  long f_namelen;
  /** @brief Fragment size. */
  long f_frsize;
  /** @brief Mount flags of filesystem. */
  long f_flags;
  /** @brief Padding bytes reserved. */
  long f_spare[4];
  /** @brief Filesystem type name. */
  char f_fstypename[16];
  /** @brief Mounted filesystem source name. */
  char f_mntfromname[1024];
  /** @brief Directory on which mounted. */
  char f_mntonname[1024];
};

#if defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief Unsigned integer type for filesystem block counts. */
typedef unsigned __int64 linux_fsblkcnt_t;
/** @brief Unsigned integer type for filesystem file node counts. */
typedef unsigned __int64 linux_fsfilcnt_t;
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Unsigned integer type for filesystem block counts. */
__extension__ typedef unsigned long long linux_fsblkcnt_t;
/** @brief Unsigned integer type for filesystem file node counts. */
__extension__ typedef unsigned long long linux_fsfilcnt_t;
#else
/** @brief Unsigned integer type for filesystem block counts. */
typedef unsigned long linux_fsblkcnt_t;
/** @brief Unsigned integer type for filesystem file node counts. */
typedef unsigned long linux_fsfilcnt_t;
#endif

#ifndef _FSBLKCNT_T_DEFINED
#define _FSBLKCNT_T_DEFINED
/** @brief POSIX filesystem block count type. */
typedef linux_fsblkcnt_t fsblkcnt_t;
#endif
#ifndef _FSFILCNT_T_DEFINED
#define _FSFILCNT_T_DEFINED
/** @brief POSIX filesystem file serial number count type. */
typedef linux_fsfilcnt_t fsfilcnt_t;
#endif

/* ABI_INCOMPATIBLE(LLP64_WIDTH): unsigned long fields are 32-bit on Win64 LLP64
 * while fsblkcnt_t/fsfilcnt_t widen to 64-bit unsigned __int64. */
/**
 * @brief Structure representing POSIX virtual file system statistics.
 */
struct statvfs {
  /** @brief File system block size. */
  unsigned long f_bsize;
  /** @brief Fundamental file system block size. */
  unsigned long f_frsize;
  /** @brief Total number of blocks on file system in units of f_frsize. */
  fsblkcnt_t f_blocks;
  /** @brief Total number of free blocks. */
  fsblkcnt_t f_bfree;
  /** @brief Number of free blocks available to unprivileged process. */
  fsblkcnt_t f_bavail;
  /** @brief Total number of file serial numbers. */
  fsfilcnt_t f_files;
  /** @brief Total number of free file serial numbers. */
  fsfilcnt_t f_ffree;
  /** @brief Number of file serial numbers available to unprivileged process. */
  fsfilcnt_t f_favail;
  /** @brief File system ID. */
  unsigned long f_fsid;
  /** @brief Bit mask of f_flag values. */
  unsigned long f_flag;
  /** @brief Maximum filename length. */
  unsigned long f_namemax;
};

/**
 * @brief Gets file system statistics for a path.
 * @param path File system path.
 * @param buf Output buffer for statfs.
 * @return 0 on success, or -1 on failure with errno set.
 */
int statfs(const char *path, struct statfs *buf);

/**
 * @brief Gets file system statistics for an open file descriptor.
 * @param fd Open file descriptor.
 * @param buf Output buffer for statfs.
 * @return 0 on success, or -1 on failure with errno set.
 */
int fstatfs(int fd, struct statfs *buf);

/**
 * @brief Gets virtual file system statistics for a path (POSIX statvfs).
 * @param path File system path.
 * @param buf Output buffer for statvfs.
 * @return 0 on success, or -1 on failure with errno set.
 */
int statvfs(const char *path, struct statvfs *buf);

/**
 * @brief Gets virtual file system statistics for an open file descriptor (POSIX
 * fstatvfs).
 * @param fd Open file descriptor.
 * @param buf Output buffer for statvfs.
 * @return 0 on success, or -1 on failure with errno set.
 */
int fstatvfs(int fd, struct statvfs *buf);

#endif /* _MSC_VER || _WIN32 || __WATCOMC__ || __MSDOS__ || __DOS__ */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINUX_SYS_STATFS_H */
