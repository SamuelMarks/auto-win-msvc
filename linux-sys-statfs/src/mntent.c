/**
 * @file mntent.c
 * @brief Polyfill implementation for Linux <mntent.h> mounted filesystem
 * enumeration.
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include "mntent.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#if !defined(_WIN32) && !defined(_MSC_VER)
#include <sys/stat.h>
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__)
#include <sys/param.h>
#include <sys/mount.h>
#endif
#endif
/* clang-format on */

#if defined(_WIN32) || defined(_MSC_VER)

#ifndef MOCK_GETLOGICALDRIVESTRINGS
typedef unsigned long WIN_DWORD;
#ifdef __cplusplus
extern "C" {
#endif
__declspec(dllimport) WIN_DWORD __stdcall
GetLogicalDriveStringsA(WIN_DWORD nBufferLength, char *lpBuffer);
#ifdef __cplusplus
}
#endif
#endif

static char s_drives[512];
static const char *s_drive_ptr = NULL;
static struct mntent s_mnt;
static char s_fsname[16];
static char s_dir[16];
static char s_type[16];
static char s_opts[16];

/**
 * @brief Enumerates logical drive strings on Windows to initialize mntent scan.
 * @param[in] filename Path to mount table file (validated non-NULL).
 * @param[in] type Open mode string (validated non-NULL).
 * @param[out] out_stream Pointer receiving the sentinel FILE handle.
 * @return AUTO_WIN_MSVC_SUCCESS on success,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL argument, or
 * AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED if GetLogicalDriveStringsA fails.
 */
