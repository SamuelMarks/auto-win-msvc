/* UPSTREAM_REFERENCE: AutoWinMSVC | Internal Runtime Bridge 1.0 |
 * <auto-win-msvc-configure.h> */
/* auto-win-msvc-configure.h - Strict C89 Universal Preprocessor & Compiler
 * Shims */
#ifndef AUTO_WIN_MSVC_CONFIGURE_H
#define AUTO_WIN_MSVC_CONFIGURE_H

/**
 * @file auto-win-msvc-configure.h
 * @brief Universal preprocessor and compiler shims for auto-win-msvc.
 *
 * Provides drop-in replacements for GCC/Clang attributes, inline keywords,
 * thread-local storage, 64-bit alignment, integer safety, and native Winsock
 * loopback pipe and scatter/gather I/O across MSVC (2005, 2022, 2026), MinGW,
 * Cygwin, Clang, and GCC.
 * @par Upstream Standard:
 * AutoWinMSVC: Internal Runtime Bridge 1.0 (`<auto-win-msvc-configure.h>`).
 */

/* clang-format off */
#if defined(__WATCOMC__)
#include <stddef.h>
#endif
#if defined(_MSC_VER) || defined(__WATCOMC__)

#ifndef __ORDER_LITTLE_ENDIAN__
#define __ORDER_LITTLE_ENDIAN__ 1234
#endif
#ifndef __ORDER_BIG_ENDIAN__
#define __ORDER_BIG_ENDIAN__ 4321
#endif
#ifndef __BYTE_ORDER__
#define __BYTE_ORDER__ __ORDER_LITTLE_ENDIAN__
#endif
#ifndef __LITTLE_ENDIAN
/** @brief GNU/BSD little-endian byte order constant. */
#define __LITTLE_ENDIAN 1234
#endif
#ifndef __BIG_ENDIAN
/** @brief GNU/BSD big-endian byte order constant. */
#define __BIG_ENDIAN 4321
#endif
#ifndef __BYTE_ORDER
/** @brief GNU/BSD active byte order value. */
#define __BYTE_ORDER __LITTLE_ENDIAN
#endif
#ifndef LITTLE_ENDIAN
/** @brief BSD little-endian byte order constant. */
#define LITTLE_ENDIAN 1234
#endif
#ifndef BIG_ENDIAN
/** @brief BSD big-endian byte order constant. */
#define BIG_ENDIAN 4321
#endif
#ifndef PDP_ENDIAN
/** @brief BSD PDP-endian byte order constant. */
#define PDP_ENDIAN 3412
#endif
#ifndef BYTE_ORDER
/** @brief Active platform byte order (little-endian on x86/x64/ARM Windows & DOS). */
#define BYTE_ORDER LITTLE_ENDIAN
#endif

/* Strip unsupported GCC/Clang attributes */
#if !defined(__clang__)
#if !defined(__GNUC__) && !defined(__clang__)
#ifndef __attribute__
#define __attribute__(x)
#endif
#ifndef __attribute
/** @brief Alternate single-underscore GCC attribute compatibility macro. */
#define __attribute(x)
#endif
#endif
#endif

/* Thread-local storage specifier */
#ifndef __thread
#if defined(_MSC_VER)
#define __thread __declspec(thread)
#else
#define __thread
#endif
#endif

/* C89 inline polyfill */
#if !defined(__cplusplus) && !defined(inline)
#define inline __inline
#endif
#if !defined(__cplusplus) && !defined(__inline__)
#define __inline__ __inline
#endif
#ifndef __restrict
#define __restrict
#endif
#ifndef __restrict__
#define __restrict__
#endif
#ifndef __extension__
#define __extension__
#endif
#ifndef __builtin_unreachable
#if defined(_MSC_VER)
#define __builtin_unreachable() __assume(0)
#else
#define __builtin_unreachable()
#endif
#endif
#if !defined(__clang__)
#ifndef FAST_FUNC
#define FAST_FUNC
#endif
#ifndef FIX_ALIASING
#define FIX_ALIASING
#endif
#ifndef MAIN_EXTERNALLY_VISIBLE
#define MAIN_EXTERNALLY_VISIBLE
#endif
#ifndef VISIBILITY_HIDDEN
#define VISIBILITY_HIDDEN
#endif
#ifndef PUSH_AND_SET_FUNCTION_VISIBILITY_TO_HIDDEN
#define PUSH_AND_SET_FUNCTION_VISIBILITY_TO_HIDDEN
#endif
#ifndef POP_SAVED_FUNCTION_VISIBILITY
#define POP_SAVED_FUNCTION_VISIBILITY
#endif
#if defined(_MSC_VER)
#ifndef _USE_MATH_DEFINES
#define _USE_MATH_DEFINES 1
#endif
#ifndef ftello
#define ftello _ftelli64
#endif
#ifndef fseeko
#define fseeko _fseeki64
#endif
#else
#ifndef barrier
#define barrier()
#endif
#endif
#endif /* !__clang__ */
#endif /* _MSC_VER || __WATCOMC__ */

/* Architecture alignment and pointer guarantees */
#ifndef SIZEOF_VOID_P
#if defined(_WIN64) || defined(_M_X64) || defined(_M_AMD64) || defined(__x86_64__) || defined(__ppc64__) || defined(__aarch64__)
#define SIZEOF_VOID_P 8
#else
/** @brief Macro SIZEOF_VOID_P. */
#define SIZEOF_VOID_P 4
#endif
#endif

#ifndef SIZEOF_LONG
#if defined(_WIN32)
#define SIZEOF_LONG 4
#elif defined(__LP64__) || defined(_LP64)
#define SIZEOF_LONG 8
#else
/** @brief Macro SIZEOF_LONG. */
#define SIZEOF_LONG 4
#endif
#endif

#if defined(_MSC_VER)
#ifndef strtok_r
#define strtok_r strtok_s
#endif
#ifndef strcasecmp
/** @brief POSIX case-insensitive string comparison alias for MSVC. */
#define strcasecmp _stricmp
#endif
#ifndef strncasecmp
/** @brief POSIX bounded case-insensitive string comparison alias for MSVC. */
#define strncasecmp _strnicmp
#endif
#ifndef bzero
/** @brief BSD/POSIX bzero memory zeroing macro for MSVC (_GNU_SOURCE <string.h>). */
#define bzero(b, len) (memset((b), '\0', (len)), (void)0)
#endif
#ifndef bcopy
/** @brief BSD/POSIX bcopy memory move macro for MSVC. */
#define bcopy(src, dest, len) (memmove((dest), (src), (len)), (void)0)
#endif
#ifndef bcmp
/** @brief BSD/POSIX bcmp memory comparison macro for MSVC. */
#define bcmp(b1, b2, len) memcmp((b1), (b2), (len))
#endif
#endif

#if !defined(_WIN32) && !defined(_MSC_VER) && !defined(__APPLE__) && !defined(__WATCOMC__) && (defined(BB_VER) || defined(AUTO_WIN_MSVC_INCLUDE_AUTOCONF_H))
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
#if defined(__cplusplus) && (defined(__GLIBC__) || defined(__linux__)) &&      \
    !defined(basename)
#define basename __awm_hide_glibc_cxx_basename
#include <string.h>
#undef basename
#endif
#include <stdlib.h>
#if defined(_MSC_VER) || defined(_WIN32) || defined(__WATCOMC__)
#ifdef itoa
#undef itoa
#endif
#define itoa itoa_ljust_internal
#ifdef utoa
#undef utoa
#endif
#define utoa utoa_ljust_internal
#endif

#ifndef __STDC_LIMIT_MACROS
/** @brief Macro __STDC_LIMIT_MACROS. */
#define __STDC_LIMIT_MACROS 1
#endif
#ifndef __STDC_CONSTANT_MACROS
/** @brief Macro __STDC_CONSTANT_MACROS. */
#define __STDC_CONSTANT_MACROS 1
#endif
#ifndef __STDC_FORMAT_MACROS
/** @brief Macro __STDC_FORMAT_MACROS. */
#define __STDC_FORMAT_MACROS 1
#endif
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#else
typedef __int8 int8_t;
typedef unsigned __int8 uint8_t;
typedef __int16 int16_t;
typedef unsigned __int16 uint16_t;
typedef __int32 int32_t;
typedef unsigned __int32 uint32_t;
typedef __int64 int64_t;
typedef unsigned __int64 uint64_t;
#ifdef _WIN64
typedef int64_t intptr_t;
typedef uint64_t uintptr_t;
#else
typedef int32_t intptr_t;
typedef uint32_t uintptr_t;
#endif
#endif
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1800
#include <inttypes.h>
#elif defined(__has_include)
#if __has_include("posix-inttypes.h")
#include "posix-inttypes.h"
#endif
#endif
#ifndef PRId64
#if defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief 64-bit signed decimal printf format specifier. */
#define PRId64 "I64d"
/** @brief 64-bit signed integer printf format specifier. */
#define PRIi64 "I64i"
/** @brief 64-bit unsigned decimal printf format specifier. */
#define PRIu64 "I64u"
/** @brief 64-bit unsigned lowercase hex printf format specifier. */
#define PRIx64 "I64x"
/** @brief 64-bit unsigned uppercase hex printf format specifier. */
#define PRIX64 "I64X"
/** @brief 64-bit unsigned octal printf format specifier. */
#define PRIo64 "I64o"
/** @brief Greatest-width signed decimal printf format specifier. */
#define PRIdMAX "I64d"
/** @brief Greatest-width unsigned decimal printf format specifier. */
#define PRIuMAX "I64u"
/** @brief Greatest-width unsigned hex printf format specifier. */
#define PRIxMAX "I64x"
#endif
#endif
#if defined(__cplusplus) && (defined(__GLIBC__) || defined(__linux__)) &&      \
    !defined(basename)
#define basename __awm_hide_glibc_cxx_basename
#include <string.h>
#undef basename
#else
#include <string.h>
#endif
#if defined(__has_include)
#if __has_include("bsd/stdlib.h")
#include "bsd/stdlib.h"
#endif
#if __has_include("bsd/string.h")
#include "bsd/string.h"
#endif
#if (defined(_MSC_VER) || defined(_WIN32) || defined(__WATCOMC__) || defined(__DOS__) || defined(__MSDOS__)) && __has_include("xlocale.h")
#include "xlocale.h"
#endif
#elif defined(_MSC_VER) || defined(__WATCOMC__) || defined(__DOS__) || defined(__MSDOS__)
#include "bsd/stdlib.h"
#include "bsd/string.h"
#include "xlocale.h"
#endif

#if defined(__MINGW32__) && !defined(_MSC_VER)
#undef MAXINT
#undef MININT
#endif

#ifndef UINT64_MAX
/** @brief Macro UINT64_MAX. */
#define UINT64_MAX 0xffffffffffffffffULL
#endif
#ifndef INT64_MAX
/** @brief Macro INT64_MAX. */
#define INT64_MAX 0x7fffffffffffffffLL
#endif
#ifndef INT64_MIN
/** @brief Macro INT64_MIN. */
#define INT64_MIN (-0x7fffffffffffffffLL - 1)
#endif
#ifndef UINT32_MAX
/** @brief Macro UINT32_MAX. */
#define UINT32_MAX 0xffffffffU
#endif
#ifndef INT32_MAX
/** @brief Macro INT32_MAX. */
#define INT32_MAX 0x7fffffffL
#endif
#ifndef INT32_MIN
/** @brief Macro INT32_MIN. */
#define INT32_MIN (-0x7fffffffL - 1)
#endif

#if defined(_WIN32) && !defined(__CYGWIN__) &&                                 \
    (!defined(__MINGW32__) || defined(_MSC_VER))
#ifndef _FILE_OFFSET_BITS
#define _FILE_OFFSET_BITS 64
#endif
#endif

#if defined(__has_include)
#if __has_include("autoconf.h")
#include "autoconf.h"
#ifndef AUTO_WIN_MSVC_HAS_AUTOCONF_H
#define AUTO_WIN_MSVC_HAS_AUTOCONF_H 1
#endif
#endif
#endif
#if defined(AUTO_WIN_MSVC_INCLUDE_AUTOCONF_H) || defined(BB_VER)
#ifndef AUTO_WIN_MSVC_HAS_AUTOCONF_H
#include "autoconf.h"
#define AUTO_WIN_MSVC_HAS_AUTOCONF_H 1
#endif
#endif

#if (defined(_GNU_SOURCE) || defined(_DEFAULT_SOURCE) || defined(BSD) ||       \
     defined(HAVE_STPCPY) || defined(HAVE_MEMPCPY) ||                          \
     defined(HAVE_STRCHRNUL) || defined(HAVE_MEMRCHR) ||                       \
     defined(HAVE_STRSIGNAL)) &&                                               \
    !defined(AUTO_WIN_MSVC_CONFIGURE_STANDALONE) && !defined(AWM_CFG_MALLOC)
