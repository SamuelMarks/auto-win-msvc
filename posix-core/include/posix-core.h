/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-core.h> */
/* posix-core.h - Strict C89 Header */
#ifndef POSIX_CORE_H
#define POSIX_CORE_H

/**
 * @file posix-core.h
 * @brief POSIX core standard polyfills and utilities.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-core.h>`).
 */

#if defined(POSIX_CORE_LINKED) ||                                              \
    defined(AUTO_WIN_MSVC_EXPORT_LIB_STATIC_DEFINE) ||                         \
    defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(AUTO_WIN_MSVC_BUILD) ||     \
    defined(auto_win_msvc_export_lib_EXPORTS) ||                               \
    defined(posix_core_BUILD_DLL) || defined(posix_core_SHARED)
/** @brief Indicates the posix-core runtime library is linked into this target.
 */
#define POSIX_CORE_HAS_RUNTIME 1
#endif

#if !defined(_WIN32) && !defined(_MSC_VER) && !defined(__APPLE__)
#ifndef _POSIX_C_SOURCE
/** @brief Macro _POSIX_C_SOURCE. */
#define _POSIX_C_SOURCE 200809L
#endif
#ifndef _XOPEN_SOURCE
/** @brief Macro _XOPEN_SOURCE. */
#define _XOPEN_SOURCE 700
#endif
#ifndef _DEFAULT_SOURCE
/** @brief Macro _DEFAULT_SOURCE. */
#define _DEFAULT_SOURCE 1
#endif
#endif

#if defined(_MSC_VER)
#ifndef _CRT_DECLARE_NONSTDC_NAMES
/** @brief Expose standard unprefixed POSIX/Unix names in UCRT under /std:c11.
 */
#define _CRT_DECLARE_NONSTDC_NAMES 1
#endif
#ifndef _CRT_NONSTDC_NO_DEPRECATE
/** @brief Suppress MSVC deprecation warnings for POSIX/Unix names. */
#define _CRT_NONSTDC_NO_DEPRECATE 1
#endif
#endif

/* clang-format off */
#include <stdarg.h>
#include <stddef.h>
#include <stdlib.h>
#include <errno.h>
#ifndef EOPNOTSUPP
/** @brief Macro EOPNOTSUPP. */
#define EOPNOTSUPP 95
#endif
#ifndef ENOTSUP
/** @brief Macro ENOTSUP. */
#define ENOTSUP EOPNOTSUPP
#endif
#ifndef ELOOP
/** @brief Macro ELOOP. */
#define ELOOP 40
#endif
#ifndef EOVERFLOW
/** @brief Macro EOVERFLOW. */
#define EOVERFLOW 75
#endif
#ifndef ETXTBSY
/** @brief Macro ETXTBSY. */
#define ETXTBSY 26
#endif
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <locale.h>
#include <setjmp.h>

#if defined(_WIN32) && !defined(__CYGWIN__)
#if defined(_MSC_VER) && _MSC_VER >= 1900
#include <../ucrt/io.h>
#else
#include <io.h>
#endif
#include <direct.h>
#include <fcntl.h>
#include <process.h>
#include <share.h>
#include <sys/stat.h>
#elif defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
#if defined(__WATCOMC__)
#include <../h/sys/types.h>
#include <../h/sys/stat.h>
#include <../h/io.h>
#include <malloc.h>
#undef gid_t
#define gid_t uid_t
#endif
#include <direct.h>
#include <fcntl.h>
#if defined(_MSC_VER) && _MSC_VER >= 1900
#include <../ucrt/io.h>
#elif !defined(__WATCOMC__)
#include <io.h>
#endif
#include <process.h>
#include <share.h>
#include <stdint.h>
#include <sys/stat.h>
#include <sys/types.h>
#if !defined(_MSC_VER) && !defined(__WATCOMC__)
#include <unistd.h>
#endif
#else
#include <fcntl.h>
#include <stdint.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#if !defined(_MSC_VER)
#include <unistd.h>
#endif
#endif
#include "auto-win-msvc-error.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes and validates the posix-core module.
 * @param[out] out_status Pointer to an integer that receives the initialized
 * status.
 * @return POSIX_CORE_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t posix_core_init(int *out_status);

#ifndef NUM_FORMAT_CAST
#if defined(_MSC_VER)
#define NUM_FORMAT_CAST __int64
#else
/** @brief Macro NUM_FORMAT_CAST. */
#define NUM_FORMAT_CAST long
#endif
#endif

#ifndef NUM_FORMAT
#if defined(_MSC_VER)
#define NUM_FORMAT "%I64d"
#else
/** @brief Macro NUM_FORMAT. */
#define NUM_FORMAT "%ld"
#endif
#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
#if defined(_MSC_VER)
#ifndef EACCES
#define EACCES 13
#endif

#ifndef EISDIR
#define EISDIR 21
#endif

#ifndef ECONNRESET
#define ECONNRESET 108
#endif
#ifndef EINPROGRESS
#define EINPROGRESS 112
#endif
#ifndef EALREADY
#define EALREADY 103
#endif
#ifndef EWOULDBLOCK
#define EWOULDBLOCK 140
#endif

#ifndef ENOTSOCK
#define ENOTSOCK 128
#endif
#ifndef EMSGSIZE
#define EMSGSIZE 115
#endif
#ifndef EADDRINUSE
#define EADDRINUSE 100
#endif
#ifndef EADDRNOTAVAIL
#define EADDRNOTAVAIL 101
#endif
#ifndef ECONNABORTED
#define ECONNABORTED 106
#endif
#ifndef ECONNREFUSED
#define ECONNREFUSED 107
#endif

#ifndef _SSIZE_T_DEFINED
#ifdef _WIN64
typedef __int64 ssize_t;
#else
typedef int ssize_t;
#endif
#endif

#ifndef _PID_T_DEFINED
#define _PID_T_DEFINED
typedef int pid_t;
#endif

#if !defined(_MODE_T_DEFINED) && !defined(_MODE_T_DEFINED_) &&                 \
    !defined(_MODE_T_)
#define _MODE_T_DEFINED
#define _MODE_T_DEFINED_
#define _MODE_T_
typedef unsigned int mode_t;
#endif

#if !defined(_AWM_POSIX_OFF_T_DEFINED)
#define _AWM_POSIX_OFF_T_DEFINED 1
typedef __int64 posix_off_t;
#ifndef _OFF_T_DEFINED
#define _OFF_T_DEFINED
typedef long _off_t;
typedef posix_off_t off_t;
#else
#undef off_t
#define off_t posix_off_t
#endif
#endif

#ifndef _USECONDS_T_DEFINED
#define _USECONDS_T_DEFINED
typedef unsigned int useconds_t;
#endif

#ifndef _UID_T_DEFINED
#define _UID_T_DEFINED
typedef unsigned int uid_t;
#endif
#ifndef _GID_T_DEFINED
#define _GID_T_DEFINED
typedef unsigned int gid_t;
#endif
#endif /* _MSC_VER */
#if (defined(__MINGW32__) || defined(__MINGW64__)) && !defined(_MSC_VER)
#ifndef _UID_T_DEFINED
#define _UID_T_DEFINED
typedef unsigned int uid_t;
#endif
#ifndef _GID_T_DEFINED
#define _GID_T_DEFINED
typedef unsigned int gid_t;
#endif
#endif

__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
#endif

#if (defined(_WIN32) && !defined(__CYGWIN__)) || defined(__DOS__) ||           \
    defined(__MSDOS__) || defined(__WATCOMC__)
#ifndef STDIN_FILENO
#define STDIN_FILENO 0
#endif
#else
#ifndef STDIN_FILENO
/** @brief Macro STDIN_FILENO. */
#define STDIN_FILENO STDIN_FILENO
#endif
#endif
#if (defined(_WIN32) && !defined(__CYGWIN__)) || defined(__DOS__) ||           \
    defined(__MSDOS__) || defined(__WATCOMC__)
#ifndef STDOUT_FILENO
#define STDOUT_FILENO 1
#endif
#else
#ifndef STDOUT_FILENO
/** @brief Macro STDOUT_FILENO. */
#define STDOUT_FILENO STDOUT_FILENO
#endif
#endif
#if (defined(_WIN32) && !defined(__CYGWIN__)) || defined(__DOS__) ||           \
    defined(__MSDOS__) || defined(__WATCOMC__)
#ifndef STDERR_FILENO
#define STDERR_FILENO 2
#endif
#else
#ifndef STDERR_FILENO
/** @brief Macro STDERR_FILENO. */
#define STDERR_FILENO STDERR_FILENO
#endif
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef O_RDONLY
#define O_RDONLY _O_RDONLY
#endif
#else
#ifndef O_RDONLY
/** @brief Macro O_RDONLY. */
#define O_RDONLY O_RDONLY
#endif
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef O_WRONLY
#define O_WRONLY _O_WRONLY
#endif
#else
#ifndef O_WRONLY
/** @brief Macro O_WRONLY. */
#define O_WRONLY O_WRONLY
#endif
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef O_RDWR
#define O_RDWR _O_RDWR
#endif
#else
#ifndef O_RDWR
/** @brief Macro O_RDWR. */
#define O_RDWR O_RDWR
#endif
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef O_APPEND
#define O_APPEND _O_APPEND
#endif
#else
#ifndef O_APPEND
/** @brief Macro O_APPEND. */
#define O_APPEND O_APPEND
#endif
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef O_CREAT
#define O_CREAT _O_CREAT
#endif
#else
#ifndef O_CREAT
/** @brief Macro O_CREAT. */
#define O_CREAT O_CREAT
#endif
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef O_TRUNC
#define O_TRUNC _O_TRUNC
#endif
#else
#ifndef O_TRUNC
/** @brief Macro O_TRUNC. */
#define O_TRUNC O_TRUNC
#endif
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef O_EXCL
#define O_EXCL _O_EXCL
#endif
#else
#ifndef O_EXCL
/** @brief Macro O_EXCL. */
#define O_EXCL O_EXCL
#endif
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef O_TEXT
#define O_TEXT _O_TEXT
#endif
#else
#ifndef O_TEXT
/** @brief Macro O_TEXT. */
#define O_TEXT 0
#endif
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef O_BINARY
#define O_BINARY _O_BINARY
#endif
#else
#ifndef O_BINARY
/** @brief Macro O_BINARY. */
#define O_BINARY 0
#endif
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef O_CLOEXEC
#define O_CLOEXEC _O_NOINHERIT
#endif
#elif defined(__WATCOMC__) || defined(__DOS__) || defined(__MSDOS__)
#ifndef O_CLOEXEC
#define O_CLOEXEC 0
#endif
#else
#ifndef O_CLOEXEC
/** @brief Macro O_CLOEXEC. */
#define O_CLOEXEC O_CLOEXEC
#endif
#endif

#ifndef O_ACCMODE
/** @brief File access mode bitmask (O_RDONLY | O_WRONLY | O_RDWR). */
#define O_ACCMODE 3
#endif
#ifndef O_NOATIME
/** @brief Do not update file last access timestamp on read (stub when
 * unsupported). */
#define O_NOATIME 0
#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef O_NONBLOCK
#define O_NONBLOCK 0x4000
#endif
#ifndef F_DUPFD
#define F_DUPFD 0
#endif
#ifndef F_DUPFD_CLOEXEC
#define F_DUPFD_CLOEXEC 67
#endif
#ifndef FD_CLOEXEC
#define FD_CLOEXEC 1
#endif
#ifndef F_GETFD
#define F_GETFD 1
#endif
#ifndef F_SETFD
#define F_SETFD 2
#endif
#ifndef F_GETFL
#define F_GETFL 3
#endif
#ifndef F_SETFL
#define F_SETFL 4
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
/** @brief flock structure */
struct flock {
  short l_type;
  short l_whence;
  off_t l_start;
  off_t l_len;
  pid_t l_pid;
};
#endif
#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef F_OK
#define F_OK 0
#endif
#ifndef X_OK
#define X_OK 0
#endif
#ifndef W_OK
#define W_OK 2
#endif
#ifndef R_OK
#define R_OK 4
#endif
#else
#ifndef F_OK
/** @brief Macro F_OK. */
#define F_OK 0
#endif
#ifndef X_OK
/** @brief Macro X_OK. */
#define X_OK 1
#endif
#ifndef W_OK
/** @brief Macro W_OK. */
#define W_OK 2
#endif
#ifndef R_OK
/** @brief Macro R_OK. */
#define R_OK 4
#endif
#endif

/* NUM_FORMAT macro for cross-platform printf of 64-bit integers */

/* Functions */
/** @brief Open file descriptor with POSIX semantics. */
int posix_open(const char *pathname, int flags, ...);

