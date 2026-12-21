/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE / Darwin 24 | <xlocale.h> */
/* xlocale.h - Strict C89 Header */
/**
 * @file xlocale.h
 * @brief Extended locale (<xlocale.h>) compatibility header for Windows and
 * OpenWatcom DOS.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE / Darwin 24 (`<xlocale.h>`).
 */

/* clang-format off */
#if !defined(AUTO_WIN_MSVC_XLOCALE_H) && !defined(_WIN32) &&                   \
    !defined(__DOS__) && !defined(__MSDOS__) && !defined(__WATCOMC__)
#if defined(__has_include_next)
#if __has_include_next(<xlocale.h>)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#endif
#include_next <xlocale.h>
#ifndef AUTO_WIN_MSVC_XLOCALE_H
/** @brief Indicates the host provides a native <xlocale.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_XLOCALE_H 1
#endif
#endif
#elif (defined(__APPLE__) || defined(__FreeBSD__) || defined(__NetBSD__) ||    \
       defined(__CYGWIN__)) &&                                                 \
    (defined(__GNUC__) || defined(__clang__))
#pragma GCC system_header
#include_next <xlocale.h>
#ifndef AUTO_WIN_MSVC_XLOCALE_H
/** @brief Indicates the host provides a native <xlocale.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_XLOCALE_H 1
#endif
#endif
#endif

#ifndef AUTO_WIN_MSVC_XLOCALE_H
/** @brief Header guard for <xlocale.h>. */
#define AUTO_WIN_MSVC_XLOCALE_H

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_XLOCALE_H)
#include <ctype.h>
#include <locale.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_XLOCALE_H)
#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)

#if defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief Portable C89 inline specifier for xlocale helper stubs. */
#define AWM_XLOCALE_INLINE static __inline
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Portable C89 inline specifier for xlocale helper stubs. */
#define AWM_XLOCALE_INLINE static __inline__
#else
/** @brief Portable C89 inline specifier for xlocale helper stubs. */
#define AWM_XLOCALE_INLINE static
#endif

/* ABI_INCOMPATIBLE(CONSTANT_VALUE): LC_*_MASK bitmasks are synthetic polyfill
 * constants on Windows and DOS. */
/* ABI_INCOMPATIBLE(SYMBOL_LINKAGE): newlocale, duplocale, uselocale,
 * freelocale, and *_l helpers are provided as static __inline shims and macros
 * on Windows/DOS rather than external libc symbols. */
#ifndef _AUTO_WIN_MSVC_LOCALE_T_DEFINED
#define _AUTO_WIN_MSVC_LOCALE_T_DEFINED
/** @brief Opaque extended locale handle. */
typedef void *locale_t;
#endif

#ifndef LC_COLLATE_MASK
/** @brief Collation locale category bitmask. */
#define LC_COLLATE_MASK 0x01
#endif
#ifndef LC_CTYPE_MASK
/** @brief Character classification locale category bitmask. */
#define LC_CTYPE_MASK 0x02
#endif
#ifndef LC_MONETARY_MASK
/** @brief Monetary formatting locale category bitmask. */
#define LC_MONETARY_MASK 0x04
#endif
#ifndef LC_NUMERIC_MASK
/** @brief Numeric formatting locale category bitmask. */
#define LC_NUMERIC_MASK 0x08
#endif
#ifndef LC_TIME_MASK
/** @brief Time formatting locale category bitmask. */
#define LC_TIME_MASK 0x10
#endif
#ifndef LC_MESSAGES_MASK
/** @brief Messages locale category bitmask. */
#define LC_MESSAGES_MASK 0x20
#endif
#ifndef LC_ALL_MASK
/** @brief All locale categories bitmask. */
#define LC_ALL_MASK 0x7f
#endif
#ifndef LC_GLOBAL_LOCALE
/** @brief Sentinel handle representing the process-wide global locale. */
#define LC_GLOBAL_LOCALE ((locale_t)(size_t)-1)
#endif

#ifndef _AUTO_WIN_MSVC_XLOCALE_FUNCS_DEFINED
#define _AUTO_WIN_MSVC_XLOCALE_FUNCS_DEFINED
/**
 * @brief Create or modify a locale object.
 * @param mask Bitmask of locale categories to initialize or modify.
 * @param loc Locale name string.
 * @param base Existing locale handle to modify, or (locale_t)0.
 * @return Non-NULL opaque locale handle.
 */