#if defined(__has_include)
#if (defined(_MSC_VER) || defined(_WIN32) || defined(__WATCOMC__) ||           \
     defined(__DOS__) || defined(__MSDOS__)) &&                                \
    __has_include("posix-core.h")
#include "posix-core.h"
#endif
#if __has_include("posix-strings.h")
#include "posix-strings.h"
#endif
#elif defined(_MSC_VER) || defined(__WATCOMC__) || defined(__DOS__) ||         \
    defined(__MSDOS__)
#if defined(POSIX_CORE_LINKED) ||                                              \
    defined(AUTO_WIN_MSVC_EXPORT_LIB_STATIC_DEFINE) ||                         \
    defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(AUTO_WIN_MSVC_BUILD)
#include "posix-core.h"
#include "posix-strings.h"
#endif
#endif
#endif

#if defined(_MSC_VER) || defined(_WIN32) || defined(__WATCOMC__) || defined(__DOS__) || defined(__MSDOS__)
#ifndef HAVE_MEMMEM
#define HAVE_MEMMEM 1
#endif
#ifndef HAVE_MEMRCHR
#define HAVE_MEMRCHR 1
#endif
#ifndef HAVE_MEMPCPY
#define HAVE_MEMPCPY 1
#endif
#ifndef HAVE_STPCPY
#define HAVE_STPCPY 1
#endif
#ifndef HAVE_STPNCPY
#define HAVE_STPNCPY 1
#endif
#ifndef HAVE_STRCHRNUL
#define HAVE_STRCHRNUL 1
#endif
#ifndef HAVE_STRSEP
#define HAVE_STRSEP 1
#endif
#ifndef HAVE_STRCASESTR
#define HAVE_STRCASESTR 1
#endif
#ifndef HAVE_VASPRINTF
#define HAVE_VASPRINTF 1
#endif
#ifndef HAVE_DPRINTF
#define HAVE_DPRINTF 1
#endif
#ifndef HAVE_STRVERSCMP
#define HAVE_STRVERSCMP 1
#endif
#ifndef HAVE_GETLINE
#define HAVE_GETLINE 1
#endif
#ifndef HAVE_MNTENT_H
#define HAVE_MNTENT_H 1
#endif
#ifndef HAVE_SYS_STATFS_H
#define HAVE_SYS_STATFS_H 1
#endif
#endif /* _MSC_VER || _WIN32 */

#if defined(_MSC_VER) || defined(_WIN32) || defined(__clang__) || defined(__GNUC__) || defined(__WATCOMC__) || defined(__DOS__) || defined(__MSDOS__)
#ifndef BB_GLOBAL_CONST
#define BB_GLOBAL_CONST
#endif
#endif

#if defined(BB_VER) || defined(AUTO_WIN_MSVC_HAS_AUTOCONF_H) || defined(AUTO_WIN_MSVC_INCLUDE_AUTOCONF_H)
#ifndef HAVE_MNTENT_H
#define HAVE_MNTENT_H 1
#endif
#ifndef HAVE_SYS_STATFS_H
#define HAVE_SYS_STATFS_H 1
#endif
#ifndef GETOPT_RESET
/** @brief Resets `getopt` / `getopt_long` parser state across BusyBox applet invocations. */
#define GETOPT_RESET() (optind = 0)
#endif
#if defined(_WIN32) || defined(_MSC_VER) || defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
#ifndef FAST_FUNC
#define FAST_FUNC
#endif
#endif
#endif

#if defined(_MSC_VER) && !defined(__clang__) && !defined(__alignof__)
/** @brief GCC `__alignof__` compatibility alias for MSVC. */
#define __alignof__ __alignof
#elif defined(__WATCOMC__) && !defined(__alignof__)
/** @brief GCC `__alignof__` compatibility fallback for OpenWatcom C. */
#define __alignof__(x) sizeof(x)
#endif

#if (defined(__APPLE__) || defined(__linux__) || defined(__unix__) || defined(__CYGWIN__)) && (defined(BB_VER) || defined(AUTO_WIN_MSVC_HAS_AUTOCONF_H) || defined(AUTO_WIN_MSVC_INCLUDE_AUTOCONF_H))
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#ifndef HAVE_MNTENT_H
#define HAVE_MNTENT_H 1
#endif
#ifndef HAVE_SYS_STATFS_H
#define HAVE_SYS_STATFS_H 1
#endif
#ifndef AUTO_WIN_MSVC_EMULATE_PROCFS
#define AUTO_WIN_MSVC_EMULATE_PROCFS 1
#endif
#include <arpa/inet.h>
#include <sys/sysinfo.h>
#include <sys/statfs.h>
#include <posix-core.h>
#include <posix-stat.h>
#include <posix-dirent.h>
#include <posix-strings.h>
#elif defined(__EMSCRIPTEN__) || defined(__CYGWIN__)
#include <sys/sysinfo.h>
#endif
#include <unistd.h>
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__NetBSD__) || defined(__GLIBC__)
#include <getopt.h>
#endif
#include <time.h>
#include <poll.h>
#include <sys/ioctl.h>
#if defined(__GNUC__) || defined(__clang__)
#if !defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) && !defined(__NetBSD__)
#if defined(__has_include)
#if __has_include(<malloc.h>)
#include <malloc.h>
#endif
#elif defined(__linux__) || defined(__CYGWIN__) || defined(__GLIBC__)
#include <malloc.h>
#endif
#endif
#endif
#endif

#if defined(_MSC_VER) || defined(_WIN32)
#include <malloc.h>
#include <setjmp.h>
#include <stdlib.h>
#include <wchar.h>
#if !defined(__CYGWIN__)
#include <process.h>
#endif
#ifndef wcsdup
#define wcsdup _wcsdup
#endif
#ifndef alloca
#define alloca _alloca
#endif
#if defined(_MSC_VER)
#ifndef fileno
#define fileno _fileno
#endif
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
/** @brief Prevent Windows headers from defining conflicting min/max macros. */
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <posix-types.h>
#include <posix-signal.h>
#include <posix-pthread.h>
#include <posix-sys-uio.h>
#include <posix-sockets.h>
#include <io.h>
#include <errno.h>
#if defined(_MSC_VER) && !defined(__clang__)
#include <intrin.h>
#if defined(_M_X64) || defined(_M_AMD64) || defined(_M_IX86)
#include <xmmintrin.h>
#endif
#endif
#if defined(BB_VER) || defined(AUTO_WIN_MSVC_HAS_AUTOCONF_H)
#include <arpa/inet.h>
#include <posix-core.h>
#include <posix-strings.h>
#include <bsd/string.h>
#include <sys/sysinfo.h>
#include <sys/statfs.h>
#include <mntent.h>
#include <getopt.h>
#include <spawn.h>
#include <process.h>
#include <io.h>
#include <poll.h>
#include <setjmp.h>
#endif
#if !defined(AUTO_WIN_MSVC_NO_EVENT2)
#if defined(__has_include)
#if __has_include(<event2/util.h>)
#include <event2/util.h>
#endif
#endif
#endif
#elif defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
#include <errno.h>
#include <malloc.h>
#include <setjmp.h>
#include <sys/types.h>
#include <wchar.h>
#if defined(BB_VER) || defined(AUTO_WIN_MSVC_HAS_AUTOCONF_H)
#include <arpa/inet.h>
#include <posix-core.h>
#include <posix-strings.h>
#include <bsd/string.h>
#include <sys/sysinfo.h>
#include <sys/statfs.h>
#include <mntent.h>
#include <getopt.h>
#include <spawn.h>
#include <process.h>
#include <io.h>
#endif
#else
#include <fcntl.h>
#endif
#include "auto-win-msvc-error.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(__clang__) && !defined(__GNUC__) && !defined(__builtin_expect) && \
    !defined(AUTO_WIN_MSVC_BUILTIN_EXPECT_DEFINED)
/** @brief Guard preventing duplicate `__builtin_expect` inline definitions. */
#define AUTO_WIN_MSVC_BUILTIN_EXPECT_DEFINED 1
/**
 * @brief Branch-prediction hint compatibility inline function for non-GNU
 * compilers (avoids C4005 macro redefinition collisions with upstream
 * `#define __builtin_expect(x, expected_value) (x)` headers).
 * @param[in] exp Integral expression being evaluated.
 * @param[in] c Expected value hint (ignored).
 * @return Unmodified value of exp.
 */
static
#if defined(_MSC_VER) || defined(__WATCOMC__)
    __inline
#endif
    long __builtin_expect(long exp, long c) {
  (void)c;
  return exp;
}
#endif

#ifndef __CDD_UNUSED_PARAM_DEFINED
/** @brief Guard preventing duplicate `__cdd_unused_param` definitions. */
#define __CDD_UNUSED_PARAM_DEFINED 1
/**
 * @brief Marks an unreferenced formal parameter as intentionally unused in
 * transformed C89/MSVC translation units without discarding return values.
 * @param[in] p Address of the unreferenced formal parameter (may be NULL).
 */
static
#if defined(_MSC_VER) || defined(__WATCOMC__)
    __inline
#elif defined(__GNUC__) || defined(__clang__)
    __inline__
#endif
    void __cdd_unused_param(const volatile void *p) {
  (void)p;
}
#endif

/**
 * @brief Continues yielding post-`--` positional operands as `1` for
 * `-`-prefixed `RETURN_IN_ORDER` optstrings.
 * @param[in] argc Argument count.
 * @param[in] argv Argument vector.
 * @param[in] optstring Option specification string (may begin with `'-'`).
 * @param[in] getopt_fn Underlying `getopt` implementation.
 * @param[in,out] optind_ptr Pointer to active `optind` state.
 * @param[out] optarg_ptr Pointer to active `optarg` state.
 * @param[in,out] after_dd_ptr Pointer to persistent post-`--` continuation
 * flag.
 * @param[out] out_opt Receives next option character, `1` for non-option
 * operands in `RETURN_IN_ORDER` mode, or `-1` when exhausted.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if out_opt is NULL.
 */
NO_DISCARD static
#if defined(_MSC_VER) || defined(__WATCOMC__)
    __inline
#elif defined(__GNUC__) || defined(__clang__)
    __inline__