static NO_DISCARD auto_win_msvc_error_t setmntent_win_impl(const char *filename,
                                                           const char *type,
                                                           FILE **out_stream) {
  static void *s_win_mnt_sentinel = NULL;
  WIN_DWORD len;
  if (out_stream == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_stream = NULL;
  if (filename == NULL || type == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  len = GetLogicalDriveStringsA((WIN_DWORD)(sizeof(s_drives) - 2), s_drives);
  if (len == 0 || len >= sizeof(s_drives)) {
    s_drive_ptr = NULL;
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }
  s_drives[len] = '\0';
  s_drives[len + 1] = '\0';
  s_drive_ptr = s_drives;
  *out_stream = (FILE *)(void *)&s_win_mnt_sentinel;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Advances to the next mounted Windows drive entry.
 * @param[in] stream Opaque sentinel stream returned by setmntent_win_impl.
 * @param[out] out_mnt Pointer receiving the static mntent structure.
 * @return AUTO_WIN_MSVC_SUCCESS on entry read,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if stream or out_mnt is NULL, or
 * AUTO_WIN_MSVC_ERROR_NOT_FOUND when enumeration is exhausted.
 */
static NO_DISCARD auto_win_msvc_error_t
getmntent_win_impl(FILE *stream, struct mntent **out_mnt) {
  size_t len;
  if (out_mnt == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_mnt = NULL;
  if (stream == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  if (s_drive_ptr == NULL || *s_drive_ptr == '\0') {
    return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  }
  len = strlen(s_drive_ptr);
  if (len >= sizeof(s_fsname)) {
    len = sizeof(s_fsname) - 1;
  }
  memcpy(s_fsname, s_drive_ptr, len);
  s_fsname[len] = '\0';
  if (len > 1 && (s_fsname[len - 1] == '\\' || s_fsname[len - 1] == '/')) {
    s_fsname[len - 1] = '\0';
  }

  memcpy(s_dir, s_drive_ptr, len);
  s_dir[len] = '\0';

#if defined(_MSC_VER)
  if (strcpy_s(s_type, sizeof(s_type), "ntfs") != 0 ||
      strcpy_s(s_opts, sizeof(s_opts), "rw") != 0) {
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }
#else
  strcpy(s_type, "ntfs");
  strcpy(s_opts, "rw");
#endif

  s_mnt.mnt_fsname = s_fsname;
  s_mnt.mnt_dir = s_dir;
  s_mnt.mnt_type = s_type;
  s_mnt.mnt_opts = s_opts;
  s_mnt.mnt_freq = 0;
  s_mnt.mnt_passno = 0;

  s_drive_ptr += strlen(s_drive_ptr) + 1;
  *out_mnt = &s_mnt;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Resets Windows logical drive enumeration state.
 * @param[in] stream Opaque sentinel stream (may be NULL).
 * @param[out] out_result Pointer receiving the GNU endmntent return code (1).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if out_result is NULL.
 */
static NO_DISCARD auto_win_msvc_error_t endmntent_win_impl(FILE *stream,
                                                           int *out_result) {
  if (out_result == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  if (stream == NULL) {
    *out_result = 1;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  s_drive_ptr = NULL;
  *out_result = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Searches mnt->mnt_opts for a matching mount option substring.
 * @param[in] mnt Mount table entry.
 * @param[in] opt Option substring to search for.
 * @param[out] out_match Pointer receiving the matching substring pointer (or
 * NULL).
 * @return AUTO_WIN_MSVC_SUCCESS if found,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if mnt, opt, mnt->mnt_opts, or out_match
 * is NULL, or AUTO_WIN_MSVC_ERROR_NOT_FOUND if opt is absent.
 */
static NO_DISCARD auto_win_msvc_error_t hasmntopt_win_impl(
    const struct mntent *mnt, const char *opt, char **out_match) {
  const char *found;
  if (out_match == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_match = NULL;
  if (mnt == NULL || opt == NULL || mnt->mnt_opts == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  found = strstr(mnt->mnt_opts, opt);
  if (found == NULL) {
    return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  }
  *out_match = mnt->mnt_opts + (size_t)(found - mnt->mnt_opts);
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Opens the filesystem description table for enumeration.
 * @param[in] filename Path to mount table file.
 * @param[in] type Open mode string.
 * @return Non-NULL opaque FILE pointer on success, or NULL on error.
 */
FILE *setmntent(const char *filename, const char *type) {
  FILE *stream = NULL;
  auto_win_msvc_error_t rc;
  rc = setmntent_win_impl(filename, type, &stream);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return NULL;
  }
  return stream;
}

/**
 * @brief Reads the next entry from the mounted filesystem table.
 * @param[in] stream Stream returned by setmntent().
 * @return Pointer to static mntent structure, or NULL at EOF/error.
 */
struct mntent *getmntent(FILE *stream) {
  struct mntent *entry = NULL;
  auto_win_msvc_error_t rc;
  rc = getmntent_win_impl(stream, &entry);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return NULL;
  }
  return entry;
}

/**
 * @brief Closes the filesystem description table stream.
 * @param[in] stream Stream returned by setmntent().
 * @return Always 1.
 */
int endmntent(FILE *stream) {
  int result = 1;
  auto_win_msvc_error_t rc;
  rc = endmntent_win_impl(stream, &result);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return 1;
  }
  return result;
}

/**
 * @brief Scans mnt_opts for a matching substring option.
 * @param[in] mnt Mount table entry.
 * @param[in] opt Option substring to locate.
 * @return Pointer to match within mnt_opts, or NULL if absent.
 */
char *hasmntopt(const struct mntent *mnt, const char *opt) {
  char *match = NULL;
  auto_win_msvc_error_t rc;
  rc = hasmntopt_win_impl(mnt, opt, &match);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return NULL;
  }
  return match;
}

#elif defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) ||    \
    defined(__NetBSD__) || defined(__WATCOMC__) || defined(__MSDOS__) ||       \
    defined(__DOS__)

static int s_apple_mnt_idx = 0;
static struct mntent s_apple_mnt;
static void *s_apple_mnt_sentinel = NULL;
static char s_apple_opts[] = "rw";
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__)
static int s_apple_mnt_cnt = 0;
static struct statfs *s_apple_mntbuf = NULL;
#else
static char s_apple_fsname[] = "/dev/disk0";
static char s_apple_dir[] = "/";
static char s_apple_type[] = "apfs";
#endif

/**
 * @brief Opens the filesystem description table on BSD/macOS/DOS.
 * @param[in] filename Path to mount table file.
 * @param[in] type Open mode string.
 * @return Non-NULL opaque FILE pointer on success, or NULL on error.
 */
FILE *setmntent(const char *filename, const char *type) {
#ifndef AUTO_WIN_MSVC_MEGA_LIBRARY
  if (filename == NULL || type == NULL) {
    return NULL;
  }
#else
  (void)filename;
  (void)type;
#endif
  s_apple_mnt_idx = 0;
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__)
  s_apple_mnt_cnt = getmntinfo(&s_apple_mntbuf, MNT_NOWAIT);
#endif
  return (FILE *)(void *)&s_apple_mnt_sentinel;
}

/**
 * @brief Reads the next entry from the mounted filesystem table on
 * BSD/macOS/DOS.
 * @param[in] stream Stream returned by setmntent().
 * @return Pointer to static mntent structure, or NULL at EOF/error.
 */
struct mntent *getmntent(FILE *stream) {
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__)
#ifndef AUTO_WIN_MSVC_MEGA_LIBRARY
  if (stream == NULL || s_apple_mnt_idx >= s_apple_mnt_cnt) {
    return NULL;
  }
#else
  (void)stream;
  if (s_apple_mnt_idx >= s_apple_mnt_cnt) {
    return NULL;
  }
#endif
  s_apple_mnt.mnt_fsname = s_apple_mntbuf[s_apple_mnt_idx].f_mntfromname;
  s_apple_mnt.mnt_dir = s_apple_mntbuf[s_apple_mnt_idx].f_mntonname;
  s_apple_mnt.mnt_type = s_apple_mntbuf[s_apple_mnt_idx].f_fstypename;
  s_apple_mnt.mnt_opts = s_apple_opts;
  s_apple_mnt.mnt_freq = 0;
  s_apple_mnt.mnt_passno = 0;
  s_apple_mnt_idx++;
  return &s_apple_mnt;
#else
#ifndef AUTO_WIN_MSVC_MEGA_LIBRARY
  if (stream == NULL || s_apple_mnt_idx > 0) {
    return NULL;
  }
#else
  (void)stream;
  if (s_apple_mnt_idx > 0) {
    return NULL;
  }
#endif
  s_apple_mnt_idx++;
  s_apple_mnt.mnt_fsname = s_apple_fsname;
  s_apple_mnt.mnt_dir = s_apple_dir;
  s_apple_mnt.mnt_type = s_apple_type;
  s_apple_mnt.mnt_opts = s_apple_opts;
  s_apple_mnt.mnt_freq = 0;
  s_apple_mnt.mnt_passno = 0;
  return &s_apple_mnt;
#endif
}

/**
 * @brief Closes the filesystem description table stream on BSD/macOS/DOS.
 * @param[in] stream Stream returned by setmntent().
 * @return Always 1.
 */
int endmntent(FILE *stream) {
  (void)stream;
  s_apple_mnt_idx = 0;
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__)
  s_apple_mnt_cnt = 0;
  s_apple_mntbuf = NULL;
#endif
  return 1;
}

#ifndef AUTO_WIN_MSVC_MEGA_LIBRARY
/**
 * @brief Scans mnt_opts for a matching substring option on BSD/macOS/DOS.
 * @param[in] mnt Mount table entry.
 * @param[in] opt Option substring to locate.
 * @return Pointer to match within mnt_opts, or NULL if absent.
 */
char *hasmntopt(const struct mntent *mnt, const char *opt) {
  const char *found;
  if (mnt == NULL || opt == NULL || mnt->mnt_opts == NULL) {
    return NULL;
  }
  found = strstr(mnt->mnt_opts, opt);
  if (found == NULL) {
    return NULL;
  }
  return mnt->mnt_opts + (size_t)(found - mnt->mnt_opts);
}
#endif

#elif defined(__CYGWIN__)

/**
 * @brief Scans mnt_opts for a matching substring option on Cygwin.
 * @param[in] mnt Mount table entry.
 * @param[in] opt Option substring to locate.
 * @return Pointer to match within mnt_opts, or NULL if absent.
 */
char *hasmntopt(const struct mntent *mnt, const char *opt) {
  const char *found;
  if (mnt == NULL || opt == NULL || mnt->mnt_opts == NULL) {
    return NULL;
  }
  found = strstr(mnt->mnt_opts, opt);
  if (found == NULL) {
    return NULL;
  }
  return mnt->mnt_opts + (size_t)(found - mnt->mnt_opts);
}

#endif

/** @brief Typedef make_iso_compilers_happy_tu_mntent. */
typedef int make_iso_compilers_happy_tu_mntent;
