/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <time.h> */
/* time.h - Strict C89 Header */
/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__) &&                                                       \
    (defined(__need_time_t) || defined(__need_clock_t) ||                      \
     defined(__need_timespec) || defined(__need_clockid_t) ||                  \
     defined(__need_timer_t))
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <time.h>
#else
#include <time.h>
#endif
#else
#ifndef POSIX_TIME_STD_TIME_H
/** @brief Macro POSIX_TIME_STD_TIME_H. */
#define POSIX_TIME_STD_TIME_H

/**
 * @file time.h
 * @brief POSIX and BSD <time.h> wrapper providing tm_gmtoff, tm_zone, timegm,
 * localtime_r, gmtime_r, and Win64-safe timeval conversion helpers.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<time.h>`).
 */

#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if !defined(_SYS_CDEFS_H_) && !defined(_FEATURES_H)
#ifndef _DEFAULT_SOURCE
/** @brief Macro _DEFAULT_SOURCE. */
#define _DEFAULT_SOURCE 1
#endif
#ifndef _BSD_SOURCE
/** @brief Macro _BSD_SOURCE. */
#define _BSD_SOURCE 1
#endif
#ifndef _DARWIN_C_SOURCE
/** @brief Macro _DARWIN_C_SOURCE. */
#define _DARWIN_C_SOURCE 1
#endif
#endif
#if defined(__CYGWIN__) && !defined(_SYS_CDEFS_H_)
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#endif
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <time.h>
#else
#include <time.h>
#endif
#elif defined(_MSC_VER) && !defined(__clang__) && !defined(__GNUC__) &&        \
    _MSC_VER >= 1900
#if !defined(AUTO_WIN_MSVC_NO_TM_MACRO) && !defined(__cplusplus)
#pragma push_macro("strftime")
#undef strftime
#define strftime _crt_orig_strftime
#endif
#include <../ucrt/time.h>
#if !defined(AUTO_WIN_MSVC_NO_TM_MACRO) && !defined(__cplusplus)
#pragma pop_macro("strftime")
#endif
#include <../ucrt/wchar.h>
#elif defined(_MSC_VER) && !defined(__clang__) && !defined(__GNUC__)
#if !defined(AUTO_WIN_MSVC_NO_TM_MACRO) && !defined(__cplusplus)
#pragma push_macro("strftime")
#undef strftime
#define strftime _crt_orig_strftime
#endif
#include <../../VC/include/time.h>
#if !defined(AUTO_WIN_MSVC_NO_TM_MACRO) && !defined(__cplusplus)
#pragma pop_macro("strftime")
#endif
#include <../../VC/include/wchar.h>
#elif defined(__WATCOMC__)
#include <../h/time.h>
#include <../h/wchar.h>
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#if defined(_MSC_VER) && !defined(AUTO_WIN_MSVC_NO_TM_MACRO) &&                \
    !defined(__cplusplus)
#pragma push_macro("strftime")
#undef strftime
#define strftime _crt_orig_strftime
#endif
#include_next <time.h>
#if defined(_MSC_VER) && !defined(AUTO_WIN_MSVC_NO_TM_MACRO) &&                \
    !defined(__cplusplus)
#pragma pop_macro("strftime")
#endif
#include <wchar.h>
#if (defined(__MINGW32__) || defined(__MINGW64__)) && !defined(_MSC_VER)
#include <pthread_time.h>
#endif
#if defined(__CYGWIN__)
#include <sys/types.h>
#endif
#else
#include <time.h>
#include <wchar.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Forward declaration of struct timeval for conversion helpers. */
struct timeval;

/* ABI_INCOMPATIBLE(CONSTANT_VALUE): CLOCK_REALTIME..CLOCK_THREAD_CPUTIME_ID
 * use synthetic polyfill identifiers on Windows and DOS. */
/* ABI_INCOMPATIBLE(STRUCT_LAYOUT): struct tm redirects via #define tm posix_tm
 * on Windows/DOS to append BSD tm_gmtoff and tm_zone beyond UCRT struct tm. */