/** @brief open */
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifdef POSIX_CORE_HAS_RUNTIME
/**
 * @brief Opens a file in binary mode on Windows forwarding safely to
 * posix_open without reading missing variadic mode arguments on 2-arg O_CREAT.
 * @param[in] filename Null-terminated path to open.
 * @param[in] oflag Open access and creation flags.
 * @return Non-negative file descriptor on success, or -1 on error.
 */
static __inline int posix_core_open(const char *filename, int oflag, ...) {
  return posix_open(filename, oflag | _O_BINARY, (_S_IREAD | _S_IWRITE));
}
#ifndef open
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#define open posix_core_open
#endif
#endif
#else
#ifndef open
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#define open _open
#endif
#endif
#endif
#elif (defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&      \
    !defined(_WIN32)
#ifdef POSIX_CORE_HAS_RUNTIME
#ifndef open
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#define open posix_open
#endif
#endif
#endif
#elif (defined(__APPLE__) || defined(AUTO_WIN_MSVC_EMULATE_PROCFS)) &&         \
    (defined(BB_VER) || defined(AUTO_WIN_MSVC_EMULATE_PROCFS)) &&              \
    defined(POSIX_CORE_HAS_RUNTIME) &&                                         \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS)
#ifndef open
#define open posix_open
#endif
#else
/* open */
#endif
/** @brief close */
#if !defined(_WIN32)
#undef posix_close
#define posix_close awm_posix_close
#endif
/* ABI_INCOMPATIBLE(LLP64_WIDTH): posix_close accepts intptr_t fd so raw 64-bit
 * Win64 SOCKET/HANDLE descriptors can be passed to posix_close directly. */
/**
 * @brief Function posix_close.
 * @param fd Parameter fd.
 * @return Resulting status or value.
 */
int posix_close(intptr_t fd);
#if defined(_WIN32) && !defined(__CYGWIN__)
/**
 * @brief Closes a POSIX file or socket descriptor (`int fildes` signature).
 * @param[in] fildes Open file or socket descriptor.
 * @return 0 on success, or -1 on error with errno set.
 */
static __inline int posix_win_close(int fildes) {
  return posix_close((intptr_t)fildes);
}
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef close
#ifdef POSIX_CORE_HAS_RUNTIME
#define close posix_win_close
#else
#define close _close
#endif
#endif
#elif (defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&      \
    !defined(_WIN32)
/**
 * @brief Closes a POSIX file descriptor on DOS (`int fildes` signature).
 * @param[in] fildes Open file descriptor.
 * @return 0 on success, or -1 on error with errno set.
 */
static __inline int posix_dos_close(int fildes) {
  return posix_close((intptr_t)fildes);
}
#ifdef POSIX_CORE_HAS_RUNTIME
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef close
#define close posix_dos_close
#endif
#endif
#endif

/* ABI_INCOMPATIBLE(LLP64_WIDTH): posix_read accepts intptr_t fd on Win64. */
/**
 * @brief read
 * @param fd Parameter fd.
 * @param buf Parameter buf.
 * @param count Parameter count.
 * @return Resulting status or value.
 */
ssize_t posix_read(intptr_t fd, void *buf, size_t count);
#if defined(_WIN32) && !defined(__CYGWIN__)
/**
 * @brief Reads up to nbyte bytes from a POSIX descriptor (`int fildes`
 * signature).
 * @param[in] fildes Open file or socket descriptor.
 * @param[out] buf Destination buffer.
 * @param[in] nbyte Maximum bytes to read.
 * @return Bytes read, 0 on EOF, or -1 on error.
 */
static __inline ssize_t posix_win_read(int fildes, void *buf, size_t nbyte) {
#ifdef POSIX_CORE_HAS_RUNTIME
  return posix_read((intptr_t)fildes, buf, nbyte);
#else
  return (ssize_t)_read(fildes, buf, (unsigned int)nbyte);
#endif
}
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef read
#define read posix_win_read
#endif
#elif (defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&      \
    !defined(_WIN32)
/**
 * @brief Reads up to nbyte bytes from a POSIX descriptor on DOS.
 * @param[in] fildes Open file descriptor.
 * @param[out] buf Destination buffer.
 * @param[in] nbyte Maximum bytes to read.
 * @return Bytes read, 0 on EOF, or -1 on error.
 */
static __inline ssize_t posix_dos_read(int fildes, void *buf, size_t nbyte) {
  return posix_read((intptr_t)fildes, buf, nbyte);
}
#ifdef POSIX_CORE_HAS_RUNTIME
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef read
#define read posix_dos_read
#endif
#endif
#endif

/* ABI_INCOMPATIBLE(LLP64_WIDTH): posix_write accepts intptr_t fd on Win64. */
/**
 * @brief write
 * @param fd Parameter fd.
 * @param buf Parameter buf.
 * @param count Parameter count.
 * @return Resulting status or value.
 */
ssize_t posix_write(intptr_t fd, const void *buf, size_t count);
#if defined(_WIN32) && !defined(__CYGWIN__)
/**
 * @brief Writes up to nbyte bytes to a POSIX descriptor (`int fildes`
 * signature).
 * @param[in] fildes Open file or socket descriptor.
 * @param[in] buf Source buffer.
 * @param[in] nbyte Maximum bytes to write.
 * @return Bytes written, or -1 on error.
 */
static __inline ssize_t posix_win_write(int fildes, const void *buf,
                                        size_t nbyte) {
#ifdef POSIX_CORE_HAS_RUNTIME
  return posix_write((intptr_t)fildes, buf, nbyte);
#else
  return (ssize_t)_write(fildes, buf, (unsigned int)nbyte);
#endif
}
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef write
#define write posix_win_write
#endif
#elif (defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&      \
    !defined(_WIN32)
/**
 * @brief Writes up to nbyte bytes to a POSIX descriptor on DOS.
 * @param[in] fildes Open file descriptor.
 * @param[in] buf Source buffer.
 * @param[in] nbyte Maximum bytes to write.
 * @return Bytes written, or -1 on error.
 */
static __inline ssize_t posix_dos_write(int fildes, const void *buf,
                                        size_t nbyte) {
  return posix_write((intptr_t)fildes, buf, nbyte);
}
#ifdef POSIX_CORE_HAS_RUNTIME
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef write
#define write posix_dos_write
#endif
#endif
#endif

/** @brief Open file descriptor with POSIX semantics. */
int posix_open(const char *pathname, int flags, ...);

/**
 * @brief Create a file with POSIX semantics.
 * @param[in] pathname Path to the file to create.
 * @param[in] mode Permissions for the new file.
 * @return File descriptor on success, -1 on failure.
 */
int posix_creat(const char *pathname, mode_t mode);
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef creat
#ifdef POSIX_CORE_HAS_RUNTIME
#define creat posix_creat
#else
#define creat _creat
#endif
#endif
#endif
#endif

/**
 * @brief lseek
 * @param fd Parameter fd.
 * @param offset Parameter offset.
 * @param whence Parameter whence.
 * @return Resulting status or value.
 */
off_t posix_lseek(int fd, off_t offset, int whence);
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef lseek
#ifdef POSIX_CORE_HAS_RUNTIME
#define lseek posix_lseek
#else
#define lseek _lseek
#endif
#endif
#endif
#elif (defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&      \
    !defined(_WIN32)
#ifdef POSIX_CORE_HAS_RUNTIME
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef lseek
#define lseek(fd, off, wh) posix_lseek((int)(fd), (off_t)(off), (wh))
#endif
#endif
#endif
#else
/* lseek */
#endif
/**
 * @brief dup
 * @param oldfd Parameter oldfd.
 * @return Resulting status or value.
 */
int posix_dup(int oldfd);
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef dup
#ifdef POSIX_CORE_HAS_RUNTIME
#define dup posix_dup
#else
#define dup _dup
#endif
#endif
#endif
#else
/* dup */
#endif
/**
 * @brief dup2
 * @param oldfd Parameter oldfd.
 * @param newfd Parameter newfd.
 * @return Resulting status or value.
 */
int posix_dup2(int oldfd, int newfd);
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef dup2
#ifdef POSIX_CORE_HAS_RUNTIME
#define dup2 posix_dup2
#else
#define dup2 _dup2
#endif
#endif
#endif
#else
/* dup2 */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef tell
#define tell _tell
#endif
#ifndef fsync
#define fsync fdatasync
#endif
#endif
#else
/* fsync */
#endif
/** @brief ftruncate */
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef ftruncate
/**
 * @brief Truncates or extends an open file descriptor to length bytes.
 * @param[in] fildes Open writable file descriptor.
 * @param[in] length Target file size in bytes.
 * @return 0 on success, or -1 on error with errno set.
 */
static __inline int ftruncate(int fildes, off_t length) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
  int err = _chsize_s(fildes, (__int64)length);
  if (err != 0) {
    errno = err;
    return -1;
  }
  return 0;
#else
  return _chsize(fildes, (long)length);
#endif
}
#endif
#else
/* ftruncate */
#endif
/** @brief access */
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef access
#define access _access
#endif
#endif
#else
/* access */
#endif
/** @brief rmdir */
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef rmdir
#define rmdir _rmdir
#endif
#endif
#else
/* rmdir */
#endif
/** @brief chdir */
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef chdir
#define chdir _chdir
#endif
#endif
#else
/* chdir */
#endif
/** @brief getcwd */
#if defined(_WIN32) && !defined(__CYGWIN__)
/* ABI_INCOMPATIBLE(SYMBOL_LINKAGE): static __inline + macro alias; unprefixed
 * getcwd resolves to UCRT int-sized getcwd in binary symbol lookups. */
/**
 * @brief Copies the current working directory pathname into buf.
 * @param[out] buf Destination character buffer.
 * @param[in] size Size of buf in bytes.
 * @return Pointer to buf on success, or NULL on error.
 */
static __inline char *posix_core_getcwd(char *buf, size_t size) {
  int max_len;
  if (size == 0U) {
    errno = EINVAL;
    return NULL;
  }
  max_len = (size > 2147483647U) ? 2147483647 : (int)size;
  return _getcwd(buf, max_len);
}
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef getcwd
#define getcwd posix_core_getcwd
#endif
#endif
#else
/* getcwd */
#endif
/** @brief unlink */
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef unlink
#define unlink _unlink
#endif
#endif
#else
/* unlink */
#endif
/** @brief execve */
#if defined(_WIN32) && !defined(__CYGWIN__)
int posix_execve(const char *pathname, char *const argv[], char *const envp[]);
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef execve
#ifdef POSIX_CORE_HAS_RUNTIME
#define execve posix_execve
#else
#define execve _execve
#endif
#endif
#else
/* execve */
#endif
/** @brief execv */
#if defined(_WIN32) && !defined(__CYGWIN__)
int posix_execv(const char *pathname, char *const argv[]);
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef execv
#ifdef POSIX_CORE_HAS_RUNTIME
#define execv posix_execv
#else
#define execv _execv
#endif
#endif
#else
/* execv */
#endif
/** @brief execvp */
#if defined(_WIN32) && !defined(__CYGWIN__)
int posix_execvp(const char *file, char *const argv[]);
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef execvp
#ifdef POSIX_CORE_HAS_RUNTIME
#define execvp posix_execvp
#else
#define execvp _execvp
#endif
#endif
#else
/* execvp */
#endif
/** @brief execl */
#if defined(_WIN32) && !defined(__CYGWIN__)
/**
 * @brief Executes a file path with variadic argument list returning POSIX int.
 * @param[in] pathname Path to executable file.
 * @param[in] arg0 First argument string (conventionally program name).
 * @return -1 on failure with errno set (does not return on process overlay).
 */
int posix_execl(const char *pathname, const char *arg0, ...);
/**
 * @brief Executes a file path with variadic argument list and environment.
 * @param[in] pathname Path to executable file.
 * @param[in] arg0 First argument string (conventionally program name).
 * @return -1 on failure with errno set (does not return on process overlay).
 */
int posix_execle(const char *pathname, const char *arg0, ...);
/**
 * @brief Executes a PATH-searched file with variadic argument list.
 * @param[in] file Executable filename or path.
 * @param[in] arg0 First argument string (conventionally program name).
 * @return -1 on failure with errno set (does not return on process overlay).
 */
int posix_execlp(const char *file, const char *arg0, ...);
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef execl
#define execl posix_execl
#endif
#ifndef execle
#define execle posix_execle
#endif
#ifndef execlp
#define execlp posix_execlp
#endif
#endif
#else
/* execl / execle / execlp */
#endif
/** @brief getpid */
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef getpid
#define getpid _getpid
#endif
#endif
#else
/* getpid */
#endif
/** @brief sleep */
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Sleeps for the specified number of seconds. */
static __inline unsigned int posix_core_sleep(unsigned int seconds) {
  Sleep(seconds * 1000);
  return 0;
}
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef sleep
#define sleep posix_core_sleep
#endif
#else
/**
 * @brief Sleeps for the specified number of seconds.
 * @param seconds Number of seconds to sleep.
 * @return Zero on completion.
 */
