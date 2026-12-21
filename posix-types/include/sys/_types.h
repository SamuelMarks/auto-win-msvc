/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/_types.h> */
/* sys/_types.h - Strict C89 Header */
#ifndef SYS__TYPES_WRAPPER_H
#define SYS__TYPES_WRAPPER_H

/**
 * @file _types.h
 * @brief FreeBSD/BSD sys/_types.h forwarding polyfill for MSVC, DOS, macOS,
 * and Linux.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/_types.h>`).
 */

/* clang-format off */
#include <stddef.h>
#ifdef __size_t
#undef __size_t
#endif

#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__NetBSD__) ||       \
    defined(__OpenBSD__) || defined(__DragonFly__) || defined(__CYGWIN__)
#pragma GCC system_header
#include_next <sys/_types.h>
#define AWM_HAS_NEXT_SYS__TYPES_H 1
#elif !defined(_WIN32) && !defined(_MSC_VER) && !defined(__WATCOMC__) &&       \
    !defined(__MSDOS__) && !defined(__DOS__)
#if defined(__has_include_next)
#if __has_include_next(<sys/_types.h>)
#pragma GCC system_header
#include_next <sys/_types.h>
#define AWM_HAS_NEXT_SYS__TYPES_H 1
#endif
#endif
#endif

#if !defined(AWM_HAS_NEXT_SYS__TYPES_H)
#include <stdarg.h>
#include <wchar.h>
#include "posix-types.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __size_t
#undef __size_t
#endif

#if defined(__APPLE__)

#ifndef AWM_BSD_INTERNAL_OFF_T_DEFINED
#define AWM_BSD_INTERNAL_OFF_T_DEFINED 1
/** @brief BSD internal file offset type on Darwin. */
typedef __darwin_off_t __off_t;
#endif

#ifndef AWM_BSD_INTERNAL_SIZE_T_DEFINED
#define AWM_BSD_INTERNAL_SIZE_T_DEFINED 1
/** @brief BSD internal unsigned object size type on Darwin. */
typedef __darwin_size_t __size_t;
#endif

#ifndef AWM_BSD_INTERNAL_SSIZE_T_DEFINED
#define AWM_BSD_INTERNAL_SSIZE_T_DEFINED 1
/** @brief BSD internal signed byte count type on Darwin. */
typedef __darwin_ssize_t __ssize_t;
#endif

#ifndef AWM_BSD_INTERNAL_PID_T_DEFINED
#define AWM_BSD_INTERNAL_PID_T_DEFINED 1
/** @brief BSD internal process identifier type on Darwin. */
typedef __darwin_pid_t __pid_t;
#endif

#ifndef AWM_BSD_INTERNAL_UID_T_DEFINED
#define AWM_BSD_INTERNAL_UID_T_DEFINED 1
/** @brief BSD internal user identifier type on Darwin. */
typedef __darwin_uid_t __uid_t;
#endif

#ifndef AWM_BSD_INTERNAL_GID_T_DEFINED
#define AWM_BSD_INTERNAL_GID_T_DEFINED 1
/** @brief BSD internal group identifier type on Darwin. */
typedef __darwin_gid_t __gid_t;
#endif

#ifndef AWM_BSD_INTERNAL_MODE_T_DEFINED
#define AWM_BSD_INTERNAL_MODE_T_DEFINED 1
/** @brief BSD internal file mode type on Darwin. */
typedef __darwin_mode_t __mode_t;
#endif

#ifndef AWM_BSD_INTERNAL_TIME_T_DEFINED
#define AWM_BSD_INTERNAL_TIME_T_DEFINED 1
/** @brief BSD internal epoch seconds type on Darwin. */
typedef __darwin_time_t __time_t;
#endif

#ifndef AWM_BSD_INTERNAL_SUSECONDS_T_DEFINED
#define AWM_BSD_INTERNAL_SUSECONDS_T_DEFINED 1
/** @brief BSD internal signed microseconds type on Darwin. */
typedef __darwin_suseconds_t __suseconds_t;
#endif

#ifndef AWM_BSD_INTERNAL_SOCKLEN_T_DEFINED
#define AWM_BSD_INTERNAL_SOCKLEN_T_DEFINED 1
/** @brief BSD internal socket address length type on Darwin. */
typedef __darwin_socklen_t __socklen_t;
#endif

#ifndef AWM_BSD_INTERNAL_VA_LIST_DEFINED
#define AWM_BSD_INTERNAL_VA_LIST_DEFINED 1
/** @brief BSD internal variadic argument list type on Darwin. */
typedef __darwin_va_list __va_list;
#endif

#ifndef AWM_BSD_INTERNAL_WCHAR_T_DEFINED
#define AWM_BSD_INTERNAL_WCHAR_T_DEFINED 1
/** @brief BSD internal wide character type on Darwin. */
typedef __darwin_wchar_t __wchar_t;
#endif

#ifndef AWM_BSD_INTERNAL_WINT_T_DEFINED
#define AWM_BSD_INTERNAL_WINT_T_DEFINED 1
/** @brief BSD internal wide integer character type on Darwin. */
typedef __darwin_wint_t __wint_t;
#endif

#elif defined(__CYGWIN__)

#ifndef AWM_BSD_INTERNAL_WINT_T_DEFINED
/** @brief Macro AWM_BSD_INTERNAL_WINT_T_DEFINED. */
#define AWM_BSD_INTERNAL_WINT_T_DEFINED 1
#if defined(__WINT_TYPE__)
/** @brief BSD internal wide integer character type on Cygwin. */
typedef __WINT_TYPE__ __wint_t;
#else
/** @brief BSD internal wide integer character type on Cygwin. */
typedef unsigned int __wint_t;
#endif
#endif