/* ABI_INCOMPATIBLE(SYMBOL_LINKAGE): localtime, gmtime, mktime, timegm,
 * strftime, wcsftime, asctime, ctime, and tzset redirect via #define macros. */
/* Clock Types */
#ifndef CLOCK_REALTIME
/** @brief System-wide real-time clock identifier. */
#define CLOCK_REALTIME 0
#endif
#ifndef CLOCK_MONOTONIC
/** @brief Monotonic non-adjustable clock identifier. */
#define CLOCK_MONOTONIC 1
#endif
#ifndef CLOCK_PROCESS_CPUTIME_ID
/** @brief High-resolution per-process CPU timer clock identifier. */
#define CLOCK_PROCESS_CPUTIME_ID 2
#endif
#ifndef CLOCK_THREAD_CPUTIME_ID
/** @brief Thread-specific CPU-time clock identifier. */
#define CLOCK_THREAD_CPUTIME_ID 3
#endif
#ifndef CLOCK_UPTIME
/** @brief FreeBSD monotonic uptime clock identifier mapped to CLOCK_MONOTONIC.
 */
#define CLOCK_UPTIME CLOCK_MONOTONIC
#endif

#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)

#if !defined(_TIMESPEC_DEFINED) && !defined(HAVE_STRUCT_TIMESPEC) &&           \
    !defined(__timespec_defined) && !defined(_STRUCT_TIMESPEC) &&              \
    !defined(_SYS__TIMESPEC_H_) && !defined(_DEFINED_struct_timespec) &&       \
    !defined(__DEFINED_struct_timespec)
#if defined(_MSC_VER) && _MSC_VER >= 1900
/* UCRT defines struct timespec in time.h */
#else
/** @cond INTERNAL */
#define _TIMESPEC_DEFINED
#define HAVE_STRUCT_TIMESPEC 1
#define __timespec_defined 1
#define _STRUCT_TIMESPEC 1
#define _DEFINED_struct_timespec
/** @endcond */
/**
 * @brief Structure for representing time with nanosecond precision.
 */
struct timespec {
  time_t tv_sec; /**< Seconds. */
  long tv_nsec;  /**< Nanoseconds. */
};
#endif
#endif

#ifndef POSIX_CRT_TM_T_DEFINED
#define POSIX_CRT_TM_T_DEFINED 1
/** @brief Native 9-field C runtime struct tm alias preserved before macro
 * bridging. */
typedef struct tm posix_crt_tm_t;
#endif

#ifndef POSIX_TM_STRUCT_DEFINED
#define POSIX_TM_STRUCT_DEFINED 1
/**
 * @brief Extended broken-down calendar time structure with BSD timezone fields.
 */
struct posix_tm {
  int tm_sec;     /**< Seconds after the minute [0, 60]. */
  int tm_min;     /**< Minutes after the hour [0, 59]. */
  int tm_hour;    /**< Hours since midnight [0, 23]. */
  int tm_mday;    /**< Day of the month [1, 31]. */
  int tm_mon;     /**< Months since January [0, 11]. */
  int tm_year;    /**< Years since 1900. */
  int tm_wday;    /**< Days since Sunday [0, 6]. */
  int tm_yday;    /**< Days since January 1 [0, 365]. */
  int tm_isdst;   /**< Daylight Saving Time flag (positive active, 0 inactive,
                     negative unknown). */
  long tm_gmtoff; /**< Seconds east of UTC (BSD timezone extension). */
  const char
      *tm_zone; /**< Timezone abbreviation string (BSD timezone extension). */
};
/** @brief Cross-platform broken-down time typedef including BSD extensions. */
typedef struct posix_tm posix_tm_t;
#endif

#if defined(_WIN32)
#ifndef tzset
/** @brief Map POSIX tzset to Windows CRT _tzset. */
#define tzset _tzset
#endif
#endif

#if (!defined(__MINGW32__) && !defined(__MINGW64__)) || defined(_MSC_VER)
/**
 * @brief Get the current time of the specified clock.
 * @param clk_id The clock ID (e.g., CLOCK_REALTIME, CLOCK_MONOTONIC).
 * @param tp A pointer to a timespec structure to store the time.
 * @return 0 on success, -1 on error.
 */