static __inline unsigned int sleep(unsigned int seconds) {
  return posix_core_sleep(seconds);
}
#endif
#else
/* sleep */
#endif
/** @brief usleep */
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Sleeps for the specified number of microseconds. */
static __inline int posix_core_usleep(unsigned int usec) {
  Sleep(usec / 1000);
  return 0;
}
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef usleep
#define usleep posix_core_usleep
#endif
#else
/**
 * @brief Sleeps for the specified number of microseconds.
 * @param usec Number of microseconds to sleep.
 * @return Zero on completion.
 */
static __inline int usleep(unsigned int usec) {
  return posix_core_usleep(usec);
}
#endif
#else
/* usleep */
#endif
/** @brief isatty */
#if defined(_WIN32) && !defined(__CYGWIN__)
/* ABI_INCOMPATIBLE(LLP64_WIDTH): posix_isatty accepts intptr_t fd on Win64. */
/** @brief Check if file descriptor is a tty. */
extern int posix_isatty(intptr_t fd);
/**
 * @brief Tests whether fildes refers to a terminal (`int fildes` signature).
 * @param[in] fildes Open file descriptor.
 * @return 1 if terminal, 0 otherwise.
 */
static __inline int posix_win_isatty(int fildes) {
#ifdef POSIX_CORE_HAS_RUNTIME
  return posix_isatty((intptr_t)fildes);
#else
  return _isatty(fildes);
#endif
}
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef isatty
#define isatty posix_win_isatty
#endif
#endif
#elif (defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&      \
    !defined(_WIN32)
/** @brief Check if file descriptor is an interactive DOS console tty. */
extern int posix_isatty(intptr_t fd);
/**
 * @brief Tests whether fildes refers to a DOS console terminal.
 * @param[in] fildes Open file descriptor.
 * @return 1 if terminal, 0 otherwise.
 */
static __inline int posix_dos_isatty(int fildes) {
  return posix_isatty((intptr_t)fildes);
}
#ifdef POSIX_CORE_HAS_RUNTIME
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef isatty
#define isatty posix_dos_isatty
#endif
#endif
#else
/* isatty */
#endif
/** @brief swab */
#if defined(_WIN32) && !defined(__CYGWIN__)
/**
 * @brief Copies nbytes from src to dest exchanging adjacent even and odd bytes.
 * @param[in] src Source byte buffer.
 * @param[out] dest Destination byte buffer.
 * @param[in] nbytes Number of bytes to exchange.
 */
static __inline void posix_core_swab(const void *src, void *dest,
                                     ssize_t nbytes) {
  if (nbytes > 1) {
    int count = (nbytes > (ssize_t)2147483646) ? 2147483646 : (int)nbytes;
    _swab((char *)(uintptr_t)src, (char *)dest, count);
  }
}
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef swab
#define swab posix_core_swab
#endif
#endif
#else
/* swab */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#undef fcntl
/** @brief fcntl */
int fcntl(int fildes, int cmd, ...);
#else
/* fcntl */
#endif
/** \brief Special value to indicate current working directory for at-functions.
 */
#ifndef AT_FDCWD
#if defined(__CYGWIN__) || defined(__APPLE__)
#define AT_FDCWD -2
#else
#define AT_FDCWD -100
#endif
#endif

/** \brief Flag to not follow symlinks for at-functions. */
#ifndef AT_SYMLINK_NOFOLLOW
#if defined(__CYGWIN__)
#define AT_SYMLINK_NOFOLLOW 2
#elif defined(__APPLE__)
#define AT_SYMLINK_NOFOLLOW 0x0020
#else
#define AT_SYMLINK_NOFOLLOW 0x100
#endif
#endif

/** \brief Flag to check effective user/group IDs for at-functions. */
#ifndef AT_EACCESS
#define AT_EACCESS 0x200
#endif

/** \brief Flag to remove directory instead of unlinking file for unlinkat. */
#ifndef AT_REMOVEDIR
#define AT_REMOVEDIR 0x200
#endif

/**
 * @brief Sets an environment variable.
 * @param[in] name Variable name.
 * @param[in] value Variable value.
 * @param[in] overwrite Flag whether to overwrite existing variable.
 * @return 0 on success, -1 on failure.
 */
int setenv(const char *name, const char *value, int overwrite);

/**
 * @brief Unsets an environment variable.
 * @param[in] name Variable name.
 * @return 0 on success, -1 on failure.
 */
int unsetenv(const char *name);

/**
 * @brief Clears the environment.
 * @return 0 on success, -1 on failure.
 */
int clearenv(void);

/**
 * @brief Duplicates at most n bytes of a string.
 * @param[in] s String to duplicate.
 * @param[in] n Maximum number of bytes to copy.
 * @return Pointer to newly allocated duplicate string, or NULL on error.
 */
char *strndup(const char *s, size_t n);

#if defined(__GNUC__) || defined(__clang__)
#define POSIX_CORE_PRINTF_FORMAT(fmt_idx, arg_idx)                             \
  __attribute__((format(printf, fmt_idx, arg_idx)))
#else
/**
 * @brief Macro POSIX_CORE_PRINTF_FORMAT.
 * @param fmt_idx Macro parameter fmt_idx.
 * @param arg_idx Macro parameter arg_idx.
 */
#define POSIX_CORE_PRINTF_FORMAT(fmt_idx, arg_idx)
#endif

/**
 * @brief Allocates and prints to a string buffer using va_list.
 * @param[out] strp Pointer to output string buffer.
 * @param[in] fmt Format string.
 * @param[in] ap Argument list.
 * @return Number of characters printed on success, -1 on error.
 */
int vasprintf(char **strp, const char *fmt, va_list ap)
    POSIX_CORE_PRINTF_FORMAT(2, 0);

/**
 * @brief Allocates and prints to a string buffer.
 * @param[out] strp Pointer to output string buffer.
 * @param[in] fmt Format string.
 * @return Number of characters printed on success, -1 on error.
 */
int asprintf(char **strp, const char *fmt, ...) POSIX_CORE_PRINTF_FORMAT(2, 3);

/**
 * @brief Prints formatted output to a file descriptor.
 * @param[in] fd File descriptor.
 * @param[in] fmt Format string.
 * @return Number of characters printed on success, -1 on error.
 */
int dprintf(int fd, const char *fmt, ...) POSIX_CORE_PRINTF_FORMAT(2, 3);

/**
 * @brief Gets the memory page size.
 * @return System page size in bytes.
 */
int getpagesize(void);

/**
 * @brief Resolves an absolute or canonical path.
 * @param[in] path Input pathname.
 * @param[out] resolved_path Buffer to store resolved path, or NULL to allocate.
 * @return Pointer to resolved path, or NULL on error.
 */
char *realpath(const char *path, char *resolved_path);

/**
 * @brief Changes working directory given an open directory file descriptor.
 * @param[in] fd Open directory file descriptor.
 * @return 0 on success, -1 on error.
 */
int fchdir(int fd);

/**
 * @brief Changes the root directory.
 * @param[in] path Pathname of the new root directory.
 * @return 0 on success, -1 on error.
 */
int chroot(const char *path);

/** \brief Flag to follow symlinks for linkat. */
#ifndef AT_SYMLINK_FOLLOW
#define AT_SYMLINK_FOLLOW 0x400
#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief openat */
int openat(int dirfd, const char *pathname, int flags, ...);
/** @brief unlinkat */
int unlinkat(int dirfd, const char *pathname, int flags);
/** @brief renameat */
int renameat(int olddirfd, const char *oldpath, int newdirfd,
             const char *newpath);
#else
/* openat */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief posix_fadvise */
int posix_fadvise(int fd, off_t offset, off_t len, int advice);
/**
 * @brief Function posix_fadvise.
 * @param fd Parameter fd.
 * @param offset Parameter offset.
 * @param len Parameter len.
 * @param advice Parameter advice.
 * @return Resulting status or value.
 */
#elif (defined(__APPLE__) || !defined(__linux__)) && !defined(__CYGWIN__) &&   \
    !defined(__EMSCRIPTEN__)
int posix_fadvise(int fd, off_t offset, off_t len, int advice);
#else
/* posix_fadvise */
#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief posix_fallocate */
int posix_fallocate(int fd, off_t offset, off_t len);
/**
 * @brief Function posix_fallocate.
 * @param fd Parameter fd.
 * @param offset Parameter offset.
 * @param len Parameter len.
 * @return Resulting status or value.
 */
#elif (defined(__APPLE__) || !defined(__linux__)) && !defined(__CYGWIN__) &&   \
    !defined(__EMSCRIPTEN__)
int posix_fallocate(int fd, off_t offset, off_t len);
#else
/* posix_fallocate */
#endif
/** @brief sync_file_range */
#ifndef SYNC_FILE_RANGE_WAIT_BEFORE
#define SYNC_FILE_RANGE_WAIT_BEFORE 1
#endif
#ifndef SYNC_FILE_RANGE_WRITE
/** @brief Macro SYNC_FILE_RANGE_WRITE. */
#define SYNC_FILE_RANGE_WRITE 2
#endif
#ifndef SYNC_FILE_RANGE_WAIT_AFTER
/** @brief Macro SYNC_FILE_RANGE_WAIT_AFTER. */
#define SYNC_FILE_RANGE_WAIT_AFTER 4
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** \brief sync_file_range function. */
int sync_file_range(intptr_t fd, off_t offset, off_t nbytes,
                    unsigned int flags);
#elif defined(__APPLE__) || !defined(__linux__)
/**
 * @brief Synchronizes a file segment with disk storage.
 * @param[in] fd File descriptor.
 * @param[in] offset Starting byte offset.
 * @param[in] nbytes Number of bytes to synchronize.
 * @param[in] flags Synchronization flags.
 * @return 0 on success, or -1 on error.
 */
int sync_file_range(int fd, off_t offset, off_t nbytes, unsigned int flags);
#else
#if !defined(_GNU_SOURCE)
extern int sync_file_range(int fd, off_t offset, off_t nbytes,
                           unsigned int flags);
#endif
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief alarm */
unsigned int alarm(unsigned int seconds);
#else
/* alarm */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief chown */
int chown(const char *pathname, uid_t owner, gid_t group);
#else
/* chown */
#endif
#ifndef _CS_PATH
/** @brief Macro _CS_PATH. */
#define _CS_PATH 1
#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief confstr */
size_t confstr(int name, char *buf, size_t len);
#else
/* confstr */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief crypt */
char *crypt(const char *key, const char *salt);
#else
/* crypt */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief encrypt */
void encrypt(char block[64], int edflag);
#else
/* encrypt */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief faccessat */
int faccessat(int dirfd, const char *pathname, int mode, int flags);
#else
/* faccessat */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief fchown */
int fchown(int fildes, uid_t owner, gid_t group);
#else
/* fchown */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief fchownat */
int fchownat(int dirfd, const char *pathname, uid_t owner, gid_t group,
             int flags);
#else
/* fchownat */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief Flushes modified file data to permanent storage. */
int fdatasync(int fd);
#elif defined(__APPLE__)
/** @brief Flushes modified file data to permanent storage. */
int fdatasync(int fd);
#else
/* fdatasync */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief fexecve */
int fexecve(int fd, char *const argv[], char *const envp[]);
/**
 * @brief Function fexecve.
 * @param fd Parameter fd.
 * @param argv Parameter argv.
 * @param envp Parameter envp.
 * @return Resulting status or value.
 */
#elif (defined(__APPLE__) || !defined(__linux__)) && !defined(__CYGWIN__) &&   \
    !defined(__EMSCRIPTEN__)
int fexecve(int fd, char *const argv[], char *const envp[]);
#else
/* fexecve */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief fork */
int fork(void);
#else
/* fork */
#endif
#ifndef _PC_LINK_MAX
/** @brief Macro _PC_LINK_MAX. */
#define _PC_LINK_MAX 1
/** @brief Macro _PC_MAX_CANON. */
#define _PC_MAX_CANON 2
/** @brief Macro _PC_MAX_INPUT. */
#define _PC_MAX_INPUT 3
/** @brief Macro _PC_NAME_MAX. */
#define _PC_NAME_MAX 4
/** @brief Macro _PC_PATH_MAX. */
#define _PC_PATH_MAX 5
/** @brief Macro _PC_PIPE_BUF. */
#define _PC_PIPE_BUF 6
/** @brief Macro _PC_CHOWN_RESTRICTED. */
#define _PC_CHOWN_RESTRICTED 7
/** @brief Macro _PC_NO_TRUNC. */
#define _PC_NO_TRUNC 8
/** @brief Macro _PC_VDISABLE. */
#define _PC_VDISABLE 9
#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief fpathconf */
long fpathconf(int fildes, int name);
#else
/* fpathconf */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief getegid */
gid_t getegid(void);
#else
/* getegid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief geteuid */
uid_t geteuid(void);
#else
/* geteuid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief getgid */
gid_t getgid(void);
#else
/* getgid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief getgroups */
int getgroups(int size, gid_t list[]);
#else
/* getgroups */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief setgroups */
int setgroups(size_t size, const gid_t *list);
#else
/* setgroups */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief gethostid */
long gethostid(void);
#else
/* gethostid */
#endif
/**
 * @brief gethostname
 * @return Resulting status or value.
 */
