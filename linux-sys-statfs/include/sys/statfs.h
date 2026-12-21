/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <sys/statfs.h> */
#ifndef SYS_STATFS_H
#define SYS_STATFS_H

/**
 * @file statfs.h
 * @brief Forwarding header to linux-sys-statfs.h or platform <sys/statvfs.h>.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<sys/statfs.h>`).
 */

/* clang-format off */
#include <stddef.h>
#if defined(_MSC_VER) || defined(_WIN32) || defined(__WATCOMC__) ||            \
    defined(__MSDOS__) || defined(__DOS__)
#include "../linux-sys-statfs.h"
#elif defined(__APPLE__) || defined(__NetBSD__)
#include <sys/statvfs.h>
#elif defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__DragonFly__)
#include <sys/param.h>
#include <sys/mount.h>
#elif defined(__has_include_next)
#if __has_include_next(<sys/statfs.h>)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#endif
#include_next <sys/statfs.h>
#else
#include <sys/statvfs.h>
#endif
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/statfs.h>
#else
#include <sys/statfs.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__APPLE__) && !defined(_MSC_VER) && !defined(_WIN32) &&            \
    !defined(_SYS_MOUNT_H_)
/* ABI_INCOMPATIBLE(STRUCT_LAYOUT): Synthesizes Linux-compatible struct statfs
 * (including f_namelen) over POSIX <sys/statvfs.h> on macOS when <sys/mount.h>
 * is not active; layout differs from Darwin's BSD struct statfs. */
/**
 * @brief Linux-compatible statfs structure mapped over POSIX statvfs on macOS.
 */
struct statfs {
  /** @brief Type of filesystem. */
  unsigned long f_type;
  /** @brief Optimal transfer block size. */
  unsigned long f_bsize;
  /** @brief Total data blocks in filesystem. */
  fsblkcnt_t f_blocks;
  /** @brief Free blocks in filesystem. */
  fsblkcnt_t f_bfree;
  /** @brief Free blocks available to unprivileged user. */
  fsblkcnt_t f_bavail;
  /** @brief Total file nodes in filesystem. */
  fsfilcnt_t f_files;
  /** @brief Free file nodes in filesystem. */
  fsfilcnt_t f_ffree;
  /** @brief Filesystem ID. */
  unsigned long f_fsid;
  /** @brief Maximum length of filenames. */
  unsigned long f_namelen;
  /** @brief Fragment size. */
  unsigned long f_frsize;
  /** @brief Mount flags of filesystem. */
  unsigned long f_flags;
};

#if defined(__GNUC__) || defined(__clang__)
/** @brief Portable inline keyword for sys/statfs.h header shim. */
#define SYS_STATFS_INLINE static __inline__
#elif defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief Portable inline keyword for sys/statfs.h header shim. */
#define SYS_STATFS_INLINE static __inline
#else
/** @brief Portable inline keyword for sys/statfs.h header shim. */
#define SYS_STATFS_INLINE static
#endif

/**
 * @brief Populates a Linux-compatible statfs buffer from a POSIX statvfs
 * struct.
 * @param[in] vfs Source statvfs buffer.
 * @param[out] buf Destination statfs buffer.
 */
SYS_STATFS_INLINE void awm_statfs_from_statvfs(const struct statvfs *vfs,
                                               struct statfs *buf) {
  buf->f_type = 0;
  buf->f_bsize = vfs->f_frsize;
  buf->f_blocks = vfs->f_blocks;
  buf->f_bfree = vfs->f_bfree;
  buf->f_bavail = vfs->f_bavail;
  buf->f_files = vfs->f_files;
  buf->f_ffree = vfs->f_ffree;
  buf->f_fsid = vfs->f_fsid;
  buf->f_namelen = vfs->f_namemax;
  buf->f_frsize = vfs->f_frsize;
  buf->f_flags = vfs->f_flag;
}

/**
 * @brief Queries filesystem statistics for path via POSIX statvfs on macOS.
 * @param[in] path Filesystem path.
 * @param[out] buf Output statfs structure.
 * @return 0 on success, or -1 on error.
 */
SYS_STATFS_INLINE int statfs(const char *path, struct statfs *buf) {
  struct statvfs vfs;
  if (path == NULL || buf == NULL || statvfs(path, &vfs) != 0) {
    return -1;
  }
  awm_statfs_from_statvfs(&vfs, buf);
  return 0;
}

/**
 * @brief Queries filesystem statistics for an open fd via POSIX fstatvfs on
 * macOS.
 * @param[in] fd Open file descriptor.
 * @param[out] buf Output statfs structure.
 * @return 0 on success, or -1 on error.
 */
SYS_STATFS_INLINE int fstatfs(int fd, struct statfs *buf) {
  struct statvfs vfs;
  if (fd < 0 || buf == NULL || fstatvfs(fd, &vfs) != 0) {
    return -1;
  }
  awm_statfs_from_statvfs(&vfs, buf);
  return 0;
}
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_STATFS_H */