int clock_gettime(int clk_id, struct timespec *tp);

/**
 * @brief Set the time of the specified clock.
 * @param clk_id The clock ID (e.g., CLOCK_REALTIME).
 * @param tp A pointer to a timespec structure containing the new time.
 * @return 0 on success, -1 on error.
 */
int clock_settime(int clk_id, const struct timespec *tp);

/**
 * @brief High-resolution sleep with nanosecond precision.
 * @param req The requested time to sleep.
 * @param rem The remaining time if interrupted (optional).
 * @return 0 on success, -1 on error.
 */
int nanosleep(const struct timespec *req, struct timespec *rem);
#endif

/**
 * @brief Thread-safe localtime populating BSD tm_gmtoff and tm_zone fields.
 * @param timep Pointer to epoch time_t value to convert.
 * @param result Pointer to destination struct posix_tm buffer.
 * @return Pointer to result on success, or NULL on error.
 */
struct posix_tm *posix_localtime_r(const time_t *timep,
                                   struct posix_tm *result);

/**
 * @brief Thread-safe gmtime populating BSD tm_gmtoff (0) and tm_zone ("UTC").
 * @param timep Pointer to epoch time_t value to convert.
 * @param result Pointer to destination struct posix_tm buffer.
 * @return Pointer to result on success, or NULL on error.
 */
struct posix_tm *posix_gmtime_r(const time_t *timep, struct posix_tm *result);

/**
 * @brief Converts epoch time_t to thread-local localtime struct posix_tm.
 * @param timep Pointer to epoch time_t value to convert.
 * @return Pointer to internal struct posix_tm buffer, or NULL on error.
 */
struct posix_tm *posix_localtime(const time_t *timep);

/**
 * @brief Converts epoch time_t to thread-local UTC struct posix_tm.
 * @param timep Pointer to epoch time_t value to convert.
 * @return Pointer to internal struct posix_tm buffer, or NULL on error.
 */
struct posix_tm *posix_gmtime(const time_t *timep);

/**
 * @brief Normalizes local broken-down time and populates tm_gmtoff and tm_zone.
 * @param tm_ptr Pointer to broken-down local time structure.
 * @return Epoch time_t on success, or (time_t)-1 on error.
 */
time_t posix_mktime(struct posix_tm *tm_ptr);

/**
 * @brief Normalizes UTC broken-down time and populates tm_gmtoff (0) and
 * tm_zone ("UTC").
 * @param tm_ptr Pointer to broken-down UTC time structure.
 * @return Epoch time_t on success, or (time_t)-1 on error.
 */
time_t posix_timegm(struct posix_tm *tm_ptr);

/**
 * @brief Parses a formatted time string into a struct posix_tm.
 * @param buf Null-terminated input string to parse.
 * @param fmt Null-terminated strptime format string.
 * @param tm_ptr Destination struct posix_tm structure.
 * @return Pointer to first unprocessed character in buf, or NULL on error.
 */
char *posix_strptime(const char *buf, const char *fmt, struct posix_tm *tm_ptr);

/**
 * @brief Formats broken-down struct posix_tm into a narrow string buffer.
 * @param s Destination character buffer.
 * @param maxsize Maximum bytes to write including terminating NUL.
 * @param format Null-terminated strftime format string.
 * @param tm_ptr Source struct posix_tm pointer.
 * @return Number of bytes written (excluding NUL), or 0 on overflow/error.
 */
size_t posix_strftime(char *s, size_t maxsize, const char *format,
                      const struct posix_tm *tm_ptr);

/**
 * @brief Formats broken-down struct posix_tm into a wide string buffer.
 * @param wcs Destination wide-character buffer.
 * @param maxsize Maximum wide characters to write including terminating NUL.
 * @param format Null-terminated wcsftime format string.
 * @param tm_ptr Source struct posix_tm pointer.
 * @return Number of wide characters written (excluding NUL), or 0 on error.
 */
size_t posix_wcsftime(wchar_t *wcs, size_t maxsize, const wchar_t *format,
                      const struct posix_tm *tm_ptr);

