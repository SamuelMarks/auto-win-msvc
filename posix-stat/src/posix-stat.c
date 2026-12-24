/**
 * @file posix-stat.c
 * @brief Strict C89 implementation of POSIX sys/stat.h polyfills and /proc
 * emulation.
 */

/* clang-format off */
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS 1
#endif
#include "posix-stat.h"
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(__GNUC__) || defined(__clang__)
__extension__ typedef unsigned long long stat_u64;
#elif defined(_MSC_VER) || defined(__WATCOMC__)
typedef unsigned __int64 stat_u64;
#define U64_C(x) x##UI64
#else
/** @brief Typedef stat_u64. */
typedef unsigned long long stat_u64;
#endif

#ifdef _WIN32
#undef st_atime
#undef st_mtime
#undef st_ctime
#include <direct.h>
#if defined(_MSC_VER) && _MSC_VER >= 1900
#include <../ucrt/io.h>
#else
#include <io.h>
#endif
#if defined(_MSC_VER) && _MSC_VER >= 1400
#include <crtdbg.h>
#include <stdlib.h>
static void null_invalid_param_handler(const wchar_t *expression,
                                       const wchar_t *function,
                                       const wchar_t *file, unsigned int line,
                                       uintptr_t pReserved) {
  (void)expression;
  (void)function;
  (void)file;
  (void)line;
  (void)pReserved;
}
#endif

#define WINAPI __stdcall
typedef void *HANDLE;
typedef void *HMODULE;
typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef int BOOL;
typedef char *LPSTR;

#define MAX_PATH 260
#define INVALID_HANDLE_VALUE ((HANDLE)(size_t)-1)
#define INVALID_FILE_ATTRIBUTES ((DWORD)-1)
#define FILE_ATTRIBUTE_READONLY 1
#define FILE_ATTRIBUTE_NORMAL 128
#define FILE_ATTRIBUTE_REPARSE_POINT 1024
#define FILE_FLAG_BACKUP_SEMANTICS 0x02000000
#define GENERIC_WRITE 0x40000000UL
#define FILE_WRITE_ATTRIBUTES 0x0100
#define CREATE_NEW 1
#define OPEN_EXISTING 3
#define ERROR_FILE_EXISTS 80
#define FILE_SHARE_READ 1
#define FILE_SHARE_WRITE 2
#define FILE_SHARE_DELETE 4

typedef struct _FILETIME {
  DWORD dwLowDateTime;
  DWORD dwHighDateTime;
} FILETIME;

typedef struct _SYSTEMTIME {
  WORD wYear;
  WORD wMonth;
  WORD wDayOfWeek;
  WORD wDay;
  WORD wHour;
  WORD wMinute;
  WORD wSecond;
  WORD wMilliseconds;
} SYSTEMTIME;

typedef enum _GET_FILEEX_INFO_LEVELS {
  GetFileExInfoStandard,
  GetFileExMaxInfoLevel
} GET_FILEEX_INFO_LEVELS;

typedef struct _WIN32_FILE_ATTRIBUTE_DATA {
  DWORD dwFileAttributes;
  FILETIME ftCreationTime;
  FILETIME ftLastAccessTime;
  FILETIME ftLastWriteTime;
  DWORD nFileSizeHigh;
  DWORD nFileSizeLow;
} WIN32_FILE_ATTRIBUTE_DATA;

typedef struct _BY_HANDLE_FILE_INFORMATION {
  DWORD dwFileAttributes;
  FILETIME ftCreationTime;
  FILETIME ftLastAccessTime;
  FILETIME ftLastWriteTime;
  DWORD dwVolumeSerialNumber;
  DWORD nFileSizeHigh;
  DWORD nFileSizeLow;
  DWORD nNumberOfLinks;
  DWORD nFileIndexHigh;
  DWORD nFileIndexLow;
} BY_HANDLE_FILE_INFORMATION;