#if defined(_WIN32) && !defined(__CYGWIN__)
/* int gethostname(char *name, int len); */
#else
/* gethostname */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief getlogin */
char *getlogin(void);
#else
/* getlogin */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief getlogin_r */
int getlogin_r(char *buf, size_t bufsize);
#else
/* getlogin_r */
#endif
/** @brief getopt */
#if defined(_WIN32) && !defined(__CYGWIN__) && defined(_MSC_VER)
#if defined(posix_core_BUILD_DLL)
#define POSIX_CORE_DECL __declspec(dllexport)
#elif defined(AUTO_WIN_MSVC_MEGA_LIBRARY)
#define POSIX_CORE_DECL
#elif defined(posix_core_SHARED) || defined(BUILD_SHARED_LIBS)
#define POSIX_CORE_DECL __declspec(dllimport)
#else
#define POSIX_CORE_DECL
#endif

/** @brief Current option argument pointer. */
extern POSIX_CORE_DECL char *optarg;
/** @brief Index of next element to be processed in argv. */
extern POSIX_CORE_DECL int optind;
/** @brief Whether getopt prints error messages. */
extern POSIX_CORE_DECL int opterr;
/** @brief Last unknown option character. */
extern POSIX_CORE_DECL int optopt;
/** @brief Parse command-line options. */
POSIX_CORE_DECL int getopt(int argc, char *const argv[], const char *optstring);
#elif defined(_WIN32) && !defined(__CYGWIN__) && !defined(_MSC_VER)
extern char *optarg;
extern int optind;
extern int opterr;
extern int optopt;
int getopt(int argc, char *const argv[], const char *optstring);
#else
/* getopt */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief getsubopt */
int getsubopt(char **optionp, char *const *tokens, char **valuep);
#else
/* getsubopt */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief getpgid */
pid_t getpgid(pid_t pid);
#else
/* getpgid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief getpgrp */
pid_t getpgrp(void);
#else
/* getpgrp */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief getppid */
pid_t getppid(void);
#else
/* getppid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief getsid */
pid_t getsid(pid_t pid);
#else
/* getsid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief getuid */
uid_t getuid(void);
#else
/* getuid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief lchown */
int lchown(const char *pathname, uid_t owner, gid_t group);
#else
/* lchown */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief link */
int link(const char *oldpath, const char *newpath);
#else
/* link */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief linkat */
int linkat(int olddirfd, const char *oldpath, int newdirfd, const char *newpath,
           int flags);
#else
/* linkat */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief lockf */
int lockf(int fildes, int function, off_t size);
#else
/* lockf */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief pathconf */
long pathconf(const char *pathname, int name);
#else
/* pathconf */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief pause */
int pause(void);
#else
/* pause */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
#undef pipe
/** @brief pipe */
int pipe(int pipefd[2]);
#else
/* pipe */
#endif
/**
 * @brief pipe2
 * @param pipefd Parameter pipefd.
 * @param flags Parameter flags.
 */
int pipe2(int pipefd[2], int flags);
/* pipe2 */
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief pread */
ssize_t pread(int fildes, void *buf, size_t nbyte, off_t offset);
#else
/* pread */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief pwrite */
ssize_t pwrite(int fildes, const void *buf, size_t nbyte, off_t offset);
#else
/* pwrite */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief readlink */
ssize_t readlink(const char *pathname, char *buf, size_t bufsiz);
#else
/* readlink */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief readlinkat */
ssize_t readlinkat(int dirfd, const char *pathname, char *buf, size_t bufsiz);
/** @brief Unlink a file or directory relative to a directory fd on DOS. */
int unlinkat(int dirfd, const char *pathname, int flags);
/** @brief Rename a file relative to directory fds on DOS. */
int renameat(int olddirfd, const char *oldpath, int newdirfd,
             const char *newpath);
/** @brief Create a unique temporary directory on DOS. */
char *mkdtemp(char *template_str);
/** @brief Stub password encryption function on DOS. */
char *crypt(const char *key, const char *salt);
#else
/* readlinkat */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief setegid */
int setegid(gid_t egid);
#else
/* setegid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief seteuid */
int seteuid(uid_t euid);
#else
/* seteuid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief setgid */
int setgid(gid_t gid);
#else
/* setgid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief setpgid */
int setpgid(pid_t pid, pid_t pgid);
#else
/* setpgid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief setpgrp */
pid_t setpgrp(void);
#else
/* setpgrp */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief setregid */
int setregid(gid_t rgid, gid_t egid);
#else
/* setregid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief setreuid */
int setreuid(uid_t ruid, uid_t euid);
#else
/* setreuid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief setsid */
pid_t setsid(void);
#else
/* setsid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief setuid */
int setuid(uid_t uid);
#else
/* setuid */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief symlink */
int symlink(const char *target, const char *linkpath);
#else
/* symlink */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief symlinkat */
int symlinkat(const char *target, int newdirfd, const char *linkpath);
#else
/* symlinkat */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief sync */
void sync(void);
#else
/* sync */
#endif
#ifndef _SC_PAGESIZE
/** @brief Macro _SC_PAGESIZE. */
#define _SC_PAGESIZE 1
#endif
#ifndef _SC_PAGE_SIZE
/** @brief Macro _SC_PAGE_SIZE. */
#define _SC_PAGE_SIZE _SC_PAGESIZE
#endif
#ifndef _SC_NPROCESSORS_ONLN
/** @brief Macro _SC_NPROCESSORS_ONLN. */
#define _SC_NPROCESSORS_ONLN 2
#endif
#ifndef _SC_NPROCESSORS_CONF
/** @brief Macro _SC_NPROCESSORS_CONF. */
#define _SC_NPROCESSORS_CONF 3
#endif
#ifndef _SC_CLK_TCK
/** @brief Macro _SC_CLK_TCK. */
#define _SC_CLK_TCK 4
#endif
#ifndef _SC_PHYS_PAGES
/** @brief Macro _SC_PHYS_PAGES. */
#define _SC_PHYS_PAGES 5
#endif
#ifndef _SC_AVPHYS_PAGES
/** @brief Macro _SC_AVPHYS_PAGES. */
#define _SC_AVPHYS_PAGES 6
#endif
#ifndef _SC_OPEN_MAX
/** @brief Macro _SC_OPEN_MAX. */
#define _SC_OPEN_MAX 7
#endif
#ifndef _SC_ARG_MAX
/** @brief Macro _SC_ARG_MAX. */
#define _SC_ARG_MAX 8
#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief sysconf */
long sysconf(int name);
#else
/* sysconf */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief tcgetpgrp */
pid_t tcgetpgrp(int fildes);
#else
/* tcgetpgrp */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief tcsetpgrp */
int tcsetpgrp(int fildes, pid_t pgid_id);
#else
/* tcsetpgrp */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief truncate */
int truncate(const char *path, off_t length);
#else
/* truncate */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief ttyname */
char *ttyname(int fildes);
#else
/* ttyname */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief ttyname_r */
int ttyname_r(int fildes, char *name, size_t namesize);
#else
/* ttyname_r */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief ualarm */
useconds_t ualarm(useconds_t value, useconds_t interval);
#else
/* ualarm */
#endif
#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief vfork */
pid_t vfork(void);
#else
/* vfork */
#endif

/**
 * @brief fileno
 * @return Resulting status or value.
 */
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef fileno
#define fileno _fileno
#endif
#else
/* fileno */
#endif

/** @brief pclose */
#if defined(_WIN32) && !defined(__CYGWIN__)
#if defined(_MSC_VER)
#pragma push_macro("pclose")
#undef pclose
/**
 * @brief Close a pipe stream to or from a process on MSVC.
 * @param[in] stream Pipe stream opened by popen.
 * @return Process termination status, or -1 on error.
 */
int pclose(FILE *stream);
#pragma pop_macro("pclose")
#endif
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef pclose
#define pclose _pclose
#endif
#endif
#else
/* pclose */
#endif

/** @brief popen */
#if defined(_WIN32) && !defined(__CYGWIN__)
#if defined(_MSC_VER)
#pragma push_macro("popen")
#undef popen
/**
 * @brief Initiate pipe streams to or from a process on MSVC.
 * @param[in] command Shell command to execute.
 * @param[in] type Stream mode string ("r", "w", "rb", "wb", etc.).
 * @return Open FILE stream pointer, or NULL on error.
 */
FILE *popen(const char *command, const char *type);
#pragma pop_macro("popen")
#endif
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#ifndef popen
#define popen _popen
#endif
#endif
#else
/* popen */
#endif

/** @brief tell */
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef tell
#define tell _tell
#endif
#else
/* tell */
#endif

/** @brief strdup */
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef strdup
#define strdup _strdup
#endif
#else
/* strdup */
#endif

/**
 * @brief rename (POSIX semantics)
 * @param oldpath Parameter oldpath.
 * @param newpath Parameter newpath.
 */
int posix_rename(const char *oldpath, const char *newpath);
#ifdef POSIX_CORE_HAS_RUNTIME
#if (defined(_WIN32) && !defined(__CYGWIN__)) ||                               \
    ((defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&       \
     !defined(_WIN32))
#undef rename
#ifndef rename
#define rename(oldpath, newpath) posix_rename((oldpath), (newpath))
#endif
#endif
#endif

/**
 * @brief Formats a mkstemp template into a strict 8.3 MS-DOS filename.
 * @param[out] out_buf Destination buffer of capacity out_cap.
 * @param[in] out_cap Capacity of out_buf in bytes (including NUL).
 * @param[in] tmpl Input template ending with XXXXXX.
 * @param[in] attempt Monotonic collision retry index.
 * @return 0 on success, -1 on invalid template or insufficient buffer capacity.
 */
int awm_dos_mkstemp_format_83(char *out_buf, size_t out_cap, const char *tmpl,
                              unsigned int attempt);

/**
 * @brief mkstemp (POSIX semantics with SHARE_DELETE)
 * @param tmpl Parameter tmpl.
 * @return Resulting status or value.
 */
int posix_mkstemp(char *tmpl);
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef mkstemp
#define mkstemp posix_mkstemp
#endif
#endif

/**
 * @brief mkostemp creates and opens a unique temporary file with extra flags.
 * @param[in,out] tmpl File name template ending with XXXXXX.
 * @param[in] flags Additional open flags (such as O_BINARY or O_APPEND).
 * @return Non-negative file descriptor on success, -1 on error with errno set.
 */
int posix_mkostemp(char *tmpl, int flags);
#if (defined(_WIN32) && !defined(__CYGWIN__)) ||                               \
    ((defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&       \
     !defined(_WIN32))
#ifndef mkostemp
#define mkostemp posix_mkostemp
#endif
#endif

/**
 * @brief Opens a scratch-file simulated pipe stream for single-tasking targets.
 * @param[in] command Shell command string to execute.
 * @param[in] type Stream mode ("r", "rb", "w", or "wb").
 * @return FILE pointer on success, NULL on failure with errno set.
 */
FILE *awm_popen_scratch(const char *command, const char *type);

/**
 * @brief Closes a scratch-file simulated pipe stream opened by
 * awm_popen_scratch.
 * @param[in] stream Pipe stream handle.
 * @return Command exit status on success, -1 on failure with errno set.
 */
int awm_pclose_scratch(FILE *stream);

/**
 * @brief Returns non-zero if stream is open for writing or last I/O was write.
 * @param[in] stream Standard C FILE stream pointer.
 * @return Non-zero if writing, 0 otherwise.
 */
int awm_fwriting(FILE *stream);

/**
 * @brief mkdtemp creates a unique temporary directory from a template.
 * @param[in,out] tmpl Directory name template ending with XXXXXX.
 * @return Pointer to modified tmpl on success, NULL on failure with errno set.
 */
char *posix_mkdtemp(char *tmpl);
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef mkdtemp
#define mkdtemp posix_mkdtemp
#endif
#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief getdelim */
ssize_t getdelim(char **lineptr, size_t *n, int delim, FILE *stream);
#else
/* getdelim */
#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
/** @brief getline */
ssize_t getline(char **lineptr, size_t *n, FILE *stream);
#else
/* getline */
#endif

/** @brief Open stream with POSIX semantics. */
FILE *posix_fopen(const char *pathname, const char *mode);
#ifdef POSIX_CORE_HAS_RUNTIME
#if (defined(_WIN32) && !defined(__CYGWIN__)) ||                               \
    ((defined(__APPLE__) || defined(AUTO_WIN_MSVC_EMULATE_PROCFS)) &&          \
     (defined(BB_VER) || defined(AUTO_WIN_MSVC_EMULATE_PROCFS)))
#if !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS) && !defined(posix_fopen)
#ifndef fopen
#define fopen posix_fopen
#endif
#endif
#endif
#endif

/**
 * @brief Associate stream with file descriptor or socket.
 * @param fd Parameter fd.
 * @param mode Parameter mode.
 * @return Resulting status or value.
 */
FILE *posix_fdopen(intptr_t fd, const char *mode);
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef fdopen
#ifdef POSIX_CORE_HAS_RUNTIME
#define fdopen posix_fdopen
#else
#define fdopen _fdopen
#endif
#endif
#elif (defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&      \
    defined(POSIX_CORE_HAS_RUNTIME) && !defined(POSIX_CORE_SRC_BUILD) &&       \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS)
#undef fdopen
#define fdopen(fd, mode) posix_fdopen((intptr_t)(fd), (mode))
#endif

/**
 * @brief Read a line from stream or socket-backed stream.
 * @param s Parameter s.
 * @param size Parameter size.
 * @param stream Parameter stream.
 * @return Resulting status or value.
 */
char *posix_fgets(char *s, int size, FILE *stream);
#ifdef POSIX_CORE_HAS_RUNTIME
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef fgets
#undef fgets_unlocked
#define fgets posix_fgets
#define fgets_unlocked posix_fgets
#endif
#endif
#endif

/**
 * @brief Write formatted output to stream or socket-backed stream.
 * @param stream Parameter stream.
 * @param format Parameter format.
 * @param ... Parameter ....
 * @return Resulting status or value.
 */
int posix_fprintf(FILE *stream, const char *format, ...)
    POSIX_CORE_PRINTF_FORMAT(2, 3);
#ifdef POSIX_CORE_HAS_RUNTIME
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef fprintf
#define fprintf posix_fprintf
#endif
#endif
#endif

/**
 * @brief Read binary data from stream or socket-backed stream.
 * @param ptr Parameter ptr.
 * @param size Parameter size.
 * @param nmemb Parameter nmemb.
 * @param stream Parameter stream.
 * @return Resulting status or value.
 */
size_t posix_fread(void *ptr, size_t size, size_t nmemb, FILE *stream);
#ifdef POSIX_CORE_HAS_RUNTIME
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef fread
#define fread posix_fread
#endif
#endif
#endif

/**
 * @brief Write binary data to stream or socket-backed stream.
 * @param ptr Parameter ptr.
 * @param size Parameter size.
 * @param nmemb Parameter nmemb.
 * @param stream Parameter stream.
 * @return Resulting status or value.
 */
size_t posix_fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream);
#ifdef POSIX_CORE_HAS_RUNTIME
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef fwrite
#define fwrite posix_fwrite
#endif
#endif
#endif