/**
 * @brief Formats broken-down struct posix_tm into a 26-byte ASCII timestamp.
 * @param tm_ptr Source struct posix_tm pointer.
 * @return Pointer to thread-local 26-byte string, or NULL on error.
 */
char *posix_asctime(const struct posix_tm *tm_ptr);

/**
 * @brief Thread-safe asctime formatting into a caller-supplied 26-byte buffer.
 * @param tm_ptr Source struct posix_tm pointer.
 * @param buf Destination buffer of at least 26 bytes.
 * @return Pointer to buf on success, or NULL on error.
 */
char *posix_asctime_r(const struct posix_tm *tm_ptr, char *buf);

/**
 * @brief Formats epoch time_t as a local 26-byte ASCII timestamp.
 * @param timep Pointer to epoch time_t value.
 * @return Pointer to thread-local 26-byte string, or NULL on error.
 */
char *posix_ctime(const time_t *timep);

/**
 * @brief Thread-safe ctime formatting into a caller-supplied 26-byte buffer.
 * @param timep Pointer to epoch time_t value.
 * @param buf Destination buffer of at least 26 bytes.
 * @return Pointer to buf on success, or NULL on error.
 */
char *posix_ctime_r(const time_t *timep, char *buf);

#if (!defined(__MINGW32__) && !defined(__MINGW64__)) || defined(_MSC_VER)
/**
 * @brief Unprefixed POSIX localtime_r symbol forwarding to posix_localtime_r.
 * @param timep Pointer to epoch time_t value.
 * @param result Destination struct posix_tm buffer.
 * @return Pointer to result on success, or NULL on error.
 */
struct posix_tm *localtime_r(const time_t *timep, struct posix_tm *result);

/**
 * @brief Unprefixed POSIX gmtime_r symbol forwarding to posix_gmtime_r.
 * @param timep Pointer to epoch time_t value.
 * @param result Destination struct posix_tm buffer.
 * @return Pointer to result on success, or NULL on error.
 */
struct posix_tm *gmtime_r(const time_t *timep, struct posix_tm *result);
#endif

/**
 * @brief Unprefixed POSIX strptime symbol forwarding to posix_strptime.
 * @param buf Null-terminated input string.
 * @param fmt Null-terminated format string.
 * @param tm_ptr Destination struct posix_tm pointer.
 * @return Pointer to first unprocessed character in buf, or NULL on error.
 */
char *strptime(const char *buf, const char *fmt, struct posix_tm *tm_ptr);

#if (!defined(__MINGW32__) && !defined(__MINGW64__)) || defined(_MSC_VER)
/**
 * @brief Unprefixed POSIX asctime_r symbol forwarding to posix_asctime_r.
 * @param tm_ptr Source struct posix_tm pointer.
 * @param buf Destination buffer of at least 26 bytes.
 * @return Pointer to buf on success, or NULL on error.
 */
char *asctime_r(const struct posix_tm *tm_ptr, char *buf);

/**
 * @brief Unprefixed POSIX ctime_r symbol forwarding to posix_ctime_r.
 * @param timep Pointer to epoch time_t value.
 * @param buf Destination buffer of at least 26 bytes.
 * @return Pointer to buf on success, or NULL on error.
 */
char *ctime_r(const time_t *timep, char *buf);
#endif

#if defined(_WIN32) && !defined(_MSC_VER)
/**
 * @brief Overrides CRT localtime/gmtime hooks on non-MSVC Windows toolchains.
 * @param lt_fn Custom CRT localtime hook, or NULL to restore default.
 * @param gm_fn Custom CRT gmtime hook, or NULL to restore default.
 */
void posix_time_set_crt_tm_hooks(posix_crt_tm_t *(*lt_fn)(const time_t *),
                                 posix_crt_tm_t *(*gm_fn)(const time_t *));
#endif