#ifdef __cplusplus
extern "C" {
#endif

__declspec(dllimport) HMODULE WINAPI GetModuleHandleA(const char *lpModuleName);
__declspec(dllimport) void *WINAPI GetProcAddress(HMODULE hModule,
                                                  const char *lpProcName);
__declspec(dllimport) DWORD WINAPI GetFileAttributesA(const char *lpFileName);
__declspec(dllimport) BOOL WINAPI SetFileAttributesA(const char *lpFileName,
                                                     DWORD dwFileAttributes);
__declspec(dllimport) BOOL WINAPI GetFileAttributesExA(
    const char *lpFileName, GET_FILEEX_INFO_LEVELS fInfoLevelId,
    void *lpFileInformation);
__declspec(dllimport) BOOL WINAPI GetFileInformationByHandle(
    HANDLE hFile, BY_HANDLE_FILE_INFORMATION *lpFileInformation);
__declspec(dllimport) void WINAPI GetSystemTime(SYSTEMTIME *lpSystemTime);
__declspec(dllimport) BOOL WINAPI
SystemTimeToFileTime(const SYSTEMTIME *lpSystemTime, FILETIME *lpFileTime);
__declspec(dllimport) BOOL WINAPI SetFileTime(HANDLE hFile,
                                              const FILETIME *lpCreationTime,
                                              const FILETIME *lpLastAccessTime,
                                              const FILETIME *lpLastWriteTime);
__declspec(dllimport) HANDLE WINAPI
CreateFileA(const char *lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
            void *lpSecurityAttributes, DWORD dwCreationDisposition,
            DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
__declspec(dllimport) BOOL WINAPI CloseHandle(HANDLE hObject);
__declspec(dllimport) DWORD WINAPI GetLastError(void);

#ifdef __cplusplus
}
#endif

static void *default_stat_get_mod(const char *name) {
  return (void *)GetModuleHandleA(name);
}
static void *default_stat_get_proc(void *hMod, const char *name) {
  return GetProcAddress((HMODULE)hMod, name);
}
static unsigned long default_stat_get_attrs(const char *path) {
  return (unsigned long)GetFileAttributesA(path);
}
static int default_stat_set_attrs(const char *path, unsigned long attrs) {
  return (int)SetFileAttributesA(path, (DWORD)attrs);
}
static int default_stat_get_attrs_ex(const char *path, void *info) {
  return (int)GetFileAttributesExA(path, GetFileExInfoStandard, info);
}
static int default_stat_get_info(void *hFile, void *info) {
  return (int)GetFileInformationByHandle((HANDLE)hFile,
                                         (BY_HANDLE_FILE_INFORMATION *)info);
}
static int default_stat_set_time(void *hFile, const void *ct, const void *at,
                                 const void *mt) {
  return (int)SetFileTime((HANDLE)hFile, (const FILETIME *)ct,
                          (const FILETIME *)at, (const FILETIME *)mt);
}
static void *default_stat_create_file(const char *path, unsigned long access,
                                      unsigned long share, unsigned long disp,
                                      unsigned long flags) {
  return (void *)CreateFileA(path, (DWORD)access, (DWORD)share, NULL,
                             (DWORD)disp, (DWORD)flags, NULL);
}

static void *(*g_stat_get_mod)(const char *) = default_stat_get_mod;
static void *(*g_stat_get_proc)(void *, const char *) = default_stat_get_proc;
static unsigned long (*g_stat_get_attrs)(const char *) = default_stat_get_attrs;
static int (*g_stat_set_attrs)(const char *,
                               unsigned long) = default_stat_set_attrs;
static int (*g_stat_get_attrs_ex)(const char *,
                                  void *) = default_stat_get_attrs_ex;
static int (*g_stat_get_info)(void *, void *) = default_stat_get_info;
static int (*g_stat_set_time)(void *, const void *, const void *,
                              const void *) = default_stat_set_time;
static void *(*g_stat_create_file)(const char *, unsigned long, unsigned long,
                                   unsigned long,
                                   unsigned long) = default_stat_create_file;

/**
 * @brief Overrides Win32 API hooks used by posix-stat for deterministic branch
 * testing.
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
                            unsigned long, unsigned long)) {
  g_stat_get_mod = (get_mod_fn != NULL) ? get_mod_fn : default_stat_get_mod;
  g_stat_get_proc =
      (get_proc_fn != NULL) ? get_proc_fn : default_stat_get_proc;
  g_stat_get_attrs =
      (get_attrs_fn != NULL) ? get_attrs_fn : default_stat_get_attrs;
  g_stat_set_attrs =
      (set_attrs_fn != NULL) ? set_attrs_fn : default_stat_set_attrs;
  g_stat_get_attrs_ex = (get_attrs_ex_fn != NULL) ? get_attrs_ex_fn
                                                  : default_stat_get_attrs_ex;
  g_stat_get_info =
      (get_info_fn != NULL) ? get_info_fn : default_stat_get_info;
  g_stat_set_time =
      (set_time_fn != NULL) ? set_time_fn : default_stat_set_time;
  g_stat_create_file =
      (create_file_fn != NULL) ? create_file_fn : default_stat_create_file;
}

#define IS_ABSOLUTE_PATH(p)                                                    \
  ((p)[0] == '\\' || (p)[0] == '/' ||                                          \
   (((p)[0] != '\0') && (p)[1] == ':' && ((p)[2] == '\\' || (p)[2] == '/')))

#endif /* _WIN32 */
/* clang-format on */

/**
 * @brief Retrieves information on posix-stat module availability and status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
#ifndef AUTO_WIN_MSVC_MEGA_LIBRARY
NO_DISCARD auto_win_msvc_error_t posix_stat_get_info(int *out_available) {
  if (out_available == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_available = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}
#endif

/**
 * @brief Checks whether pathname ends with a Windows executable or shared
 * library extension (.exe, .dll, .bat, .cmd, .com, case-insensitive).
 * @return Non-zero if pathname carries an executable/shared-library suffix.
 */
int posix_stat_has_executable_ext(const char *pathname) {
  size_t len;
  char c0;
  char c1;
  char c2;
  if (pathname == NULL) {
    return 0;
  }
  len = strlen(pathname);
  if (len < 4U || pathname[len - 4U] != '.') {
    return 0;
  }
  c0 = pathname[len - 3U];
  c1 = pathname[len - 2U];
  c2 = pathname[len - 1U];
  if (c0 >= 'A' && c0 <= 'Z') {
    c0 = (char)(c0 + ('a' - 'A'));
  }
  if (c1 >= 'A' && c1 <= 'Z') {
    c1 = (char)(c1 + ('a' - 'A'));
  }
  if (c2 >= 'A' && c2 <= 'Z') {
    c2 = (char)(c2 + ('a' - 'A'));
  }
  if ((c0 == 'd' && c1 == 'l' && c2 == 'l') ||
      (c0 == 'e' && c1 == 'x' && c2 == 'e') ||
      (c0 == 'b' && c1 == 'a' && c2 == 't') ||
      (c0 == 'c' && c1 == 'm' && c2 == 'd') ||
      (c0 == 'c' && c1 == 'o' && c2 == 'm')) {
    return 1;
  }
  return 0;
}

#ifdef _WIN32

/**
 * @brief Safely retrieves the OS file handle for a given CRT file descriptor.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on failure.
 */
NO_DISCARD auto_win_msvc_error_t
posix_stat_safe_get_osfhandle(int fd, ptrdiff_t *out_handle) {
  ptrdiff_t h;
  if (out_handle == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  if (fd < 0 || fd >= 2048) {
    *out_handle = -1;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
#if defined(_MSC_VER) && _MSC_VER >= 1400
  {
    _invalid_parameter_handler old =
        _set_invalid_parameter_handler(null_invalid_param_handler);
    AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT();
    h = (ptrdiff_t)_get_osfhandle(fd);
    _set_invalid_parameter_handler(old);
  }
#else
  h = (ptrdiff_t)_get_osfhandle(fd);
#endif
  *out_handle = h;
  if (h == -1) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Resolves a pathname relative to a directory file descriptor on
 * Windows.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t posix_stat_resolve_at_path(
    int dirfd, const char *pathname, char *out_path, size_t out_size) {
  HANDLE hFile;
  void *hKernel32;
  typedef DWORD(WINAPI * GetFinalPathNameByHandleA_t)(HANDLE, LPSTR, DWORD,
                                                      DWORD);
  GetFinalPathNameByHandleA_t pGetFinalPathName;
  DWORD len;
  ptrdiff_t osfh;
  auto_win_msvc_error_t osf_rc;

  if (pathname == NULL || out_path == NULL || out_size == 0) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  if (IS_ABSOLUTE_PATH(pathname) || dirfd == AT_FDCWD) {
#if defined(_MSC_VER)
    strncpy_s(out_path, out_size, pathname, _TRUNCATE);
#else
    strncpy(out_path, pathname, out_size - 1);
    out_path[out_size - 1] = '\0';
#endif
    return AUTO_WIN_MSVC_SUCCESS;
  }

  if (dirfd < 0) {
    errno = EBADF;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  osf_rc = posix_stat_safe_get_osfhandle(dirfd, &osfh);
  if (osf_rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = EBADF;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  hFile = (HANDLE)(size_t)osfh;

  hKernel32 = g_stat_get_mod("kernel32.dll");
  if (!hKernel32) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  }

  pGetFinalPathName = (GetFinalPathNameByHandleA_t)(size_t)g_stat_get_proc(
      hKernel32, "GetFinalPathNameByHandleA");
  if (!pGetFinalPathName) {
    errno = ENOSYS;
    return AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED;
  }

  len = pGetFinalPathName(hFile, out_path, (DWORD)out_size, 0);
  if (len == 0 || len >= out_size) {
    errno = EACCES;
    return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  }

  /* Strip \\?\ prefix if present */
  if (strncmp(out_path, "\\\\?\\", 4) == 0) {
    memmove(out_path, out_path + 4, len - 3);
    len -= 4;
  }

  if (len > 0 && out_path[len - 1] != '\\' && out_path[len - 1] != '/') {
    if (len + 1 < out_size) {
      out_path[len] = '\\';
      out_path[len + 1] = '\0';
      len++;
    }
  }

#if defined(_MSC_VER)
  strncat_s(out_path, out_size, pathname, _TRUNCATE);
#else
  strncat(out_path, pathname, out_size - len - 1);
#endif

  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Converts timespec structure to Win32 FILETIME.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t posix_stat_fill_filetime(
    const struct timespec *ts, void *out_filetime, int *out_omit) {
  FILETIME *ft;
  if (out_filetime == NULL || out_omit == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  ft = (FILETIME *)out_filetime;
  if (ts == NULL) {
    SYSTEMTIME st;
    GetSystemTime(&st);
    SystemTimeToFileTime(&st, ft);
    *out_omit = 0;
  } else if (ts->tv_nsec == UTIME_OMIT) {
    *out_omit = 1;
  } else if (ts->tv_nsec == UTIME_NOW) {
    SYSTEMTIME st;
    GetSystemTime(&st);
    SystemTimeToFileTime(&st, ft);
    *out_omit = 0;
  } else {
    stat_u64 t;
    if (ts->tv_nsec < 0 || ts->tv_nsec >= 1000000000L) {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
    t = ((stat_u64)ts->tv_sec * ((stat_u64)10000000UL)) +
        (((stat_u64)116444736UL) * 1000000000UL);
    ft->dwLowDateTime = (DWORD)(t & 0xFFFFFFFF);
    ft->dwHighDateTime = (DWORD)(t >> 32);
    *out_omit = 0;
  }
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Changes permissions of a file descriptor.
 * @return 0 on success, -1 on failure with errno set.
 */
int fchmod(int fd, mode_t mode) {
  HANDLE hFile;
  void *hKernel32;
  DWORD attrs;
  char path[MAX_PATH];
  typedef DWORD(WINAPI * GetFinalPathNameByHandleA_t)(HANDLE, LPSTR, DWORD,
                                                      DWORD);
  GetFinalPathNameByHandleA_t pGetFinalPathName;
  ptrdiff_t osfh;
  auto_win_msvc_error_t osf_rc;

  osf_rc = posix_stat_safe_get_osfhandle(fd, &osfh);
  if (osf_rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = EBADF;
    return -1;
  }
  hFile = (HANDLE)(size_t)osfh;

  hKernel32 = g_stat_get_mod("kernel32.dll");
  if (!hKernel32) {
    errno = EINVAL;
    return -1;
  }

  pGetFinalPathName = (GetFinalPathNameByHandleA_t)(size_t)g_stat_get_proc(
      hKernel32, "GetFinalPathNameByHandleA");
  if (!pGetFinalPathName) {
    errno = EINVAL;
    return -1;
  }

  if (pGetFinalPathName(hFile, path, MAX_PATH, 0) == 0) {
    errno = EACCES;
    return -1;
  }

  attrs = (DWORD)g_stat_get_attrs(path);
  if (attrs == INVALID_FILE_ATTRIBUTES) {
    errno = ENOENT;
    return -1;
  }

  if (!(mode & _S_IWRITE)) {
    attrs |= (DWORD)FILE_ATTRIBUTE_READONLY;
  } else {
    attrs &= ~(DWORD)FILE_ATTRIBUTE_READONLY;
  }

  if (!g_stat_set_attrs(path, (unsigned long)attrs)) {
    errno = EACCES;
    return -1;
  }

  return 0;
}

/**
 * @brief Changes permissions of a file relative to a directory file descriptor.
 * @return 0 on success, -1 on failure with errno set.
 */
int fchmodat(int dirfd, const char *pathname, mode_t mode, int flags) {
  char fullpath[MAX_PATH];
  auto_win_msvc_error_t rc;
  (void)flags;

  rc = posix_stat_resolve_at_path(dirfd, pathname, fullpath, sizeof(fullpath));
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }
  return _chmod(fullpath, mode);
}

static void win32_copy_raw_to_posix_stat(struct posix_stat *st,
                                         const struct _stat64 *raw_st) {
  memset(st, 0, sizeof(*st));
  st->st_dev = (dev_t)raw_st->st_dev;
  st->st_ino = (ino_t)raw_st->st_ino;
  st->st_mode = (mode_t)raw_st->st_mode;
  st->st_nlink = (nlink_t)raw_st->st_nlink;
  st->st_uid = (uid_t)raw_st->st_uid;
  st->st_gid = (gid_t)raw_st->st_gid;
  st->st_rdev = (dev_t)raw_st->st_rdev;
  st->st_size = (off_t)raw_st->st_size;
  st->st_atim.tv_sec = (time_t)raw_st->st_atime;
  st->st_atim.tv_nsec = 0L;
  st->st_mtim.tv_sec = (time_t)raw_st->st_mtime;
  st->st_mtim.tv_nsec = 0L;
  st->st_ctim.tv_sec = (time_t)raw_st->st_ctime;
  st->st_ctim.tv_nsec = 0L;
}

static void populate_posix_stat_extras(struct posix_stat *st, HANDLE hFile) {
  BY_HANDLE_FILE_INFORMATION bhfi;
  st->st_blksize = 4096;
  st->st_blocks = (blkcnt_t)((st->st_size + (off_t)511) / (off_t)512);
  st->st_birthtim.tv_sec = st->st_ctim.tv_sec;
  st->st_birthtim.tv_nsec = st->st_ctim.tv_nsec;
  st->st_flags = 0UL;
  st->st_gen = 0UL;
  if (hFile != INVALID_HANDLE_VALUE && g_stat_get_info(hFile, &bhfi)) {
    stat_u64 file_idx =
        ((stat_u64)bhfi.nFileIndexHigh << 32) | (stat_u64)bhfi.nFileIndexLow;
    if (bhfi.dwVolumeSerialNumber != 0) {
      st->st_dev = (dev_t)(bhfi.dwVolumeSerialNumber & 0x7FFFU);
    }
    if (file_idx != 0) {
      st->st_ino = (ino_t)file_idx;
    }
    if (bhfi.nNumberOfLinks > 0 && bhfi.nNumberOfLinks < 32767) {
      st->st_nlink = (nlink_t)bhfi.nNumberOfLinks;
    }
  }
}

/**
 * @brief Checks whether pathname matches an emulated virtual /dev, /etc, or
 * /proc entry on Windows and populates statbuf.
 * @param[in] pathname Normalized file or directory path to inspect.
 * @param[out] statbuf Output stat structure populated when matched.
 * @param[out] out_matched Pointer receiving 1 on virtual path match, 0
 * otherwise.
 * @return AUTO_WIN_MSVC_SUCCESS when a virtual path matched, or
 * AUTO_WIN_MSVC_ERROR_NOT_FOUND when pathname is not virtual.
 */
static NO_DISCARD auto_win_msvc_error_t is_virtual_proc_stat(
    const char *pathname, struct posix_stat *statbuf, int *out_matched) {
  *out_matched = 0;
  if (strcmp(pathname, "/dev/null") == 0 ||
      strcmp(pathname, "\\dev\\null") == 0 ||
      strcmp(pathname, "/dev/urandom") == 0 ||
      strcmp(pathname, "\\dev\\urandom") == 0 ||
      strcmp(pathname, "/dev/random") == 0 ||
      strcmp(pathname, "\\dev\\random") == 0) {
    memset(statbuf, 0, sizeof(*statbuf));
    statbuf->st_mode =
        S_IFCHR | S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;
    statbuf->st_nlink = 1;
    statbuf->st_ino = (ino_t)0xFFFEU;
    statbuf->st_blksize = 4096;
    *out_matched = 1;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  if (strcmp(pathname, "/etc/services") == 0 ||
      strcmp(pathname, "\\etc\\services") == 0) {
    memset(statbuf, 0, sizeof(*statbuf));
    statbuf->st_mode = S_IFREG | S_IRUSR | S_IRGRP | S_IROTH;
    statbuf->st_nlink = 1;
    statbuf->st_ino = (ino_t)0xFFFDU;
    statbuf->st_size = 512;
    statbuf->st_blksize = 4096;
    *out_matched = 1;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  if (strcmp(pathname, "/proc") == 0 || strcmp(pathname, "/proc/") == 0 ||
      strcmp(pathname, "\\proc") == 0 || strcmp(pathname, "\\proc\\") == 0 ||
      strncmp(pathname, "/proc/", 6) == 0 ||
      strncmp(pathname, "\\proc\\", 6) == 0 ||
      strcmp(pathname, "version") == 0 || strcmp(pathname, "uptime") == 0 ||
      strcmp(pathname, "meminfo") == 0 || strcmp(pathname, "loadavg") == 0 ||
      strcmp(pathname, "stat") == 0 || strcmp(pathname, "mounts") == 0 ||
      strcmp(pathname, "filesystems") == 0 || strcmp(pathname, "swaps") == 0 ||
      strcmp(pathname, "cpuinfo") == 0) {
    const char *sub = pathname;
    int is_dir = 0;
    if (strncmp(pathname, "/proc/", 6) == 0 ||
        strncmp(pathname, "\\proc\\", 6) == 0) {
      sub = pathname + 6;
      if (sub[0] == '\0') {
        is_dir = 1;
      }
    } else if (strcmp(pathname, "/proc") == 0 ||
               strcmp(pathname, "\\proc") == 0) {
      is_dir = 1;
    }
    if (!is_dir &&
        ((unsigned int)((unsigned char)sub[0] - (unsigned char)'0') <= 9U ||
         strncmp(sub, "self", 4) == 0)) {
      const char *slash = strchr(sub, '/');
      if (!slash) {
        slash = strchr(sub, '\\');
      }
      if (!slash || slash[1] == '\0') {
        is_dir = 1;
      }
    }
    memset(statbuf, 0, sizeof(*statbuf));
    statbuf->st_mode =
        (is_dir ? S_IFDIR : S_IFREG) | S_IRUSR | S_IXUSR | S_IRGRP | S_IROTH;
    statbuf->st_nlink = 1;
    statbuf->st_blksize = 4096;
    *out_matched = 1;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
}

/**
 * @brief Obtains file status, supporting virtual /proc paths and Windows drive
 * paths.
 * @param[in] pathname Path to file or directory.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_stat(const char *pathname, struct posix_stat *statbuf) {
  struct posix_stat *st = statbuf;
  struct _stat64 raw_st;
  int rc;
  int is_virt = 0;
  auto_win_msvc_error_t vrc;
  HANDLE hFile;
  if (pathname == NULL || st == NULL) {
    errno = EINVAL;
    return -1;
  }
  while (pathname[0] == '/' && pathname[1] == '/') {
    pathname++;
  }
  vrc = is_virtual_proc_stat(pathname, st, &is_virt);
  if (vrc == AUTO_WIN_MSVC_SUCCESS) {
    return 1 - is_virt;
  }
  memset(&raw_st, 0, sizeof(raw_st));
  rc = _stat64(pathname, &raw_st);
  if (rc != 0) {
    return rc;
  }
  win32_copy_raw_to_posix_stat(st, &raw_st);
  if (S_ISREG(st->st_mode) && ((st->st_mode & S_IXUSR) != 0 ||
                               posix_stat_has_executable_ext(pathname))) {
    st->st_mode = (mode_t)(st->st_mode | S_IXUSR | S_IXGRP | S_IXOTH);
  }
  hFile = (HANDLE)g_stat_create_file(
      pathname, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
      OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS);
  populate_posix_stat_extras(st, hFile);
  if (hFile != INVALID_HANDLE_VALUE) {
    CloseHandle(hFile);
  }
  return 0;
}

/**
 * @brief Addressable function-pointer target for POSIX stat(pathname, statbuf).
 * @param[in] pathname Path to file or directory.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_stat_func(const char *pathname, struct posix_stat *statbuf) {
  return posix_stat(pathname, statbuf);
}

/**
 * @brief Obtains file status by file descriptor, synthesizing execute
 * permission bits (S_IXUSR | S_IXGRP | S_IXOTH) for executable and .dll files.
 * @param[in] fd Open file descriptor.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_fstat(int fd, struct posix_stat *statbuf) {
  struct posix_stat *st = statbuf;
  struct _stat64 raw_st;
  int rc;
  ptrdiff_t osfh = -1;
  auto_win_msvc_error_t osf_rc;
  HANDLE hFile = INVALID_HANDLE_VALUE;
  if (st == NULL) {
    errno = EINVAL;
    return -1;
  }
  memset(&raw_st, 0, sizeof(raw_st));
#if defined(_MSC_VER) && _MSC_VER >= 1400
  {
    _invalid_parameter_handler old =
        _set_invalid_parameter_handler(null_invalid_param_handler);
    AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT();
    rc = _fstat64(fd, &raw_st);
    _set_invalid_parameter_handler(old);
  }
#else
  rc = _fstat64(fd, &raw_st);
#endif
  if (rc != 0) {
    return rc;
  }
  win32_copy_raw_to_posix_stat(st, &raw_st);
  osf_rc = posix_stat_safe_get_osfhandle(fd, &osfh);
  hFile = (HANDLE)(size_t)((osf_rc == AUTO_WIN_MSVC_SUCCESS) ? osfh
                                                             : (ptrdiff_t)-1);
  populate_posix_stat_extras(st, hFile);
  if (S_ISREG(st->st_mode)) {
    if ((st->st_mode & S_IXUSR) != 0) {
      st->st_mode = (mode_t)(st->st_mode | S_IXGRP | S_IXOTH);
    } else if (hFile != INVALID_HANDLE_VALUE) {
      void *hKernel32 = g_stat_get_mod("kernel32.dll");
      if (hKernel32 != NULL) {
        typedef DWORD(WINAPI * GetFinalPathNameByHandleA_t)(HANDLE, LPSTR,
                                                            DWORD, DWORD);
        GetFinalPathNameByHandleA_t pGetFinalPathName =
            (GetFinalPathNameByHandleA_t)(size_t)g_stat_get_proc(
                hKernel32, "GetFinalPathNameByHandleA");
        char fpath[MAX_PATH];
        if (pGetFinalPathName != NULL &&
            pGetFinalPathName(hFile, fpath, MAX_PATH, 0) > 0 &&
            posix_stat_has_executable_ext(fpath)) {
          st->st_mode = (mode_t)(st->st_mode | S_IXUSR | S_IXGRP | S_IXOTH);
        }
      }
    }
  }
  return 0;
}

/**
 * @brief Obtains file status relative to a directory file descriptor.
 * @return 0 on success, -1 on failure with errno set.
 */
int fstatat(int dirfd, const char *pathname, struct posix_stat *statbuf,
            int flags) {
  char fullpath[MAX_PATH];
  auto_win_msvc_error_t rc;

  rc = posix_stat_resolve_at_path(dirfd, pathname, fullpath, sizeof(fullpath));
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }
  if (flags & AT_SYMLINK_NOFOLLOW) {
    return posix_lstat(fullpath, statbuf);
  }
  return posix_stat(fullpath, statbuf);
}

/**
 * @brief Sets file access and modification times by file descriptor.
 * @return 0 on success, -1 on failure with errno set.
 */
int futimens(int fd, const struct timespec times[2]) {
  HANDLE hFile;
  FILETIME atime, mtime;
  FILETIME *pAtime;
  FILETIME *pMtime;
  int omit_a;
  int omit_m;
  ptrdiff_t osfh;
  auto_win_msvc_error_t rc;

  pAtime = NULL;
  pMtime = NULL;
  omit_a = 0;
  omit_m = 0;

  rc = posix_stat_safe_get_osfhandle(fd, &osfh);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = EBADF;
    return -1;
  }
  hFile = (HANDLE)(size_t)osfh;

  if (times != NULL) {
    rc = posix_stat_fill_filetime(&times[0], &atime, &omit_a);
    if (rc != AUTO_WIN_MSVC_SUCCESS) {
      errno = auto_win_msvc_error_to_errno(rc);
      return -1;
    }
    if (!omit_a) {
      pAtime = &atime;
    }
    rc = posix_stat_fill_filetime(&times[1], &mtime, &omit_m);
    if (rc != AUTO_WIN_MSVC_SUCCESS) {
      errno = auto_win_msvc_error_to_errno(rc);
      return -1;
    }
    if (!omit_m) {
      pMtime = &mtime;
    }
  } else {
    SYSTEMTIME st;
    GetSystemTime(&st);
    SystemTimeToFileTime(&st, &atime);
    pAtime = &atime;
    pMtime = &atime;
  }

  if (!g_stat_set_time(hFile, NULL, pAtime, pMtime)) {
    errno = EACCES;
    return -1;
  }
  return 0;
}

/**
 * @brief Obtains file status without following symbolic links.
 * @param[in] pathname Path to file or symbolic link.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_lstat(const char *pathname, struct posix_stat *statbuf) {
  WIN32_FILE_ATTRIBUTE_DATA info;
  stat_u64 t;
  int is_virt = 0;
  auto_win_msvc_error_t vrc;

  if (pathname == NULL || statbuf == NULL) {
    errno = EINVAL;
    return -1;
  }
  while (pathname[0] == '/' && pathname[1] == '/') {
    pathname++;
  }

  vrc = is_virtual_proc_stat(pathname, statbuf, &is_virt);
  if (vrc == AUTO_WIN_MSVC_SUCCESS) {
    return 1 - is_virt;
  }

  if (!g_stat_get_attrs_ex(pathname, &info)) {
    errno = ENOENT;
    return -1;
  }
  if (info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) {
    memset(statbuf, 0, sizeof(*statbuf));
    statbuf->st_mode = S_IFLNK | S_IRWXU | S_IRWXG | S_IRWXO;
    statbuf->st_size = 0;

    t = ((stat_u64)info.ftLastAccessTime.dwHighDateTime << 32) |
        info.ftLastAccessTime.dwLowDateTime;
    statbuf->st_atim.tv_sec =
        (time_t)((t - (((stat_u64)116444736UL) * 1000000000UL)) /
                 ((stat_u64)10000000UL));
    statbuf->st_atim.tv_nsec = 0L;

    t = ((stat_u64)info.ftLastWriteTime.dwHighDateTime << 32) |
        info.ftLastWriteTime.dwLowDateTime;
    statbuf->st_mtim.tv_sec =
        (time_t)((t - (((stat_u64)116444736UL) * 1000000000UL)) /
                 ((stat_u64)10000000UL));
    statbuf->st_mtim.tv_nsec = 0L;

    t = ((stat_u64)info.ftCreationTime.dwHighDateTime << 32) |
        info.ftCreationTime.dwLowDateTime;
    statbuf->st_ctim.tv_sec =
        (time_t)((t - (((stat_u64)116444736UL) * 1000000000UL)) /
                 ((stat_u64)10000000UL));
    statbuf->st_ctim.tv_nsec = 0L;

    statbuf->st_dev = 0;
    statbuf->st_ino = 0;
    statbuf->st_nlink = 1;
    statbuf->st_uid = 0;
    statbuf->st_gid = 0;
    statbuf->st_rdev = 0;
    populate_posix_stat_extras(statbuf, INVALID_HANDLE_VALUE);
    return 0;
  }
  return posix_stat(pathname, statbuf);
}

/**
 * @brief Creates a filesystem node.
 * @return 0 on success, -1 on failure with errno set.
 */
int mknod(const char *pathname, mode_t mode, dev_t dev) {
  HANDLE hFile;
  (void)dev;

  if (pathname == NULL) {
    errno = EINVAL;
    return -1;
  }
  if (S_ISDIR(mode)) {
    return _mkdir(pathname);
  }
  if (S_ISCHR(mode) || S_ISBLK(mode) || S_ISFIFO(mode) || S_ISSOCK(mode)) {
    errno = EINVAL;
    return -1;
  }
  hFile = (HANDLE)g_stat_create_file(pathname, GENERIC_WRITE, 0, CREATE_NEW,
                                     FILE_ATTRIBUTE_NORMAL);
  if (hFile == INVALID_HANDLE_VALUE) {
    if (GetLastError() == ERROR_FILE_EXISTS) {
      errno = EEXIST;
    } else {
      errno = EINVAL;
    }
    return -1;
  }
  CloseHandle(hFile);
  return 0;
}

/**
 * @brief Creates a directory relative to a directory file descriptor.
 * @return 0 on success, -1 on failure with errno set.
 */
int mkdirat(int dirfd, const char *pathname, mode_t mode) {
  char path_buf[4096];
  auto_win_msvc_error_t rc;
  (void)mode;
  rc = posix_stat_resolve_at_path(dirfd, pathname, path_buf, sizeof(path_buf));
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }
  return _mkdir(path_buf);
}

/**
 * @brief Creates a FIFO special file.
 * @return 0 on success, -1 on failure with errno set.
 */
int mkfifo(const char *pathname, mode_t mode) {
  return mkfifoat(AT_FDCWD, pathname, mode);
}

/**
 * @brief Creates a FIFO special file relative to a directory file descriptor.
 * @return 0 on success, -1 on failure with errno set.
 */
int mkfifoat(int dirfd, const char *pathname, mode_t mode) {
  (void)dirfd;
  (void)pathname;
  (void)mode;
  errno = ENOSYS;
  return -1;
}

/**
 * @brief Creates a filesystem node relative to a directory file descriptor.
 * @return 0 on success, -1 on failure with errno set.
 */
int mknodat(int dirfd, const char *pathname, mode_t mode, dev_t dev) {
  char fullpath[MAX_PATH];
  auto_win_msvc_error_t rc;

  rc = posix_stat_resolve_at_path(dirfd, pathname, fullpath, sizeof(fullpath));
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }
  return mknod(fullpath, mode, dev);
}

/**
 * @brief Sets file timestamps relative to a directory file descriptor.
 * @return 0 on success, -1 on failure with errno set.
 */
int utimensat(int dirfd, const char *pathname, const struct timespec times[2],
              int flags) {
  HANDLE hFile;
  DWORD attrs;
  FILETIME atime, mtime;
  FILETIME *pAtime;
  FILETIME *pMtime;
  int omit_a;
  int omit_m;
  char fullpath[MAX_PATH];
  auto_win_msvc_error_t rc;

  attrs = FILE_FLAG_BACKUP_SEMANTICS;
  pAtime = NULL;
  pMtime = NULL;
  omit_a = 0;
  omit_m = 0;

  rc = posix_stat_resolve_at_path(dirfd, pathname, fullpath, sizeof(fullpath));
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }

  if (flags & AT_SYMLINK_NOFOLLOW) {
    attrs |= 0x00200000; /* FILE_FLAG_OPEN_REPARSE_POINT */
  }

  hFile = (HANDLE)g_stat_create_file(fullpath, FILE_WRITE_ATTRIBUTES,
                                     FILE_SHARE_READ | FILE_SHARE_WRITE |
                                         FILE_SHARE_DELETE,
                                     OPEN_EXISTING, attrs);
  if (hFile == INVALID_HANDLE_VALUE) {
    errno = ENOENT;
    return -1;
  }

  if (times != NULL) {
    rc = posix_stat_fill_filetime(&times[0], &atime, &omit_a);
    if (rc != AUTO_WIN_MSVC_SUCCESS) {
      CloseHandle(hFile);
      errno = auto_win_msvc_error_to_errno(rc);
      return -1;
    }
    if (!omit_a) {
      pAtime = &atime;
    }
    rc = posix_stat_fill_filetime(&times[1], &mtime, &omit_m);
    if (rc != AUTO_WIN_MSVC_SUCCESS) {
      CloseHandle(hFile);
      errno = auto_win_msvc_error_to_errno(rc);
      return -1;
    }
    if (!omit_m) {
      pMtime = &mtime;
    }
  } else {
    SYSTEMTIME st;
    GetSystemTime(&st);
    SystemTimeToFileTime(&st, &atime);
    pAtime = &atime;
    pMtime = &atime;
  }

  if (!g_stat_set_time(hFile, NULL, pAtime, pMtime)) {
    CloseHandle(hFile);
    errno = EACCES;
    return -1;
  }

  CloseHandle(hFile);
  return 0;
}

/**
 * @brief Sets and returns file mode creation mask with POSIX mode_t signature.
 * @param[in] cmask New file creation mode mask.
 * @return Previous file mode creation mask.
 */
mode_t posix_stat_umask(mode_t cmask) {
  static mode_t g_umask_extra_bits = 0;
  int crt_old = _umask(((int)cmask) & (_S_IREAD | _S_IWRITE));
  mode_t prev =
      ((mode_t)(crt_old & (_S_IREAD | _S_IWRITE))) | g_umask_extra_bits;
  g_umask_extra_bits = cmask & ((mode_t)0777 & ~(mode_t)(_S_IREAD | _S_IWRITE));
  return prev;
}

#else /* !_WIN32 */

#undef stat
#undef fstat
#undef lstat

#if !defined(__linux__)
/**
 * @brief Checks whether pathname matches an emulated virtual /proc entry on
 * non-Linux POSIX/DOS systems and populates statbuf.
 * @param[in] pathname Normalized file or directory path to inspect.
 * @param[out] statbuf Output stat structure populated when matched.
 * @param[out] out_matched Pointer receiving 1 on virtual path match, 0
 * otherwise.
 * @return AUTO_WIN_MSVC_SUCCESS when a virtual path matched, or
 * AUTO_WIN_MSVC_ERROR_NOT_FOUND when pathname is not virtual.
 */
static NO_DISCARD auto_win_msvc_error_t is_virtual_proc_stat_posix(
    const char *pathname, struct stat *statbuf, int *out_matched) {
  *out_matched = 0;
#if defined(AUTO_WIN_MSVC_MEGA_LIBRARY)
  if (strncmp(pathname, "/proc/", 6) == 0) {
    const char *sub = pathname + 6;
    const char *slash = strchr(sub, '/');
    int is_dir = (slash == NULL);
    memset(statbuf, 0, sizeof(*statbuf));
    statbuf->st_mode = (mode_t)((is_dir ? S_IFDIR : S_IFREG) | S_IRUSR |
                                S_IXUSR | S_IRGRP | S_IROTH);
    statbuf->st_nlink = 1;
#if defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
    statbuf->st_uid = 0;
    statbuf->st_gid = 0;
#else
    statbuf->st_uid = getuid();
    statbuf->st_gid = getgid();
#endif
#if !defined(__STRICT_ANSI__) && defined(_DARWIN_C_SOURCE)
    statbuf->st_blksize = 4096;
#endif
    *out_matched = 1;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
#else
  if (strcmp(pathname, "/proc") == 0 || strcmp(pathname, "/proc/") == 0 ||
      strncmp(pathname, "/proc/", 6) == 0) {
    const char *sub = pathname;
    int is_dir = 0;
    if (strncmp(pathname, "/proc/", 6) == 0) {
      sub = pathname + 6;
      if (sub[0] == '\0') {
        is_dir = 1;
      }
    } else {
      is_dir = 1;
    }
    if (!is_dir &&
        ((unsigned int)((unsigned char)sub[0] - (unsigned char)'0') <= 9U ||
         strncmp(sub, "self", 4) == 0)) {
      const char *slash = strchr(sub, '/');
      if (!slash || slash[1] == '\0') {
        is_dir = 1;
      }
    }
    memset(statbuf, 0, sizeof(*statbuf));
    statbuf->st_mode = (mode_t)((is_dir ? S_IFDIR : S_IFREG) | S_IRUSR |
                                S_IXUSR | S_IRGRP | S_IROTH);
    statbuf->st_nlink = 1;
#if defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
    statbuf->st_uid = 0;
    statbuf->st_gid = 0;
#else
    statbuf->st_uid = getuid();
    statbuf->st_gid = getgid();
#endif
#if !defined(__STRICT_ANSI__) && defined(_DARWIN_C_SOURCE)
    statbuf->st_blksize = 4096;
#endif
    *out_matched = 1;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
#endif
}
#endif /* !__linux__ */

#if defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/**
 * @brief Determines whether a DOS path denotes a root directory or `.` / `..`.
 * @param[in] p Path string to evaluate.
 * @param[out] out_is_dir Pointer receiving 1 if root/dot directory, 0
 * otherwise.
 * @return AUTO_WIN_MSVC_SUCCESS on valid path evaluation, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if p is NULL or empty.
 */
static NO_DISCARD auto_win_msvc_error_t
dos_is_root_or_dot_dir(const char *p, int *out_is_dir) {
  *out_is_dir = 0;
  if (!p || p[0] == '\0') {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  if (strcmp(p, ".") == 0 || strcmp(p, "..") == 0 || strcmp(p, "/") == 0 ||
      strcmp(p, "\\") == 0) {
    *out_is_dir = 1;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  if (((p[0] >= 'A' && p[0] <= 'Z') || (p[0] >= 'a' && p[0] <= 'z')) &&
      p[1] == ':') {
    p += 2;
    if (p[0] == '\0' || ((p[0] == '/' || p[0] == '\\') && p[1] == '\0')) {
      *out_is_dir = 1;
      return AUTO_WIN_MSVC_SUCCESS;
    }
  }
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Obtains native DOS file status with DOS 1.x fallback support.
 * @param[in] pathname File or directory path.
 * @param[out] st Output stat structure.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or AUTO_WIN_MSVC_ERROR_NOT_FOUND on
 * failure with errno set.
 */
static NO_DISCARD auto_win_msvc_error_t dos_native_stat(const char *pathname,
                                                        struct stat *st) {
  int is_root_dir = 0;
  auto_win_msvc_error_t rc;
  rc = dos_is_root_or_dot_dir(pathname, &is_root_dir);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = ENOENT;
    return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  }
  if (is_root_dir) {
    memset(st, 0, sizeof(*st));
    st->st_mode = S_IFDIR | 0777;
    st->st_nlink = 1;
    return AUTO_WIN_MSVC_SUCCESS;
  }
#if defined(__WATCOMC__)
  if (_osmajor < 2) {
    const char *p = pathname;
    FILE *fp;
    if (((p[0] >= 'A' && p[0] <= 'Z') || (p[0] >= 'a' && p[0] <= 'z')) &&
        p[1] == ':') {
      p += 2;
    }
    while (p[0] == '/' || p[0] == '\\') {
      p++;
    }
    if (p[0] == '.' && (p[1] == '/' || p[1] == '\\')) {
      p += 2;
      while (p[0] == '/' || p[0] == '\\') {
        p++;
      }
    }
    if (p[0] == '\0' || strchr(p, '/') != NULL || strchr(p, '\\') != NULL) {
      errno = ENOENT;
      return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
    }
#if defined(_MSC_VER)
    fp = NULL;
    if (fopen_s(&fp, p, "rb") != 0) {
      fp = NULL;
    }
#else
    fp = fopen(p, "rb");
#endif
    if (!fp) {
      errno = ENOENT;
      return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
    }
    memset(st, 0, sizeof(*st));
    if (fseek(fp, 0L, SEEK_END) == 0) {
      long sz = ftell(fp);
      if (sz > 0L) {
        st->st_size = (off_t)sz;
      }
    }
    fclose(fp);
    st->st_mode = S_IFREG | 0666;
    st->st_nlink = 1;
    return AUTO_WIN_MSVC_SUCCESS;
  }
#endif
  if ((stat)(pathname, st) != 0) {
    return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  }
  return AUTO_WIN_MSVC_SUCCESS;
}

static void dos_copy_raw_to_posix_stat(struct posix_stat *dst,
                                       const struct stat *src) {
  memset(dst, 0, sizeof(*dst));
  dst->st_dev = src->st_dev;
  dst->st_ino = src->st_ino;
  dst->st_mode = src->st_mode;
  dst->st_nlink = src->st_nlink;
  dst->st_uid = src->st_uid;
  dst->st_gid = (gid_t)src->st_gid;
  dst->st_rdev = src->st_rdev;
  dst->st_size = src->st_size;
  dst->st_atime = src->st_atime;
  dst->st_mtime = src->st_mtime;
  dst->st_ctime = src->st_ctime;
#if defined(__WATCOMC__)
  dst->st_btime = src->st_btime;
  dst->st_attr = src->st_attr;
  dst->st_archivedID = src->st_archivedID;
  dst->st_updatedID = src->st_updatedID;
  dst->st_inheritedRightsMask = src->st_inheritedRightsMask;
  dst->st_originatingNameSpace = src->st_originatingNameSpace;
#endif
  dst->st_blksize = (blksize_t)4096;
  dst->st_blocks =
      (blkcnt_t)((src->st_size > 0) ? ((src->st_size + 511) / 512) : 0);
  dst->st_atim.tv_sec = src->st_atime;
  dst->st_atim.tv_nsec = 0L;
  dst->st_mtim.tv_sec = src->st_mtime;
  dst->st_mtim.tv_nsec = 0L;
  dst->st_ctim.tv_sec = src->st_ctime;
  dst->st_ctim.tv_nsec = 0L;
#if defined(__WATCOMC__)
  dst->st_birthtim.tv_sec =
      (src->st_btime != 0) ? src->st_btime : src->st_ctime;
#else
  dst->st_birthtim.tv_sec = src->st_ctime;
#endif
  dst->st_birthtim.tv_nsec = 0L;
}
#endif

#if defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)

/**
 * @brief Obtains file status on DOS.
 * @param[in] pathname Path to file or directory.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_stat(const char *pathname, struct posix_stat *statbuf) {
  struct stat raw_st;
  int is_virt = 0;
  auto_win_msvc_error_t rc;
  if (pathname == NULL || statbuf == NULL) {
    errno = EINVAL;
    return -1;
  }
  while (pathname[0] == '/' && pathname[1] == '/') {
    pathname++;
  }
  rc = is_virtual_proc_stat_posix(pathname, &raw_st, &is_virt);
  if (rc == AUTO_WIN_MSVC_SUCCESS) {
    dos_copy_raw_to_posix_stat(statbuf, &raw_st);
    return 1 - is_virt;
  }
  rc = dos_native_stat(pathname, &raw_st);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }
  dos_copy_raw_to_posix_stat(statbuf, &raw_st);
  return 0;
}

/**
 * @brief Addressable function-pointer target for POSIX stat(pathname, statbuf)
 * on DOS.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_stat_func(const char *pathname, struct posix_stat *statbuf) {
  return posix_stat(pathname, statbuf);
}

/**
 * @brief Obtains file status without following symbolic links on DOS.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_lstat(const char *pathname, struct posix_stat *statbuf) {
  return posix_stat(pathname, statbuf);
}

/**
 * @brief Obtains file status by open file descriptor on DOS.
 * @param[in] fd Open file descriptor.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_fstat(int fd, struct posix_stat *statbuf) {
  struct stat raw_st;
  if (statbuf == NULL) {
    errno = EINVAL;
    return -1;
  }
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
#if defined(__WATCOMC__)
  if (_osmajor < 2) {
    off_t cur_pos = lseek(fd, (off_t)0, SEEK_CUR);
    memset(statbuf, 0, sizeof(*statbuf));
    statbuf->st_mode = (mode_t)(S_IFREG | S_IRUSR | S_IWUSR);
    statbuf->st_nlink = 1;
    statbuf->st_blksize = (blksize_t)4096;
    if (cur_pos >= (off_t)0) {
      off_t end_pos = lseek(fd, (off_t)0, SEEK_END);
      off_t restore_pos;
      if (end_pos > (off_t)0) {
        statbuf->st_size = end_pos;
        statbuf->st_blocks = (blkcnt_t)((end_pos + (off_t)511) / (off_t)512);
      }
      restore_pos = lseek(fd, cur_pos, SEEK_SET);
      if (restore_pos < (off_t)0) {
        return -1;
      }
    }
    return 0;
  }
#endif
  memset(&raw_st, 0, sizeof(raw_st));
  if ((fstat)(fd, &raw_st) != 0) {
    return -1;
  }
  dos_copy_raw_to_posix_stat(statbuf, &raw_st);
  statbuf->st_mode = (mode_t)(statbuf->st_mode | S_IWUSR);
  return 0;
}

#else

/**
 * @brief Obtains file status, supporting virtual /proc paths on non-Linux
 * POSIX systems.
 * @param[in] pathname Path to file or directory.
 * @param[out] statbuf Structure receiving file status.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_stat(const char *pathname, struct stat *statbuf) {
#if !defined(__linux__)
  int is_virt = 0;
  auto_win_msvc_error_t vrc;
#endif
#ifndef AUTO_WIN_MSVC_MEGA_LIBRARY
  if (pathname == NULL || statbuf == NULL) {
    errno = EINVAL;
    return -1;
  }
  while (pathname[0] == '/' && pathname[1] == '/') {
    pathname++;
  }
#endif
#if !defined(__linux__)
  vrc = is_virtual_proc_stat_posix(pathname, statbuf, &is_virt);
  if (vrc == AUTO_WIN_MSVC_SUCCESS) {
    return 1 - is_virt;
  }
#endif
  return stat(pathname, statbuf);
}

/**
 * @brief Addressable function-pointer target for POSIX stat(pathname, statbuf).
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_stat_func(const char *pathname, struct stat *statbuf) {
  return posix_stat(pathname, statbuf);
}

/**
 * @brief Obtains file status by open file descriptor.
 */
int posix_fstat(int fd, struct stat *statbuf) {
  if (statbuf == NULL) {
    errno = EINVAL;
    return -1;
  }
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  return fstat(fd, statbuf);
}

/**
 * @brief Obtains file status without following symbolic links, supporting
 * virtual /proc paths on non-Linux POSIX systems.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_lstat(const char *pathname, struct stat *statbuf) {
#ifndef AUTO_WIN_MSVC_MEGA_LIBRARY
#if !defined(__linux__)
  int is_virt = 0;
  auto_win_msvc_error_t vrc;
#endif
  if (pathname == NULL || statbuf == NULL) {
    errno = EINVAL;
    return -1;
  }
  while (pathname[0] == '/' && pathname[1] == '/') {
    pathname++;
  }
#if !defined(__linux__)
  vrc = is_virtual_proc_stat_posix(pathname, statbuf, &is_virt);
  if (vrc == AUTO_WIN_MSVC_SUCCESS) {
    return 1 - is_virt;
  }
#endif
#endif
  return lstat(pathname, statbuf);
}

#endif

#if defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)

/**
 * @brief DOS-1.x/2.x-safe chmod wrapper.
 * @param[in] pathname Path to file or directory.
 * @param[in] mode Target POSIX permission bits.
 * @return 0 on success, -1 on failure with errno set.
 */
int posix_dos_chmod(const char *pathname, mode_t mode) {
  if (!pathname) {
    errno = EINVAL;
    return -1;
  }
#if defined(__WATCOMC__)
  if (_osmajor < 2) {
    struct stat st;
    auto_win_msvc_error_t rc = dos_native_stat(pathname, &st);
    if (rc != AUTO_WIN_MSVC_SUCCESS) {
      return -1;
    }
    (void)mode;
    return 0;
  }
#endif
#undef chmod
  return chmod(pathname, mode);
}

/** @brief Change permissions of a file descriptor on DOS. */
int fchmod(int fd, mode_t mode) {
  (void)mode;
  if (fd < 0 || fd >= 256) {
    errno = EBADF;
    return -1;
  }
  return 0;
}

/** @brief Change permissions of a file relative to a directory fd on DOS. */
int fchmodat(int dirfd, const char *pathname, mode_t mode, int flags) {
  (void)flags;
  if ((dirfd != AT_FDCWD && (dirfd < 0 || dirfd >= 256)) || !pathname) {
    errno = EBADF;
    return -1;
  }
  return posix_dos_chmod(pathname, mode);
}

/** @brief Obtain file status relative to a directory fd on DOS. */
int fstatat(int dirfd, const char *pathname, struct posix_stat *statbuf,
            int flags) {
  (void)flags;
  if ((dirfd != AT_FDCWD && (dirfd < 0 || dirfd >= 256)) || !pathname ||
      !statbuf) {
    errno = EBADF;
    return -1;
  }
  return posix_stat(pathname, statbuf);
}

/** @brief Set file timestamps by file descriptor on DOS. */
int futimens(int fd, const struct timespec times[2]) {
  (void)times;
  if (fd < 0 || fd >= 256) {
    errno = EBADF;
    return -1;
  }
  return 0;
}

/** @brief Set file timestamps relative to a directory fd on DOS. */
int utimensat(int dirfd, const char *pathname, const struct timespec times[2],
              int flags) {
  struct posix_stat st;
  (void)times;
  (void)flags;
  if ((dirfd != AT_FDCWD && (dirfd < 0 || dirfd >= 256)) || !pathname) {
    errno = EBADF;
    return -1;
  }
  if (posix_stat(pathname, &st) != 0) {
    return -1;
  }
  return 0;
}

/** @brief Create a filesystem node stub on DOS. */
int mknod(const char *pathname, mode_t mode, dev_t dev) {
  (void)pathname;
  (void)mode;
  (void)dev;
  errno = EPERM;
  return -1;
}

/** @brief Create a filesystem node relative to a directory fd on DOS. */
int mknodat(int dirfd, const char *pathname, mode_t mode, dev_t dev) {
  if ((dirfd != AT_FDCWD && (dirfd < 0 || dirfd >= 256)) || !pathname) {
    errno = EBADF;
    return -1;
  }
  return mknod(pathname, mode, dev);
}

/** @brief Create a directory relative to a directory fd on DOS. */
int mkdirat(int dirfd, const char *pathname, mode_t mode) {
  if ((dirfd != AT_FDCWD && (dirfd < 0 || dirfd >= 256)) || !pathname) {
    errno = EBADF;
    return -1;
  }
  return posix_dos_mkdir(pathname, mode);
}

/** @brief Create a FIFO relative to a directory fd on DOS. */
int mkfifoat(int dirfd, const char *pathname, mode_t mode) {
  (void)dirfd;
  (void)pathname;
  (void)mode;
  errno = ENOSYS;
  return -1;
}

#endif

#endif /* _WIN32 */

#if !defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) &&   \
    !defined(__NetBSD__)
/**
 * @brief Set file flags by path.
 * @return 0 on success, -1 on NULL path.
 */
int chflags(const char *path, unsigned long flags) {
  (void)flags;
  if (path == NULL) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}

/**
 * @brief Set file flags on symbolic link or file by path.
 * @return 0 on success, -1 on NULL path.
 */
int lchflags(const char *path, unsigned long flags) {
  return chflags(path, flags);
}

/**
 * @brief Set file flags by file descriptor.
 * @return 0 on success, -1 on invalid fd.
 */
int fchflags(int fd, unsigned long flags) {
  (void)flags;
  if (fd < 0) {
    errno = EBADF;
    return -1;
  }
  return 0;
}
#endif

/* Prevent empty translation unit on ISO C compilers */
/** @brief Typedef make_iso_compilers_happy_tu_posix_stat. */
typedef int make_iso_compilers_happy_tu_posix_stat;