/**
 * @brief Read a character from stream or socket-backed stream.
 * @param stream Parameter stream.
 * @return Resulting status or value.
 */
int posix_fgetc(FILE *stream);
#ifdef POSIX_CORE_HAS_RUNTIME
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef fgetc
#define fgetc posix_fgetc
#undef getc
#define getc posix_fgetc
#undef getc_unlocked
#define getc_unlocked posix_fgetc
#endif
#endif
#endif

/**
 * @brief Close stream or socket-backed stream.
 * @param stream Parameter stream.
 * @return Resulting status or value.
 */
int posix_fclose(FILE *stream);
#ifdef POSIX_CORE_HAS_RUNTIME
#if (defined(_WIN32) && !defined(__CYGWIN__)) ||                               \
    ((defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&       \
     !defined(_WIN32))
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef fclose
#define fclose posix_fclose
#endif
#endif
#endif

/**
 * @brief Flushes a stream, synchronizing open_memstream buffers when tracked.
 * @param[in] stream Stream to flush, or NULL to flush all open streams.
 * @return 0 on success, or EOF on error.
 */
int posix_fflush(FILE *stream);
#ifdef POSIX_CORE_HAS_RUNTIME
#if (defined(_WIN32) && !defined(__CYGWIN__)) ||                               \
    ((defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&       \
     !defined(_WIN32))
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef fflush
#define fflush posix_fflush
#endif
#endif
#endif

/**
 * @brief Opens a dynamic memory buffer output stream (POSIX.1-2008).
 * @param[out] bufp Receives heap buffer pointer updated on fflush/fclose.
 * @param[out] sizep Receives byte count (excluding NUL) on fflush/fclose.
 * @return Writable FILE stream on success, or NULL on error with errno set.
 */
FILE *posix_open_memstream(char **bufp, size_t *sizep);
#if (defined(_WIN32) && !defined(__CYGWIN__)) ||                               \
    ((defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&       \
     !defined(_WIN32))
#ifndef open_memstream
#define open_memstream posix_open_memstream
#endif
#endif

/**
 * @brief Installs custom allocation and tmpfile hooks for open_memstream tests.
 * @param[in] malloc_fn Custom allocation callback, or NULL for default malloc.
 * @param[in] tmpfile_fn Custom temporary stream callback, or NULL for default.
 */
void posix_rw_set_memstream_hooks(void *(*malloc_fn)(size_t),
                                  FILE *(*tmpfile_fn)(void));

/**
 * @brief Clears all tracked open_memstream slots for isolated unit testing.
 */
void posix_rw_reset_memstreams(void);

#if !defined(_WIN32) || defined(__CYGWIN__)
/**
 * @brief Clears all tracked virtual /dev/urandom and /dev/random descriptors.
 */
void posix_rw_reset_virtual_random_fds(void);
#endif

/**
 * @brief Test end-of-file indicator on stream or socket-backed stream.
 * @param stream Parameter stream.
 * @return Resulting status or value.
 */
int posix_feof(FILE *stream);
#ifdef POSIX_CORE_HAS_RUNTIME
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef feof
#undef feof_unlocked
#define feof posix_feof
#define feof_unlocked posix_feof
#endif
#endif
#endif

/**
 * @brief Test error indicator on stream or socket-backed stream.
 * @param stream Parameter stream.
 * @return Resulting status or value.
 */
int posix_ferror(FILE *stream);
#ifdef POSIX_CORE_HAS_RUNTIME
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef ferror
#undef ferror_unlocked
#define ferror posix_ferror
#define ferror_unlocked posix_ferror
#endif
#endif
#endif

/**
 * @brief Return integer file descriptor or socket for stream.
 * @param stream Parameter stream.
 * @return Resulting status or value.
 */
int posix_fileno(FILE *stream);
#ifdef POSIX_CORE_HAS_RUNTIME
#if defined(_WIN32) && !defined(__CYGWIN__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef fileno
#undef fileno_unlocked
#define fileno posix_fileno
#define fileno_unlocked posix_fileno
#endif
#endif
#endif

#if (defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&        \
    !defined(_WIN32)
#ifndef F_OK
#define F_OK 0
#endif
#ifndef W_OK
#define W_OK 2
#endif
#ifndef R_OK
#define R_OK 4
#endif
#ifndef X_OK
#define X_OK 1
#endif
#ifndef STDIN_FILENO
#define STDIN_FILENO 0
#endif
#ifndef STDOUT_FILENO
#define STDOUT_FILENO 1
#endif
#ifndef STDERR_FILENO
#define STDERR_FILENO 2
#endif
#ifndef F_DUPFD
#define F_DUPFD 0
#endif
#ifndef F_GETFD
#define F_GETFD 1
#endif
#ifndef F_SETFD
#define F_SETFD 2
#endif
#ifndef F_GETFL
#define F_GETFL 3
#endif
#ifndef F_SETFL
#define F_SETFL 4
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
/** @brief Advisory file record lock descriptor structure on DOS. */
struct flock {
  short l_type;   /**< Lock type: F_RDLCK, F_WRLCK, or F_UNLCK. */
  short l_whence; /**< Starting offset base: SEEK_SET, SEEK_CUR, or SEEK_END. */
  off_t l_start;  /**< Relative starting byte offset. */
  off_t l_len;    /**< Number of bytes to lock (0 means until EOF). */
  pid_t l_pid;    /**< Process ID holding the blocking lock. */
};
#endif
#ifndef F_DUPFD_CLOEXEC
#define F_DUPFD_CLOEXEC 1030
#endif
#ifndef FD_CLOEXEC
#define FD_CLOEXEC 1
#endif
#ifndef O_NONBLOCK
#define O_NONBLOCK 0x0004
#endif
#ifndef O_CLOEXEC
#define O_CLOEXEC 0x0080
#endif
#ifndef ftruncate
/**
 * @brief Truncates or extends an open file descriptor on DOS/OpenWatcom.
 * @param[in] fildes Open writable file descriptor.
 * @param[in] length Target file size in bytes.
 * @return 0 on success, or -1 on error.
 */
static __inline int ftruncate(int fildes, off_t length) {
  return chsize(fildes, (long)length);
}
#endif
#ifndef _USECONDS_T_DEFINED
#define _USECONDS_T_DEFINED
typedef unsigned long useconds_t;
#endif
/** @brief Synchronizes file state on DOS/OpenWatcom. */
int fsync(int fd);
/** @brief Synchronizes file data on DOS/OpenWatcom. */
int fdatasync(int fd);
/** @brief File control operations on DOS/OpenWatcom. */
int fcntl(int fildes, int cmd, ...);
/** @brief Sets an environment variable on DOS/OpenWatcom. */
int setenv(const char *name, const char *value, int overwrite);
/** @brief Unsets an environment variable on DOS/OpenWatcom. */
int unsetenv(const char *name);
/** @brief Duplicates at most n bytes of string s on DOS/OpenWatcom. */
char *strndup(const char *s, size_t n);
/** @brief Formats a string into a newly allocated buffer (va_list) on
 * DOS/OpenWatcom. */
int vasprintf(char **strp, const char *fmt, va_list ap);
/** @brief Formats a string into a newly allocated buffer on DOS/OpenWatcom. */
int asprintf(char **strp, const char *fmt, ...);
/** @brief Reads a delimited record from stream on DOS/OpenWatcom. */
ssize_t getdelim(char **lineptr, size_t *n, int delim, FILE *stream);
/** @brief Reads a line from stream on DOS/OpenWatcom. */
ssize_t getline(char **lineptr, size_t *n, FILE *stream);
/** @brief Parses suboptions from a string on DOS/OpenWatcom. */
int getsubopt(char **optionp, char *const *tokens, char **valuep);
/** @brief Creates and opens a unique temporary file on DOS/OpenWatcom. */
int mkstemp(char *tmpl);
/** @brief Creates and opens a unique temporary file with flags on
 * DOS/OpenWatcom. */
int mkostemp(char *tmpl, int flags);
/** @brief Creates a unique temporary directory on DOS/OpenWatcom. */
char *mkdtemp(char *tmpl);
/** @brief Opens a simulated pipe stream on DOS/OpenWatcom. */
FILE *popen(const char *command, const char *type);
/** @brief Closes a simulated pipe stream on DOS/OpenWatcom. */
int pclose(FILE *stream);
/** @brief Stubs fork on single-tasking DOS. */
int fork(void);
/** @brief Stubs vfork on single-tasking DOS. */
int vfork(void);
/** @brief Stubs pipe on single-tasking DOS. */
int pipe(int pipefd[2]);
/** @brief Stubs waitpid on single-tasking DOS. */
int waitpid(int pid, int *status, int options);
/** @brief Stubs alarm on DOS/OpenWatcom. */
unsigned int alarm(unsigned int seconds);
/** @brief Stubs ualarm on DOS/OpenWatcom. */
useconds_t ualarm(useconds_t value, useconds_t interval);
/** @brief Stubs pause on DOS/OpenWatcom. */
int pause(void);
/** @brief Stubs chown on DOS/OpenWatcom. */
int chown(const char *pathname, uid_t owner, gid_t group);
/** @brief Stubs fchown on DOS/OpenWatcom. */
int fchown(int fildes, uid_t owner, gid_t group);
/** @brief Stubs lchown on DOS/OpenWatcom. */
int lchown(const char *pathname, uid_t owner, gid_t group);
/** @brief Stubs fchownat on DOS/OpenWatcom. */
int fchownat(int dirfd, const char *pathname, uid_t owner, gid_t group,
             int flags);
/** @brief Stubs faccessat on DOS/OpenWatcom. */
int faccessat(int dirfd, const char *pathname, int mode, int flags);
/** @brief Stubs openat on DOS/OpenWatcom. */
int openat(int dirfd, const char *pathname, int flags, ...);
/** @brief Stubs link on DOS/OpenWatcom. */
int link(const char *oldpath, const char *newpath);
/** @brief Stubs linkat on DOS/OpenWatcom. */
int linkat(int olddirfd, const char *oldpath, int newdirfd, const char *newpath,
           int flags);
/** @brief Stubs symlink on DOS/OpenWatcom. */
int symlink(const char *target, const char *linkpath);
/** @brief Stubs symlinkat on DOS/OpenWatcom. */
int symlinkat(const char *target, int newdirfd, const char *linkpath);
/** @brief Stubs readlink on DOS/OpenWatcom. */
ssize_t readlink(const char *pathname, char *buf, size_t bufsiz);
/** @brief Stubs readlinkat on DOS/OpenWatcom. */
ssize_t readlinkat(int dirfd, const char *pathname, char *buf, size_t bufsiz);
/** @brief Unlink a file or directory relative to a directory fd on DOS. */
int unlinkat(int dirfd, const char *pathname, int flags);
/** @brief Rename a file relative to directory fds on DOS. */
int renameat(int olddirfd, const char *oldpath, int newdirfd,
             const char *newpath);
/** @brief Create a unique temporary directory on DOS. */
char *mkdtemp(char *template_str);
/** @brief Stub password encryption function on DOS. */
char *crypt(const char *key, const char *salt);
/** @brief Stubs pread on DOS/OpenWatcom. */
ssize_t pread(int fildes, void *buf, size_t nbyte, off_t offset);
/** @brief Stubs pwrite on DOS/OpenWatcom. */
ssize_t pwrite(int fildes, const void *buf, size_t nbyte, off_t offset);
/** @brief Stubs sync on DOS/OpenWatcom. */
void sync(void);
/** @brief Stubs truncate on DOS/OpenWatcom. */
int truncate(const char *path, off_t length);
/** @brief Stubs lockf on DOS/OpenWatcom. */
int lockf(int fildes, int function, off_t size);
/** @brief Stubs confstr on DOS/OpenWatcom. */
size_t confstr(int name, char *buf, size_t len);
/** @brief Stubs fpathconf on DOS/OpenWatcom. */
long fpathconf(int fildes, int name);
/** @brief Stubs pathconf on DOS/OpenWatcom. */
long pathconf(const char *pathname, int name);
/** @brief Stubs sysconf on DOS/OpenWatcom. */
long sysconf(int name);
/** @brief Stubs gethostid on DOS/OpenWatcom. */
long gethostid(void);
/** @brief Stubs gethostname on DOS/OpenWatcom. */
int gethostname(char *name, size_t len);
/** @brief Stubs getlogin on DOS/OpenWatcom. */
char *getlogin(void);
/** @brief Stubs getlogin_r on DOS/OpenWatcom. */
int getlogin_r(char *buf, size_t bufsize);
/** @brief Stubs ttyname on DOS/OpenWatcom. */
char *ttyname(int fildes);
/** @brief Stubs ttyname_r on DOS/OpenWatcom. */
int ttyname_r(int fildes, char *name, size_t namesize);
/** @brief Stubs tcgetpgrp on DOS/OpenWatcom. */
pid_t tcgetpgrp(int fildes);
/** @brief Stubs tcsetpgrp on DOS/OpenWatcom. */
int tcsetpgrp(int fildes, pid_t pgid_id);
/** @brief Stubs getuid on DOS/OpenWatcom. */
uid_t getuid(void);
/** @brief Stubs geteuid on DOS/OpenWatcom. */
uid_t geteuid(void);
/** @brief Stubs getgid on DOS/OpenWatcom. */
gid_t getgid(void);
/** @brief Stubs getegid on DOS/OpenWatcom. */
gid_t getegid(void);
/** @brief Stubs getpgid on DOS/OpenWatcom. */
pid_t getpgid(pid_t pid);
/** @brief Stubs getpgrp on DOS/OpenWatcom. */
pid_t getpgrp(void);
/** @brief Stubs getppid on DOS/OpenWatcom. */
pid_t getppid(void);
/** @brief Stubs getsid on DOS/OpenWatcom. */
pid_t getsid(pid_t pid);
/** @brief Stubs setuid on DOS/OpenWatcom. */
int setuid(uid_t uid);
/** @brief Stubs seteuid on DOS/OpenWatcom. */
int seteuid(uid_t euid);
/** @brief Stubs setreuid on DOS/OpenWatcom. */
int setreuid(uid_t ruid, uid_t euid);
/** @brief Stubs setgid on DOS/OpenWatcom. */
int setgid(gid_t gid);
/** @brief Stubs setegid on DOS/OpenWatcom. */
int setegid(gid_t egid);
/** @brief Stubs setregid on DOS/OpenWatcom. */
int setregid(gid_t rgid, gid_t egid);
/** @brief Stubs setpgid on DOS/OpenWatcom. */
int setpgid(pid_t pid, pid_t pgid);
/** @brief Stubs setpgrp on DOS/OpenWatcom. */
pid_t setpgrp(void);
/** @brief Stubs setsid on DOS/OpenWatcom. */
pid_t setsid(void);
/** @brief Stubs getgroups on DOS/OpenWatcom. */
int getgroups(int size, gid_t list[]);
/** @brief Stubs setgroups on DOS/OpenWatcom. */
int setgroups(size_t size, const gid_t *list);
#endif

#if defined(_WIN32) && !defined(__CYGWIN__)
#if defined(_MSC_VER)
/** @brief 64-bit file offset type used by posix_read_write hooks. */
typedef __int64 posix_rw_off_t;
#else
/** @brief Platform file offset type used by posix_read_write hooks. */
typedef off_t posix_rw_off_t;
#endif

/** @brief Hook table for mocking Win32 and CRT I/O calls in posix_read_write.
 */
struct posix_rw_win32_hooks {
  void *(*malloc_fn)(size_t size);      /**< Heap allocation callback. */
  void (*free_fn)(void *ptr);           /**< Heap deallocation callback. */
  intptr_t (*get_osfhandle_fn)(int fd); /**< CRT _get_osfhandle callback. */
  int (*open_osfhandle_fn)(intptr_t osfhandle,
                           int flags); /**< CRT _open_osfhandle callback. */
  FILE *(*fdopen_fn)(int fd, const char *mode); /**< CRT _fdopen callback. */
  int (*fileno_fn)(FILE *stream);               /**< CRT _fileno callback. */
  int (*close_fn)(int fd);                      /**< CRT _close callback. */
  int (*read_fn)(int fd, void *buf,
                 unsigned int count); /**< CRT _read callback. */
  int (*write_fn)(int fd, const void *buf,
                  unsigned int count); /**< CRT _write callback. */
  int (*dup_fn)(int fd);               /**< CRT _dup callback. */
  int (*dup2_fn)(int fd1, int fd2);    /**< CRT _dup2 callback. */
  posix_rw_off_t (*lseek_fn)(int fd, posix_rw_off_t offset,
                             int whence); /**< CRT lseek callback. */
  int (*setmode_fn)(int fd, int mode);    /**< CRT _setmode callback. */
  int (*vscprintf_fn)(const char *format, va_list argptr)
      POSIX_CORE_PRINTF_FORMAT(1, 0); /**< Format length callback. */
  int (*vsprintf_buf_fn)(char *buf, size_t cap, const char *format,
                         va_list argptr)
      POSIX_CORE_PRINTF_FORMAT(3, 0); /**< Format buffer callback. */
  unsigned long (*get_temp_path_fn)(unsigned long buf_len,
                                    char *buf); /**< GetTempPathA callback. */
  unsigned int (*get_temp_file_name_fn)(
      const char *path, const char *prefix, unsigned int unique,
      char *out_file); /**< GetTempFileNameA callback. */
  void *(*create_file_fn)(const char *name, unsigned long access,
                          unsigned long share, void *sa, unsigned long disp,
                          unsigned long flags,
                          void *tmpl);  /**< CreateFileA callback. */
  int (*close_handle_fn)(void *handle); /**< CloseHandle callback. */
  unsigned long (*get_current_dir_fn)(
      unsigned long buf_len, char *buf); /**< GetCurrentDirectoryA callback. */
  unsigned long (*get_file_attributes_fn)(
      const char *name); /**< GetFileAttributesA callback. */
  unsigned long (*get_file_type_fn)(void *handle); /**< GetFileType callback. */
  unsigned long (*get_last_error_fn)(void); /**< GetLastError callback. */
  void *(*get_module_handle_fn)(
      const char *name); /**< GetModuleHandleA callback. */
  void *(*get_proc_address_fn)(
      void *module, const char *proc_name); /**< GetProcAddress callback. */
  unsigned long (*get_tick_count_fn)(void); /**< GetTickCount callback. */
  unsigned long (*get_current_pid_fn)(
      void); /**< GetCurrentProcessId callback. */
  int (*read_file_fn)(void *handle, void *buf, unsigned long to_read,
                      unsigned long *bytes_read,
                      void *overlapped); /**< ReadFile callback. */
  int (*write_file_fn)(void *handle, const void *buf, unsigned long to_write,
                       unsigned long *bytes_written,
                       void *overlapped); /**< WriteFile callback. */
  int (*get_overlapped_result_fn)(
      void *handle, void *overlapped, unsigned long *bytes_transferred,
      int wait); /**< GetOverlappedResult callback. */
  int (*set_std_handle_fn)(unsigned long std_id,
                           void *handle); /**< SetStdHandle callback. */
  int (*wsa_startup_fn)(unsigned short ver,
                        void *wsa_data); /**< WSAStartup callback. */
  int (*wsa_get_last_error_fn)(void);    /**< WSAGetLastError callback. */
  int (*getsockopt_fn)(uintptr_t s, int level, int optname, char *optval,
                       int *optlen); /**< getsockopt callback. */
  int (*recv_fn)(uintptr_t s, char *buf, int len,
                 int flags); /**< recv callback. */
  int (*send_fn)(uintptr_t s, const char *buf, int len,
                 int flags);                /**< send callback. */
  int (*shutdown_fn)(uintptr_t s, int how); /**< shutdown callback. */
  int (*closesocket_fn)(uintptr_t s);       /**< closesocket callback. */
  int (*epoll_close_fn)(int fd);            /**< posix_epoll_close callback. */
};

/** @brief Copies default Win32 hooks for posix_read_write into out_hooks. */
void posix_rw_get_default_win32_hooks(struct posix_rw_win32_hooks *out_hooks);
/** @brief Installs custom Win32 hooks for posix_read_write (NULL resets). */
void posix_rw_set_win32_hooks(const struct posix_rw_win32_hooks *hooks);
/** @brief Runs binary stdio initialization (optionally forcing re-init). */
void posix_rw_ensure_binary_stdio(int force_reinit);
/** @brief Clears all registered socket stream entries for isolated testing. */
void posix_rw_reset_socket_streams(void);
/** @brief Drains and reaps any expired half-closed TCP sockets in the linger
 * ring. */
void posix_rw_poll_linger_sockets(void);
#elif !defined(__DOS__) && !defined(__MSDOS__) && !defined(__WATCOMC__) &&     \
    !defined(__linux__) && !defined(__CYGWIN__)
/** @brief Hook table for mocking POSIX calls in posix_read_write. */
struct posix_rw_posix_hooks {
  FILE *(*tmpfile_fn)(void); /**< Temporary file stream creation callback. */
};

/**
 * @brief Copies default POSIX hooks for posix_read_write into out_hooks.
 * @param out_hooks Parameter out_hooks.
 */
void posix_rw_get_default_posix_hooks(struct posix_rw_posix_hooks *out_hooks);
/**
 * @brief Installs custom POSIX hooks for posix_read_write (NULL resets).
 * @param hooks Parameter hooks.
 */
void posix_rw_set_posix_hooks(const struct posix_rw_posix_hooks *hooks);
#endif

/** @brief Hook table for cross-platform scratch/mkostemp helpers in posix-core.
 */
struct posix_core_common_hooks {
  void *(*malloc_fn)(size_t size); /**< Heap allocation callback. */
  void (*free_fn)(void *ptr);      /**< Heap deallocation callback. */
  int (*open_scratch_fn)(
      const char *path); /**< Scratch file creation callback. */
  FILE *(*fopen_fn)(const char *path,
                    const char *mode); /**< Stream open callback. */
  int (*system_fn)(const char *cmd);   /**< Command execution callback. */
#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&            \
    !defined(__WATCOMC__)
  int (*mkstemp_fn)(char *tmpl); /**< POSIX mkstemp callback. */
#endif
};

/**
 * @brief Copies default cross-platform hooks for posix-core into out_hooks.
 * @param out_hooks Parameter out_hooks.
 */
void posix_core_get_default_common_hooks(
    struct posix_core_common_hooks *out_hooks);
/**
 * @brief Installs custom cross-platform hooks for posix-core (NULL resets).
 * @param hooks Parameter hooks.
 */
void posix_core_set_common_hooks(const struct posix_core_common_hooks *hooks);

#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/** @brief Checks whether a file descriptor refers to a terminal device. */
int posix_isatty(intptr_t fd);
#endif

#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/**
 * @brief Assigns a pointer value through a const-qualified pointer slot.
 * @param pptr Parameter pptr.
 * @param v Parameter v.
 */
void ASSIGN_CONST_PTR(const void *pptr, void *v);
/**
 * @brief Zero-allocates memory into a const-qualified pointer slot.
 * @param pptr Parameter pptr.
 * @param size Parameter size.
 */
void XZALLOC_CONST_PTR(const void *pptr, size_t size);
/**
 * @brief Arms or disarms the caller-frame vfork bridge for the next fork()
 * call.
 * @param[in] mode 1 to return 0 (child), 2 to return parent_pid (parent), 0 to
 * disarm.
 * @param[in] parent_pid Simulated child PID returned to parent when mode == 2.
 */
void awm_vfork_arm_fork(int mode, int parent_pid);
/**
 * @brief Arms the next fork() call to run the child path (returning 0).
 */
void awm_vfork_arm_child_fork(void);
/**
 * @brief Arms the next fork() call to run the parent path (returning pid).
 * @param[in] pid Simulated child PID to return from fork().
 */
void awm_vfork_arm_parent_fork(int pid);
/**
 * @brief Consumes any armed caller-frame fork override state.
 * @param[out] out_pid Receives 0 in child mode or armed PID in parent mode.
 * @return Armed mode consumed (1 or 2), or 0 if not armed.
 */
int awm_vfork_consume_armed_fork(int *out_pid);
/**
 * @brief Generates a 31-bit non-negative pseudo-random integer in [0,
 * 0x7fffffff].
 * @return Pseudo-random long value in [0, 2147483647].
 */
long posix_random(void);
/**
 * @brief Seeds the 31-bit POSIX pseudo-random number generator.
 * @param[in] seed Unsigned seed value.
 */
void posix_srandom(unsigned int seed);
/**
 * @brief Determines the number of terminal column positions required by wc.
 * @param[in] wc Wide character code point.
 * @return 0 for NUL/combining characters, 1 or 2 for printable characters, or
 * -1 if non-printable.
 */
int posix_wcwidth(wchar_t wc);
/**
 * @brief Sets the host name of the current machine (validated unprivileged
 * stub).
 * @param[in] name Host name character array.
 * @param[in] len Length of name in bytes.
 * @return 0 on success, or -1 on error with errno set.
 */
int posix_sethostname(const char *name, size_t len);
/**
 * @brief Adjusts the scheduling priority (nice value) of the calling process.
 * @param[in] inc Priority increment to add to the current nice value.
 * @return Updated nice value clamped to [-20, 19].
 */
int posix_nice(int inc);
#endif

#if (defined(_WIN32) && !defined(__CYGWIN__)) ||                               \
    ((defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)) &&       \
     !defined(_WIN32))
#ifndef random
/** @brief Generates a 31-bit non-negative pseudo-random integer in [0,
 * 0x7fffffff]. */
long random(void);
#endif
#ifndef srandom
/** @brief Seeds the 31-bit POSIX pseudo-random number generator. */
void srandom(unsigned int seed);
#endif
/** @brief Determines the display column width of wide character wc. */
int wcwidth(wchar_t wc);
/** @brief Sets the host name of the current machine. */
int sethostname(const char *name, size_t len);
/** @brief Increments the process scheduling nice value by inc. */
int nice(int inc);
#endif

#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_AMD64)) &&             \
    _MSC_VER >= 1900
extern int __cdecl _guard_icall_checks_enforced(void);
#endif

/**
 * @brief Clears the x64 MSVC jmp_buf unwind frame slot when Control Flow Guard
 * is not enforced, enabling caller-frame vfork longjmp unwinds safely.
 * @param[in,out] env Active jmp_buf storage.
 * @param[in] rc Return value from _setjmp / setjmp.
 * @return Unchanged rc value.
 */
static
#if defined(_MSC_VER) || defined(__WATCOMC__)
    __inline
#elif defined(__GNUC__) || defined(__clang__)
    __inline__
#endif
    int _awm_win_clear_jmp_frame(jmp_buf env, int rc) {
#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_AMD64))
  if (rc == 0
#if _MSC_VER >= 1900
      && !_guard_icall_checks_enforced()
#endif
  ) {
    ((unsigned __int64 *)(void *)env)[0] = 0;
  }
#else
  (void)env;
#endif
  return rc;
}

/** @brief Arena save callback signature invoked during awm_vfork_push. */
typedef int (*awm_vfork_arena_save_fn)(void **out_snapshot);

/** @brief Arena restore/release callback invoked during awm_vfork_exit. */
typedef void (*awm_vfork_arena_restore_fn)(void *snapshot, int do_restore);

/**
 * @brief Registers a mutable .data/.bss or custom memory region to snapshot and
 * restore across in-process awm_vfork subshells.
 * @param[in] addr Base address of mutable memory region.
 * @param[in] size Size of region in bytes.
 * @return 0 on success, or -1 if arguments are invalid or table is full.
 */
int awm_vfork_register_region(void *addr, size_t size);

/**
 * @brief Clears all registered awm_vfork memory snapshot regions.
 */
void awm_vfork_clear_regions(void);

/**
 * @brief Registers custom bump-arena save/restore callbacks for awm_vfork.
 * @param[in] save_fn Callback capturing arena state on subshell entry.
 * @param[in] restore_fn Callback restoring/freeing arena state on subshell
 * exit.
 * @return 0 on success, or -1 if arguments are invalid or table is full.
 */
int awm_vfork_register_arena(awm_vfork_arena_save_fn save_fn,
                             awm_vfork_arena_restore_fn restore_fn);

/**
 * @brief Clears all registered awm_vfork custom arena callbacks.
 */
void awm_vfork_clear_arenas(void);

/**
 * @brief Discovers writable PE/COFF .data and .bss sections in module_base,
 * strictly excluding .awm_rt and CRT metadata sections.
 * @param[in] module_base Pointer to PE/COFF image base in memory.
 * @param[out] out_addrs Array of up to 8 section virtual addresses.
 * @param[out] out_sizes Array of up to 8 section byte sizes.
 * @return Number of discovered sections (0..8), or -1 on invalid arguments.
 */
int awm_vfork_discover_pe_data_sections(const void *module_base,
                                        void *out_addrs[8],
                                        size_t out_sizes[8]);

/**
 * @brief Captures registered memory regions and custom arenas into vfork slot
 * frame_idx.
 * @param[in] frame_idx Active vfork frame slot index (0..15).
 * @return 0 on success, or -1 on invalid index or snapshot failure.
 */
int awm_vfork_snapshot_push(int frame_idx);

/**
 * @brief Restores or discards captured memory regions and custom arenas for
 * vfork slot frame_idx.
 * @param[in] frame_idx Active vfork frame slot index (0..15).
 * @param[in] do_restore Non-zero to restore memory contents, 0 to free only.
 */
void awm_vfork_snapshot_pop(int frame_idx, int do_restore);

/**
 * @brief Configures C locale with UCRT UTF-8 (*.UTF-8 -> .UTF-8) and POSIX -> C
 * fallback resolution using explicit environment and callback parameters.
 * @param[in] category Standard <locale.h> LC_* category constant.
 * @param[in] locale Requested locale string, "" for environment, or NULL.
 * @param[in] env_override Optional LC_ALL/LANG override string when locale=="".
 * @param[in] setlocale_cb Underlying setlocale implementation (NULL uses CRT).
 * @return Active locale name string, or NULL if unresolvable.
 */
char *posix_setlocale_with_env(int category, const char *locale,
                               const char *env_override,
                               char *(*setlocale_cb)(int, const char *));

/**
 * @brief Configures C locale with MSVC UCRT UTF-8 (*.UTF-8 -> .UTF-8) and
 * POSIX -> C fallback resolution.
 * @param[in] category Standard <locale.h> LC_* category constant.
 * @param[in] locale Requested locale string, "" for environment, or NULL.
 * @return Active locale name string, or NULL if unresolvable.
 */
char *posix_setlocale(int category, const char *locale);
#if defined(_MSC_VER) && defined(POSIX_CORE_HAS_RUNTIME) &&                    \
    !defined(POSIX_CORE_SRC_BUILD) &&                                          \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS) &&                              \
    !(defined(BB_VER) && defined(ENABLE_LOCALE_SUPPORT) &&                     \
      !ENABLE_LOCALE_SUPPORT)
#undef setlocale
#define setlocale(cat, loc) posix_setlocale((cat), (loc))
#endif

/**
 * @brief Zero-size-safe malloc wrapper clamping 0-byte requests to 1 byte.
 * @param[in] size Requested byte count.
 * @return Allocated memory block, or NULL on allocation failure.
 */
void *posix_watcom_malloc(size_t size);

/**
 * @brief Zero-size-safe calloc wrapper clamping 0-element/size requests to 1.
 * @param[in] nmemb Requested element count.
 * @param[in] size Requested element byte size.
 * @return Zero-initialized memory block, or NULL on allocation failure.
 */
void *posix_watcom_calloc(size_t nmemb, size_t size);

/**
 * @brief Zero-size-safe realloc wrapper clamping 0-byte requests to 1 byte.
 * @param[in] ptr Existing allocation pointer, or NULL.
 * @param[in] size Requested new byte count.
 * @return Reallocated memory block, or NULL on allocation failure.
 */
void *posix_watcom_realloc(void *ptr, size_t size);
#if defined(__WATCOMC__) && defined(POSIX_CORE_HAS_RUNTIME) &&                 \
    !defined(POSIX_CORE_SRC_BUILD) &&                                          \
    !defined(AUTO_WIN_MSVC_NO_WATCOM_ALLOC_SHIMS) &&                           \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS)