#if !defined(AUTO_WIN_MSVC_NO_TM_MACRO) && !defined(__cplusplus)
#undef tm
/** @brief Bridge struct tm to BSD-extended struct posix_tm on Windows/DOS. */
#define tm posix_tm
#undef localtime_r
/** @brief Bridge localtime_r to posix_localtime_r. */
#define localtime_r posix_localtime_r
#undef gmtime_r
/** @brief Bridge gmtime_r to posix_gmtime_r. */
#define gmtime_r posix_gmtime_r
#undef localtime
/** @brief Bridge localtime to posix_localtime. */
#define localtime posix_localtime
#undef gmtime
/** @brief Bridge gmtime to posix_gmtime. */
#define gmtime posix_gmtime
#undef mktime
/** @brief Bridge mktime to posix_mktime. */
#define mktime posix_mktime
#undef timegm
/** @brief Bridge timegm to posix_timegm. */
#define timegm posix_timegm
#if defined(_WIN32)
#undef _mkgmtime
/** @brief Bridge _mkgmtime to posix_timegm when struct tm maps to posix_tm. */
#define _mkgmtime posix_timegm
#endif
#undef strptime
/** @brief Bridge strptime to posix_strptime. */
#define strptime posix_strptime
#undef strftime
#if defined(_MSC_VER)
/**
 * @brief Formats broken-down struct posix_tm via the C runtime strftime symbol.
 * @param s Destination character buffer.
 * @param maxsize Maximum bytes to write including terminating NUL.
 * @param format Null-terminated strftime format string.
 * @param timeptr Source struct posix_tm pointer.
 * @return Number of bytes written (excluding NUL), or 0 on overflow/error.
 */
size_t strftime(char *s, size_t maxsize, const char *format,
                const struct posix_tm *timeptr);
#endif
/** @brief Bridge strftime to posix_strftime. */
#define strftime posix_strftime
#undef wcsftime
/** @brief Bridge wcsftime to posix_wcsftime. */
#define wcsftime posix_wcsftime
#undef asctime
/** @brief Bridge asctime to posix_asctime. */
#define asctime posix_asctime
#undef asctime_r
/** @brief Bridge asctime_r to posix_asctime_r. */
#define asctime_r posix_asctime_r
#undef ctime
/** @brief Bridge ctime to posix_ctime. */
#define ctime posix_ctime
#undef ctime_r
/** @brief Bridge ctime_r to posix_ctime_r. */
#define ctime_r posix_ctime_r
#endif

#else /* !_WIN32 && !DOS && !__WATCOMC__ */

#ifndef POSIX_TM_STRUCT_DEFINED
/** @brief Macro POSIX_TM_STRUCT_DEFINED. */
#define POSIX_TM_STRUCT_DEFINED 1
/** @brief Cross-platform broken-down time typedef mapping to native struct tm.
 */
typedef struct tm posix_tm_t;
#endif

#if defined(__CYGWIN__)
/**
 * @brief Sets the time of the specified clock with POSIX tv_nsec validation.
 * @param clk_id The clock to set.
 * @param tp A pointer to a timespec structure containing the new time.
 * @return 0 on success, -1 on error.
 */
int posix_cygwin_clock_settime(clockid_t clk_id, const struct timespec *tp);
#undef clock_settime
/** @brief Redefine clock_settime on Cygwin to enforce POSIX tv_nsec bounds. */
#define clock_settime posix_cygwin_clock_settime
#endif

#endif /* _WIN32 || DOS || __WATCOMC__ */

/**
 * @brief Reads the BSD tm_gmtoff value (seconds east of UTC) from a broken-down
 * time.
 * @param tp Pointer to broken-down time structure, or NULL.
 * @return Offset in seconds east of UTC, or 0L if tp is NULL.
 */
long posix_tm_get_gmtoff(const posix_tm_t *tp);

/**
 * @brief Reads the BSD tm_zone abbreviation string from a broken-down time.
 * @param tp Pointer to broken-down time structure, or NULL.
 * @return Non-NULL timezone abbreviation string ("UTC" if tp or tm_zone is
 * NULL).
 */
const char *posix_tm_get_zone(const posix_tm_t *tp);

#ifndef __AWM_BSD_TM_DEFINED
/** @brief Guard indicating auto-win-msvc provides BSD tm_gmtoff/tm_zone
 * accessors. */
