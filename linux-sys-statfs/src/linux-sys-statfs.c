/**
 * @file linux-sys-statfs.c
 * @brief Polyfill implementation for Linux <sys/statfs.h> and POSIX
 * <sys/statvfs.h>.
 */

/* clang-format off */
#include "linux-sys-statfs.h"
#include <stddef.h>
#if defined(_MSC_VER) || defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#if defined(_MSC_VER) && _MSC_VER >= 1900
#include <../ucrt/io.h>
#else
#include <io.h>
#endif
#if defined(_MSC_VER) && _MSC_VER >= 1400
#include <crtdbg.h>
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#elif defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
#include <errno.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif
/* clang-format on */

#if defined(_MSC_VER) || defined(_WIN32)

#ifndef STATFS_MOCK_get_osfhandle
#define STATFS_MOCK_get_osfhandle _get_osfhandle
#endif
#ifndef STATFS_MOCK_GetDiskFreeSpaceExA
#define STATFS_MOCK_GetDiskFreeSpaceExA GetDiskFreeSpaceExA
#endif
#ifndef STATFS_MOCK_GetModuleHandleA
#define STATFS_MOCK_GetModuleHandleA GetModuleHandleA
#endif
#ifndef STATFS_MOCK_GetProcAddress
#define STATFS_MOCK_GetProcAddress GetProcAddress
#endif

#if defined(_MSC_VER) && _MSC_VER >= 1400
/**
 * @brief Silent invalid parameter handler suppressing CRT abort during
 * _get_osfhandle probes.
 * @param[in] expression Wide string expression (unused).
 * @param[in] function Wide string function name (unused).
 * @param[in] file Wide string source file (unused).
 * @param[in] line Source line number (unused).
 * @param[in] pReserved Reserved parameter (unused).
 */
static void statfs_null_invalid_param_handler(const wchar_t *expression,
                                              const wchar_t *function,
                                              const wchar_t *file,
                                              unsigned int line,
                                              uintptr_t pReserved) {
  (void)expression;
  (void)function;
  (void)file;
  (void)line;
  (void)pReserved;
}
#endif

/**
 * @brief Safely resolves a CRT file descriptor to an OS handle.
 * @param[in] fd CRT file descriptor.
 * @param[out] out_handle Pointer receiving the resolved handle.
 * @return AUTO_WIN_MSVC_SUCCESS on success,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if out_handle is NULL or fd is out of
 * range, or AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED if _get_osfhandle fails.
 */
