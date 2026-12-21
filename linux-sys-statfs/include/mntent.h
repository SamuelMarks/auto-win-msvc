/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <mntent.h> */
/**
 * @file mntent.h
 * @brief Polyfill for Linux mntent.h mounted filesystem description.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<mntent.h>`).
 */

/* clang-format off */
#if !defined(MNTENT_H) && !defined(_WIN32) && !defined(DEFINED_WIN32_FOR_TEST)
#if defined(__has_include_next)
#if __has_include_next(<mntent.h>)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#endif
#include_next <mntent.h>
#ifndef MNTENT_H
/** @brief Indicates the host provides a native <mntent.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_MNTENT_H 1
#endif
#endif
#elif (defined(__linux__) || defined(__GLIBC__) || defined(__CYGWIN__)) &&     \
    (defined(__GNUC__) || defined(__clang__))
#pragma GCC system_header
#include_next <mntent.h>
#ifndef MNTENT_H
/** @brief Indicates the host provides a native <mntent.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_MNTENT_H 1
#endif
#endif
#endif

#ifndef MNTENT_H
/** @brief Header guard for <mntent.h>. */
#define MNTENT_H

#include <stdio.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_MNTENT_H)

/**
 * @struct mntent
 * @brief Structure describing a mounted filesystem.
 */
struct mntent {
  /** @brief File system name. */
  char *mnt_fsname;
  /** @brief Directory mount point. */
  char *mnt_dir;
  /** @brief File system type. */
  char *mnt_type;
  /** @brief Mount options. */
  char *mnt_opts;
  /** @brief Dump frequency in days. */
  int mnt_freq;
  /** @brief Pass number on parallel fsck. */
  int mnt_passno;
};

#ifndef MOUNTED
/** @brief Path to file describing mounted filesystems. */
#define MOUNTED "/etc/mtab"
#endif

/**
 * @brief Opens a filesystem description file.
 * @param filename Path to file.
 * @param type Open mode.
 * @return File pointer or NULL.
 */
FILE *setmntent(const char *filename, const char *type);

/**
 * @brief Reads the next filesystem description entry.
 * @param stream File stream pointer.
 * @return Pointer to mntent structure or NULL.
 */
struct mntent *getmntent(FILE *stream);

/**
 * @brief Closes filesystem description file.
 * @param stream File stream pointer.
 * @return 1 on success, 0 on failure.
 */
int endmntent(FILE *stream);

/**
 * @brief Searches mount options for matching option.
 * @param mnt Pointer to mntent structure.
 * @param opt Option substring to search.
 * @return Pointer to option substring or NULL.
 */
char *hasmntopt(const struct mntent *mnt, const char *opt);

#elif defined(__CYGWIN__)
/**
 * @brief Searches mount options for matching option on Cygwin.
 * @param mnt Pointer to mntent structure.
 * @param opt Option substring to search.
 * @return Pointer to option substring or NULL.
 */
char *hasmntopt(const struct mntent *mnt, const char *opt);
#endif /* !AUTO_WIN_MSVC_HAS_NEXT_MNTENT_H */

#ifndef HAVE_MNTENT_H
/** @brief Indicates <mntent.h> is available. */
#define HAVE_MNTENT_H 1
#endif

/**
 * @brief Finds the mount table entry for a path or device.
 * @param[in] name Path or block device name.
 * @param[in] subdir_too Non-zero to match subdirectories on the mount point.
 * @return Pointer to mntent structure, or NULL if not found.
 */
extern struct mntent *find_mount_point(const char *name, int subdir_too);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MNTENT_H */