#define __AWM_BSD_TM_DEFINED 1
/** @brief Accessor macro reading BSD tm_gmtoff for cdd-c-transform
 * compatibility. */
#define __awm_bsd_tm_gmtoff(tp) posix_tm_get_gmtoff(tp)
/** @brief Accessor macro reading BSD tm_zone for cdd-c-transform compatibility.
 */
#define __awm_bsd_tm_zone(tp) posix_tm_get_zone(tp)
#endif

/**
 * @brief Widens an epoch seconds value into a thread-local time_t slot for
 * LLP64 Win64.
 * @param sec Seconds since the Unix epoch widened to time_t.
 * @return Pointer to thread-local time_t holding sec.
 */
const time_t *posix_tv_sec_to_timep(time_t sec);

#ifndef __AWM_TV_TIMEP_DEFINED
/** @brief Guard indicating auto-win-msvc provides LLP64 timeval::tv_sec pointer
 * widening. */
#define __AWM_TV_TIMEP_DEFINED 1
/** @brief Widens a 32-bit/64-bit tv_sec expression to const time_t * on LLP64
 * Win64. */
#define __awm_tv_timep(s) posix_tv_sec_to_timep((time_t)(s))
#endif

/**
 * @brief Safely converts struct timeval::tv_sec to time_t across LP64 and LLP64
 * Win64.
 * @param tv Pointer to source struct timeval, or NULL.
 * @return tv->tv_sec widened to time_t, or (time_t)0 with errno=EINVAL if tv is
 * NULL.
 */
time_t posix_timeval_to_time_t(const struct timeval *tv);

/**
 * @brief Safely populates a struct timeval from a 64-bit/native time_t and
 * microseconds.
 * @param tv Destination struct timeval pointer (sets errno=EINVAL if NULL).
 * @param sec Seconds value as time_t.
 * @param usec Microseconds value.
 */
void posix_timeval_from_time_t(struct timeval *tv, time_t sec, long usec);

/**
 * @brief Win64-safe localtime wrapper accepting const struct timeval *
 * directly.
 * @param tv Pointer to struct timeval whose tv_sec is converted to local time.
 * @return Pointer to thread-local broken-down local time, or NULL on error.
 */
posix_tm_t *posix_localtime_tv(const struct timeval *tv);

/**
 * @brief Win64-safe localtime_r wrapper accepting const struct timeval *
 * directly.
 * @param tv Pointer to struct timeval whose tv_sec is converted to local time.
 * @param result Destination broken-down time structure.
 * @return Pointer to result on success, or NULL on error.
 */
posix_tm_t *posix_localtime_tv_r(const struct timeval *tv, posix_tm_t *result);

/**
 * @brief Win64-safe gmtime wrapper accepting const struct timeval * directly.
 * @param tv Pointer to struct timeval whose tv_sec is converted to UTC.
 * @return Pointer to thread-local broken-down UTC time, or NULL on error.
 */
posix_tm_t *posix_gmtime_tv(const struct timeval *tv);

/**
 * @brief Win64-safe gmtime_r wrapper accepting const struct timeval * directly.
 * @param tv Pointer to struct timeval whose tv_sec is converted to UTC.
 * @param result Destination broken-down time structure.
 * @return Pointer to result on success, or NULL on error.
 */
posix_tm_t *posix_gmtime_tv_r(const struct timeval *tv, posix_tm_t *result);

/**
 * @brief Win64-safe ctime wrapper accepting const struct timeval * directly.
 * @param tv Pointer to struct timeval whose tv_sec is formatted as local ASCII
 * time.
 * @return Pointer to 26-byte timestamp string, or NULL on error.
 */
char *posix_ctime_tv(const struct timeval *tv);

/**
 * @brief Win64-safe ctime_r wrapper accepting const struct timeval * directly.
 * @param tv Pointer to struct timeval whose tv_sec is formatted as local ASCII
 * time.
 * @param buf Destination buffer of at least 26 bytes.
 * @return Pointer to buf on success, or NULL on error.
 */
char *posix_ctime_tv_r(const struct timeval *tv, char *buf);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_TIME_STD_TIME_H */
#endif /* !__need_* */