#elif !defined(AWM_HAS_NEXT_SYS__TYPES_H)

#if !defined(__GLIBC__) && !defined(_BITS_TYPES_H)

#ifndef AWM_BSD_INTERNAL_OFF_T_DEFINED
/** @brief Macro AWM_BSD_INTERNAL_OFF_T_DEFINED. */
#define AWM_BSD_INTERNAL_OFF_T_DEFINED 1
/** @brief BSD internal file offset type. */
typedef off_t __off_t;
#endif

#ifndef AWM_BSD_INTERNAL_SSIZE_T_DEFINED
/** @brief Macro AWM_BSD_INTERNAL_SSIZE_T_DEFINED. */
#define AWM_BSD_INTERNAL_SSIZE_T_DEFINED 1
/** @brief BSD internal signed byte count type. */
typedef ssize_t __ssize_t;
#endif

#ifndef AWM_BSD_INTERNAL_PID_T_DEFINED
/** @brief Macro AWM_BSD_INTERNAL_PID_T_DEFINED. */
#define AWM_BSD_INTERNAL_PID_T_DEFINED 1
/** @brief BSD internal process identifier type. */
typedef pid_t __pid_t;
#endif

#ifndef AWM_BSD_INTERNAL_UID_T_DEFINED
/** @brief Macro AWM_BSD_INTERNAL_UID_T_DEFINED. */
#define AWM_BSD_INTERNAL_UID_T_DEFINED 1
/** @brief BSD internal user identifier type. */
typedef uid_t __uid_t;
#endif

#ifndef AWM_BSD_INTERNAL_GID_T_DEFINED
/** @brief Macro AWM_BSD_INTERNAL_GID_T_DEFINED. */
#define AWM_BSD_INTERNAL_GID_T_DEFINED 1
/** @brief BSD internal group identifier type. */
typedef gid_t __gid_t;
#endif

#ifndef AWM_BSD_INTERNAL_MODE_T_DEFINED
/** @brief Macro AWM_BSD_INTERNAL_MODE_T_DEFINED. */
#define AWM_BSD_INTERNAL_MODE_T_DEFINED 1
/** @brief BSD internal file mode type. */
typedef mode_t __mode_t;
#endif

#ifndef AWM_BSD_INTERNAL_TIME_T_DEFINED
/** @brief Macro AWM_BSD_INTERNAL_TIME_T_DEFINED. */
#define AWM_BSD_INTERNAL_TIME_T_DEFINED 1
/** @brief BSD internal epoch seconds type. */
typedef time_t __time_t;
#endif

#ifndef AWM_BSD_INTERNAL_SUSECONDS_T_DEFINED
/** @brief Macro AWM_BSD_INTERNAL_SUSECONDS_T_DEFINED. */
#define AWM_BSD_INTERNAL_SUSECONDS_T_DEFINED 1
/** @brief BSD internal signed microseconds type. */
typedef suseconds_t __suseconds_t;
#endif

#ifndef AWM_BSD_INTERNAL_SOCKLEN_T_DEFINED
/** @brief Macro AWM_BSD_INTERNAL_SOCKLEN_T_DEFINED. */
#define AWM_BSD_INTERNAL_SOCKLEN_T_DEFINED 1
#if defined(__MSDOS__) || defined(__DOS__) || defined(__WATCOMC__)
/** @brief BSD internal socket address length type on DOS. */
typedef int __socklen_t;
#else
/** @brief BSD internal socket address length type. */
typedef socklen_t __socklen_t;
#endif
#endif

#endif /* !defined(__GLIBC__) && !defined(_BITS_TYPES_H) */

#ifndef AWM_BSD_INTERNAL_SIZE_T_DEFINED
/** @brief Macro AWM_BSD_INTERNAL_SIZE_T_DEFINED. */
#define AWM_BSD_INTERNAL_SIZE_T_DEFINED 1
/** @brief BSD internal unsigned object size type. */
typedef size_t __size_t;
#endif

#ifndef AWM_BSD_INTERNAL_VA_LIST_DEFINED
/** @brief Macro AWM_BSD_INTERNAL_VA_LIST_DEFINED. */
#define AWM_BSD_INTERNAL_VA_LIST_DEFINED 1
/** @brief BSD internal variadic argument list type. */
typedef va_list __va_list;
#endif

#if defined(_MSC_VER) && (defined(__clang__) || defined(__cplusplus))
/* __wchar_t is a built-in keyword under clang -fms-extensions and MSVC C++. */
#elif !defined(AWM_BSD_INTERNAL_WCHAR_T_DEFINED)
/** @brief Macro AWM_BSD_INTERNAL_WCHAR_T_DEFINED. */
#define AWM_BSD_INTERNAL_WCHAR_T_DEFINED 1
/** @brief BSD internal wide character type. */
typedef wchar_t __wchar_t;
#endif

#ifndef AWM_BSD_INTERNAL_WINT_T_DEFINED
/** @brief Macro AWM_BSD_INTERNAL_WINT_T_DEFINED. */
#define AWM_BSD_INTERNAL_WINT_T_DEFINED 1
/** @brief BSD internal wide integer character type. */
typedef wint_t __wint_t;
#endif

#endif /* __APPLE__ / !AWM_HAS_NEXT_SYS__TYPES_H */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS__TYPES_WRAPPER_H */
