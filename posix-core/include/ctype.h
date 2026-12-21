/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <ctype.h>
 */
/* ctype.h - Strict C89 Header */
/**
 * @file ctype.h
 * @brief POSIX and ISO C <ctype.h> wrapper providing static-addressable
 * character classification and case-mapping functions across MSVC dynamic CRT,
 * Windows, MS-DOS, and POSIX toolchains.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<ctype.h>`).
 */

/* clang-format off */
#if defined(__WATCOMC__)
#include <../h/ctype.h>
#elif defined(_MSC_VER) && !defined(__clang__) && !defined(__GNUC__) &&        \
    _MSC_VER >= 1900
#include <../ucrt/ctype.h>
#elif defined(_MSC_VER) && !defined(__clang__) && !defined(__GNUC__)
#include <../../VC/include/ctype.h>
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <ctype.h>
#else
#include <ctype.h>
#endif
/* clang-format on */

#ifndef POSIX_CORE_CTYPE_H
#define POSIX_CORE_CTYPE_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Tests whether character c is alphanumeric with static function
 * linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is alphanumeric, 0 otherwise.
 */
int posix_isalnum(int c);

/**
 * @brief Tests whether character c is alphabetic with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is alphabetic, 0 otherwise.
 */
int posix_isalpha(int c);

/**
 * @brief Tests whether character c is a horizontal blank (space or tab) with
 * static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is a blank character, 0 otherwise.
 */
int posix_isblank(int c);

/**
 * @brief Tests whether character c is a control character with static function
 * linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is a control character, 0 otherwise.
 */
int posix_iscntrl(int c);

/**
 * @brief Tests whether character c is a decimal digit with static function
 * linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is a decimal digit, 0 otherwise.
 */
int posix_isdigit(int c);

/**
 * @brief Tests whether character c has a graphical representation with static
 * function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is graphical (excluding space), 0 otherwise.
 */
int posix_isgraph(int c);

/**
 * @brief Tests whether character c is lowercase with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is lowercase, 0 otherwise.
 */
int posix_islower(int c);

/**
 * @brief Tests whether character c is printable (including space, excluding
 * horizontal tab) with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is printable and not horizontal tab, 0 otherwise.
 */
int posix_isprint(int c);

/**
 * @brief Tests whether character c is punctuation with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is punctuation, 0 otherwise.
 */
int posix_ispunct(int c);

/**
 * @brief Tests whether character c is white-space with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is white-space, 0 otherwise.
 */
int posix_isspace(int c);

/**
 * @brief Tests whether character c is uppercase with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is uppercase, 0 otherwise.
 */
int posix_isupper(int c);

/**
 * @brief Tests whether character c is a hexadecimal digit with static function
 * linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Non-zero if c is a hexadecimal digit, 0 otherwise.
 */
int posix_isxdigit(int c);

/**
 * @brief Converts uppercase letter c to lowercase with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Lowercase equivalent if c is uppercase, otherwise c unchanged.
 */
int posix_tolower(int c);

/**
 * @brief Converts lowercase letter c to uppercase with static function linkage.
 * @param[in] c Character value castable from unsigned char, or EOF.
 * @return Uppercase equivalent if c is lowercase, otherwise c unchanged.
 */
int posix_toupper(int c);

/**
 * @brief Tests whether integer c is a 7-bit US-ASCII character code (0..127).
 * @param[in] c Integer character value to test.
 * @return 1 if c is in the inclusive range 0..127, 0 otherwise.
 */
int posix_isascii(int c);

/**
 * @brief Masks integer c to a 7-bit US-ASCII character code by clearing high
 * bits.
 * @param[in] c Integer character value to mask.
 * @return Bitwise AND of c with 0x7f.
 */
int posix_toascii(int c);

/* ABI_INCOMPATIBLE(SYMBOL_LINKAGE): Character classification and case-mapping
 * identifiers redirect via #define macros to posix_* static-linkage wrappers on
 * MSVC to remain addressable under /MD without C4232. */
