/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-time.h> */
/* posix-time.h - Strict C89 Header */
#ifndef POSIX_TIME_H
#define POSIX_TIME_H

/**
 * @file posix-time.h
 * @brief POSIX sys/time.h and BSD time.h polyfills for MSVC, Windows, and DOS.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-time.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"

#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&             \
    !defined(__WATCOMC__)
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
#endif

#include <time.h>
#ifndef POSIX_TIME_STD_TIME_H
#include "time.h"
#endif

#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
#include <sys/utime.h>
#if (defined(_MSC_VER) || defined(__MINGW32__)) && defined(_WIN32)
#ifndef WIN32
#define AWM_POSIX_TIME_RESTORE_UNDEF_WIN32 1
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#if !defined(_WINSOCKAPI_) && !defined(_WINSOCK2API_)
#include <winsock2.h>
#endif
#ifdef AWM_POSIX_TIME_RESTORE_UNDEF_WIN32
#undef WIN32
#undef AWM_POSIX_TIME_RESTORE_UNDEF_WIN32
#endif
#endif
#else
#include <sys/time.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Retrieves information on posix-time module availability.
 * @param[out] out_available Pointer to integer receiving availability status
 * (1).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t posix_time_get_info(int *out_available);

#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)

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

/* ABI_INCOMPATIBLE(LLP64_WIDTH): Winsock and fallback struct timeval use 32-bit
 * long tv_sec and tv_usec on Win64 even when time_t is 64-bit __time64_t. */
#if !defined(_WINSOCK2API_) && !defined(_WINSOCKAPI_)
#ifndef _TIMEVAL_DEFINED
#define _TIMEVAL_DEFINED
#if defined(_MSC_VER) || defined(__MINGW32__)
#else
/**
 * @brief Structure for representing time with microsecond precision.
 */
struct timeval {
  long tv_sec;  /**< Seconds. */
  long tv_usec; /**< Microseconds. */
};
#endif
#endif
#endif

#ifndef _TIMEZONE_DEFINED
#define _TIMEZONE_DEFINED
/**
 * @brief Structure for representing timezone information (obsolete).
 */
struct timezone {
  int tz_minuteswest; /**< Minutes west of Greenwich. */
  int tz_dsttime;     /**< Type of DST correction. */
};
#endif

#ifndef _ITIMERVAL_DEFINED
#define _ITIMERVAL_DEFINED
/**
 * @brief Structure for configuring an interval timer.
 */
struct itimerval {
  struct timeval it_interval; /**< Timer interval. */
  struct timeval it_value;    /**< Current value. */
};
#endif

#ifndef timeradd
/**
 * @brief Adds timeval structures: result = a + b.
 */
#define timeradd(a, b, result)                                                 \
  do {                                                                         \
    (result)->tv_sec = (a)->tv_sec + (b)->tv_sec;                              \
    (result)->tv_usec = (a)->tv_usec + (b)->tv_usec;                           \
    if ((result)->tv_usec >= 1000000L) {                                       \
      ++(result)->tv_sec;                                                      \
      (result)->tv_usec -= 1000000L;                                           \
    }                                                                          \
  } while (0)
#endif

#ifndef timersub
/**
 * @brief Subtracts timeval structures: result = a - b.
 */
#define timersub(a, b, result)                                                 \
  do {                                                                         \
    (result)->tv_sec = (a)->tv_sec - (b)->tv_sec;                              \
    (result)->tv_usec = (a)->tv_usec - (b)->tv_usec;                           \
    if ((result)->tv_usec < 0L) {                                              \
      --(result)->tv_sec;                                                      \
      (result)->tv_usec += 1000000L;                                           \
    }                                                                          \
  } while (0)
#endif

#ifndef timerclear
/**
 * @brief Clears a timeval structure to zero.
 */
#define timerclear(tvp) ((tvp)->tv_sec = (tvp)->tv_usec = 0)
#endif

#ifndef timerisset
/**
 * @brief Tests whether a timeval structure is non-zero.
 */
#define timerisset(tvp) ((tvp)->tv_sec != 0 || (tvp)->tv_usec != 0)
#endif

#ifndef timercmp
/**
 * @brief Compares two timeval structures using comparison operator CMP.
 */
#define timercmp(a, b, CMP)                                                    \
  (((a)->tv_sec == (b)->tv_sec) ? ((a)->tv_usec CMP(b)->tv_usec)               \
                                : ((a)->tv_sec CMP(b)->tv_sec))
#endif

/* Interval timer definitions */
/** @brief Decrements in real time, and delivers SIGALRM upon expiration. */
#define ITIMER_REAL 0
/** @brief Decrements only when the process is executing, delivering SIGVTALRM.
 */
#define ITIMER_VIRTUAL 1
/** @brief Decrements both when process and system execute on behalf of process.
 */
#define ITIMER_PROF 2

#if defined(_WIN32)
#ifndef tzset
/** @brief Map tzset to _tzset on Windows. */
#define tzset _tzset
#endif
#endif
#if defined(_MSC_VER) && defined(__STDC__)
/** @brief Map utimbuf to _utimbuf in strict ANSI mode on MSVC. */
#define utimbuf _utimbuf
#endif

/**
 * @brief Gets the value of an interval timer.
 * @param which The timer to get (e.g., ITIMER_REAL).
 * @param value A pointer to an itimerval structure to store the value.
 * @return 0 on success, -1 on error.
 */
int getitimer(int which, struct itimerval *value);

/**
 * @brief Gets the current time of day.
 * @param tv A pointer to a timeval structure to store the time.
 * @param tz A pointer to a timezone structure to store the timezone (obsolete,
 * usually NULL).
 * @return 0 on success, -1 on error.
 */
int gettimeofday(struct timeval *tv, void *tz);

/**
 * @brief Sets the current time of day (unprivileged validation polyfill).
 * @param tv Pointer to a timeval structure containing the requested time.
 * @param tz Pointer to a timezone structure (obsolete, may be NULL).
 * @return 0 if both tv and tz are NULL, or -1 with errno set (EINVAL or EPERM).
 */
int settimeofday(const struct timeval *tv, const struct timezone *tz);

/**
 * @brief Sets the value of an interval timer.
 * @param which The timer to set (e.g., ITIMER_REAL).
 * @param value A pointer to an itimerval structure containing the new value.
 * @param ovalue A pointer to an itimerval structure to store the old value
 * (optional).
 * @return 0 on success, -1 on error.
 */
int setitimer(int which, const struct itimerval *value,
              struct itimerval *ovalue);

/**
 * @brief Sets the access and modification times of a file with microsecond
 * precision.
 * @param filename The name of the file.
 * @param times An array of two timeval structures (access time, modification
 * time). If NULL, times are set to current time.
 * @return 0 on success, -1 on error.
 */
int utimes(const char *filename, const struct timeval times[2]);

#endif /* _WIN32 || DOS || __WATCOMC__ */

/**
 * @brief Portable settimeofday validation helper.
 * @param tv Pointer to a timeval structure containing the requested time.
 * @param tz Pointer to a timezone structure (obsolete, may be NULL).
 * @return 0 if both tv and tz are NULL, or -1 with errno set (EINVAL or EPERM).
 */
int posix_settimeofday(const struct timeval *tv, const struct timezone *tz);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_TIME_H */