AWM_XLOCALE_INLINE locale_t newlocale(int mask, const char *loc,
                                      locale_t base) {
  (void)mask;
  (void)loc;
  return base ? base : (locale_t)(size_t)1;
}

/**
 * @brief Duplicate an existing locale object.
 * @param loc Existing locale handle (or LC_GLOBAL_LOCALE).
 * @return Duplicated opaque locale handle.
 */
AWM_XLOCALE_INLINE locale_t duplocale(locale_t loc) {
  return loc ? loc : (locale_t)(size_t)1;
}

/**
 * @brief Set or query the current thread's extended locale.
 * @param loc New locale handle, or (locale_t)0 to query without changing.
 * @return Previous or active locale handle.
 */
AWM_XLOCALE_INLINE locale_t uselocale(locale_t loc) {
  return loc ? loc : (locale_t)(size_t)1;
}

/**
 * @brief Free resources associated with a locale object.
 * @param loc Locale handle created by newlocale or duplocale.
 */
AWM_XLOCALE_INLINE void freelocale(locale_t loc) { (void)loc; }
#endif /* _AUTO_WIN_MSVC_XLOCALE_FUNCS_DEFINED */

#ifndef isalnum_l
/** @brief Locale-aware isalnum. */
#define isalnum_l(c, l)                                                        \
  ((void)(l), ((c) == EOF ? 0 : isalnum((unsigned char)(c))))
#endif
#ifndef isalpha_l
/** @brief Locale-aware isalpha. */
#define isalpha_l(c, l)                                                        \
  ((void)(l), ((c) == EOF ? 0 : isalpha((unsigned char)(c))))
#endif
#ifndef isdigit_l
/** @brief Locale-aware isdigit. */
#define isdigit_l(c, l)                                                        \
  ((void)(l), ((c) == EOF ? 0 : isdigit((unsigned char)(c))))
#endif
#ifndef isxdigit_l
/** @brief Locale-aware isxdigit. */
#define isxdigit_l(c, l)                                                       \
  ((void)(l), ((c) == EOF ? 0 : isxdigit((unsigned char)(c))))
#endif
#ifndef isspace_l
/** @brief Locale-aware isspace. */
#define isspace_l(c, l)                                                        \
  ((void)(l), ((c) == EOF ? 0 : isspace((unsigned char)(c))))
#endif
#ifndef isupper_l
/** @brief Locale-aware isupper. */
#define isupper_l(c, l)                                                        \
  ((void)(l), ((c) == EOF ? 0 : isupper((unsigned char)(c))))
#endif
#ifndef islower_l
/** @brief Locale-aware islower. */
#define islower_l(c, l)                                                        \
  ((void)(l), ((c) == EOF ? 0 : islower((unsigned char)(c))))
#endif
#ifndef tolower_l
/** @brief Locale-aware tolower. */
#define tolower_l(c, l)                                                        \
  ((void)(l), ((c) == EOF ? EOF : tolower((unsigned char)(c))))
#endif
#ifndef toupper_l
/** @brief Locale-aware toupper. */
#define toupper_l(c, l)                                                        \
  ((void)(l), ((c) == EOF ? EOF : toupper((unsigned char)(c))))
#endif
#ifndef strtol_l
/** @brief Locale-aware strtol. */
#define strtol_l(s, e, b, l) ((void)(l), strtol((s), (e), (b)))
#endif
#ifndef strtoul_l
/** @brief Locale-aware strtoul. */
#define strtoul_l(s, e, b, l) ((void)(l), strtoul((s), (e), (b)))
#endif
#if defined(_MSC_VER)
#ifndef strtoll_l
/** @brief Locale-aware strtoll. */
#define strtoll_l(s, e, b, l) ((void)(l), _strtoi64((s), (e), (b)))
#endif
#ifndef strtoull_l
/** @brief Locale-aware strtoull. */
#define strtoull_l(s, e, b, l) ((void)(l), _strtoui64((s), (e), (b)))
#endif
#else
#ifndef strtoll_l
/** @brief Locale-aware strtoll. */
#define strtoll_l(s, e, b, l) ((void)(l), strtoll((s), (e), (b)))
#endif
#ifndef strtoull_l
/** @brief Locale-aware strtoull. */
#define strtoull_l(s, e, b, l) ((void)(l), strtoull((s), (e), (b)))
#endif
#endif

#endif /* _WIN32 || DOS || __WATCOMC__ */
#endif /* !__APPLE__ */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* AUTO_WIN_MSVC_XLOCALE_H */