#if !defined(__cplusplus) && !defined(AUTO_WIN_MSVC_NO_CTYPE_MACROS) &&        \
    (defined(POSIX_CORE_LINKED) ||                                             \
     defined(AUTO_WIN_MSVC_EXPORT_LIB_STATIC_DEFINE) ||                        \
     defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(AUTO_WIN_MSVC_BUILD) ||    \
     defined(auto_win_msvc_export_lib_EXPORTS) ||                              \
     defined(posix_core_BUILD_DLL) || defined(posix_core_SHARED))
#if defined(_MSC_VER)
#undef isalnum
/** @brief Static-addressable POSIX isalnum wrapper avoiding MSVC C4232 under
 * /MD. */
#define isalnum posix_isalnum
#undef isalpha
/** @brief Static-addressable POSIX isalpha wrapper avoiding MSVC C4232 under
 * /MD. */
#define isalpha posix_isalpha
#undef isblank
/** @brief Static-addressable POSIX isblank wrapper avoiding MSVC C4232 under
 * /MD. */
#define isblank posix_isblank
#undef iscntrl
/** @brief Static-addressable POSIX iscntrl wrapper avoiding MSVC C4232 under
 * /MD. */
#define iscntrl posix_iscntrl
#undef isdigit
/** @brief Static-addressable POSIX isdigit wrapper avoiding MSVC C4232 under
 * /MD. */
#define isdigit posix_isdigit
#undef isgraph
/** @brief Static-addressable POSIX isgraph wrapper avoiding MSVC C4232 under
 * /MD. */
#define isgraph posix_isgraph
#undef islower
/** @brief Static-addressable POSIX islower wrapper avoiding MSVC C4232 under
 * /MD. */
#define islower posix_islower
#undef isprint
/** @brief Static-addressable POSIX isprint wrapper excluding horizontal tab and
 * avoiding C4232. */
#define isprint posix_isprint
#undef ispunct
/** @brief Static-addressable POSIX ispunct wrapper avoiding MSVC C4232 under
 * /MD. */
#define ispunct posix_ispunct
#undef isspace
/** @brief Static-addressable POSIX isspace wrapper avoiding MSVC C4232 under
 * /MD. */
#define isspace posix_isspace
#undef isupper
/** @brief Static-addressable POSIX isupper wrapper avoiding MSVC C4232 under
 * /MD. */
#define isupper posix_isupper
#undef isxdigit
/** @brief Static-addressable POSIX isxdigit wrapper avoiding MSVC C4232 under
 * /MD. */
#define isxdigit posix_isxdigit
#undef tolower
/** @brief Static-addressable POSIX tolower wrapper avoiding MSVC C4232 under
 * /MD. */
#define tolower posix_tolower
#undef toupper
/** @brief Static-addressable POSIX toupper wrapper avoiding MSVC C4232 under
 * /MD. */
#define toupper posix_toupper
#undef isascii
/** @brief Static-addressable POSIX XSI isascii wrapper for MSVC C builds. */
#define isascii posix_isascii
#undef toascii
/** @brief Static-addressable POSIX XSI toascii wrapper for MSVC C builds. */
#define toascii posix_toascii
#else
#if (defined(__WATCOMC__) && defined(_NO_EXT_KEYS) &&                          \
     (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 199901L)) ||            \
    ((defined(__MINGW32__) || defined(__MINGW64__)) &&                         \
     defined(__STRICT_ANSI__) &&                                               \
     (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 199901L))
#ifndef isblank
/** @brief Strict ISO C89 fallback mapping isblank to posix_isblank. */
#define isblank posix_isblank
#endif
#endif
#ifndef isascii
/** @brief Strict ISO C89 fallback mapping POSIX XSI isascii to posix_isascii.
 */
#define isascii posix_isascii
#endif
#ifndef toascii
/** @brief Strict ISO C89 fallback mapping POSIX XSI toascii to posix_toascii.
 */
#define toascii posix_toascii
#endif
#endif
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_CORE_CTYPE_H */