#undef malloc
#define malloc(n) posix_watcom_malloc((n))
#undef calloc
#define calloc(n, s) posix_watcom_calloc((n), (s))
#undef realloc
#define realloc(p, n) posix_watcom_realloc((p), (n))
#endif

/**
 * @brief Sets binary/text translation mode on fd, safely handling MS-DOS < 2.0
 * standard FCB streams without unsupported DOS 2+ handle syscalls.
 * @param[in] fd File descriptor.
 * @param[in] mode Translation mode (e.g. O_BINARY or O_TEXT).
 * @return Previous translation mode or 0 on success, -1 on invalid fd.
 */
int posix_setmode(int fd, int mode);
#if defined(__WATCOMC__) && defined(POSIX_CORE_HAS_RUNTIME) &&                 \
    !defined(POSIX_CORE_SRC_BUILD) &&                                          \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS)
#undef _setmode
#define _setmode(fd, mode) posix_setmode((fd), (mode))
#endif

/**
 * @brief Caches an MS-DOS 1.25 FCB FILE stream and descriptor so a subsequent
 * fdopen / posix_claim_dos125_mkstemp_fp call can adopt it.
 * @param[in] fp Open stdio stream pointer (or NULL to clear any cached stream).
 * @param[in] fd File descriptor associated with fp.
 * @return Cached descriptor fd on success, or -1 if fp is NULL or fd < 0.
 */