static NO_DISCARD auto_win_msvc_error_t
statfs_safe_get_osfhandle(int fd, ptrdiff_t *out_handle) {
  ptrdiff_t h = -1;
  int saved_err = errno;
  if (out_handle == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_handle = -1;
  if (fd < 0 || fd >= 2048) {
    errno = EBADF;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
#if defined(_MSC_VER) && _MSC_VER >= 1400
  {
    _invalid_parameter_handler old =
        _set_invalid_parameter_handler(statfs_null_invalid_param_handler);
    AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT();
    h = (ptrdiff_t)STATFS_MOCK_get_osfhandle(fd);
    _set_invalid_parameter_handler(old);
  }
#else
  h = (ptrdiff_t)STATFS_MOCK_get_osfhandle(fd);
#endif
  errno = saved_err;
  if ((HANDLE)(size_t)h == INVALID_HANDLE_VALUE) {
    errno = EBADF;
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }
  *out_handle = h;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Queries filesystem statistics for a path on Windows.
 * @param[in] path Filesystem path.
 * @param[out] buf Output statfs structure.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code with errno set.
 */
static NO_DISCARD auto_win_msvc_error_t statfs_win_impl(const char *path,
                                                        struct statfs *buf) {
  ULARGE_INTEGER freeBytesAvailable;
  ULARGE_INTEGER totalNumberOfBytes;
  ULARGE_INTEGER totalNumberOfFreeBytes;
  const char *win_path;

  if (!buf || !path) {
    errno = EFAULT;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  win_path = (path[0] == '/' && path[1] == '\0') ? "C:\\" : path;

  if (STATFS_MOCK_GetDiskFreeSpaceExA(win_path, &freeBytesAvailable,
                                      &totalNumberOfBytes,
                                      &totalNumberOfFreeBytes)) {
    memset(buf, 0, sizeof(*buf));
    buf->f_type = 0;
    buf->f_bsize = 4096;
    buf->f_iosize = 4096;
    buf->f_blocks = (long)(totalNumberOfBytes.QuadPart / 4096);
    buf->f_bfree = (long)(totalNumberOfFreeBytes.QuadPart / 4096);
    buf->f_bavail = (long)(freeBytesAvailable.QuadPart / 4096);
    buf->f_files = 0;
    buf->f_ffree = 0;
    buf->f_namelen = 255;
#if defined(_MSC_VER)
    if (strncpy_s(buf->f_fstypename, sizeof(buf->f_fstypename), "ntfs",
                  _TRUNCATE) != 0 ||
        strncpy_s(buf->f_mntfromname, sizeof(buf->f_mntfromname),
                  "C:", _TRUNCATE) != 0 ||
        strncpy_s(buf->f_mntonname, sizeof(buf->f_mntonname), "C:\\",
                  _TRUNCATE) != 0) {
      errno = EINVAL;
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
#else
    strncpy(buf->f_fstypename, "ntfs", sizeof(buf->f_fstypename) - 1);
    strncpy(buf->f_mntfromname, "C:", sizeof(buf->f_mntfromname) - 1);
    strncpy(buf->f_mntonname, "C:\\", sizeof(buf->f_mntonname) - 1);
#endif
    return AUTO_WIN_MSVC_SUCCESS;
  }

  errno = ENOENT;
  return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
}

#ifndef FILE_NAME_NORMALIZED
#define FILE_NAME_NORMALIZED 0x0
#endif

typedef DWORD(WINAPI *GetFinalPathNameByHandleA_t)(HANDLE, LPSTR, DWORD, DWORD);

/**
 * @brief Normalizes a GetFinalPathNameByHandleA file path into a directory path
 * suitable for GetDiskFreeSpaceExA on Windows and Wine.
 * @param[in,out] path Mutable NUL-terminated path buffer.
 * @param[out] out_dir Receives pointer within path to normalized directory.
 * @return AUTO_WIN_MSVC_SUCCESS.
 */
static NO_DISCARD auto_win_msvc_error_t
statfs_normalize_handle_dir(char *path, const char **out_dir) {
  char *dir = path;
  char *last_bs;
  char *last_fs;
  char *sep;
  if (path == NULL || out_dir == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  if (dir[0] == '\\' && dir[1] == '\\' && dir[2] == '?' && dir[3] == '\\' &&
      dir[4] != '\0' && dir[5] == ':') {
    dir += 4;
  }
  last_bs = strrchr(dir, '\\');
  last_fs = strrchr(dir, '/');
  sep = (last_bs != NULL && last_fs != NULL)
            ? ((last_bs > last_fs) ? last_bs : last_fs)
            : ((last_bs != NULL) ? last_bs : last_fs);
  if (sep != NULL) {
    sep[1] = '\0';
  }
  *out_dir = dir;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Queries filesystem statistics for an open descriptor on Windows.
 * @param[in] fd Open file descriptor.
 * @param[out] buf Output statfs structure.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code with errno set.
 */
static NO_DISCARD auto_win_msvc_error_t fstatfs_win_impl(int fd,
                                                         struct statfs *buf) {
  ptrdiff_t raw_handle = -1;
  HANDLE hFile;
  HMODULE hKernel32;
  GetFinalPathNameByHandleA_t pGetFinalPathNameByHandleA;
  char path[MAX_PATH];
  DWORD res;
  auto_win_msvc_error_t rc;

  if (!buf) {
    errno = EFAULT;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  rc = statfs_safe_get_osfhandle(fd, &raw_handle);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = EBADF;
    return rc;
  }
  hFile = (HANDLE)(size_t)raw_handle;

  hKernel32 = STATFS_MOCK_GetModuleHandleA("kernel32.dll");
  if (!hKernel32) {
    errno = ENOSYS;
    return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
  }

  pGetFinalPathNameByHandleA =
      (GetFinalPathNameByHandleA_t)(size_t)STATFS_MOCK_GetProcAddress(
          hKernel32, "GetFinalPathNameByHandleA");

  if (!pGetFinalPathNameByHandleA) {
    errno = ENOSYS;
    return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
  }

  res = pGetFinalPathNameByHandleA(hFile, path, MAX_PATH, FILE_NAME_NORMALIZED);
  if (res == 0 || res >= MAX_PATH) {
    errno = ENOENT;
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }
  {
    const char *dir_path = path;
    rc = statfs_normalize_handle_dir(path, &dir_path);
    return AUTO_WIN_MSVC_FIRST_ERR(rc, statfs_win_impl(dir_path, buf));
  }
}

/**
 * @brief Queries POSIX virtual filesystem statistics for a path on Windows.
 * @param[in] path Filesystem path.
 * @param[out] buf Output statvfs structure.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code with errno set.
 */
static NO_DISCARD auto_win_msvc_error_t statvfs_win_impl(const char *path,
                                                         struct statvfs *buf) {
  ULARGE_INTEGER freeBytesAvailable;
  ULARGE_INTEGER totalNumberOfBytes;
  ULARGE_INTEGER totalNumberOfFreeBytes;
  const char *win_path;

  if (!buf || !path) {
    errno = EFAULT;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  win_path = (path[0] == '/' && path[1] == '\0') ? "C:\\" : path;

  if (STATFS_MOCK_GetDiskFreeSpaceExA(win_path, &freeBytesAvailable,
                                      &totalNumberOfBytes,
                                      &totalNumberOfFreeBytes)) {
    buf->f_bsize = 4096;
    buf->f_frsize = 4096;
    buf->f_blocks = (linux_fsblkcnt_t)(totalNumberOfBytes.QuadPart / 4096);
    buf->f_bfree = (linux_fsblkcnt_t)(totalNumberOfFreeBytes.QuadPart / 4096);
    buf->f_bavail = (linux_fsblkcnt_t)(freeBytesAvailable.QuadPart / 4096);
    buf->f_files = 0;
    buf->f_ffree = 0;
    buf->f_favail = 0;
    buf->f_fsid = 0;
    buf->f_flag = 0;
    buf->f_namemax = 255;
    return AUTO_WIN_MSVC_SUCCESS;
  }

  errno = ENOENT;
  return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
}

/**
 * @brief Queries POSIX virtual filesystem statistics for an open descriptor on
 * Windows.
 * @param[in] fd Open file descriptor.
 * @param[out] buf Output statvfs structure.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code with errno set.
 */
static NO_DISCARD auto_win_msvc_error_t fstatvfs_win_impl(int fd,
                                                          struct statvfs *buf) {
  ptrdiff_t raw_handle = -1;
  HANDLE hFile;
  HMODULE hKernel32;
  GetFinalPathNameByHandleA_t pGetFinalPathNameByHandleA;
  char path[MAX_PATH];
  DWORD res;
  auto_win_msvc_error_t rc;

  if (!buf) {
    errno = EFAULT;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  rc = statfs_safe_get_osfhandle(fd, &raw_handle);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = EBADF;
    return rc;
  }
  hFile = (HANDLE)(size_t)raw_handle;

  hKernel32 = STATFS_MOCK_GetModuleHandleA("kernel32.dll");
  if (!hKernel32) {
    errno = ENOSYS;
    return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
  }

  pGetFinalPathNameByHandleA =
      (GetFinalPathNameByHandleA_t)(size_t)STATFS_MOCK_GetProcAddress(
          hKernel32, "GetFinalPathNameByHandleA");

  if (!pGetFinalPathNameByHandleA) {
    errno = ENOSYS;
    return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
  }

  res = pGetFinalPathNameByHandleA(hFile, path, MAX_PATH, FILE_NAME_NORMALIZED);
  if (res == 0 || res >= MAX_PATH) {
    errno = ENOENT;
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }
  {
    const char *dir_path = path;
    rc = statfs_normalize_handle_dir(path, &dir_path);
    return AUTO_WIN_MSVC_FIRST_ERR(rc, statvfs_win_impl(dir_path, buf));
  }
}

/**
 * @brief Gets file system statistics for a path.
 * @param[in] path File system path.
 * @param[out] buf Output buffer for statfs.
 * @return 0 on success, or -1 on failure with errno set.
 */
int statfs(const char *path, struct statfs *buf) {
  auto_win_msvc_error_t rc;
  rc = statfs_win_impl(path, buf);
  return (rc == AUTO_WIN_MSVC_SUCCESS) ? 0 : -1;
}

/**
 * @brief Gets file system statistics for an open file descriptor.
 * @param[in] fd Open file descriptor.
 * @param[out] buf Output buffer for statfs.
 * @return 0 on success, or -1 on failure with errno set.
 */
int fstatfs(int fd, struct statfs *buf) {
  auto_win_msvc_error_t rc;
  rc = fstatfs_win_impl(fd, buf);
  return (rc == AUTO_WIN_MSVC_SUCCESS) ? 0 : -1;
}

/**
 * @brief Gets virtual file system statistics for a path (POSIX statvfs).
 * @param[in] path File system path.
 * @param[out] buf Output buffer for statvfs.
 * @return 0 on success, or -1 on failure with errno set.
 */
int statvfs(const char *path, struct statvfs *buf) {
  auto_win_msvc_error_t rc;
  rc = statvfs_win_impl(path, buf);
  return (rc == AUTO_WIN_MSVC_SUCCESS) ? 0 : -1;
}

/**
 * @brief Gets virtual file system statistics for an open file descriptor (POSIX
 * fstatvfs).
 * @param[in] fd Open file descriptor.
 * @param[out] buf Output buffer for statvfs.
 * @return 0 on success, or -1 on failure with errno set.
 */
int fstatvfs(int fd, struct statvfs *buf) {
  auto_win_msvc_error_t rc;
  rc = fstatvfs_win_impl(fd, buf);
  return (rc == AUTO_WIN_MSVC_SUCCESS) ? 0 : -1;
}

#elif defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)

/**
 * @brief Checks whether a DOS filesystem path exists.
 * @param[in] path Filesystem path to probe.
 * @param[out] out_exists Pointer receiving 1 if the path exists, or 0 if not.
 * @return AUTO_WIN_MSVC_SUCCESS on completion, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if out_exists is NULL.
 */
static NO_DISCARD auto_win_msvc_error_t
dos_statfs_path_exists(const char *path, int *out_exists) {
  const char *p = path;
  if (out_exists == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_exists = 0;
  if (!path || path[0] == '\0') {
    return AUTO_WIN_MSVC_SUCCESS;
  }
  if (strcmp(p, ".") == 0 || strcmp(p, "..") == 0 || strcmp(p, "/") == 0 ||
      strcmp(p, "\\") == 0) {
    *out_exists = 1;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  if (((p[0] >= 'A' && p[0] <= 'Z') || (p[0] >= 'a' && p[0] <= 'z')) &&
      p[1] == ':') {
    p += 2;
    if (p[0] == '\0' || ((p[0] == '/' || p[0] == '\\') && p[1] == '\0')) {
      *out_exists = 1;
      return AUTO_WIN_MSVC_SUCCESS;
    }
  }
#if defined(__WATCOMC__)
  if (_osmajor < 2) {
    FILE *fp = NULL;
    if (p[0] == '/' || p[0] == '\\') {
      p++;
    }
    if (p[0] == '.' && (p[1] == '/' || p[1] == '\\')) {
      p += 2;
    }
    if (strchr(p, '/') != NULL || strchr(p, '\\') != NULL) {
      return AUTO_WIN_MSVC_SUCCESS;
    }
#if defined(_MSC_VER)
    if (fopen_s(&fp, p, "rb") != 0) {
      fp = NULL;
    }
#else
    fp = fopen(p, "rb");
#endif
    if (!fp) {
      return AUTO_WIN_MSVC_SUCCESS;
    }
    fclose(fp);
    *out_exists = 1;
    return AUTO_WIN_MSVC_SUCCESS;
  }
#endif
  *out_exists = (access(path, 0) == 0) ? 1 : 0;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Gets file system statistics for a path on DOS.
 * @param[in] path File system path.
 * @param[out] buf Output buffer for statfs.
 * @return 0 on success, or -1 on failure with errno set.
 */
int statfs(const char *path, struct statfs *buf) {
  int exists = 0;
  auto_win_msvc_error_t rc;
  if (!buf || !path) {
    errno = EFAULT;
    return -1;
  }
  rc = dos_statfs_path_exists(path, &exists);
  if (rc != AUTO_WIN_MSVC_SUCCESS || !exists) {
    errno = ENOENT;
    return -1;
  }
  memset(buf, 0, sizeof(*buf));
  buf->f_bsize = 512;
  buf->f_frsize = 512;
  buf->f_namelen = 12;
  return 0;
}

/**
 * @brief Gets file system statistics for an open descriptor on DOS.
 * @param[in] fd Open file descriptor.
 * @param[out] buf Output buffer for statfs.
 * @return 0 on success, or -1 on failure with errno set.
 */
int fstatfs(int fd, struct statfs *buf) {
  if (!buf) {
    errno = EFAULT;
    return -1;
  }
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  return statfs(".", buf);
}

/**
 * @brief Gets POSIX virtual file system statistics for a path on DOS.
 * @param[in] path File system path.
 * @param[out] buf Output buffer for statvfs.
 * @return 0 on success, or -1 on failure with errno set.
 */
int statvfs(const char *path, struct statvfs *buf) {
  int exists = 0;
  auto_win_msvc_error_t rc;
  if (!buf || !path) {
    errno = EFAULT;
    return -1;
  }
  rc = dos_statfs_path_exists(path, &exists);
  if (rc != AUTO_WIN_MSVC_SUCCESS || !exists) {
    errno = ENOENT;
    return -1;
  }
  memset(buf, 0, sizeof(*buf));
  buf->f_bsize = 512;
  buf->f_frsize = 512;
  buf->f_namemax = 12;
  return 0;
}

/**
 * @brief Gets POSIX virtual file system statistics for an open descriptor on
 * DOS.
 * @param[in] fd Open file descriptor.
 * @param[out] buf Output buffer for statvfs.
 * @return 0 on success, or -1 on failure with errno set.
 */
int fstatvfs(int fd, struct statvfs *buf) {
  if (!buf) {
    errno = EFAULT;
    return -1;
  }
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  return statvfs(".", buf);
}

#endif /* _MSC_VER || _WIN32 */

/**
 * @brief Initializes and validates the linux-sys-statfs module.
 * @param[out] out_status Pointer to an integer receiving the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
#ifndef AUTO_WIN_MSVC_MEGA_LIBRARY
NO_DISCARD auto_win_msvc_error_t linux_sys_statfs_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

#endif
/** @brief Typedef make_iso_compilers_happy_tu_linux_sys_statfs. */
typedef int make_iso_compilers_happy_tu_linux_sys_statfs;