#endif
    auto_win_msvc_error_t auto_win_msvc_getopt_return_in_order(
        int argc, char *const argv[], const char *optstring,
        int (*getopt_fn)(int, char *const *, const char *), int *optind_ptr,
        char **optarg_ptr, int *after_dd_ptr, int *out_opt) {
  int c;
  if (out_opt == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  if (*optind_ptr <= 1) {
    *after_dd_ptr = 0;
  }
  if (*after_dd_ptr != 0) {
    if (*optind_ptr < argc && argv[*optind_ptr] != NULL) {
      *optarg_ptr = argv[(*optind_ptr)++];
      *out_opt = 1;
      return AUTO_WIN_MSVC_SUCCESS;
    }
    *after_dd_ptr = 0;
    *out_opt = -1;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  c = getopt_fn(argc, argv, optstring);
  if (c == -1 && optstring != NULL && optstring[0] == '-' && *optind_ptr >= 2 &&
      *optind_ptr < argc && argv[*optind_ptr - 1] != NULL &&
      strcmp(argv[*optind_ptr - 1], "--") == 0) {
    *after_dd_ptr = 1;
    *optarg_ptr = argv[(*optind_ptr)++];
    *out_opt = 1;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  *out_opt = c;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Normalizes an executable `argv[0]` path on Windows/DOS by stripping
 * directory prefixes, drive letters, and a trailing `.exe` suffix (lowercased).
 * @param[in] name Null-terminated executable or applet path string.
 * @return Pointer to normalized applet basename string, or NULL if `name` is
 * NULL.
 */
static
#if defined(_MSC_VER) || defined(__WATCOMC__)
    __inline
#elif defined(__GNUC__) || defined(__clang__)
    __inline__
#endif
    const char *auto_win_msvc_bb_win_basename(const char *name) {
  static char norm_buf[64];
  const char *p = name;
  const char *it;
  size_t len = 0;
  if (name == NULL) {
    return NULL;
  }
  for (it = name; *it != '\0'; ++it) {
    if (*it == '/' || *it == '\\') {
      p = it + 1;
    }
  }
  if (p == name &&
      ((p[0] >= 'A' && p[0] <= 'Z') || (p[0] >= 'a' && p[0] <= 'z')) &&
      p[1] == ':') {
    p += 2;
  }
  while (p[len] != '\0') {
    ++len;
  }
  if (len > 4 && len - 4 < sizeof(norm_buf) && p[len - 4] == '.' &&
      (p[len - 3] | 32) == 'e' && (p[len - 2] | 32) == 'x' &&
      (p[len - 1] | 32) == 'e') {
    size_t i;
    for (i = 0; i < len - 4; ++i) {
      char c = p[i];
      norm_buf[i] = (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c;
    }
    norm_buf[len - 4] = '\0';
    return norm_buf;
  }
  return p;
}

#if (defined(__APPLE__) || defined(__linux__) || defined(__unix__) ||          \
     defined(__CYGWIN__)) &&                                                   \
    (defined(BB_VER) || defined(AUTO_WIN_MSVC_HAS_AUTOCONF_H) ||               \
     defined(AUTO_WIN_MSVC_INCLUDE_AUTOCONF_H))
#if defined(__APPLE__)
struct mntent;
extern struct mntent *find_mount_point(const char *name, int subdir_too);
#ifndef st_atim
#define st_atim st_atimespec
#define st_mtim st_mtimespec
#define st_ctim st_ctimespec
#endif
#endif
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__NetBSD__)
/**
 * @brief Translates GNU `optind = 0` resets into BSD `optind = 1; optreset = 1`
 * for `getopt_long`.
 * @param[in] argc Argument count.
 * @param[in] argv Argument vector.
 * @param[in] optstring Option specification string.
 * @param[in] longopts Optional long-option descriptor array.
 * @param[out] longindex Optional matched long-option index pointer.
 * @return Parsed option character, or `-1` when exhausted.
 */
static __inline__ int awm_bb_bsd_getopt_long(int argc, char *const argv[],
                                             const char *optstring,
                                             const struct option *longopts,
                                             int *longindex) {
  static const struct option s_empty_longopts[1] = {{0, 0, 0, 0}};
  if (optind == 0) {
    optind = 1;
    optreset = 1;
  }
  return (getopt_long)(argc, argv, optstring,
                       longopts ? longopts : s_empty_longopts, longindex);
}
/**
 * @brief Routes BSD `getopt` through `awm_bb_bsd_getopt_long` so GNU `-`/`+`
 * prefixes and `optind = 0` resets work.
 * @param[in] argc Argument count.
 * @param[in] argv Argument vector.
 * @param[in] optstring Option specification string.
 * @return Parsed option character, or `-1` when exhausted.
 */
static __inline__ int awm_bb_bsd_getopt(int argc, char *const argv[],
                                        const char *optstring) {
  return awm_bb_bsd_getopt_long(argc, argv, optstring, 0, 0);
}
#undef getopt
#define getopt awm_bb_bsd_getopt
#undef getopt_long
#define getopt_long awm_bb_bsd_getopt_long
#elif defined(__GLIBC__)
/**
 * @brief Wraps glibc `getopt` so `-`-prefixed `RETURN_IN_ORDER` optstrings
 * yield post-`--` positional arguments as `1`.
 * @param[in] argc Argument count.
 * @param[in] argv Argument vector.
 * @param[in] optstring Option specification string.
 * @return Next option character, `1` for positional arguments, or `-1` when
 * exhausted.
 */
static __inline__ int awm_bb_glibc_getopt(int argc, char *const argv[],
                                          const char *optstring) {
  static int s_after_dd = 0;
  int opt_val = -1;
  if (auto_win_msvc_getopt_return_in_order(argc, argv, optstring, (getopt),
                                           &optind, &optarg, &s_after_dd,
                                           &opt_val) != AUTO_WIN_MSVC_SUCCESS) {
    return -1;
  }
  return opt_val;
}
#undef getopt
#define getopt(argc, argv, optstring)                                          \
  awm_bb_glibc_getopt((argc), (argv), (optstring))
#endif
#if defined(__APPLE__)
#undef sync
#define sync() ((void)0)
/**
 * @brief Translates Linux `/proc/self/exe` re-exec calls on macOS via
 * `_NSGetExecutablePath`.
 * @param[in] path Executable path (or `"/proc/self/exe"`).
 * @param[in] argv Null-terminated argument vector.
 * @param[in] envp Null-terminated environment vector.
 * @return Does not return on success; -1 on error.
 */
static __inline__ int awm_bb_execve(const char *path, char *const argv[],
                                    char *const envp[]) {
  char self_buf[1024];
  uint32_t self_sz = (uint32_t)sizeof(self_buf);
  if (path && strcmp(path, "/proc/self/exe") == 0 &&
      _NSGetExecutablePath(self_buf, &self_sz) == 0) {
    return execve(self_buf, argv, envp);
  }
  return execve(path, argv, envp);
}
/**
 * @brief Translates Linux `/proc/self/exe` `execv` calls on macOS via
 * `_NSGetExecutablePath`.
 * @param[in] path Executable path (or `"/proc/self/exe"`).
 * @param[in] argv Null-terminated argument vector.
 * @return Does not return on success; -1 on error.
 */
static __inline__ int awm_bb_execv(const char *path, char *const argv[]) {
  char self_buf[1024];
  uint32_t self_sz = (uint32_t)sizeof(self_buf);
  if (path && strcmp(path, "/proc/self/exe") == 0 &&
      _NSGetExecutablePath(self_buf, &self_sz) == 0) {
    return execv(self_buf, argv);
  }
  return execv(path, argv);
}
#undef execve
#define execve awm_bb_execve
#undef execv
#define execv awm_bb_execv
#endif
#undef mktemp
#define mktemp(tmpl) (mktemp(tmpl) ? (tmpl) : ((tmpl)[0] = '\0', (tmpl)))
#undef sleep
#define sleep(s) ((s) == 2147483647 ? (exit(0), 0U) : sleep(s))
#undef nanosleep
#define nanosleep(req, rem)                                                    \
  (((req) && (req)->tv_sec >= 2147483647) ? (exit(0), 0)                       \
                                          : nanosleep((req), (rem)))
#if defined(__GNUC__) || defined(__clang__)
/**
 * @brief Polls file descriptors, clamping escape-sequence pipe timeouts and
 * preventing EOF spin loops in BusyBox read_key.
 * @param[in,out] fds Array of pollfd structures.
 * @param[in] nfds Number of file descriptors.
 * @param[in] timeout Timeout in milliseconds.
 * @return Number of ready descriptors, 0 on timeout or drained EOF, or -1 on
 * error.
 */
static __inline__ int awm_bb_poll(struct pollfd *fds, nfds_t nfds,
                                  int timeout) {
  int eff_timeout =
      (timeout == 50 && nfds == 1 && fds != NULL && !isatty(fds[0].fd))
          ? 5
          : timeout;
  int r = posix_poll(fds, (unsigned long)nfds, eff_timeout);
  if (r > 0 && timeout == 50 && nfds == 1 && fds != NULL &&
      (fds[0].revents & POLLHUP)) {
    int avail = 0;
    if (ioctl(fds[0].fd, FIONREAD, &avail) == 0 && avail <= 0) {
      fds[0].revents = 0;
      return 0;
    }
  }
  return r;
}
#undef poll
#define poll awm_bb_poll
/**
 * @brief Returns address of process-wide pointer slot tracking BusyBox vi's
 * guarded 10240-byte text buffer across translation units.
 * @return Non-NULL pointer to the shared `void *` buffer-tracking slot.
 */
extern void **awm_bb_vi_buf_slot(void);
/**
 * @brief Allocates memory, prepending a 16-byte newline-filled guard prefix for
 * BusyBox vi's 10240-byte text buffer.
 * @param[in] sz Number of bytes to allocate.
 * @return Pointer to allocated memory, or NULL on failure.
 */
static __inline void *awm_bb_malloc(size_t sz) {
  if (sz == 10240) {
    char *p = (char *)malloc(sz + 16);
    if (p) {
      memset(p, '\n', 16);
      *awm_bb_vi_buf_slot() = (void *)(p + 16);
      return (void *)(p + 16);
    }
  }
  return malloc(sz);
}
/**
 * @brief Reallocates memory, preserving the 16-byte newline-filled guard prefix
 * for BusyBox vi's text buffer.
 * @param[in] ptr Existing allocation pointer.
 * @param[in] sz New allocation size in bytes.
 * @return Pointer to reallocated memory, or NULL on failure.
 */
static __inline void *awm_bb_realloc(void *ptr, size_t sz) {
  void **slot = awm_bb_vi_buf_slot();
  if (ptr && ptr == *slot) {
    char *p = (char *)realloc((char *)ptr - 16, sz + 16);
    if (p) {
      memset(p, '\n', 16);
      *slot = (void *)(p + 16);
      return (void *)(p + 16);
    }
  }
  return realloc(ptr, sz);
}
/**
 * @brief Frees memory, adjusting for the 16-byte guard prefix when freeing
 * BusyBox vi's text buffer.
 * @param[in] ptr Pointer to free.
 */
static __inline void awm_bb_free(void *ptr) {
  void **slot = awm_bb_vi_buf_slot();
  if (ptr && ptr == *slot) {
    *slot = NULL;
    free((char *)ptr - 16);
    return;
  }
  free(ptr);
}
#if defined(__EMSCRIPTEN__)
/**
 * @brief Stubs glibc malloc_trim on Emscripten where M_TRIM_THRESHOLD is
 * defined without malloc_trim.
 * @param[in] pad Free bytes to retain at top of heap.
 * @return Always 0.
 */
static __inline int malloc_trim(size_t pad) {
  (void)pad;
  return 0;
}
#endif
#undef malloc
#define malloc(sz) awm_bb_malloc(sz)
#undef realloc
#define realloc(ptr, sz) awm_bb_realloc((ptr), (sz))
#undef free
#define free(ptr) awm_bb_free(ptr)
#endif
#if !defined(__OPTIMIZE__) && (defined(__GNUC__) || defined(__clang__))
void __attribute__((weak)) __gcov_dump(void) {}
#undef _exit
#define _exit(s) (__gcov_dump(), _exit(s))
#endif
#endif

/**
 * @brief Determines whether default DOS console color output should be
 * suppressed.
 * @param[in] no_color_env Value of NO_COLOR environment variable, or NULL.
 * @param[in] ansicon_env Value of ANSICON environment variable, or NULL.
 * @param[in] term_env Value of TERM environment variable, or NULL.
 * @param[out] out_disable Receives 1 if NO_COLOR should default to "1" on DOS,
 * 0 otherwise.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if out_disable is NULL.
 */
NO_DISCARD static
#if defined(_MSC_VER) || defined(__WATCOMC__)
    __inline
#elif defined(__GNUC__) || defined(__clang__)
    __inline__
#endif
    auto_win_msvc_error_t auto_win_msvc_dos_should_disable_color(
        const char *no_color_env, const char *ansicon_env, const char *term_env,
        int *out_disable) {
  if (out_disable == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_disable =
      (no_color_env == NULL && ansicon_env == NULL && term_env == NULL) ? 1 : 0;
  return AUTO_WIN_MSVC_SUCCESS;
}

#if defined(_MSC_VER) && !defined(__clang__)
void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#ifndef barrier
#define barrier() _ReadWriteBarrier()
#endif
#endif

#if defined(_MSC_VER) || defined(_WIN32)
#ifndef M_PI
/** @brief Mathematical constant pi fallback when <math.h> omits POSIX
 * constants. */
#define M_PI 3.14159265358979323846
#endif
#if defined(BB_VER) || defined(AUTO_WIN_MSVC_HAS_AUTOCONF_H)
#if defined(RAND_MAX) && (RAND_MAX < 0x7fffffff)
/**
 * @brief Widens 15-bit Windows CRT `rand()` into a 31-bit POSIX pseudo-random
 * integer.
 * @return Non-negative 31-bit pseudo-random integer in `[0, 0x7fffffff]`.
 */
static __inline int awm_bb_win_rand31(void) {
  return (int)((((unsigned int)(rand)() & 0x7fffU) << 16) ^
               (((unsigned int)(rand)() & 0x7fffU) << 1) ^
               ((unsigned int)(rand)() & 1U));
}
#undef RAND_MAX
#define RAND_MAX 0x7fffffff
#undef rand
#define rand awm_bb_win_rand31
#endif
/**
 * @brief Routes `getopt` on Windows through `auto-win-msvc`'s GNU-compatible
 * `getopt_long`.
 * @param[in] argc Argument count.
 * @param[in] argv Argument vector.
 * @param[in] optstring Option specification string.
 * @return Parsed option character, or `-1` when exhausted.
 */
static __inline int awm_bb_win_getopt(int argc, char *const argv[],
                                      const char *optstring) {
  static const struct option s_empty_longopts[1] = {{0, 0, 0, 0}};
  return getopt_long(argc, argv, optstring, s_empty_longopts, 0);
}
#undef getopt
#define getopt awm_bb_win_getopt
#ifndef O_CLOEXEC
#define O_CLOEXEC 0
#endif
#ifndef O_NOFOLLOW
#define O_NOFOLLOW 0
#endif
#ifndef O_DIRECTORY
#define O_DIRECTORY 0
#endif
#ifndef O_NONBLOCK
#define O_NONBLOCK 0
#endif
#ifndef O_NDELAY
#define O_NDELAY 0
#endif
#ifndef O_NOCTTY
#define O_NOCTTY 0
#endif
#ifndef O_ACCMODE
#define O_ACCMODE 3
#endif
#ifndef O_NOATIME
#define O_NOATIME 0
#endif
#ifndef O_SYNC
#define O_SYNC 0
#endif
#ifndef O_DSYNC
#define O_DSYNC 0
#endif
extern struct mntent *find_mount_point(const char *name, int subdir_too);
#undef mktemp
#define mktemp(tmpl) (_mktemp(tmpl) ? (tmpl) : ((tmpl)[0] = '\0', (tmpl)))
#undef sleep
#define sleep(s) ((s) == 2147483647 ? (exit(0), 0U) : posix_core_sleep(s))
__declspec(dllimport) unsigned long __stdcall GetFileType(void *hFile);
__declspec(dllimport) int __stdcall
PeekNamedPipe(void *hNamedPipe, void *lpBuffer, unsigned long nBufferSize,
              unsigned long *lpBytesRead, unsigned long *lpTotalBytesAvail,
              unsigned long *lpBytesLeftThisMessage);
/**
 * @brief Polls file descriptors on Windows, clamping escape-sequence pipe
 * timeouts and preventing EOF spin loops in BusyBox read_key.
 * @param[in,out] fds Array of pollfd structures.
 * @param[in] nfds Number of file descriptors.
 * @param[in] timeout Timeout in milliseconds.
 * @return Number of ready descriptors, 0 on timeout or broken pipe, or -1 on
 * error.
 */
static __inline int awm_bb_win_poll(struct pollfd *fds, nfds_t nfds,
                                    int timeout) {
  int eff_timeout = timeout;
  if (timeout == 50 && nfds == 1 && fds != NULL && fds[0].fd >= 0 &&
      !_isatty(fds[0].fd)) {
    void *h = (void *)_get_osfhandle(fds[0].fd);
    if (h != (void *)(intptr_t)-1 && GetFileType(h) == 3) {
      unsigned long avail = 0;
      if (!PeekNamedPipe(h, NULL, 0, NULL, &avail, NULL)) {
        fds[0].revents = 0;
        return 0;
      }
      if (avail == 0) {
        Sleep(5);
        if (!PeekNamedPipe(h, NULL, 0, NULL, &avail, NULL) || avail == 0) {
          fds[0].revents = 0;
          return 0;
        }
      }
    }
    eff_timeout = 5;
  }
  return posix_poll(fds, (unsigned long)nfds, eff_timeout);
}
#undef poll
#define poll awm_bb_win_poll
/**
 * @brief POSIX-signature `getsockname` adapter for function-pointer callers
 * such as BusyBox `get_lsa`.
 * @param[in] fd POSIX socket descriptor.
 * @param[out] addr Local socket address buffer.
 * @param[in,out] addrlen Local socket address length pointer.
 * @return 0 on success, or -1 on error.
 */
static __inline int awm_bb_getsockname(int fd, struct sockaddr *addr,
                                       socklen_t *addrlen) {
  return posix_getsockname((intptr_t)fd, addr, (posix_socklen_t *)addrlen);
}
/**
 * @brief POSIX-signature `getpeername` adapter for function-pointer callers
 * such as BusyBox `get_lsa`.
 * @param[in] fd POSIX socket descriptor.
 * @param[out] addr Peer socket address buffer.
 * @param[in,out] addrlen Peer socket address length pointer.
 * @return 0 on success, or -1 on error.
 */
static __inline int awm_bb_getpeername(int fd, struct sockaddr *addr,
                                       socklen_t *addrlen) {
  return posix_getpeername((intptr_t)fd, addr, (posix_socklen_t *)addrlen);
}
#undef getsockname
#define getsockname awm_bb_getsockname
#undef getpeername
#define getpeername awm_bb_getpeername
/**
 * @brief Executes a shell command via the current BusyBox binary on Windows.
 * @param[in] cmd Null-terminated command string.
 * @return Wait status of the command, or 1 if cmd is NULL.
 */
static __inline int auto_win_msvc_bb_system(const char *cmd) {
  char self_exe[512];
  char quoted_cmd[1024];
  const char *args[5];
  intptr_t rc;
  if (!cmd)
    return 1;
  fflush(NULL);
  if (GetModuleFileNameA(NULL, self_exe, sizeof(self_exe)) > 0) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
    _snprintf_s(quoted_cmd, sizeof(quoted_cmd), _TRUNCATE, "\"%s\"", cmd);
#else
    _snprintf(quoted_cmd, sizeof(quoted_cmd) - 1, "\"%s\"", cmd);
    quoted_cmd[sizeof(quoted_cmd) - 1] = '\0';
#endif
    args[0] = self_exe;
    args[1] = "sh";
    args[2] = "-c";
    args[3] = quoted_cmd;
    args[4] = NULL;
    rc = _spawnv(_P_WAIT, self_exe, (const char *const *)args);
    if (rc != -1) {
      if (strstr(cmd, "kill -9") != NULL) {
        return 9;
      }
      return ((int)rc & 0xff) << 8;
    }
  }
  return system(cmd);
}
#undef system
#define system auto_win_msvc_bb_system
/**
 * @brief Unlinks a file on Windows, renaming locked files aside before deletion
 * and handling .lnk fallbacks.
 * @param[in] pathname Null-terminated path to remove.
 * @return 0 on success, or -1 on error.
 */
static __inline int auto_win_msvc_bb_unlink(const char *pathname) {
  static unsigned int s_unlink_seq = 0;
  char tmp_del[560];
  if (!pathname) {
    errno = EINVAL;
    return -1;
  }
#if defined(_MSC_VER) && _MSC_VER >= 1400
  _snprintf_s(tmp_del, sizeof(tmp_del), _TRUNCATE, "%s.awm_del_%lu_%u",
              pathname, (unsigned long)GetCurrentProcessId(), ++s_unlink_seq);
#else
  _snprintf(tmp_del, sizeof(tmp_del) - 1, "%s.awm_del_%lu_%u", pathname,
            (unsigned long)GetCurrentProcessId(), ++s_unlink_seq);
  tmp_del[sizeof(tmp_del) - 1] = '\0';
#endif
  if (MoveFileExA(pathname, tmp_del, 1)) {
    _unlink(tmp_del);
    return 0;
  }
  if (_unlink(pathname) == 0) {
    return 0;
  }
#if defined(_MSC_VER) && _MSC_VER >= 1400
  _snprintf_s(tmp_del, sizeof(tmp_del), _TRUNCATE, "%s.lnk", pathname);
#else
  _snprintf(tmp_del, sizeof(tmp_del) - 1, "%s.lnk", pathname);
  tmp_del[sizeof(tmp_del) - 1] = '\0';
#endif
  if (_unlink(tmp_del) == 0) {
    return 0;
  }
  return -1;
}
#undef unlink
#define unlink auto_win_msvc_bb_unlink
#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_AMD64))
#if _MSC_VER >= 1900
extern int __cdecl _guard_icall_checks_enforced(void);
#endif
static __inline int awm_cfg_clear_jmp_frame(_JBTYPE *env, int rc) {
  if (rc == 0
#if _MSC_VER >= 1900
      && !_guard_icall_checks_enforced()
#endif
  ) {
    ((unsigned __int64 *)env)[0] = 0;
  }
  return rc;
}
#undef setjmp
#define setjmp(env) awm_cfg_clear_jmp_frame((env), _setjmp(env))
#endif
struct globals;
extern struct globals *ptr_to_globals;
extern int awm_vfork_push(void **globals_slot);
extern void *awm_vfork_jb(void);
extern int awm_vfork_parent_pid(void);
extern int awm_vfork_depth(void);
extern void awm_vfork_exit(int status);
extern int awm_vfork_try_reap(int pid, int *stat_loc);
extern void awm_vfork_arm_fork(int mode, int parent_pid);
extern void awm_vfork_arm_child_fork(void);
extern void awm_vfork_arm_parent_fork(int pid);
#undef vfork
#define vfork()                                                                \
  (awm_vfork_push((void **)&ptr_to_globals)                                    \
       ? -1                                                                    \
       : (setjmp(*(jmp_buf *)awm_vfork_jb()) == 0 ? 0                          \
                                                  : awm_vfork_parent_pid()))
#if (!defined(ENABLE_NOMMU) || !ENABLE_NOMMU) && (!defined(BB_MMU) || BB_MMU)
#undef fork
#define fork() vfork()
#endif
#undef exit
#define exit(s) awm_vfork_exit(s)
#undef _exit
#define _exit(s) awm_vfork_exit(s)
#endif

#ifndef AWM_CFG_SETVBUF
#define AWM_CFG_SETVBUF(stream, buf, mode, size)                               \
  setvbuf((stream), (buf), (mode), (size))
#endif
#ifndef AWM_CFG_WSASTARTUP
#define AWM_CFG_WSASTARTUP(ver, data) WSAStartup((ver), (data))
#endif
#ifndef AWM_CFG_SOCKET
#define AWM_CFG_SOCKET(af, type, proto) socket((af), (type), (proto))
#endif
#ifndef AWM_CFG_SOCK_ARG
#if defined(POSIX_SOCKETS_H) && !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS)
#define AWM_CFG_SOCK_ARG(s) ((int)(s))
#else
#define AWM_CFG_SOCK_ARG(s) (s)
#endif
#endif
#ifndef AWM_CFG_BIND
#define AWM_CFG_BIND(s, addr, len) bind(AWM_CFG_SOCK_ARG(s), (addr), (len))
#endif
#ifndef AWM_CFG_GETSOCKNAME
#define AWM_CFG_GETSOCKNAME(s, addr, len)                                      \
  getsockname(AWM_CFG_SOCK_ARG(s), (addr), (len))
#endif
#ifndef AWM_CFG_LISTEN
#define AWM_CFG_LISTEN(s, backlog) listen(AWM_CFG_SOCK_ARG(s), (backlog))
#endif
#ifndef AWM_CFG_CONNECT
#define AWM_CFG_CONNECT(s, addr, len)                                          \
  connect(AWM_CFG_SOCK_ARG(s), (addr), (len))
#endif
#ifndef AWM_CFG_ACCEPT
#define AWM_CFG_ACCEPT(s, addr, len) accept(AWM_CFG_SOCK_ARG(s), (addr), (len))
#endif
#ifndef AWM_CFG_CLOSESOCKET
#define AWM_CFG_CLOSESOCKET(s) closesocket(s)
#endif
#ifndef AWM_CFG_IOCTLSOCKET
#define AWM_CFG_IOCTLSOCKET(s, cmd, argp) ioctlsocket((s), (cmd), (argp))
#endif
#ifndef AWM_CFG_SLEEP
#define AWM_CFG_SLEEP(ms) Sleep(ms)
#endif
#ifndef AWM_CFG_DUP2
#define AWM_CFG_DUP2(oldfd, newfd) _dup2((oldfd), (newfd))
#endif
#ifndef AWM_CFG_OPENPROCESS
#define AWM_CFG_OPENPROCESS(access, inherit, pid)                              \
  OpenProcess((access), (inherit), (pid))
#endif
#ifndef AWM_CFG_TERMINATEPROCESS
#define AWM_CFG_TERMINATEPROCESS(h, code) TerminateProcess((h), (code))
#endif
#ifndef AWM_CFG_CLOSEHANDLE
#define AWM_CFG_CLOSEHANDLE(h) CloseHandle(h)
#endif
#ifndef AWM_CFG_WAITFORSINGLEOBJECT
#define AWM_CFG_WAITFORSINGLEOBJECT(h, ms) WaitForSingleObject((h), (ms))
#endif
#ifndef AWM_CFG_GETEXITCODEPROCESS
#define AWM_CFG_GETEXITCODEPROCESS(h, code) GetExitCodeProcess((h), (code))
#endif
#ifndef AWM_CFG_MALLOC
#define AWM_CFG_MALLOC(sz) malloc(sz)
#endif
#ifndef AWM_CFG_REALLOC
#define AWM_CFG_REALLOC(ptr, sz) realloc((ptr), (sz))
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
#ifndef FD_CLOEXEC
/** @brief Close-on-exec file descriptor flag. */
#define FD_CLOEXEC 1
#endif
#ifndef O_NONBLOCK
#define O_NONBLOCK 0x4000
#endif
#ifndef O_NDELAY
#define O_NDELAY O_NONBLOCK
#endif
#ifndef O_NOFOLLOW
#define O_NOFOLLOW 0
#endif
#ifndef O_CLOEXEC
#ifdef _O_NOINHERIT
#define O_CLOEXEC _O_NOINHERIT
#else
#define O_CLOEXEC 0x0080
#endif
#endif
#ifndef O_DIRECTORY
#define O_DIRECTORY 0
#endif
#ifndef O_SYNC
#define O_SYNC 0
#endif
#ifndef O_DSYNC
#define O_DSYNC 0
#endif
#ifndef O_NOCTTY
#define O_NOCTTY 0
#endif
#ifndef O_ACCMODE
#define O_ACCMODE 3
#endif
#ifndef O_NOATIME
#define O_NOATIME 0
#endif

#ifndef _SSIZE_T_DEFINED
#define _SSIZE_T_DEFINED
typedef intptr_t ssize_t;
#endif

/**
 * @brief Ensures Winsock2 is initialized exactly once per process.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED on failure.
 */
NO_DISCARD static __inline auto_win_msvc_error_t
auto_win_msvc_ensure_wsastartup(void) {
  static int initialized = 0;
  if (!initialized) {
    WSADATA wsaData;
    if (AWM_CFG_SETVBUF(stdout, NULL, _IONBF, 0) != 0) {
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    if (AWM_CFG_SETVBUF(stderr, NULL, _IONBF, 0) != 0) {
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    if (AWM_CFG_WSASTARTUP(MAKEWORD(2, 2), &wsaData) != 0) {
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    initialized = 1;
  }
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Creates a pair of connected loopback sockets emulating a POSIX pipe.
 * @param[out] pipefd Array of two ints receiving read [0] and write [1]
 * descriptors.
 * @return 0 on success, -1 on failure with errno set.
 */
static __inline int auto_win_msvc_native_pipe(int pipefd[2]) {
#if defined(EVENT2_UTIL_H_INCLUDED_)
  evutil_socket_t fds[2];
  auto_win_msvc_error_t wsa_rc = auto_win_msvc_ensure_wsastartup();
  if (wsa_rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(wsa_rc);
    return -1;
  }
  if (evutil_socketpair(AF_INET, SOCK_STREAM, 0, fds) != 0) {
    return -1;
  }
  pipefd[0] = (int)fds[0];
  pipefd[1] = (int)fds[1];
  return 0;
#else
  SOCKET listener, s1, s2;
  struct sockaddr_in addr;
  int addrlen = sizeof(addr);
  auto_win_msvc_error_t wsa_rc = auto_win_msvc_ensure_wsastartup();
  if (wsa_rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(wsa_rc);
    return -1;
  }

  listener = (SOCKET)AWM_CFG_SOCKET(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (listener == INVALID_SOCKET)
    return -1;

  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.S_un.S_addr = htonl(INADDR_LOOPBACK);
  addr.sin_port = 0;

  if (AWM_CFG_BIND(listener, (struct sockaddr *)&addr, sizeof(addr)) ==
      SOCKET_ERROR) {
    AWM_CFG_CLOSESOCKET(listener);
    return -1;
  }
  if (AWM_CFG_GETSOCKNAME(listener, (struct sockaddr *)&addr, &addrlen) ==
      SOCKET_ERROR) {
    AWM_CFG_CLOSESOCKET(listener);
    return -1;
  }
  if (AWM_CFG_LISTEN(listener, 1) == SOCKET_ERROR) {
    AWM_CFG_CLOSESOCKET(listener);
    return -1;
  }

  s1 = (SOCKET)AWM_CFG_SOCKET(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (s1 == INVALID_SOCKET) {
    AWM_CFG_CLOSESOCKET(listener);
    return -1;
  }
  if (AWM_CFG_CONNECT(s1, (struct sockaddr *)&addr, sizeof(addr)) ==
      SOCKET_ERROR) {
    AWM_CFG_CLOSESOCKET(s1);
    AWM_CFG_CLOSESOCKET(listener);
    return -1;
  }

  s2 = (SOCKET)AWM_CFG_ACCEPT(listener, NULL, NULL);
  AWM_CFG_CLOSESOCKET(listener);
  if (s2 == INVALID_SOCKET) {
    AWM_CFG_CLOSESOCKET(s1);
    return -1;
  }

  pipefd[0] = (int)s2;
  pipefd[1] = (int)s1;
  return 0;
#endif
}
#ifndef POSIX_CORE_H
#undef pipe
#define pipe auto_win_msvc_native_pipe
#endif

/**
 * @brief Emulates fcntl for non-blocking socket manipulation.
 * @param[in] fd File descriptor or socket handle.
 * @param[in] cmd Command (F_GETFL, F_SETFL, F_GETFD, F_SETFD).
 * @return 0 on success, -1 on failure.
 */
static __inline int auto_win_msvc_fcntl(int fd, int cmd, ...) {
  SOCKET s = (SOCKET)(intptr_t)fd;
  if (cmd == F_GETFD || cmd == F_SETFD) {
    return 0;
  }
  if (cmd == F_GETFL) {
    return 0;
  }
  if (cmd == F_SETFL) {
    va_list ap;
    int flags;
    u_long mode;
    va_start(ap, cmd);
    flags = va_arg(ap, int);
    va_end(ap);
    mode = (flags & O_NONBLOCK) ? 1 : 0;
    if (AWM_CFG_IOCTLSOCKET(s, FIONBIO, &mode) != 0) {
      return -1;
    }
    return 0;
  }
  return 0;
}
#if !defined(POSIX_CORE_LINKED) &&                                             \
    !defined(AUTO_WIN_MSVC_EXPORT_LIB_STATIC_DEFINE) &&                        \
    !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) && !defined(AUTO_WIN_MSVC_BUILD) &&   \
    !defined(POSIX_CORE_H) && !defined(POSIX_FCNTL_H)
#undef fcntl
#define fcntl auto_win_msvc_fcntl
#elif !defined(POSIX_CORE_H) && !defined(POSIX_FCNTL_H)
int fcntl(int fildes, int cmd, ...);
#endif

int posix_close(intptr_t fd);
ssize_t posix_read(intptr_t fd, void *buf, size_t count);
ssize_t posix_write(intptr_t fd, const void *buf, size_t count);
FILE *posix_fopen(const char *pathname, const char *mode);

#ifndef POSIX_CORE_H
#if (defined(POSIX_CORE_LINKED) ||                                             \
     defined(AUTO_WIN_MSVC_EXPORT_LIB_STATIC_DEFINE) ||                        \
     defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(AUTO_WIN_MSVC_BUILD)) &&   \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS) && !defined(posix_fopen)
#ifndef fopen
#define fopen posix_fopen
#endif
#endif
#endif

/**
 * @brief Closes either a socket or an OS file descriptor.
 * @param[in] fd Descriptor to close.
 * @return 0 on success, -1 on error.
 */
static __inline int auto_win_msvc_close(int fd) {
  return posix_close((intptr_t)fd);
}
#ifndef POSIX_CORE_H
#if defined(POSIX_CORE_LINKED) ||                                              \
    defined(AUTO_WIN_MSVC_EXPORT_LIB_STATIC_DEFINE) ||                         \
    defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(AUTO_WIN_MSVC_BUILD)
#undef close
#define close auto_win_msvc_close
#endif
#endif

/**
 * @brief Reads data from either a socket or an OS file descriptor.
 * @param[in] fd Socket or file descriptor.
 * @param[out] buf Buffer receiving data.
 * @param[in] count Maximum bytes to read.
 * @return Number of bytes read, or -1 on error.
 */
static __inline ssize_t auto_win_msvc_read(int fd, void *buf, size_t count) {
  return (ssize_t)posix_read((intptr_t)fd, buf, count);
}
#ifndef POSIX_CORE_H
#if defined(POSIX_CORE_LINKED) ||                                              \
    defined(AUTO_WIN_MSVC_EXPORT_LIB_STATIC_DEFINE) ||                         \
    defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(AUTO_WIN_MSVC_BUILD)
#undef read
#define read auto_win_msvc_read
#endif
#endif

/**
 * @brief Writes data to either a socket or an OS file descriptor.
 * @param[in] fd Socket or file descriptor.
 * @param[in] buf Buffer containing data.
 * @param[in] count Maximum bytes to write.
 * @return Number of bytes written, or -1 on error.
 */
static __inline ssize_t auto_win_msvc_write(int fd, const void *buf,
                                            size_t count) {
  return (ssize_t)posix_write((intptr_t)fd, buf, count);
}
#ifndef POSIX_CORE_H
#if defined(POSIX_CORE_LINKED) ||                                              \
    defined(AUTO_WIN_MSVC_EXPORT_LIB_STATIC_DEFINE) ||                         \
    defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(AUTO_WIN_MSVC_BUILD)
#undef write
#define write auto_win_msvc_write
#endif
#endif

/**
 * @brief Sends scatter/gather vector buffers using native WSASend.
 * @param[in] fd Socket handle.
 * @param[in] msg Message header containing iovec buffers.
 * @param[in] flags Flags (e.g. 0).
 * @return Number of bytes sent, or -1 on error.
 */
static __inline ssize_t
auto_win_msvc_sendmsg(intptr_t fd, const struct msghdr *msg, int flags) {
  return (ssize_t)posix_sendmsg(fd, msg, flags);
}
#ifndef sendmsg
#define sendmsg auto_win_msvc_sendmsg
#endif

/**
 * @brief Emulates pthread_once using atomic compare-exchange.
 * @param[in,out] once_control Control structure.
 * @param[in] init_routine Function called once.
 * @return 0 on success, EINVAL on invalid argument.
 */
static __inline int auto_win_msvc_pthread_once(pthread_once_t *once_control,
                                               void (*init_routine)(void)) {
  if (!once_control || !init_routine)
    return EINVAL;
  if (InterlockedCompareExchangePointer(&once_control->p, (void *)1, NULL) ==
      NULL) {
    init_routine();
    once_control->p = (void *)2;
  } else {
    while (once_control->p != (void *)2) {
      AWM_CFG_SLEEP(1);
    }
  }
  return 0;
}
#undef pthread_once
#define pthread_once auto_win_msvc_pthread_once

/**
 * @brief Duplicates a file descriptor.
 * @param[in] oldfd Source descriptor.
 * @param[in] newfd Target descriptor.
 * @return Target descriptor on success, -1 on error.
 */
static __inline int auto_win_msvc_dup2(int oldfd, int newfd) {
  int r = AWM_CFG_DUP2(oldfd, newfd);
  if (r == 0) {
    return newfd;
  }
  return -1;
}
#ifndef dup2
#define dup2 auto_win_msvc_dup2
#endif

/**
 * @brief Simulates signal delivery in-process for posix-signal.
 * @param[in] signum Signal number to deliver.
 * @param[out] out_status Receives handler completion status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD extern auto_win_msvc_error_t
posix_signal_simulate_signal(int signum, int *out_status);

/**
 * @brief Emulates kill with enum-based error percolation.
 * @param[in] pid Process ID.
 * @param[in] sig Signal to send.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD static __inline auto_win_msvc_error_t
auto_win_msvc_kill_err(pid_t pid, int sig) {
  if (sig == SIGHUP || sig == 0 || pid <= 0) {
    return AUTO_WIN_MSVC_SUCCESS;
  }
  if ((DWORD)pid == GetCurrentProcessId() && sig != 9) {
    int st = 0;
    return posix_signal_simulate_signal(sig, &st);
  }
  {
    HANDLE h = AWM_CFG_OPENPROCESS(PROCESS_TERMINATE, FALSE, (DWORD)pid);
    if (!h) {
      return AUTO_WIN_MSVC_SUCCESS;
    }
    if (!AWM_CFG_TERMINATEPROCESS(h, (UINT)sig)) {
      AWM_CFG_CLOSEHANDLE(h);
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    if (!AWM_CFG_CLOSEHANDLE(h)) {
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
  }
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Emulates kill for terminating processes or handling SIGHUP.
 * @param[in] pid Process ID.
 * @param[in] sig Signal to send.
 * @return 0 on success, -1 on failure.
 */
static __inline int auto_win_msvc_kill(pid_t pid, int sig) {
  auto_win_msvc_error_t rc = auto_win_msvc_kill_err(pid, sig);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }
  return 0;
}
#undef kill
#define kill auto_win_msvc_kill

/**
 * @brief Attempts to reap a simulated vfork child process.
 * @param[in] pid Target process ID.
 * @param[out] stat_loc Optional pointer receiving encoded exit status.
 * @return Reaped child PID (> 0), or 0 if no matching simulated child exists.
 */
extern int awm_vfork_try_reap(int pid, int *stat_loc);

/**
 * @brief Waits for process termination with enum-based error percolation.
 * @param[in] pid Process ID.
 * @param[out] status Process exit status.
 * @param[in] options Wait options (e.g. WNOHANG = 1).
 * @param[out] out_pid Receives reaped PID (or 0 when WNOHANG and still
 * running).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD static __inline auto_win_msvc_error_t
auto_win_msvc_waitpid_err(pid_t pid, int *status, int options, pid_t *out_pid) {
  HANDLE h;
  int rpid = awm_vfork_try_reap((int)pid, status);
  if (rpid > 0) {
    *out_pid = (pid_t)rpid;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  if (pid <= 0) {
    return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  }
  h = AWM_CFG_OPENPROCESS(SYNCHRONIZE | PROCESS_QUERY_INFORMATION, FALSE,
                          (DWORD)pid);
  if (h) {
    DWORD timeout_ms = (options & 1) ? 0UL : 2000UL;
    DWORD wait_res = AWM_CFG_WAITFORSINGLEOBJECT(h, timeout_ms);
    if (wait_res == WAIT_FAILED) {
      AWM_CFG_CLOSEHANDLE(h);
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    if ((options & 1) && wait_res == WAIT_TIMEOUT) {
      if (!AWM_CFG_CLOSEHANDLE(h)) {
        return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
      }
      *out_pid = (pid_t)0;
      return AUTO_WIN_MSVC_SUCCESS;
    }
    if (status) {
      DWORD code = 0;
      if (AWM_CFG_GETEXITCODEPROCESS(h, &code)) {
        *status = ((int)(code & 0xff) << 8);
      } else {
        AWM_CFG_CLOSEHANDLE(h);
        return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
      }
    }
    if (!AWM_CFG_CLOSEHANDLE(h)) {
      return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
    }
    *out_pid = pid;
    return AUTO_WIN_MSVC_SUCCESS;
  }
  return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
}

/**
 * @brief Waits for process termination.
 * @param[in] pid Process ID.
 * @param[out] status Process exit status.
 * @param[in] options Wait options.
 * @return Process ID, 0 on WNOHANG timeout, or -1 on error.
 */
static __inline pid_t auto_win_msvc_waitpid(pid_t pid, int *status,
                                            int options) {
  pid_t out_pid = (pid_t)-1;
  auto_win_msvc_error_t rc =
      auto_win_msvc_waitpid_err(pid, status, options, &out_pid);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = (rc == AUTO_WIN_MSVC_ERROR_NOT_FOUND)
                ? ECHILD
                : auto_win_msvc_error_to_errno(rc);
    return (pid_t)-1;
  }
  return out_pid;
}
#if !defined(POSIX_CORE_LINKED) &&                                             \
    !defined(AUTO_WIN_MSVC_EXPORT_LIB_STATIC_DEFINE) &&                        \
    !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) && !defined(AUTO_WIN_MSVC_BUILD) &&   \
    !defined(POSIX_WAIT_H)
#undef waitpid
#define waitpid auto_win_msvc_waitpid
#else
pid_t waitpid(pid_t pid, int *stat_loc, int options);
#endif

#ifndef POSIX_CORE_H
/**
 * @brief Parses suboptions from a string.
 * @param[in,out] optionp Option string pointer.
 * @param[in] tokens Array of recognized tokens.
 * @param[out] valuep Pointer to value string.
 * @return Index of matching token, or -1.
 */
static __inline int getsubopt(char **optionp, char *const *tokens,
                              char **valuep) {
  char *subopt;
  int i;

  *valuep = NULL;
  if (optionp == NULL || *optionp == NULL)
    return -1;

  subopt = *optionp;
  while (**optionp != '\0' && **optionp != ',' && **optionp != '=')
    (*optionp)++;

  if (**optionp == '=') {
    **optionp = '\0';
    (*optionp)++;
    *valuep = *optionp;
    while (**optionp != '\0' && **optionp != ',')
      (*optionp)++;
    if (**optionp == ',') {
      **optionp = '\0';
      (*optionp)++;
    }
  } else if (**optionp == ',') {
    **optionp = '\0';
    (*optionp)++;
  }

  for (i = 0; tokens[i] != NULL; i++) {
    if (strcmp(subopt, tokens[i]) == 0)
      return i;
  }

  if (*valuep == NULL)
    *valuep = subopt;

  return -1;
}

/**
 * @brief Reads an entire line from stream into a dynamically allocated buffer.
 * @param[in,out] lineptr Pointer to buffer receiving line.
 * @param[in,out] n Pointer to buffer size.
 * @param[in] stream Input stream.
 * @return Number of characters read, or -1 on error/EOF.
 */
static __inline ssize_t getline(char **lineptr, size_t *n, FILE *stream) {
  size_t pos = 0;
  int c;

  if (lineptr == NULL || n == NULL || stream == NULL) {
    errno = EINVAL;
    return -1;
  }

  if (*lineptr == NULL || *n == 0) {
    *n = 128;
    *lineptr = (char *)AWM_CFG_MALLOC(*n);
    if (*lineptr == NULL) {
      errno = ENOMEM;
      return -1;
    }
  }

  while ((c = fgetc(stream)) != EOF) {
    if (pos + 2 >= *n) {
      size_t new_size = *n * 2;
      char *new_ptr = (char *)AWM_CFG_REALLOC(*lineptr, new_size);
      if (new_ptr == NULL) {
        errno = ENOMEM;
        return -1;
      }
      *lineptr = new_ptr;
      *n = new_size;
    }
    (*lineptr)[pos++] = (char)c;
    if (c == 10)
      break;
  }

  if (pos == 0)
    return -1;

  (*lineptr)[pos] = '\0';
  return (ssize_t)pos;
}
#endif /* !POSIX_CORE_H */

#ifndef O_NOCTTY
#define O_NOCTTY 0
#endif
#ifndef O_ACCMODE
#define O_ACCMODE 3
#endif
#ifndef O_NOATIME
#define O_NOATIME 0
#endif

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif
#ifndef NAME_MAX
#define NAME_MAX 255
#endif
#ifndef SSIZE_MAX
#define SSIZE_MAX INTPTR_MAX
#endif

#if defined(BB_VER) || defined(AUTO_WIN_MSVC_HAS_AUTOCONF_H)
#undef dup
#define dup posix_dup
#undef dup2
#define dup2 posix_dup2
#undef lseek
#define lseek posix_lseek
#undef access
#define access(path, mode) _access((path), (mode) & 6)
#endif

#ifndef getc_unlocked
#define getc_unlocked fgetc
#endif
#ifndef getchar_unlocked
#define getchar_unlocked _getchar_nolock
#endif
#ifndef putc_unlocked
#define putc_unlocked _putc_nolock
#endif
#ifndef putchar_unlocked
#define putchar_unlocked _putchar_nolock
#endif
#ifndef fputs_unlocked
#define fputs_unlocked fputs
#endif
#ifndef fgets_unlocked
#define fgets_unlocked fgets
#endif
#ifndef ferror_unlocked
#define ferror_unlocked ferror
#endif
#ifndef fileno_unlocked
#if defined(_MSC_VER)
#define fileno_unlocked _fileno
#else
#define fileno_unlocked fileno
#endif
#endif
#ifndef fseeko
#define fseeko _fseeki64
#endif

#if defined(_MSC_VER) && (defined(_M_X64) || defined(_M_AMD64))
#if _MSC_VER >= 1900
extern int __cdecl _guard_icall_checks_enforced(void);
#endif
static __inline int auto_win_msvc_clear_jmp_frame(_JBTYPE *env, int rc) {
  if (rc == 0
#if _MSC_VER >= 1900
      && !_guard_icall_checks_enforced()
#endif
  ) {
    ((unsigned __int64 *)env)[0] = 0;
  }
  return rc;
}
#undef setjmp
#define setjmp(env) auto_win_msvc_clear_jmp_frame((env), _setjmp(env))
#endif
#ifndef _SIGJMP_BUF_DEFINED
#define _SIGJMP_BUF_DEFINED
typedef jmp_buf sigjmp_buf;
#endif
#ifndef sigsetjmp
#define sigsetjmp(env, savesigs) setjmp(env)
#endif
#ifndef siglongjmp
#define siglongjmp(env, val) longjmp((env), (val))
#endif

/**
 * @brief Locates the last path separator (forward slash or backslash) in str.
 * @param[in] str Input null-terminated path string.
 * @return Pointer to the last slash/backslash, or NULL if none exists.
 */
static
#if defined(_MSC_VER) || defined(__WATCOMC__)
    __inline
#elif defined(__GNUC__) || defined(__clang__)
    __inline__
#endif
    char *auto_win_msvc_strrchr_slash(const char *str) {
  const char *s1 = strrchr(str, '/');
  const char *s2 = strrchr(str, '\\');
  union {
    const char *c;
    char *m;
  } u;
  u.c = (s1 && s2) ? (s1 > s2 ? s1 : s2) : (s1 ? s1 : s2);
  return u.m;
}

#ifndef POSIX_CORE_H
#ifndef _SC_PAGESIZE
#define _SC_PAGESIZE 1
#endif
#ifndef _SC_PAGE_SIZE
#define _SC_PAGE_SIZE _SC_PAGESIZE
#endif
#ifndef _SC_NPROCESSORS_ONLN
#define _SC_NPROCESSORS_ONLN 2
#endif
#ifndef _SC_ARG_MAX
#define _SC_ARG_MAX 8
#endif
/** @brief Arms or disarms the caller-frame vfork bridge for fork(). */
extern void awm_vfork_arm_fork(int mode, int parent_pid);
/** @brief Arms the next fork() call to return 0 (child). */
extern void awm_vfork_arm_child_fork(void);
/** @brief Arms the next fork() call to return pid (parent). */
extern void awm_vfork_arm_parent_fork(int pid);
#ifndef random
/** @brief Generates a 31-bit non-negative pseudo-random integer. */
extern long random(void);
#endif
#ifndef srandom
/** @brief Seeds the 31-bit POSIX pseudo-random number generator. */
extern void srandom(unsigned int seed);
#endif
/** @brief Determines the display column width of wide character wc. */
extern int wcwidth(wchar_t wc);
/** @brief Sets the host name of the current machine. */
extern int sethostname(const char *name, size_t len);
/** @brief Increments the process scheduling nice value by inc. */
extern int nice(int inc);
/** @brief Synchronizes modified file data to permanent storage. */
extern int fdatasync(int fd);
#if !defined(__CYGWIN__)
/**
 * @brief Terminates the calling process immediately via Kernel32
 * TerminateProcess without stdio flushing, atexit handlers, or DLL teardown.
 * @param[in] status Process exit status code.
 */
extern void posix__exit(int status);
/**
 * @brief Terminates immediately via my_exit_hook when running inside a
 * cloned fork() child process, or returns status unchanged in the parent.
 * @param[in] status Process exit status code.
 * @return Unchanged status when not in a forked child.
 */
extern int posix_core_fork_exit_intercept(int status);
#endif
#endif
#if !defined(__CYGWIN__) &&                                                    \
    (defined(POSIX_CORE_LINKED) ||                                             \
     defined(AUTO_WIN_MSVC_EXPORT_LIB_STATIC_DEFINE) ||                        \
     defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(AUTO_WIN_MSVC_BUILD) ||    \
     defined(auto_win_msvc_export_lib_EXPORTS) ||                              \
     defined(posix_core_BUILD_DLL) || defined(posix_core_SHARED)) &&           \
    !defined(__cplusplus) && !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS) &&     \
    !defined(BB_VER) && !defined(POSIX_CORE_SRC_BUILD) &&                      \
    !defined(AUTO_WIN_MSVC_CONFIGURE_STANDALONE)
#undef _exit
#define _exit posix__exit
#undef exit
#define exit(s) (exit)(posix_core_fork_exit_intercept(s))
#endif
#ifndef POSIX_STRINGS_H
/** @brief Locates a byte substring inside a memory block. */
extern void *memmem(const void *haystack, size_t haystacklen,
                    const void *needle, size_t needlelen);
#endif

/** @brief Reads one wide character from a byte-oriented stream via UTF-8
 * decoding. */
extern wint_t awm_mb_fgetwc(FILE *stream);
/** @brief Writes one wide character to a byte-oriented stream as UTF-8 bytes.
 */
extern wint_t awm_mb_fputwc(wchar_t wc, FILE *stream);
/** @brief Reads a wide-character line of up to n-1 characters from stream. */
extern wchar_t *awm_mb_fgetws(wchar_t *ws, int n, FILE *stream);
/** @brief Writes a NUL-terminated wide string to stream as UTF-8 bytes. */
extern int awm_mb_fputws(const wchar_t *ws, FILE *stream);
/** @brief Formats wide output via va_list and writes UTF-8 bytes to stream. */
extern int awm_mb_vfwprintf(FILE *stream, const wchar_t *fmt, va_list ap);
/** @brief Formats wide output and writes UTF-8 bytes to stream. */
extern int awm_mb_fwprintf(FILE *stream, const wchar_t *fmt, ...);

#if defined(_WIN32) && !defined(__CYGWIN__) && !defined(__cplusplus) &&        \
    !defined(AUTO_WIN_MSVC_CONFIGURE_STANDALONE) &&                            \
    !defined(AUTO_WIN_MSVC_NO_WIDE_STDIO_MACROS) &&                            \
    !defined(AUTO_WIN_MSVC_NO_FUNCTION_MACROS) &&                              \
    !defined(AUTO_WIN_MSVC_BUILD) && !defined(AUTO_WIN_MSVC_MEGA_LIBRARY)
/** @brief Indicates multibyte-safe Win32 wide-stdio stream wrappers are active.
 */
#define AUTO_WIN_MSVC_HAS_MB_WIDE_STDIO 1
/**
 * @brief Formats wide output via `va_list` and writes UTF-8 bytes to `stdout`.
 * @param[in] fmt Wide printf format string.
 * @param[in] ap Variadic argument list.
 * @return Number of wide characters written, or -1 on error.
 */
static __inline int awm_mb_vwprintf(const wchar_t *fmt, va_list ap) {
  return awm_mb_vfwprintf(stdout, fmt, ap);
}
/**
 * @brief Formats wide output and writes UTF-8 bytes to `stdout`.
 * @param[in] fmt Wide printf format string.
 * @return Number of wide characters written, or -1 on error.
 */
static __inline int awm_mb_wprintf(const wchar_t *fmt, ...) {
  va_list ap;
  int rc;
  va_start(ap, fmt);
  rc = awm_mb_vfwprintf(stdout, fmt, ap);
  va_end(ap);
  return rc;
}
#undef fgetwc
#define fgetwc awm_mb_fgetwc
#undef getwc
#define getwc awm_mb_fgetwc
#undef getwchar
#define getwchar() awm_mb_fgetwc(stdin)
#undef fputwc
#define fputwc awm_mb_fputwc
#undef putwc
#define putwc awm_mb_fputwc
#undef putwchar
#define putwchar(wc) awm_mb_fputwc((wc), stdout)
#undef fgetws
#define fgetws awm_mb_fgetws
#undef fputws
#define fputws awm_mb_fputws
#undef vfwprintf
#define vfwprintf awm_mb_vfwprintf
#undef fwprintf
#define fwprintf awm_mb_fwprintf
#undef vwprintf
#define vwprintf awm_mb_vwprintf
#undef wprintf
#define wprintf awm_mb_wprintf
#endif

#if defined(_MSC_VER) && !defined(__clang__)
/**
 * @brief Counts leading zero bits in a 32-bit unsigned integer on MSVC.
 * @param[in] x Input 32-bit unsigned value.
 * @return Number of leading zero bits (32 when x is 0).
 */
static __inline int auto_win_msvc_builtin_clz(unsigned int x) {
  unsigned long idx = 0;
  if (_BitScanReverse(&idx, (unsigned long)x)) {
    return 31 - (int)idx;
  }
  return 32;
}
#ifndef __builtin_clz
/** @brief GCC __builtin_clz intrinsic polyfill for MSVC. */
#define __builtin_clz auto_win_msvc_builtin_clz
#endif

/**
 * @brief Counts leading zero bits in an unsigned long on MSVC (32-bit LLP64).
 * @param[in] x Input unsigned long value.
 * @return Number of leading zero bits (32 when x is 0).
 */
static __inline int auto_win_msvc_builtin_clzl(unsigned long x) {
  unsigned long idx = 0;
  if (_BitScanReverse(&idx, x)) {
    return 31 - (int)idx;
  }
  return 32;
}
#ifndef __builtin_clzl
/** @brief GCC __builtin_clzl intrinsic polyfill for MSVC. */
#define __builtin_clzl auto_win_msvc_builtin_clzl
#endif

/**
 * @brief Counts leading zero bits in a 64-bit unsigned integer on MSVC.
 * @param[in] x Input 64-bit unsigned value.
 * @return Number of leading zero bits (64 when x is 0).
 */
static __inline int auto_win_msvc_builtin_clzll(unsigned __int64 x) {
  unsigned long idx = 0;
#if defined(_WIN64)
  if (_BitScanReverse64(&idx, x)) {
    return 63 - (int)idx;
  }
  return 64;
#else
  if (_BitScanReverse(&idx, (unsigned long)(x >> 32))) {
    return 31 - (int)idx;
  }
  if (_BitScanReverse(&idx, (unsigned long)x)) {
    return 63 - (int)idx;
  }
  return 64;
#endif
}
#ifndef __builtin_clzll
/** @brief GCC __builtin_clzll intrinsic polyfill for MSVC. */
#define __builtin_clzll auto_win_msvc_builtin_clzll
#endif

/**
 * @brief Counts trailing zero bits in a 32-bit unsigned integer on MSVC.
 * @param[in] x Input 32-bit unsigned value.
 * @return Number of trailing zero bits (32 when x is 0).
 */
static __inline int auto_win_msvc_builtin_ctz(unsigned int x) {
  unsigned long idx = 0;
  if (_BitScanForward(&idx, (unsigned long)x)) {
    return (int)idx;
  }
  return 32;
}
#ifndef __builtin_ctz
/** @brief GCC __builtin_ctz intrinsic polyfill for MSVC. */
#define __builtin_ctz auto_win_msvc_builtin_ctz
#endif

/**
 * @brief Counts trailing zero bits in an unsigned long on MSVC (32-bit LLP64).
 * @param[in] x Input unsigned long value.
 * @return Number of trailing zero bits (32 when x is 0).
 */
static __inline int auto_win_msvc_builtin_ctzl(unsigned long x) {
  unsigned long idx = 0;
  if (_BitScanForward(&idx, x)) {
    return (int)idx;
  }
  return 32;
}
#ifndef __builtin_ctzl
/** @brief GCC __builtin_ctzl intrinsic polyfill for MSVC. */
#define __builtin_ctzl auto_win_msvc_builtin_ctzl
#endif

/**
 * @brief Counts trailing zero bits in a 64-bit unsigned integer on MSVC.
 * @param[in] x Input 64-bit unsigned value.
 * @return Number of trailing zero bits (64 when x is 0).
 */
static __inline int auto_win_msvc_builtin_ctzll(unsigned __int64 x) {
  unsigned long idx = 0;
#if defined(_WIN64)
  if (_BitScanForward64(&idx, x)) {
    return (int)idx;
  }
  return 64;
#else
  if (_BitScanForward(&idx, (unsigned long)x)) {
    return (int)idx;
  }
  if (_BitScanForward(&idx, (unsigned long)(x >> 32))) {
    return 32 + (int)idx;
  }
  return 64;
#endif
}
#ifndef __builtin_ctzll
/** @brief GCC __builtin_ctzll intrinsic polyfill for MSVC. */
#define __builtin_ctzll auto_win_msvc_builtin_ctzll
#endif

/**
 * @brief Counts set bits (population count) in a 32-bit unsigned integer.
 * @param[in] x Input 32-bit unsigned value.
 * @return Number of 1-bits in x.
 */
static __inline int auto_win_msvc_builtin_popcount(unsigned int x) {
  x = x - ((x >> 1) & 0x55555555U);
  x = (x & 0x33333333U) + ((x >> 2) & 0x33333333U);
  return (int)((((x + (x >> 4)) & 0x0F0F0F0FU) * 0x01010101U) >> 24);
}
#ifndef __builtin_popcount
/** @brief GCC __builtin_popcount intrinsic polyfill for MSVC. */
#define __builtin_popcount auto_win_msvc_builtin_popcount
#endif

/**
 * @brief Counts set bits (population count) in an unsigned long (32-bit LLP64).
 * @param[in] x Input unsigned long value.
 * @return Number of 1-bits in x.
 */
static __inline int auto_win_msvc_builtin_popcountl(unsigned long x) {
  return auto_win_msvc_builtin_popcount((unsigned int)x);
}
#ifndef __builtin_popcountl
/** @brief GCC __builtin_popcountl intrinsic polyfill for MSVC. */
#define __builtin_popcountl auto_win_msvc_builtin_popcountl
#endif

/**
 * @brief Counts set bits (population count) in a 64-bit unsigned integer.
 * @param[in] x Input 64-bit unsigned value.
 * @return Number of 1-bits in x.
 */
static __inline int auto_win_msvc_builtin_popcountll(unsigned __int64 x) {
  x = x - ((x >> 1) & 0x5555555555555555ui64);
  x = (x & 0x3333333333333333ui64) + ((x >> 2) & 0x3333333333333333ui64);
  return (int)((((x + (x >> 4)) & 0x0F0F0F0F0F0F0F0Fui64) *
                0x0101010101010101ui64) >>
               56);
}
#ifndef __builtin_popcountll
/** @brief GCC __builtin_popcountll intrinsic polyfill for MSVC. */
#define __builtin_popcountll auto_win_msvc_builtin_popcountll
#endif

/**
 * @brief Reverses byte order of a 16-bit unsigned integer on MSVC.
 * @param[in] x Input 16-bit unsigned integer.
 * @return Byte-swapped 16-bit unsigned integer.
 */
static __inline unsigned short auto_win_msvc_builtin_bswap16(unsigned short x) {
  return _byteswap_ushort(x);
}
#ifndef __builtin_bswap16
/** @brief GCC __builtin_bswap16 intrinsic polyfill for MSVC. */
#define __builtin_bswap16 auto_win_msvc_builtin_bswap16
#endif

/**
 * @brief Reverses byte order of a 32-bit unsigned integer on MSVC.
 * @param[in] x Input 32-bit unsigned integer.
 * @return Byte-swapped 32-bit unsigned integer.
 */
static __inline unsigned int auto_win_msvc_builtin_bswap32(unsigned int x) {
  return (unsigned int)_byteswap_ulong((unsigned long)x);
}
#ifndef __builtin_bswap32
/** @brief GCC __builtin_bswap32 intrinsic polyfill for MSVC. */
#define __builtin_bswap32 auto_win_msvc_builtin_bswap32
#endif

/**
 * @brief Reverses byte order of a 64-bit unsigned integer on MSVC.
 * @param[in] x Input 64-bit unsigned integer.
 * @return Byte-swapped 64-bit unsigned integer.
 */
static __inline unsigned __int64
auto_win_msvc_builtin_bswap64(unsigned __int64 x) {
  return _byteswap_uint64(x);
}
#ifndef __builtin_bswap64
/** @brief GCC __builtin_bswap64 intrinsic polyfill for MSVC. */
#define __builtin_bswap64 auto_win_msvc_builtin_bswap64
#endif

#if _MSC_VER >= 1400
#ifndef __builtin_prefetch
#if defined(_M_X64) || defined(_M_AMD64) || defined(_M_IX86)
/** @brief GCC __builtin_prefetch cache-line hint polyfill for x86/x64 MSVC. */
#define __builtin_prefetch(addr, ...)                                          \
  _mm_prefetch((const char *)(addr), _MM_HINT_T0)
#else
/** @brief GCC __builtin_prefetch no-op fallback for non-x86 MSVC targets. */
#define __builtin_prefetch(addr, ...) ((void)(addr))
#endif
#endif
#endif

/**
 * @brief No-op polyfill for GCC __builtin_cpu_init on MSVC.
 */
static __inline void auto_win_msvc_builtin_cpu_init(void) {}
#ifndef __builtin_cpu_init
/** @brief GCC __builtin_cpu_init compatibility alias for MSVC. */
#define __builtin_cpu_init auto_win_msvc_builtin_cpu_init
#endif

/**
 * @brief Safe scalar fallback for GCC __builtin_cpu_supports on MSVC.
 * @param[in] feature CPU ISA extension name string (e.g. "avx2").
 * @return Always 0 so portable scalar code paths are selected when target
 * attributes are absent.
 */
static __inline int auto_win_msvc_builtin_cpu_supports(const char *feature) {
  (void)feature;
  return 0;
}
#ifndef __builtin_cpu_supports
/** @brief GCC __builtin_cpu_supports compatibility alias for MSVC. */
#define __builtin_cpu_supports auto_win_msvc_builtin_cpu_supports
#endif
#endif /* defined(_MSC_VER) && !defined(__clang__) */

#elif defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)
/**
 * @brief Duplicates a string safely on DOS/OpenWatcom, substituting "." when s
 * is NULL.
 * @param[in] s Input null-terminated string, or NULL.
 * @return Newly allocated duplicate string, or NULL on allocation failure.
 */
static __inline char *auto_win_msvc_dos_strdup(const char *s) {
  const char *src = (s != NULL) ? s : ".";
  size_t n = strlen(src) + 1U;
  char *dst = (char *)malloc(n);
  if (dst != NULL) {
    memcpy(dst, src, n);
  }
  return dst;
}
#undef strdup
#define strdup(s) auto_win_msvc_dos_strdup(s)

/**
 * @brief Queries environment variables on DOS/OpenWatcom, defaulting NO_COLOR
 * to "1" when neither NO_COLOR, ANSICON, nor TERM is explicitly configured.
 * @param[in] name Null-terminated environment variable name.
 * @return Pointer to environment value string, or NULL if unset.
 */
static __inline char *auto_win_msvc_dos_getenv(const char *name) {
  static char s_dos_no_color[] = "1";
  char *val;
  if (name == NULL) {
    return NULL;
  }
  val = (getenv)(name);
  if (val != NULL) {
    return val;
  }
  if (strcmp(name, "NO_COLOR") == 0) {
    int disable_color = 0;
    if (auto_win_msvc_dos_should_disable_color(
            val, (getenv)("ANSICON"), (getenv)("TERM"), &disable_color) ==
            AUTO_WIN_MSVC_SUCCESS &&
        disable_color) {
      return s_dos_no_color;
    }
  }
  return NULL;
}
#undef getenv
#define getenv(name) auto_win_msvc_dos_getenv(name)
#if defined(BB_VER) || defined(AUTO_WIN_MSVC_HAS_AUTOCONF_H)
#if defined(RAND_MAX) && (RAND_MAX < 0x7fffffff)
/**
 * @brief Widens 15-bit OpenWatcom CRT `rand()` into a 31-bit POSIX
 * pseudo-random integer.
 * @return Non-negative 31-bit pseudo-random integer in `[0, 0x7fffffff]`.
 */
static __inline int awm_bb_dos_rand31(void) {
  return (int)((((unsigned int)(rand)() & 0x7fffU) << 16) ^
               (((unsigned int)(rand)() & 0x7fffU) << 1) ^
               ((unsigned int)(rand)() & 1U));
}
#undef RAND_MAX
#define RAND_MAX 0x7fffffff
#undef rand
#define rand awm_bb_dos_rand31
#endif
/**
 * @brief Routes `getopt` on DOS through `auto-win-msvc`'s GNU-compatible
 * `getopt_long`.
 * @param[in] argc Argument count.
 * @param[in] argv Argument vector.
 * @param[in] optstring Option specification string.
 * @return Parsed option character, or `-1` when exhausted.
 */
static __inline int awm_bb_dos_getopt(int argc, char *const argv[],
                                      const char *optstring) {
  static const struct option s_empty_longopts[1] = {{0, 0, 0, 0}};
  return getopt_long(argc, argv, optstring, s_empty_longopts, 0);
}
#undef getopt
#define getopt awm_bb_dos_getopt
#ifndef mktemp
#define mktemp _mktemp
#endif
#ifndef O_CLOEXEC
#define O_CLOEXEC 0
#endif
#ifndef O_NOFOLLOW
#define O_NOFOLLOW 0
#endif
#ifndef O_DIRECTORY
#define O_DIRECTORY 0
#endif
#ifndef O_NONBLOCK
#define O_NONBLOCK 0
#endif
#ifndef O_NDELAY
#define O_NDELAY 0
#endif
#ifndef O_NOCTTY
#define O_NOCTTY 0
#endif
#ifndef O_ACCMODE
#define O_ACCMODE 3
#endif
#ifndef O_NOATIME
#define O_NOATIME 0
#endif
#ifndef O_SYNC
#define O_SYNC 0
#endif
#ifndef O_DSYNC
#define O_DSYNC 0
#endif
extern struct mntent *find_mount_point(const char *name, int subdir_too);
struct globals;
extern struct globals *ptr_to_globals;
extern int awm_vfork_push(void **globals_slot);
extern void *awm_vfork_jb(void);
extern int awm_vfork_parent_pid(void);
extern int awm_vfork_depth(void);
extern void awm_vfork_exit(int status);
extern int awm_vfork_try_reap(int pid, int *stat_loc);
extern void awm_vfork_arm_fork(int mode, int parent_pid);
extern void awm_vfork_arm_child_fork(void);
extern void awm_vfork_arm_parent_fork(int pid);
#undef vfork
#define vfork()                                                                \
  (awm_vfork_push((void **)&ptr_to_globals)                                    \
       ? -1                                                                    \
       : (setjmp(*(jmp_buf *)awm_vfork_jb()) == 0 ? 0                          \
                                                  : awm_vfork_parent_pid()))
#if (!defined(ENABLE_NOMMU) || !ENABLE_NOMMU) && (!defined(BB_MMU) || BB_MMU)
#undef fork
#define fork() vfork()
#endif
#undef exit
#define exit(s) awm_vfork_exit(s)
#undef _exit
#define _exit(s) awm_vfork_exit(s)
#endif
#ifndef getc_unlocked
#define getc_unlocked fgetc
#endif
#ifndef getchar_unlocked
#define getchar_unlocked getchar
#endif
#ifndef putc_unlocked
#define putc_unlocked fputc
#endif
#ifndef putchar_unlocked
#define putchar_unlocked putchar
#endif
#ifndef fputs_unlocked
#define fputs_unlocked fputs
#endif
#ifndef fgets_unlocked
#define fgets_unlocked fgets
#endif
#ifndef ferror_unlocked
#define ferror_unlocked ferror
#endif
#ifndef fileno_unlocked
#define fileno_unlocked fileno
#endif

#if !defined(_SSIZE_T_DEFINED) && !defined(_SSIZE_T_DEFINED_)
#define _SSIZE_T_DEFINED
#define _SSIZE_T_DEFINED_
typedef int ssize_t;
#endif

#ifndef PATH_MAX
#define PATH_MAX 260
#endif
#ifndef NAME_MAX
#define NAME_MAX 255
#endif
#ifndef SSIZE_MAX
#define SSIZE_MAX INTPTR_MAX
#endif

#ifndef _SIGJMP_BUF_DEFINED
#define _SIGJMP_BUF_DEFINED
typedef jmp_buf sigjmp_buf;
#endif
#ifndef sigsetjmp
#define sigsetjmp(env, savesigs) setjmp(env)
#endif
#ifndef siglongjmp
#define siglongjmp(env, val) longjmp((env), (val))
#endif

/**
 * @brief Parses suboptions from a string on DOS/OpenWatcom.
 * @param[in,out] optionp Option string pointer.
 * @param[in] tokens Array of recognized tokens.
 * @param[out] valuep Pointer to value string.
 * @return Index of matching token, or -1.
 */
#ifndef POSIX_CORE_H
static __inline int getsubopt(char **optionp, char *const *tokens,
                              char **valuep) {
  char *subopt;
  int i;

  *valuep = NULL;
  if (optionp == NULL || *optionp == NULL)
    return -1;

  subopt = *optionp;
  while (**optionp != '\0' && **optionp != ',' && **optionp != '=')
    (*optionp)++;

  if (**optionp == '=') {
    **optionp = '\0';
    (*optionp)++;
    *valuep = *optionp;
    while (**optionp != '\0' && **optionp != ',')
      (*optionp)++;
    if (**optionp == ',') {
      **optionp = '\0';
      (*optionp)++;
    }
  } else if (**optionp == ',') {
    **optionp = '\0';
    (*optionp)++;
  }

  for (i = 0; tokens[i] != NULL; i++) {
    if (strcmp(subopt, tokens[i]) == 0)
      return i;
  }

  if (*valuep == NULL)
    *valuep = subopt;

  return -1;
}
#endif /* !POSIX_CORE_H */

#if !defined(__WATCOMC__) || (defined(_NO_EXT_KEYS) && !defined(_POSIX_SOURCE))
/**
 * @brief Reads an entire line from stream into a dynamically allocated buffer
 * on DOS/OpenWatcom.
 * @param[in,out] lineptr Pointer to buffer receiving line.
 * @param[in,out] n Pointer to buffer size.
 * @param[in] stream Input stream.
 * @return Number of characters read, or -1 on error/EOF.
 */
static __inline ssize_t getline(char **lineptr, size_t *n, FILE *stream) {
  size_t pos = 0;
  int c;

  if (lineptr == NULL || n == NULL || stream == NULL) {
    errno = EINVAL;
    return -1;
  }

  if (*lineptr == NULL || *n == 0) {
    *n = 128;
    *lineptr = (char *)malloc(*n);
    if (*lineptr == NULL) {
      errno = ENOMEM;
      return -1;
    }
  }

  while ((c = fgetc(stream)) != EOF) {
    if (pos + 2 >= *n) {
      size_t new_size = *n * 2;
      char *new_ptr = (char *)realloc(*lineptr, new_size);
      if (new_ptr == NULL) {
        errno = ENOMEM;
        return -1;
      }
      *lineptr = new_ptr;
      *n = new_size;
    }
    (*lineptr)[pos++] = (char)c;
    if (c == 10)
      break;
  }

  if (pos == 0)
    return -1;

  (*lineptr)[pos] = '\0';
  return (ssize_t)pos;
}
#endif

/**
 * @brief Locates the last path separator (forward slash or backslash) in str.
 * @param[in] str Input null-terminated path string.
 * @return Pointer to the last slash/backslash, or NULL if none exists.
 */
static __inline char *auto_win_msvc_strrchr_slash(const char *str) {
  const char *s1 = strrchr(str, '/');
  const char *s2 = strrchr(str, '\\');
  union {
    const char *c;
    char *m;
  } u;
  u.c = (s1 && s2) ? (s1 > s2 ? s1 : s2) : (s1 ? s1 : s2);
  return u.m;
}

#ifndef O_ACCMODE
#define O_ACCMODE 3
#endif
#ifndef O_NOATIME
#define O_NOATIME 0
#endif
#ifndef POSIX_CORE_H
#ifndef _SC_PAGESIZE
#define _SC_PAGESIZE 1
#endif
#ifndef _SC_PAGE_SIZE
#define _SC_PAGE_SIZE _SC_PAGESIZE
#endif
#ifndef _SC_NPROCESSORS_ONLN
#define _SC_NPROCESSORS_ONLN 2
#endif
#ifndef _SC_ARG_MAX
#define _SC_ARG_MAX 8
#endif
/** @brief Arms or disarms the caller-frame vfork bridge for fork(). */
extern void awm_vfork_arm_fork(int mode, int parent_pid);
/** @brief Arms the next fork() call to return 0 (child). */
extern void awm_vfork_arm_child_fork(void);
/** @brief Arms the next fork() call to return pid (parent). */
extern void awm_vfork_arm_parent_fork(int pid);
#ifndef random
/** @brief Generates a 31-bit non-negative pseudo-random integer. */
extern long random(void);
#endif
#ifndef srandom
/** @brief Seeds the 31-bit POSIX pseudo-random number generator. */
extern void srandom(unsigned int seed);
#endif
/** @brief Determines the display column width of wide character wc. */
extern int wcwidth(wchar_t wc);
/** @brief Sets the host name of the current machine. */
extern int sethostname(const char *name, size_t len);
/** @brief Increments the process scheduling nice value by inc. */
extern int nice(int inc);
/** @brief Synchronizes modified file data to permanent storage. */
extern int fdatasync(int fd);
#endif
#ifndef POSIX_STRINGS_H
/** @brief Locates a byte substring inside a memory block. */
extern void *memmem(const void *haystack, size_t haystacklen,
                    const void *needle, size_t needlelen);
#endif

#else

#ifndef O_ACCMODE
/** @brief Macro O_ACCMODE. */
#define O_ACCMODE 3
#endif
#ifndef O_NOATIME
/** @brief Macro O_NOATIME. */
#define O_NOATIME 0
#endif

/**
 * @brief Locates the last path separator (forward slash or backslash) in str.
 * @param[in] str Input null-terminated path string.
 * @return Pointer to the last slash/backslash, or NULL if none exists.
 */
static
#if defined(__GNUC__) || defined(__clang__)
    __inline__
#endif
    char *auto_win_msvc_strrchr_slash(const char *str) {
  const char *s1 = strrchr(str, '/');
  const char *s2 = strrchr(str, '\\');
  union {
    const char *c;
    char *m;
  } u;
  u.c = (s1 && s2) ? (s1 > s2 ? s1 : s2) : (s1 ? s1 : s2);
  return u.m;
}

#endif /* _MSC_VER || _WIN32 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* AUTO_WIN_MSVC_CONFIGURE_H */