int posix_cache_dos125_mkstemp_fp(FILE *fp, int fd);

/**
 * @brief Claims a pending MS-DOS 1.25 FCB FILE stream opened by posix_mkostemp
 * when fdopen is subsequently invoked on its descriptor.
 * @param[in] fd File descriptor returned by posix_mkostemp.
 * @param[in] mode Requested stdio mode string ("w", "wb", etc.).
 * @return Claimed FILE stream pointer, or NULL if no matching stream is cached.
 */
FILE *posix_claim_dos125_mkstemp_fp(int fd, const char *mode);

#if defined(_WIN32) && !defined(__CYGWIN__)
#if defined(__GNUC__) || defined(__clang__)
/** @brief Signed 64-bit integer type for Win32 file size/offset hooks. */
__extension__ typedef long long posix_core_i64_t;
/** @brief Unsigned 64-bit integer type for Win32 memory status hooks. */
__extension__ typedef unsigned long long posix_core_u64_t;
#else
/** @brief Signed 64-bit integer type for Win32 file size/offset hooks. */
typedef __int64 posix_core_i64_t;
/** @brief Unsigned 64-bit integer type for Win32 memory status hooks. */
typedef unsigned __int64 posix_core_u64_t;
#endif

/** @brief Timer callback signature used by Win32 timer queue hooks. */
typedef void(__stdcall *posix_core_timer_cb_t)(void *param,
                                               unsigned char fired);

/** @brief Hook table for mocking Win32 and CRT calls in posix-core. */
struct posix_core_win32_hooks {
  void *(*malloc_fn)(size_t size);             /**< malloc callback. */
  void *(*realloc_fn)(void *ptr, size_t sz);   /**< realloc callback. */
  void (*free_fn)(void *ptr);                  /**< free callback. */
  intptr_t (*get_osfhandle_fn)(int fd);        /**< _get_osfhandle callback. */
  int (*open_osfhandle_fn)(intptr_t h, int f); /**< _open_osfhandle callback. */
  int (*dup_fn)(int fd);                       /**< _dup callback. */
  int (*dup2_fn)(int fd1, int fd2);            /**< _dup2 callback. */
  int (*close_fn)(int fd);                     /**< _close callback. */
  int (*commit_fn)(int fd);                    /**< _commit callback. */
  int (*locking_fn)(int fd, int mode, long nbytes); /**< _locking callback. */
  int (*pipe_fn)(int *pfds, unsigned int psize,
                 int textmode);              /**< _pipe callback. */
  int (*isatty_fn)(int fd);                  /**< _isatty callback. */
  int (*open_rdwr_fn)(const char *path);     /**< Read-write open callback. */
  int (*chsize_fn)(int fd, long size);       /**< _chsize callback. */
  int (*access_fn)(const char *p, int m);    /**< _access callback. */
  int (*chmod_fn)(const char *p, int m);     /**< _chmod callback. */
  int (*unlink_fn)(const char *p);           /**< _unlink callback. */
  int (*rmdir_fn)(const char *p);            /**< _rmdir callback. */
  char *(*getcwd_fn)(char *buf, int maxlen); /**< _getcwd callback. */
  int (*chdir_fn)(const char *p);            /**< _chdir callback. */
  char *(*fullpath_fn)(char *abs_p, const char *rel_p,
                       size_t max_len);      /**< _fullpath callback. */
  int (*mktemp_s_fn)(char *tmpl, size_t sz); /**< _mktemp_s callback. */
  intptr_t (*execve_fn)(const char *cmd, const char *const *argv,
                        const char *const *envp); /**< _execve callback. */
  intptr_t (*spawnve_fn)(int mode, const char *cmd, const char *const *argv,
                         const char *const *envp); /**< _spawnve callback. */
  intptr_t (*spawnvpe_fn)(int mode, const char *cmd, const char *const *argv,
                          const char *const *envp); /**< _spawnvpe callback. */
  intptr_t (*spawnv_fn)(int mode, const char *cmd,
                        const char *const *argv); /**< _spawnv callback. */
  int (*raise_fn)(int sig);                       /**< raise callback. */
  void *(*get_module_handle_fn)(const char *n);   /**< GetModuleHandleA. */
  void *(*get_proc_address_fn)(void *m, const char *p); /**< GetProcAddress. */
  unsigned long (*get_last_error_fn)(void);             /**< GetLastError. */
  int (*get_file_size_ex_fn)(void *h,
                             posix_core_i64_t *sz); /**< GetFileSizeEx. */
  int (*set_file_pointer_ex_fn)(void *h, posix_core_i64_t dist,
                                posix_core_i64_t *newp,
                                unsigned long method); /**< SetFilePointerEx. */
  int (*set_end_of_file_fn)(void *h);                  /**< SetEndOfFile. */
  int (*lock_file_ex_fn)(void *h, unsigned long fl, unsigned long res,
                         unsigned long lo, unsigned long hi,
                         void *ov); /**< LockFileEx. */
  int (*unlock_file_ex_fn)(void *h, unsigned long res, unsigned long lo,
                           unsigned long hi, void *ov); /**< UnlockFileEx. */
  void *(*create_file_mapping_fn)(void *h, void *sa, unsigned long prot,
                                  unsigned long hi, unsigned long lo,
                                  const char *name); /**< CreateFileMappingA. */
  void *(*map_view_of_file_fn)(void *h, unsigned long acc, unsigned long hi,
                               unsigned long lo,
                               size_t bytes);     /**< MapViewOfFile. */
  int (*unmap_view_of_file_fn)(const void *addr); /**< UnmapViewOfFile. */
  int (*create_timer_fn)(void **out_t, void *q, posix_core_timer_cb_t cb,
                         void *param, unsigned long due, unsigned long period,
                         unsigned long fl); /**< CreateTimerQueueTimer. */
  int (*delete_timer_fn)(void *q, void *t,
                         void *ev);         /**< DeleteTimerQueueTimer. */
  unsigned long (*get_tick_count_fn)(void); /**< GetTickCount. */
  unsigned long (*get_file_attributes_fn)(
      const char *p); /**< GetFileAttributesA. */
  unsigned long (*get_current_dir_fn)(unsigned long len,
                                      char *buf); /**< GetCurrentDirectoryA. */
  int (*set_current_dir_fn)(const char *p);       /**< SetCurrentDirectoryA. */
  int (*create_directory_fn)(const char *p, void *sa); /**< CreateDirectoryA. */
  void *(*create_file_fn)(const char *n, unsigned long acc, unsigned long sh,
                          void *sa, unsigned long disp, unsigned long fl,
                          void *tmpl); /**< CreateFileA. */
  int (*close_handle_fn)(void *h);     /**< CloseHandle. */
  int (*read_file_fn)(void *h, void *buf, unsigned long n, unsigned long *br,
                      void *ov); /**< ReadFile. */
  int (*write_file_fn)(void *h, const void *buf, unsigned long n,
                       unsigned long *bw, void *ov); /**< WriteFile. */
  int (*device_io_control_fn)(void *h, unsigned long code, void *in_b,
                              unsigned long in_sz, void *out_b,
                              unsigned long out_sz, unsigned long *ret_b,
                              void *ov); /**< DeviceIoControl. */
  int (*wide_char_to_multi_byte_fn)(unsigned int cp, unsigned long fl,
                                    const wchar_t *ws, int wlen, char *mb,
                                    int mblen, const char *def_c,
                                    int *used_def); /**< WideCharToMultiByte. */
  int (*create_hard_link_fn)(const char *new_p, const char *old_p,
                             void *sa); /**< CreateHardLinkA. */
  int (*move_file_ex_fn)(const char *old_p, const char *new_p,
                         unsigned long fl); /**< MoveFileExA. */
  int (*copy_file_fn)(const char *old_p, const char *new_p,
                      int fail_if_exists);               /**< CopyFileA. */
  int (*get_user_name_fn)(char *buf, unsigned long *sz); /**< GetUserNameA. */
  unsigned long (*sleep_ex_fn)(unsigned long ms,
                               int alertable);         /**< SleepEx. */
  unsigned long (*get_logical_drives_fn)(void);        /**< GetLogicalDrives. */
  unsigned int (*get_drive_type_fn)(const char *root); /**< GetDriveTypeA. */
  int (*flush_file_buffers_fn)(void *h);               /**< FlushFileBuffers. */
  void (*get_system_info_fn)(void *si);                /**< GetSystemInfo. */
  int (*global_memory_status_ex_fn)(void *ms); /**< GlobalMemoryStatusEx. */
  unsigned long (*get_module_file_name_fn)(
      void *m, char *buf, unsigned long sz); /**< GetModuleFileNameA. */
  int (*set_std_handle_fn)(unsigned long id, void *h); /**< SetStdHandle. */
  int (*set_handle_information_fn)(void *h, unsigned long mask,
                                   unsigned long fl); /**< SetHandleInfo. */
  unsigned long (*wait_for_single_object_fn)(
      void *h, unsigned long ms); /**< WaitForSingleObject. */
  int (*get_exit_code_process_fn)(
      void *h, unsigned long *code); /**< GetExitCodeProcess. */
  int (*ioctlsocket_fn)(uintptr_t s, long cmd,
                        unsigned long *argp); /**< ioctlsocket. */
  int (*wsa_get_last_error_fn)(void);         /**< WSAGetLastError. */
  int (*socketpair_fn)(int dom, int type, int proto,
                       int sv[2]); /**< posix_socketpair. */
  int (*crypt_acquire_context_fn)(size_t *prov, const char *cont,
                                  const char *prv, unsigned long type,
                                  unsigned long fl); /**< CryptAcquireCtxA. */
  int (*crypt_create_hash_fn)(size_t prov, unsigned int alg, size_t key,
                              unsigned long fl,
                              size_t *hash); /**< CryptCreateHash. */
  int (*crypt_hash_data_fn)(size_t hash, const unsigned char *data,
                            unsigned long len,
                            unsigned long fl); /**< CryptHashData. */
  int (*crypt_get_hash_param_fn)(size_t hash, unsigned long param,
                                 unsigned char *data, unsigned long *len,
                                 unsigned long fl); /**< CryptGetHashParam. */
  int (*crypt_destroy_hash_fn)(size_t hash);        /**< CryptDestroyHash. */
  int (*crypt_release_context_fn)(size_t prov,
                                  unsigned long fl); /**< CryptReleaseCtx. */
  int (*crypt_derive_key_fn)(size_t prov, unsigned int alg, size_t base,
                             unsigned long fl,
                             size_t *key); /**< CryptDeriveKey. */
  int (*crypt_encrypt_fn)(size_t key, size_t hash, int final_b,
                          unsigned long fl, unsigned char *data,
                          unsigned long *len,
                          unsigned long cap); /**< CryptEncrypt. */
  int (*crypt_decrypt_fn)(size_t key, size_t hash, int final_b,
                          unsigned long fl, unsigned char *data,
                          unsigned long *len); /**< CryptDecrypt. */
  int (*crypt_destroy_key_fn)(size_t key);     /**< CryptDestroyKey. */
  int (*create_process_fn)(const char *app_name, char *cmd_line,
                           void *proc_attr, void *thread_attr,
                           int inherit_handles, unsigned long flags,
                           void *env_block, const char *cur_dir,
                           void *startup_info,
                           void *proc_info); /**< CreateProcessA. */
  unsigned long (*search_path_fn)(const char *path, const char *file_name,
                                  const char *ext, unsigned long buf_len,
                                  char *buf,
                                  char **file_part); /**< SearchPathA. */
};

/** @brief Copies default Win32 hooks for posix-core into out_hooks. */
void posix_core_get_default_win32_hooks(
    struct posix_core_win32_hooks *out_hooks);
/** @brief Installs custom Win32 hooks for posix-core (NULL resets). */
void posix_core_set_win32_hooks(const struct posix_core_win32_hooks *hooks);
/** @brief Resets internal timer, fork, and vfork tracking tables for tests. */
void posix_core_reset_process_state(int child_count, int vfork_depth,
                                    int reap_count);
/** @brief Child exit hook used by forked processes on Windows. */
void my_exit_hook(int status);
/**
 * @brief Terminates the calling process immediately via Kernel32
 * TerminateProcess without stdio flushing, atexit handlers, or DLL teardown.
 * @param[in] status Process exit status code.
 */
void posix__exit(int status);
/**
 * @brief Terminates immediately via my_exit_hook when running inside a
 * cloned fork() child process, or returns status unchanged in the parent.
 * @param[in] status Process exit status code.
 * @return Unchanged status when not in a forked child.
 */
int posix_core_fork_exit_intercept(int status);
#if defined(POSIX_CORE_HAS_RUNTIME) && !defined(__cplusplus) &&                \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS) && !defined(BB_VER) &&          \
    !defined(POSIX_CORE_SRC_BUILD)
#undef _exit
#define _exit posix__exit
#undef exit
#define exit(s) (exit)(posix_core_fork_exit_intercept(s))
#endif
/** @brief Terminates the current process via Kernel32 TerminateProcess. */
NO_DISCARD auto_win_msvc_error_t auto_win_exit(int code);
#endif

#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
/**
 * @brief Pushes a simulated vfork state frame on Windows or DOS.
 * @param[in,out] globals_slot Optional pointer to caller globals pointer slot
 * saved and restored across simulated vfork, or NULL.
 * @return 0 on success, or -1 with errno set on frame exhaustion.
 */
int awm_vfork_push(void **globals_slot);
/**
 * @brief Retrieves the active jmp_buf pointer for the current vfork frame.
 * @return Opaque pointer to the active frame's `jmp_buf`.
 */
void *awm_vfork_jb(void);
/**
 * @brief Returns the simulated child PID to the parent after vfork longjmp.
 * @return Simulated positive child process ID.
 */
int awm_vfork_parent_pid(void);
/**
 * @brief Returns current nesting depth of simulated vfork frames.
 * @return Non-negative active vfork frame depth.
 */
int awm_vfork_depth(void);
/**
 * @brief Exits a simulated vfork child frame and restores parent context.
 * @param[in] status Child exit status code.
 */
void awm_vfork_exit(int status);
/**
 * @brief Reaps a completed simulated vfork child process.
 * @param[in] pid Target process ID (`-1` or `0` for any simulated child).
 * @param[out] stat_loc Optional pointer receiving encoded wait status, or NULL.
 * @return Reaped child PID (> 0), or 0 if no matching simulated child exists.
 */
int awm_vfork_try_reap(int pid, int *stat_loc);
#endif

/**
 * @brief Returns address of process-wide pointer slot tracking BusyBox vi's
 * guarded 10240-byte text buffer across translation units.
 * @return Non-NULL pointer to the shared `void *` buffer-tracking slot.
 */
void **awm_bb_vi_buf_slot(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_CORE_H */
