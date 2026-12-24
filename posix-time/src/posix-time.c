/**
 * @file posix-time.c
 * @brief Strict C89 implementation of POSIX sys/time.h and BSD time.h
 * polyfills.
 */

/* clang-format off */
/** @brief Macro AUTO_WIN_MSVC_NO_TM_MACRO. */
#define AUTO_WIN_MSVC_NO_TM_MACRO 1
#if !defined(_WIN32) && !defined(__DOS__) && !defined(__MSDOS__) &&             \
    !defined(__WATCOMC__)
#ifndef _GNU_SOURCE
/** @brief Macro _GNU_SOURCE. */
#define _GNU_SOURCE 1
#endif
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

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0500
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <signal.h>
#if defined(_M_IX86)
#ifndef _X86_
#define _X86_
#endif
#elif defined(_M_AMD64)
#ifndef _AMD64_
#define _AMD64_
#endif
#elif defined(_M_ARM64)
#ifndef _ARM64_
#define _ARM64_
#endif
#elif defined(_M_ARM)
#ifndef _ARM_
#define _ARM_
#endif
#endif
#if !(defined(_MSC_VER) && _MSC_VER < 1700)
#include <fileapi.h>
#include <handleapi.h>
#include <minwindef.h>
#include <sysinfoapi.h>
#include <timezoneapi.h>
#endif
#endif
#include "posix-time.h"
/* clang-format on */

#if defined(_MSC_VER)
/** @brief Thread-local static variable storage class for MSVC. */
#define POSIX_TIME_STATIC_TLS static __declspec(thread)
#elif (defined(__GNUC__) || defined(__clang__)) && !defined(__MSDOS__) &&      \
    !defined(__DOS__)
/** @brief Thread-local static variable storage class for GCC and Clang. */
#define POSIX_TIME_STATIC_TLS __extension__ static __thread
#else
/** @brief Static variable storage class for single-threaded DOS/C89 targets. */
#define POSIX_TIME_STATIC_TLS static
#endif

#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__) ||          \
    defined(__CYGWIN__)

#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)

#if defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief Signed 64-bit integer type for proleptic Gregorian calendar math. */
typedef __int64 posix_time_i64_t;
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Signed 64-bit integer type for proleptic Gregorian calendar math. */
__extension__ typedef long long posix_time_i64_t;
#else
/** @brief Signed integer fallback for proleptic Gregorian calendar math. */
typedef long posix_time_i64_t;
#endif

/** @brief Persistent buffer storing local standard timezone abbreviation. */
static char s_posix_tz_std[64];

/** @brief Persistent buffer storing local daylight timezone abbreviation. */
static char s_posix_tz_dst[64];

/** @brief Thread-local broken-down time buffer for posix_localtime. */
POSIX_TIME_STATIC_TLS struct posix_tm s_posix_tls_lt;

/** @brief Thread-local broken-down time buffer for posix_gmtime. */
POSIX_TIME_STATIC_TLS struct posix_tm s_posix_tls_gm;

/** @brief Thread-local 32-byte ASCII buffer for posix_asctime. */
POSIX_TIME_STATIC_TLS char s_posix_tls_asc[32];

/** @brief Thread-local 32-byte ASCII buffer for posix_ctime. */
POSIX_TIME_STATIC_TLS char s_posix_tls_ct[32];

/**
 * @brief Copies the 9 ISO C broken-down time fields from CRT struct tm to
 * struct posix_tm.
 * @param[out] dst Destination struct posix_tm pointer.
 * @param[in] src Source 9-field CRT struct tm pointer.
 */
static void posix_tm_copy_from_crt(struct posix_tm *dst,
                                   const posix_crt_tm_t *src) {
  dst->tm_sec = src->tm_sec;
  dst->tm_min = src->tm_min;
  dst->tm_hour = src->tm_hour;
  dst->tm_mday = src->tm_mday;
  dst->tm_mon = src->tm_mon;
  dst->tm_year = src->tm_year;
  dst->tm_wday = src->tm_wday;
  dst->tm_yday = src->tm_yday;
  dst->tm_isdst = src->tm_isdst;
  dst->tm_gmtoff = 0L;
  dst->tm_zone = "UTC";
}

/**
 * @brief Copies the 9 ISO C broken-down time fields from struct posix_tm to CRT
 * struct tm.
 * @param[out] dst Destination 9-field CRT struct tm pointer.
 * @param[in] src Source struct posix_tm pointer.
 */
static void posix_tm_copy_to_crt(posix_crt_tm_t *dst,
                                 const struct posix_tm *src) {
  dst->tm_sec = src->tm_sec;
  dst->tm_min = src->tm_min;
  dst->tm_hour = src->tm_hour;
  dst->tm_mday = src->tm_mday;
  dst->tm_mon = src->tm_mon;
  dst->tm_year = src->tm_year;
  dst->tm_wday = src->tm_wday;
  dst->tm_yday = src->tm_yday;
  dst->tm_isdst = src->tm_isdst;
}

/**
 * @brief Converts a normalized civil date-time tuple to UTC seconds since
 * 1970-01-01.
 * @param[in] tp Normalized broken-down time structure.
 * @return Signed 64-bit seconds relative to 1970-01-01T00:00:00Z.
 */
static posix_time_i64_t posix_tm_civil_to_utc_sec(const struct posix_tm *tp) {
  posix_time_i64_t y;
  posix_time_i64_t m;
  posix_time_i64_t d;
  posix_time_i64_t era;
  posix_time_i64_t yoe;
  posix_time_i64_t doy;
  posix_time_i64_t doe;
  posix_time_i64_t days;

  y = (posix_time_i64_t)tp->tm_year + (posix_time_i64_t)1900;
  m = (posix_time_i64_t)tp->tm_mon + (posix_time_i64_t)1;
  d = (posix_time_i64_t)tp->tm_mday;
  if (m <= (posix_time_i64_t)2) {
    y -= (posix_time_i64_t)1;
  }
  era = (y >= (posix_time_i64_t)0 ? y : (y - (posix_time_i64_t)399)) /
        (posix_time_i64_t)400;
  yoe = y - era * (posix_time_i64_t)400;
  doy = ((posix_time_i64_t)153 *
             (m + (m > (posix_time_i64_t)2 ? (posix_time_i64_t)-3
                                           : (posix_time_i64_t)9)) +
         (posix_time_i64_t)2) /
            (posix_time_i64_t)5 +
        d - (posix_time_i64_t)1;
  doe = yoe * (posix_time_i64_t)365 + yoe / (posix_time_i64_t)4 -
        yoe / (posix_time_i64_t)100 + doy;
  days = era * (posix_time_i64_t)146097 + doe - (posix_time_i64_t)719468;
  return days * (posix_time_i64_t)86400 +
         (posix_time_i64_t)tp->tm_hour * (posix_time_i64_t)3600 +
         (posix_time_i64_t)tp->tm_min * (posix_time_i64_t)60 +
         (posix_time_i64_t)tp->tm_sec;
}

/**
 * @brief Converts a platform time_t value to signed 64-bit epoch seconds.
 * @param[in] t Platform time_t value.
 * @return Signed 64-bit seconds since 1970-01-01T00:00:00Z.
 */
static posix_time_i64_t posix_time_t_to_i64(time_t t) {
#if defined(__WATCOMC__) || defined(__DOS__) || defined(__MSDOS__)
  return (posix_time_i64_t)(unsigned long)t;
#else
  return (posix_time_i64_t)t;
#endif
}

/**
 * @brief Resolves a persistent non-NULL timezone abbreviation string for local
 * time.
 * @param[in] is_dst Daylight Saving Time flag from struct tm.
 * @param[in] gmtoff Computed seconds east of UTC.
 * @param[out] out_abbr Receives pointer to persistent NUL-terminated timezone
 * abbreviation string.
 * @return AUTO_WIN_MSVC_SUCCESS on success.
 */
static NO_DISCARD auto_win_msvc_error_t
posix_resolve_local_tz_abbr(int is_dst, long gmtoff, const char **out_abbr) {
  int idx;
  char *dst_buf;

  idx = (is_dst > 0) ? 1 : 0;
  dst_buf = (idx != 0) ? s_posix_tz_dst : s_posix_tz_std;

#if defined(_WIN32)
  _tzset();
#if defined(_MSC_VER) && _MSC_VER >= 1400
  {
    size_t converted = 0U;
    dst_buf[0] = '\0';
    if (_get_tzname(&converted, dst_buf, sizeof(s_posix_tz_std), idx) == 0 &&
        dst_buf[0] != '\0') {
      *out_abbr = dst_buf;
      return AUTO_WIN_MSVC_SUCCESS;
    }
  }
#else
  if (_tzname[idx] != NULL && _tzname[idx][0] != '\0') {
    strncpy(dst_buf, _tzname[idx], sizeof(s_posix_tz_std) - 1U);
    dst_buf[sizeof(s_posix_tz_std) - 1U] = '\0';
    *out_abbr = dst_buf;
    return AUTO_WIN_MSVC_SUCCESS;
  }
#endif
#elif defined(__WATCOMC__) || defined(__DOS__) || defined(__MSDOS__)
  tzset();
  if (tzname[idx] != NULL && tzname[idx][0] != '\0') {
    strncpy(dst_buf, tzname[idx], sizeof(s_posix_tz_std) - 1U);
    dst_buf[sizeof(s_posix_tz_std) - 1U] = '\0';
    *out_abbr = dst_buf;
    return AUTO_WIN_MSVC_SUCCESS;
  }
#endif
  *out_abbr = (gmtoff == 0L) ? "UTC" : "LMT";
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Populates BSD tm_gmtoff and tm_zone on a local broken-down struct
 * posix_tm.
 * @param[in,out] dst Broken-down local time structure with 9 ISO C fields
 * filled.
 * @param[in] epoch_t Corresponding UTC epoch time_t value.
 */
static void posix_populate_local_bsd_fields(struct posix_tm *dst,
                                            time_t epoch_t) {
  posix_time_i64_t civil_sec;
  posix_time_i64_t epoch_sec;
  const char *abbr = "UTC";
  auto_win_msvc_error_t rc;

  civil_sec = posix_tm_civil_to_utc_sec(dst);
  epoch_sec = posix_time_t_to_i64(epoch_t);
  dst->tm_gmtoff = (long)(civil_sec - epoch_sec);
  rc = posix_resolve_local_tz_abbr(dst->tm_isdst, dst->tm_gmtoff, &abbr);
  dst->tm_zone = (rc == AUTO_WIN_MSVC_SUCCESS) ? abbr : "UTC";
}

/**
 * @brief Parses an unsigned bounded decimal integer for strptime directives.
 * @param[in] s Input character cursor.
 * @param[in] max_digits Maximum decimal digits to consume.
 * @param[in] min_val Minimum valid integer value.
 * @param[in] max_val Maximum valid integer value.
 * @param[out] out_val Receives parsed integer on success.
 * @param[out] out_next Receives updated cursor after consumed digits on
 * success.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if input digits are missing or out of
 * range.
 */
static NO_DISCARD auto_win_msvc_error_t
posix_parse_int(const char *s, int max_digits, int min_val, int max_val,
                int *out_val, const char **out_next) {
  int val = 0;
  int count = 0;
  while (*s == ' ' || *s == (char)9) {
    s++;
  }
  while (count < max_digits && *s >= '0' && *s <= '9') {
    val = val * 10 + (*s - '0');
    s++;
    count++;
  }
  if (count == 0 || val < min_val || val > max_val) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_val = val;
  *out_next = s;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Internal recursive strptime parser populating struct posix_tm.
 * @param[in] buf Input string to parse.
 * @param[in] fmt Format specification string.
 * @param[in,out] tm_ptr Destination broken-down time structure.
 * @param[out] out_end Receives pointer to first unprocessed character in buf on
 * success.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on parse failure or NULL arguments.
 */
static NO_DISCARD auto_win_msvc_error_t posix_strptime_impl(
    const char *buf, const char *fmt, struct posix_tm *tm_ptr, char **out_end) {
  const char *s = buf;
  const char *f = fmt;
  char *sub_end = NULL;
  int val = 0;
  int hh = 0;
  int mm = 0;
  long sign = 1L;
  auto_win_msvc_error_t rc;

  if (buf == NULL || fmt == NULL || tm_ptr == NULL) {
    errno = EINVAL;
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  while (*f != '\0') {
    if (isspace((unsigned char)*f)) {
      while (isspace((unsigned char)*s)) {
        s++;
      }
      f++;
      continue;
    }
    if (*f != '%') {
      if (*s != *f) {
        return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
      }
      s++;
      f++;
      continue;
    }
    f++;
    if (*f == 'E' || *f == 'O') {
      f++;
    }
    switch (*f) {
    case '%':
      if (*s != '%') {
        return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
      }
      s++;
      break;
    case 'n':
    case 't':
      while (isspace((unsigned char)*s)) {
        s++;
      }
      break;
    case 'Y':
      rc = posix_parse_int(s, 4, 0, 9999, &val, &s);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      tm_ptr->tm_year = val - 1900;
      break;
    case 'y':
      rc = posix_parse_int(s, 2, 0, 99, &val, &s);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      tm_ptr->tm_year = (val < 69) ? (val + 100) : val;
      break;
    case 'm':
      rc = posix_parse_int(s, 2, 1, 12, &val, &s);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      tm_ptr->tm_mon = val - 1;
      break;
    case 'd':
    case 'e':
      rc = posix_parse_int(s, 2, 1, 31, &val, &s);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      tm_ptr->tm_mday = val;
      break;
    case 'H':
      rc = posix_parse_int(s, 2, 0, 23, &val, &s);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      tm_ptr->tm_hour = val;
      break;
    case 'I':
      rc = posix_parse_int(s, 2, 1, 12, &val, &s);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      tm_ptr->tm_hour = val % 12;
      break;
    case 'M':
      rc = posix_parse_int(s, 2, 0, 59, &val, &s);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      tm_ptr->tm_min = val;
      break;
    case 'S':
      rc = posix_parse_int(s, 2, 0, 60, &val, &s);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      tm_ptr->tm_sec = val;
      break;
    case 'j':
      rc = posix_parse_int(s, 3, 1, 366, &val, &s);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      tm_ptr->tm_yday = val - 1;
      break;
    case 'w':
      rc = posix_parse_int(s, 1, 0, 6, &val, &s);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      tm_ptr->tm_wday = val;
      break;
    case 'F':
      rc = posix_strptime_impl(s, "%Y-%m-%d", tm_ptr, &sub_end);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      s = sub_end;
      break;
    case 'T':
      rc = posix_strptime_impl(s, "%H:%M:%S", tm_ptr, &sub_end);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      s = sub_end;
      break;
    case 'R':
      rc = posix_strptime_impl(s, "%H:%M", tm_ptr, &sub_end);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      s = sub_end;
      break;
    case 'D':
      rc = posix_strptime_impl(s, "%m/%d/%y", tm_ptr, &sub_end);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return rc;
      }
      s = sub_end;
      break;
    case 'Z': {
      const char *zstart = s;
      size_t zlen;
      while (isalpha((unsigned char)*s)) {
        s++;
      }
      zlen = (size_t)(s - zstart);
      if (zlen == 3U &&
          ((zstart[0] == 'U' && zstart[1] == 'T' && zstart[2] == 'C') ||
           (zstart[0] == 'G' && zstart[1] == 'M' && zstart[2] == 'T'))) {
        tm_ptr->tm_gmtoff = 0L;
        tm_ptr->tm_zone = "UTC";
      }
      break;
    }
    case 'z':
      if (*s == 'Z' || *s == 'z') {
        tm_ptr->tm_gmtoff = 0L;
        tm_ptr->tm_zone = "UTC";
        s++;
      } else if (*s == '+' || *s == '-') {
        sign = (*s == '-') ? -1L : 1L;
        s++;
        rc = posix_parse_int(s, 2, 0, 23, &hh, &s);
        if (rc != AUTO_WIN_MSVC_SUCCESS) {
          return rc;
        }
        if (*s == ':') {
          s++;
        }
        rc = posix_parse_int(s, 2, 0, 59, &mm, &s);
        if (rc != AUTO_WIN_MSVC_SUCCESS) {
          return rc;
        }
        tm_ptr->tm_gmtoff = sign * ((long)hh * 3600L + (long)mm * 60L);
      } else {
        return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
      }
      break;
    default:
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
    f++;
  }
#if defined(__I86__)
  *out_end = (char *)(unsigned long)s;
#else
  *out_end = (char *)(size_t)s;
#endif
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Formats a broken-down struct posix_tm into a caller-supplied 26-byte
 * buffer.
 * @return Pointer to buf on success, or NULL with errno=EINVAL on invalid
 * input.
 */
char *posix_asctime_r(const struct posix_tm *tm_ptr, char *buf) {
  static const char *const wday_names[7] = {"Sun", "Mon", "Tue", "Wed",
                                            "Thu", "Fri", "Sat"};
  static const char *const mon_names[12] = {"Jan", "Feb", "Mar", "Apr",
                                            "May", "Jun", "Jul", "Aug",
                                            "Sep", "Oct", "Nov", "Dec"};
  int year;
  int wday;
  int mon;

  if (tm_ptr == NULL || buf == NULL) {
    errno = EINVAL;
    return NULL;
  }
  wday = (tm_ptr->tm_wday >= 0 && tm_ptr->tm_wday < 7) ? tm_ptr->tm_wday : 0;
  mon = (tm_ptr->tm_mon >= 0 && tm_ptr->tm_mon < 12) ? tm_ptr->tm_mon : 0;
  year = tm_ptr->tm_year + 1900;
  if (year < -999) {
    year = -999;
  } else if (year > 9999) {
    year = 9999;
  }
#if defined(_MSC_VER) && _MSC_VER >= 1400
  _snprintf_s(buf, 26U, _TRUNCATE, "%.3s %.3s%3d %.2d:%.2d:%.2d %4d\n",
              wday_names[wday], mon_names[mon], tm_ptr->tm_mday % 100,
              tm_ptr->tm_hour % 100, tm_ptr->tm_min % 100, tm_ptr->tm_sec % 100,
              year);
#else
  sprintf(buf, "%.3s %.3s%3d %.2d:%.2d:%.2d %4d\n", wday_names[wday],
          mon_names[mon], tm_ptr->tm_mday % 100, tm_ptr->tm_hour % 100,
          tm_ptr->tm_min % 100, tm_ptr->tm_sec % 100, year);
#endif
  return buf;
}

#if !defined(__MINGW32__) && !defined(__MINGW64__)
/**
 * @brief Unprefixed POSIX asctime_r symbol forwarding to posix_asctime_r.
 * @return Pointer to buf on success, or NULL on error.
 */
char *asctime_r(const struct posix_tm *tm_ptr, char *buf) {
  return posix_asctime_r(tm_ptr, buf);
}
#endif

/**
 * @brief Formats broken-down struct posix_tm into a thread-local 26-byte
 * string.
 * @return Pointer to thread-local 26-byte timestamp string, or NULL on error.
 */
char *posix_asctime(const struct posix_tm *tm_ptr) {
  return posix_asctime_r(tm_ptr, s_posix_tls_asc);
}

/**
 * @brief Thread-safe ctime formatting into a caller-supplied 26-byte buffer.
 * @return Pointer to buf on success, or NULL on error.
 */
char *posix_ctime_r(const time_t *timep, char *buf) {
  struct posix_tm lt;
  if (timep == NULL || buf == NULL) {
    errno = EINVAL;
    return NULL;
  }
  if (posix_localtime_r(timep, &lt) == NULL) {
    return NULL;
  }
  return posix_asctime_r(&lt, buf);
}

#if !defined(__MINGW32__) && !defined(__MINGW64__)
/**
 * @brief Unprefixed POSIX ctime_r symbol forwarding to posix_ctime_r.
 * @return Pointer to buf on success, or NULL on error.
 */
char *ctime_r(const time_t *timep, char *buf) {
  return posix_ctime_r(timep, buf);
}
#endif

/**
 * @brief Formats epoch time_t as a local 26-byte ASCII timestamp.
 * @return Pointer to thread-local 26-byte timestamp string, or NULL on error.
 */
char *posix_ctime(const time_t *timep) {
  return posix_ctime_r(timep, s_posix_tls_ct);
}

/**
 * @brief Formats and appends a single strftime conversion specifier using
 * literal CRT formats and BSD/POSIX extensions.
 * @param[in] spec Conversion specifier character.
 * @param[in] crt_tm Normalized 9-field CRT struct tm.
 * @param[in] tm_ptr Extended BSD/POSIX struct posix_tm.
 * @param[out] s Destination string buffer.
 * @param[in] maxsize Capacity of destination buffer in bytes.
 * @param[in,out] io_pos Current write offset in destination buffer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or error code if buffer overflows.
 */
static NO_DISCARD auto_win_msvc_error_t posix_strftime_one(
    char spec, const posix_crt_tm_t *crt_tm, const struct posix_tm *tm_ptr,
    char *s, size_t maxsize, size_t *io_pos) {
  char chunk[128];
  const char *piece = chunk;
  size_t n = 0U;
  chunk[0] = '\0';
  switch (spec) {
  case '%':
    chunk[0] = '%';
    chunk[1] = '\0';
    n = 1U;
    break;
  case 'n':
    chunk[0] = '\n';
    chunk[1] = '\0';
    n = 1U;
    break;
  case 't':
    chunk[0] = '\t';
    chunk[1] = '\0';
    n = 1U;
    break;
  case 'a':
    n = strftime(chunk, 128U, "%a", crt_tm);
    break;
  case 'A':
    n = strftime(chunk, 128U, "%A", crt_tm);
    break;
  case 'b':
  case 'h':
    n = strftime(chunk, 128U, "%b", crt_tm);
    break;
  case 'B':
    n = strftime(chunk, 128U, "%B", crt_tm);
    break;
  case 'c':
    piece = posix_asctime_r(tm_ptr, chunk);
    n = strlen(piece) - 1U;
    chunk[n] = '\0';
    break;
  case 'd':
    n = strftime(chunk, 128U, "%d", crt_tm);
    break;
  case 'H':
    n = strftime(chunk, 128U, "%H", crt_tm);
    break;
  case 'I':
    n = strftime(chunk, 128U, "%I", crt_tm);
    break;
  case 'j':
    n = strftime(chunk, 128U, "%j", crt_tm);
    break;
  case 'm':
    n = strftime(chunk, 128U, "%m", crt_tm);
    break;
  case 'M':
    n = strftime(chunk, 128U, "%M", crt_tm);
    break;
  case 'p':
    n = strftime(chunk, 128U, "%p", crt_tm);
    break;
  case 'S':
    n = strftime(chunk, 128U, "%S", crt_tm);
    break;
  case 'U':
    n = strftime(chunk, 128U, "%U", crt_tm);
    break;
  case 'w':
    n = strftime(chunk, 128U, "%w", crt_tm);
    break;
  case 'W':
    n = strftime(chunk, 128U, "%W", crt_tm);
    break;
  case 'X':
    n = strftime(chunk, 128U, "%X", crt_tm);
    break;
  case 'y':
#if defined(_MSC_VER) && _MSC_VER >= 1400
    _snprintf_s(chunk, 128U, _TRUNCATE, "%.2d",
                ((tm_ptr->tm_year % 100) + 100) % 100);
#else
    sprintf(chunk, "%.2d", ((tm_ptr->tm_year % 100) + 100) % 100);
#endif
    n = strlen(chunk);
    break;
  case 'Y':
    n = strftime(chunk, 128U, "%Y", crt_tm);
    break;
  case 'e':
#if defined(_MSC_VER) && _MSC_VER >= 1400
    _snprintf_s(chunk, 128U, _TRUNCATE, "%2d", tm_ptr->tm_mday % 100);
#else
    sprintf(chunk, "%2d", tm_ptr->tm_mday % 100);
#endif
    n = strlen(chunk);
    break;
  case 'F':
#if defined(_MSC_VER) && _MSC_VER >= 1400
    _snprintf_s(chunk, 128U, _TRUNCATE, "%.4d-%.2d-%.2d",
                tm_ptr->tm_year + 1900, (tm_ptr->tm_mon + 1) % 100,
                tm_ptr->tm_mday % 100);
#else
    sprintf(chunk, "%.4d-%.2d-%.2d", tm_ptr->tm_year + 1900,
            (tm_ptr->tm_mon + 1) % 100, tm_ptr->tm_mday % 100);
#endif
    n = strlen(chunk);
    break;
  case 'T':
#if defined(_MSC_VER) && _MSC_VER >= 1400
    _snprintf_s(chunk, 128U, _TRUNCATE, "%.2d:%.2d:%.2d", tm_ptr->tm_hour % 100,
                tm_ptr->tm_min % 100, tm_ptr->tm_sec % 100);
#else
    sprintf(chunk, "%.2d:%.2d:%.2d", tm_ptr->tm_hour % 100,
            tm_ptr->tm_min % 100, tm_ptr->tm_sec % 100);
#endif
    n = strlen(chunk);
    break;
  case 'R':
#if defined(_MSC_VER) && _MSC_VER >= 1400
    _snprintf_s(chunk, 128U, _TRUNCATE, "%.2d:%.2d", tm_ptr->tm_hour % 100,
                tm_ptr->tm_min % 100);
#else
    sprintf(chunk, "%.2d:%.2d", tm_ptr->tm_hour % 100, tm_ptr->tm_min % 100);
#endif
    n = strlen(chunk);
    break;
  case 'x':
  case 'D':
#if defined(_MSC_VER) && _MSC_VER >= 1400
    _snprintf_s(chunk, 128U, _TRUNCATE, "%.2d/%.2d/%.2d",
                (tm_ptr->tm_mon + 1) % 100, tm_ptr->tm_mday % 100,
                ((tm_ptr->tm_year % 100) + 100) % 100);
#else
    sprintf(chunk, "%.2d/%.2d/%.2d", (tm_ptr->tm_mon + 1) % 100,
            tm_ptr->tm_mday % 100, ((tm_ptr->tm_year % 100) + 100) % 100);
#endif
    n = strlen(chunk);
    break;
  case 'Z':
    piece = (tm_ptr->tm_zone != NULL) ? tm_ptr->tm_zone : "UTC";
    n = strlen(piece);
    break;
  case 'z': {
    long off = tm_ptr->tm_gmtoff;
    char sgn = '+';
    int hh;
    int mm;
    if (off < 0L) {
      sgn = '-';
      off = -off;
    }
    hh = (int)((off / 3600L) % 100L);
    mm = (int)(((off % 3600L) / 60L) % 60L);
#if defined(_MSC_VER) && _MSC_VER >= 1400
    _snprintf_s(chunk, 128U, _TRUNCATE, "%c%.2d%.2d", sgn, hh, mm);
#else
    sprintf(chunk, "%c%.2d%.2d", sgn, hh, mm);
#endif
    n = strlen(chunk);
    break;
  }
  default:
    chunk[0] = '%';
    chunk[1] = spec;
    chunk[2] = '\0';
    n = 2U;
    break;
  }
  if (*io_pos + n >= maxsize) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  if (n > 0U) {
    memcpy(s + *io_pos, piece, n);
    *io_pos += n;
  }
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Formats broken-down struct posix_tm into a narrow string buffer.
 * @return Number of bytes written (excluding NUL), or 0 on overflow/error.
 */
size_t posix_strftime(char *s, size_t maxsize, const char *format,
                      const struct posix_tm *tm_ptr) {
  posix_crt_tm_t crt_tm;
  const char *f;
  size_t pos = 0U;
  auto_win_msvc_error_t rc;

  if (s == NULL || format == NULL || tm_ptr == NULL || maxsize == 0U) {
    return 0U;
  }
  posix_tm_copy_to_crt(&crt_tm, tm_ptr);
  f = format;
  while (*f != '\0') {
    if (*f != '%') {
      if (pos + 1U >= maxsize) {
        return 0U;
      }
      s[pos++] = *f++;
    } else {
      f++;
      if (*f == 'E' || *f == 'O') {
        f++;
      }
      if (*f == '\0') {
        if (pos + 1U >= maxsize) {
          return 0U;
        }
        s[pos++] = '%';
        break;
      }
      rc = posix_strftime_one(*f++, &crt_tm, tm_ptr, s, maxsize, &pos);
      if (rc != AUTO_WIN_MSVC_SUCCESS) {
        return 0U;
      }
    }
  }
  s[pos] = '\0';
  return pos;
}

/**
 * @brief Formats broken-down struct posix_tm into a wide string buffer.
 * @return Number of wide characters written (excluding NUL), or 0 on error.
 */
size_t posix_wcsftime(wchar_t *wcs, size_t maxsize, const wchar_t *format,
                      const struct posix_tm *tm_ptr) {
  posix_crt_tm_t crt_tm;
  if (wcs == NULL || format == NULL || tm_ptr == NULL || maxsize == 0U) {
    return 0U;
  }
  posix_tm_copy_to_crt(&crt_tm, tm_ptr);
  return wcsftime(wcs, maxsize, format, &crt_tm);
}

/**
 * @brief Converts epoch time_t to thread-local localtime struct posix_tm.
 * @return Pointer to internal struct posix_tm buffer, or NULL on error.
 */
struct posix_tm *posix_localtime(const time_t *timep) {
  return posix_localtime_r(timep, &s_posix_tls_lt);
}

/**
 * @brief Converts epoch time_t to thread-local UTC struct posix_tm.
 * @return Pointer to internal struct posix_tm buffer, or NULL on error.
 */
struct posix_tm *posix_gmtime(const time_t *timep) {
  return posix_gmtime_r(timep, &s_posix_tls_gm);
}

/**
 * @brief Normalizes local broken-down time and populates BSD tm_gmtoff and
 * tm_zone.
 * @return Epoch time_t on success, or (time_t)-1 on error.
 */
time_t posix_mktime(struct posix_tm *tm_ptr) {
  posix_crt_tm_t crt_tm;
  time_t res;

  if (tm_ptr == NULL) {
    errno = EINVAL;
    return (time_t)-1;
  }
  posix_tm_copy_to_crt(&crt_tm, tm_ptr);
  crt_tm.tm_wday = -1;
  res = mktime(&crt_tm);
  if (res == (time_t)-1 && crt_tm.tm_wday == -1) {
    return (time_t)-1;
  }
  posix_tm_copy_from_crt(tm_ptr, &crt_tm);
  posix_populate_local_bsd_fields(tm_ptr, res);
  return res;
}

/**
 * @brief Normalizes UTC broken-down time and populates BSD tm_gmtoff (0) and
 * tm_zone ("UTC").
 * @return Epoch time_t on success, or (time_t)-1 on error.
 */
time_t posix_timegm(struct posix_tm *tm_ptr) {
  posix_crt_tm_t crt_tm;
  time_t res;

  if (tm_ptr == NULL) {
    errno = EINVAL;
    return (time_t)-1;
  }
  posix_tm_copy_to_crt(&crt_tm, tm_ptr);
  crt_tm.tm_isdst = 0;
  crt_tm.tm_wday = -1;
#if (defined(_MSC_VER) && _MSC_VER >= 1400) || defined(__WATCOMC__) ||         \
    defined(__MINGW64_VERSION_MAJOR)
  res = _mkgmtime(&crt_tm);
  if (res == (time_t)-1 && crt_tm.tm_wday == -1) {
    return (time_t)-1;
  }
  posix_tm_copy_from_crt(tm_ptr, &crt_tm);
#else
  res = (time_t)posix_tm_civil_to_utc_sec(tm_ptr);
  if (posix_gmtime_r(&res, tm_ptr) == NULL) {
    return (time_t)-1;
  }
#endif
  tm_ptr->tm_isdst = 0;
  tm_ptr->tm_gmtoff = 0L;
  tm_ptr->tm_zone = "UTC";
  return res;
}

/**
 * @brief Parses a formatted time string into a struct posix_tm.
 * @param[in] buf Input character buffer to parse.
 * @param[in] fmt Format string specification.
 * @param[in,out] tm_ptr Destination broken-down time structure.
 * @return Pointer to first unprocessed character in buf, or NULL on error.
 */
char *posix_strptime(const char *buf, const char *fmt,
                     struct posix_tm *tm_ptr) {
  char *end_ptr = NULL;
  auto_win_msvc_error_t rc = posix_strptime_impl(buf, fmt, tm_ptr, &end_ptr);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return NULL;
  }
  return end_ptr;
}

#endif /* _WIN32 || DOS || __WATCOMC__ */

#ifdef _WIN32

#ifndef FILE_FLAG_BACKUP_SEMANTICS
/** @brief Win32 CreateFileA flag permitting directory handle opening. */
#define FILE_FLAG_BACKUP_SEMANTICS 0x02000000
#endif

#ifndef INVALID_HANDLE_VALUE
/** @brief Sentinel Win32 handle indicating failure. */
#define INVALID_HANDLE_VALUE ((HANDLE)(size_t)-1)
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(__MINGW32__) && !defined(__MINGW64__)
struct _SECURITY_ATTRIBUTES;
__declspec(dllimport) HANDLE WINAPI
CreateWaitableTimerA(struct _SECURITY_ATTRIBUTES *lpTimerAttributes,
                     int bManualReset, const char *lpTimerName);
/** @brief Win32 waitable timer APC completion callback pointer type. */
typedef void(WINAPI *PTIMERAPCROUTINE)(void *, unsigned long, unsigned long);
__declspec(dllimport) int WINAPI
SetWaitableTimer(HANDLE hTimer, const LARGE_INTEGER *pDueTime, long lPeriod,
                 PTIMERAPCROUTINE pfnCompletionRoutine,
                 void *lpArgToCompletionRoutine, int fResume);
__declspec(dllimport) int WINAPI CloseHandle(HANDLE hObject);
__declspec(dllimport) unsigned long WINAPI
WaitForSingleObject(HANDLE hHandle, unsigned long dwMilliseconds);
#endif

#ifdef __cplusplus
}
#endif

#if defined(_MSC_VER)
/** @brief 100-ns ticks between 1601-01-01 and 1970-01-01 Unix epoch. */
#define POSIX_TIME_EPOCH 116444736000000000i64
/** @brief 100-ns ticks per second. */
#define POSIX_TIME_10M 10000000i64
/** @brief 100-ns ticks per microsecond. */
#define POSIX_TIME_10 10i64
#elif defined(__GNUC__)
/** @brief 100-ns ticks between 1601-01-01 and 1970-01-01 Unix epoch. */
#define POSIX_TIME_EPOCH __extension__ 116444736000000000LL
/** @brief 100-ns ticks per second. */
#define POSIX_TIME_10M __extension__ 10000000LL
/** @brief 100-ns ticks per microsecond. */
#define POSIX_TIME_10 __extension__ 10LL
#else
/** @brief 100-ns ticks between 1601-01-01 and 1970-01-01 Unix epoch. */
#define POSIX_TIME_EPOCH 116444736000000000LL
/** @brief 100-ns ticks per second. */
#define POSIX_TIME_10M 10000000LL
/** @brief 100-ns ticks per microsecond. */
#define POSIX_TIME_10 10LL
#endif

/** @brief Function pointer type for GetSystemTimePreciseAsFileTime. */
typedef void(WINAPI *posix_GetSystemTimePreciseAsFileTime_t)(FILETIME *);
/** @brief Hook type for GetModuleHandleA. */
typedef HMODULE(WINAPI *time_get_mod_fn)(LPCSTR);
/** @brief Hook type for GetProcAddress. */
typedef FARPROC(WINAPI *time_get_proc_fn)(HMODULE, LPCSTR);
/** @brief Hook type for GetSystemTimeAsFileTime. */
typedef void(WINAPI *time_get_sys_time_fn)(LPFILETIME);
/** @brief Hook type for GetTimeZoneInformation. */
typedef DWORD(WINAPI *time_get_tz_fn)(LPTIME_ZONE_INFORMATION);
/** @brief Hook type for CreateFileA. */
typedef HANDLE(WINAPI *time_create_file_fn)(LPCSTR, DWORD, DWORD,
                                            LPSECURITY_ATTRIBUTES, DWORD, DWORD,
                                            HANDLE);
/** @brief Hook type for SetFileTime. */
typedef BOOL(WINAPI *time_set_file_time_fn)(HANDLE, const FILETIME *,
                                            const FILETIME *, const FILETIME *);
/** @brief Hook type for CloseHandle. */
typedef BOOL(WINAPI *time_close_handle_fn)(HANDLE);
/** @brief Hook type for CreateTimerQueueTimer. */
typedef BOOL(WINAPI *time_create_tqt_fn)(PHANDLE, HANDLE, WAITORTIMERCALLBACK,
                                         PVOID, DWORD, DWORD, ULONG);
/** @brief Hook type for DeleteTimerQueueTimer. */
typedef BOOL(WINAPI *time_delete_tqt_fn)(HANDLE, HANDLE, HANDLE);
/** @brief Hook type for raising timer expiration signals. */
typedef int (*time_raise_fn)(int);

/** @brief Default GetModuleHandleA hook wrapper. */
static HMODULE WINAPI default_time_get_mod(LPCSTR name) {
  return GetModuleHandleA(name);
}
/** @brief Default GetProcAddress hook wrapper. */
static FARPROC WINAPI default_time_get_proc(HMODULE mod, LPCSTR name) {
  return GetProcAddress(mod, name);
}
/** @brief Default GetSystemTimeAsFileTime hook wrapper. */
static void WINAPI default_time_get_sys_time(LPFILETIME ft) {
  GetSystemTimeAsFileTime(ft);
}
/** @brief Default GetTimeZoneInformation hook wrapper. */
static DWORD WINAPI default_time_get_tz(LPTIME_ZONE_INFORMATION tzi) {
  return GetTimeZoneInformation(tzi);
}
/** @brief Default CreateFileA hook wrapper. */
static HANDLE WINAPI default_time_create_file(LPCSTR fn, DWORD acc, DWORD sh,
                                              LPSECURITY_ATTRIBUTES sa,
                                              DWORD disp, DWORD fl,
                                              HANDLE tmpl) {
  return CreateFileA(fn, acc, sh, sa, disp, fl, tmpl);
}
/** @brief Default SetFileTime hook wrapper. */
static BOOL WINAPI default_time_set_file_time(HANDLE h, const FILETIME *c,
                                              const FILETIME *a,
                                              const FILETIME *w) {
  return SetFileTime(h, c, a, w);
}
/** @brief Default CloseHandle hook wrapper. */
static BOOL WINAPI default_time_close_handle(HANDLE h) {
  return CloseHandle(h);
}
/** @brief Default CreateTimerQueueTimer hook wrapper. */
static BOOL WINAPI default_time_create_tqt(PHANDLE ph, HANDLE q,
                                           WAITORTIMERCALLBACK cb, PVOID param,
                                           DWORD due, DWORD per, ULONG fl) {
  return CreateTimerQueueTimer(ph, q, cb, param, due, per, fl);
}
/** @brief Default DeleteTimerQueueTimer hook wrapper. */
static BOOL WINAPI default_time_delete_tqt(HANDLE q, HANDLE t, HANDLE ev) {
  return DeleteTimerQueueTimer(q, t, ev);
}
/** @brief Default no-op signal raise hook wrapper. */
static int default_time_raise(int sig) {
  (void)sig;
  return 0;
}
#if !defined(_MSC_VER)
/** @brief Default CRT localtime wrapper for non-MSVC Windows toolchains. */
static posix_crt_tm_t *default_time_localtime(const time_t *t) {
  return localtime(t);
}
/** @brief Default CRT gmtime wrapper for non-MSVC Windows toolchains. */
static posix_crt_tm_t *default_time_gmtime(const time_t *t) {
  return gmtime(t);
}
#endif

/** @brief Cached GetSystemTimePreciseAsFileTime pointer if supported by OS. */
static posix_GetSystemTimePreciseAsFileTime_t g_time_precise_fn = NULL;
/** @brief Non-zero once GetSystemTimePreciseAsFileTime lookup has executed. */
static int g_time_precise_init = 0;
/** @brief Active GetModuleHandleA hook pointer. */
static time_get_mod_fn g_time_get_mod = default_time_get_mod;
/** @brief Active GetProcAddress hook pointer. */
static time_get_proc_fn g_time_get_proc = default_time_get_proc;
/** @brief Active GetSystemTimeAsFileTime hook pointer. */
static time_get_sys_time_fn g_time_get_sys_time = default_time_get_sys_time;
/** @brief Active GetTimeZoneInformation hook pointer. */
static time_get_tz_fn g_time_get_tz = default_time_get_tz;
/** @brief Active CreateFileA hook pointer. */
static time_create_file_fn g_time_create_file = default_time_create_file;
/** @brief Active SetFileTime hook pointer. */
static time_set_file_time_fn g_time_set_file_time = default_time_set_file_time;
/** @brief Active CloseHandle hook pointer. */
static time_close_handle_fn g_time_close_handle = default_time_close_handle;
/** @brief Active CreateTimerQueueTimer hook pointer. */
static time_create_tqt_fn g_time_create_tqt = default_time_create_tqt;
/** @brief Active DeleteTimerQueueTimer hook pointer. */
static time_delete_tqt_fn g_time_delete_tqt = default_time_delete_tqt;
/** @brief Active timer signal raise hook pointer. */
static time_raise_fn g_time_raise = default_time_raise;
#if !defined(_MSC_VER)
/** @brief Active CRT localtime hook pointer on non-MSVC Windows toolchains. */
static posix_crt_tm_t *(*g_time_localtime)(const time_t *) =
    default_time_localtime;
/** @brief Active CRT gmtime hook pointer on non-MSVC Windows toolchains. */
static posix_crt_tm_t *(*g_time_gmtime)(const time_t *) = default_time_gmtime;
#endif

/** @brief Configured interval timer state table for ITIMER_REAL..ITIMER_PROF.
 */
static struct itimerval g_timers[3] = {
    {{0, 0}, {0, 0}}, {{0, 0}, {0, 0}}, {{0, 0}, {0, 0}}};
/** @brief Active Win32 timer queue handles for ITIMER_REAL..ITIMER_PROF. */
static HANDLE g_hTimers[3] = {NULL, NULL, NULL};

/**
 * @brief Overrides Win32 kernel/CRT hooks for deterministic posix-time testing.
 */
void posix_time_set_win32_hooks(
    time_get_mod_fn mod_fn, time_get_proc_fn proc_fn,
    time_get_sys_time_fn sys_fn, time_get_tz_fn tz_fn,
    time_create_file_fn cf_fn, time_set_file_time_fn sft_fn,
    time_close_handle_fn ch_fn, time_create_tqt_fn ctqt_fn,
    time_delete_tqt_fn dtqt_fn, time_raise_fn raise_fn);
void posix_time_set_win32_hooks(
    time_get_mod_fn mod_fn, time_get_proc_fn proc_fn,
    time_get_sys_time_fn sys_fn, time_get_tz_fn tz_fn,
    time_create_file_fn cf_fn, time_set_file_time_fn sft_fn,
    time_close_handle_fn ch_fn, time_create_tqt_fn ctqt_fn,
    time_delete_tqt_fn dtqt_fn, time_raise_fn raise_fn) {
  g_time_precise_fn = NULL;
  g_time_precise_init = 0;
  g_time_get_mod = (mod_fn != NULL) ? mod_fn : default_time_get_mod;
  g_time_get_proc = (proc_fn != NULL) ? proc_fn : default_time_get_proc;
  g_time_get_sys_time = (sys_fn != NULL) ? sys_fn : default_time_get_sys_time;
  g_time_get_tz = (tz_fn != NULL) ? tz_fn : default_time_get_tz;
  g_time_create_file = (cf_fn != NULL) ? cf_fn : default_time_create_file;
  g_time_set_file_time = (sft_fn != NULL) ? sft_fn : default_time_set_file_time;
  g_time_close_handle = (ch_fn != NULL) ? ch_fn : default_time_close_handle;
  g_time_create_tqt = (ctqt_fn != NULL) ? ctqt_fn : default_time_create_tqt;
  g_time_delete_tqt = (dtqt_fn != NULL) ? dtqt_fn : default_time_delete_tqt;
  g_time_raise = (raise_fn != NULL) ? raise_fn : default_time_raise;
}

#if !defined(_MSC_VER)
/**
 * @brief Overrides CRT localtime/gmtime hooks on non-MSVC Windows toolchains.
 */
void posix_time_set_crt_tm_hooks(posix_crt_tm_t *(*lt_fn)(const time_t *),
                                 posix_crt_tm_t *(*gm_fn)(const time_t *)) {
  g_time_localtime = (lt_fn != NULL) ? lt_fn : default_time_localtime;
  g_time_gmtime = (gm_fn != NULL) ? gm_fn : default_time_gmtime;
}
#endif

/**
 * @brief Resets all posix-time hooks and cached precise-clock pointers.
 */
void posix_time_reset_hooks(void);
void posix_time_reset_hooks(void) {
  g_time_precise_fn = NULL;
  g_time_precise_init = 0;
  g_time_get_mod = default_time_get_mod;
  g_time_get_proc = default_time_get_proc;
  g_time_get_sys_time = default_time_get_sys_time;
  g_time_get_tz = default_time_get_tz;
  g_time_create_file = default_time_create_file;
  g_time_set_file_time = default_time_set_file_time;
  g_time_close_handle = default_time_close_handle;
  g_time_create_tqt = default_time_create_tqt;
  g_time_delete_tqt = default_time_delete_tqt;
  g_time_raise = default_time_raise;
#if !defined(_MSC_VER)
  g_time_localtime = default_time_localtime;
  g_time_gmtime = default_time_gmtime;
#endif
}

/**
 * @brief Queries highest available Win32 UTC system time as FILETIME.
 * @param[out] ft Destination FILETIME structure.
 */
static void posix_get_system_time(FILETIME *ft) {
  if (!g_time_precise_init) {
    HMODULE k = g_time_get_mod("kernel32.dll");
    if (k) {
      g_time_precise_fn =
          (posix_GetSystemTimePreciseAsFileTime_t)(size_t)g_time_get_proc(
              k, "GetSystemTimePreciseAsFileTime");
    }
    g_time_precise_init = 1;
  }
  if (g_time_precise_fn) {
    g_time_precise_fn(ft);
  } else {
    g_time_get_sys_time(ft);
  }
}

/**
 * @brief Gets the current time of day and optional timezone information.
 * @return Always 0.
 */
int gettimeofday(struct timeval *tv, void *tz) {
  struct timezone *tzp = (struct timezone *)tz;
  if (tv) {
    FILETIME ft;
    ULARGE_INTEGER uli;
    posix_get_system_time(&ft);
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;
    uli.QuadPart -= POSIX_TIME_EPOCH;
    tv->tv_sec = (long)(uli.QuadPart / POSIX_TIME_10M);
    tv->tv_usec = (long)((uli.QuadPart % POSIX_TIME_10M) / POSIX_TIME_10);
  }

  if (tzp) {
    TIME_ZONE_INFORMATION tzi;
    DWORD res;
    res = g_time_get_tz(&tzi);
    tzp->tz_minuteswest = tzi.Bias;
    tzp->tz_dsttime = (res == TIME_ZONE_ID_DAYLIGHT) ? 1 : 0;
  }

  return 0;
}

/**
 * @brief Sets file access and modification times with microsecond precision.
 * @return 0 on success, or -1 on error with errno set.
 */
int utimes(const char *filename, const struct timeval times[2]) {
  HANDLE hFile;
  FILETIME ftAccess, ftWrite;
  FILETIME *pAccess = NULL, *pWrite = NULL;
  ULARGE_INTEGER uli;

  if (!filename) {
    errno = EINVAL;
    return -1;
  }

  hFile =
      g_time_create_file(filename, FILE_WRITE_ATTRIBUTES,
                         FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                         NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
  if (hFile == INVALID_HANDLE_VALUE) {
    errno = ENOENT;
    return -1;
  }

  if (times) {
    uli.QuadPart = (ULONGLONG)times[0].tv_sec * POSIX_TIME_10M +
                   (ULONGLONG)times[0].tv_usec * POSIX_TIME_10 +
                   POSIX_TIME_EPOCH;
    ftAccess.dwLowDateTime = uli.LowPart;
    ftAccess.dwHighDateTime = uli.HighPart;
    pAccess = &ftAccess;

    uli.QuadPart = (ULONGLONG)times[1].tv_sec * POSIX_TIME_10M +
                   (ULONGLONG)times[1].tv_usec * POSIX_TIME_10 +
                   POSIX_TIME_EPOCH;
    ftWrite.dwLowDateTime = uli.LowPart;
    ftWrite.dwHighDateTime = uli.HighPart;
    pWrite = &ftWrite;
  } else {
    g_time_get_sys_time(&ftAccess);
    ftWrite = ftAccess;
    pAccess = &ftAccess;
    pWrite = &ftWrite;
  }

  if (!g_time_set_file_time(hFile, NULL, pAccess, pWrite)) {
    g_time_close_handle(hFile);
    errno = EACCES;
    return -1;
  }

  g_time_close_handle(hFile);
  return 0;
}

/**
 * @brief Win32 timer queue callback raising SIGALRM (14).
 * @param[in] lpParameter Unused timer index parameter.
 * @param[in] TimerOrWaitFired Unused timer fired boolean.
 */
static void WINAPI posix_timer_callback(PVOID lpParameter,
                                        BOOLEAN TimerOrWaitFired) {
  (void)lpParameter;
  (void)TimerOrWaitFired;
  g_time_raise(14);
}

/**
 * @brief Gets the configured interval timer value.
 * @return 0 on success, or -1 with errno=EINVAL.
 */
int getitimer(int which, struct itimerval *value) {
  if (which < ITIMER_REAL || which > ITIMER_PROF || !value) {
    errno = EINVAL;
    return -1;
  }
  *value = g_timers[which];
  return 0;
}

/**
 * @brief Arms or disarms an interval timer using Win32 timer queue timers.
 * @return 0 on success, or -1 with errno=EINVAL.
 */
int setitimer(int which, const struct itimerval *value,
              struct itimerval *ovalue) {
  DWORD dueTime = 0;
  DWORD period = 0;

  if (which < ITIMER_REAL || which > ITIMER_PROF || !value) {
    errno = EINVAL;
    return -1;
  }

  if (ovalue) {
    *ovalue = g_timers[which];
  }
  g_timers[which] = *value;

  if (g_hTimers[which]) {
    g_time_delete_tqt(NULL, g_hTimers[which], INVALID_HANDLE_VALUE);
    g_hTimers[which] = NULL;
  }

  if (value->it_value.tv_sec != 0 || value->it_value.tv_usec != 0) {
    dueTime =
        (DWORD)(value->it_value.tv_sec * 1000 + value->it_value.tv_usec / 1000);
    period = (DWORD)(value->it_interval.tv_sec * 1000 +
                     value->it_interval.tv_usec / 1000);
    if (!g_time_create_tqt(&g_hTimers[which], NULL, posix_timer_callback,
                           (PVOID)(size_t)which, dueTime, period, 0x00000000)) {
      errno = EINVAL;
      return -1;
    }
  }

  return 0;
}

#if !defined(__MINGW32__) && !defined(__MINGW64__)
/**
 * @brief Queries current clock time with nanosecond resolution on Windows.
 * @return 0 on success, or -1 with errno=EINVAL.
 */
int clock_gettime(int clk_id, struct timespec *tp) {
  if (!tp) {
    errno = EINVAL;
    return -1;
  }
  if (clk_id == CLOCK_REALTIME) {
    FILETIME ft;
    ULARGE_INTEGER uli;
    posix_get_system_time(&ft);
    uli.LowPart = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;
    uli.QuadPart -= POSIX_TIME_EPOCH;
    tp->tv_sec = (time_t)(uli.QuadPart / POSIX_TIME_10M);
    tp->tv_nsec = (long)((uli.QuadPart % POSIX_TIME_10M) * 100);
    return 0;
  } else if (clk_id == CLOCK_MONOTONIC) {
    LARGE_INTEGER count, freq;
    if (QueryPerformanceFrequency(&freq) && QueryPerformanceCounter(&count)) {
      tp->tv_sec = (time_t)(count.QuadPart / freq.QuadPart);
      tp->tv_nsec = (long)(((count.QuadPart % freq.QuadPart) * 1000000000) /
                           freq.QuadPart);
      return 0;
    }
  }
  errno = EINVAL;
  return -1;
}

/**
 * @brief Validates arguments for clock_settime (returns -1/EPERM without
 * privilege).
 * @return -1 with errno set to EINVAL or EPERM.
 */
int clock_settime(int clk_id, const struct timespec *tp) {
  if (tp == NULL || tp->tv_nsec < 0 || tp->tv_nsec >= 1000000000L) {
    errno = EINVAL;
    return -1;
  }
  if (clk_id != CLOCK_REALTIME) {
    errno = EINVAL;
    return -1;
  }
  errno = EPERM;
  return -1;
}

/**
 * @brief High-resolution sleep using Win32 waitable timers.
 * @return 0 on success, or -1 on error.
 */
int nanosleep(const struct timespec *req, struct timespec *rem) {
  HANDLE timer;
  LARGE_INTEGER li;

  if (!req) {
    errno = EFAULT;
    return -1;
  }

  timer = CreateWaitableTimerA(NULL, TRUE, NULL);
  if (!timer) {
    errno = EINVAL;
    return -1;
  }

  li.QuadPart = -((LONGLONG)req->tv_sec * POSIX_TIME_10M + req->tv_nsec / 100);
  if (!SetWaitableTimer(timer, &li, 0, NULL, NULL, 0)) {
    g_time_close_handle(timer);
    errno = EINVAL;
    return -1;
  }

  WaitForSingleObject(timer, INFINITE);
  g_time_close_handle(timer);

  if (rem) {
    rem->tv_sec = 0;
    rem->tv_nsec = 0;
  }

  return 0;
}
#endif /* !__MINGW32__ */

/**
 * @brief Thread-safe localtime populating BSD tm_gmtoff and tm_zone on Windows.
 * @return Pointer to result on success, or NULL on error.
 */
struct posix_tm *posix_localtime_r(const time_t *timep,
                                   struct posix_tm *result) {
  posix_crt_tm_t crt_tm;
  if (!timep || !result) {
    return NULL;
  }
#if defined(_MSC_VER)
  if (localtime_s(&crt_tm, timep) != 0) {
    return NULL;
  }
#else
  {
    posix_crt_tm_t *res = g_time_localtime(timep);
    if (!res) {
      return NULL;
    }
    crt_tm = *res;
  }
#endif
  posix_tm_copy_from_crt(result, &crt_tm);
  posix_populate_local_bsd_fields(result, *timep);
  return result;
}

/**
 * @brief Thread-safe gmtime populating BSD tm_gmtoff (0) and tm_zone ("UTC") on
 * Windows.
 * @return Pointer to result on success, or NULL on error.
 */
struct posix_tm *posix_gmtime_r(const time_t *timep, struct posix_tm *result) {
  posix_crt_tm_t crt_tm;
  if (!timep || !result) {
    return NULL;
  }
#if defined(_MSC_VER)
  if (gmtime_s(&crt_tm, timep) != 0) {
    return NULL;
  }
#else
  {
    posix_crt_tm_t *res = g_time_gmtime(timep);
    if (!res) {
      return NULL;
    }
    crt_tm = *res;
  }
#endif
  posix_tm_copy_from_crt(result, &crt_tm);
  result->tm_isdst = 0;
  result->tm_gmtoff = 0L;
  result->tm_zone = "UTC";
  return result;
}

#if !defined(__MINGW32__) && !defined(__MINGW64__)
/**
 * @brief Unprefixed POSIX localtime_r symbol forwarding to posix_localtime_r.
 * @return Pointer to result on success, or NULL on error.
 */
struct posix_tm *localtime_r(const time_t *timep, struct posix_tm *result) {
  return posix_localtime_r(timep, result);
}

/**
 * @brief Unprefixed POSIX gmtime_r symbol forwarding to posix_gmtime_r.
 * @return Pointer to result on success, or NULL on error.
 */
struct posix_tm *gmtime_r(const time_t *timep, struct posix_tm *result) {
  return posix_gmtime_r(timep, result);
}
#endif

/**
 * @brief Unprefixed POSIX strptime symbol forwarding to posix_strptime.
 * @param[in] buf Input character buffer to parse.
 * @param[in] fmt Format string specification.
 * @param[in,out] tm_ptr Destination broken-down time structure.
 * @return Pointer to first unprocessed character in buf, or NULL on error.
 */
char *strptime(const char *buf, const char *fmt, struct posix_tm *tm_ptr) {
  return posix_strptime(buf, fmt, tm_ptr);
}

/**
 * @brief Unprefixed settimeofday forwarding to posix_settimeofday on Windows.
 * @return 0 if both tv and tz are NULL, or -1 with errno set.
 */
int settimeofday(const struct timeval *tv, const struct timezone *tz) {
  return posix_settimeofday(tv, tz);
}

#elif defined(__DOS__) || defined(__MSDOS__) || defined(__WATCOMC__)

#ifndef ENOSYS
/** @brief Fallback ENOSYS errno constant for MS-DOS. */
#define ENOSYS 38
#endif

/** @brief Configured interval timer state table for MS-DOS. */
static struct itimerval g_dos_timers[3] = {
    {{0, 0}, {0, 0}}, {{0, 0}, {0, 0}}, {{0, 0}, {0, 0}}};

/**
 * @brief Gets the configured interval timer value on MS-DOS.
 * @return 0 on success, or -1 with errno=EINVAL.
 */
int getitimer(int which, struct itimerval *value) {
  if (which < ITIMER_REAL || which > ITIMER_PROF || !value) {
    errno = EINVAL;
    return -1;
  }
  *value = g_dos_timers[which];
  return 0;
}

/**
 * @brief Gets the current time of day on MS-DOS using time() and clock().
 * @return Always 0.
 */
int gettimeofday(struct timeval *tv, void *tz) {
  struct timezone *tzp = (struct timezone *)tz;
  if (tv) {
    clock_t c = clock();
    tv->tv_sec = (long)time(NULL);
    tv->tv_usec = (long)((c % CLOCKS_PER_SEC) * (1000000L / CLOCKS_PER_SEC));
  }
  if (tzp) {
    tzp->tz_minuteswest = 0;
    tzp->tz_dsttime = 0;
  }
  return 0;
}

/**
 * @brief Unprefixed settimeofday forwarding to posix_settimeofday on MS-DOS.
 * @return 0 if both tv and tz are NULL, or -1 with errno set.
 */
int settimeofday(const struct timeval *tv, const struct timezone *tz) {
  return posix_settimeofday(tv, tz);
}

/**
 * @brief Stores interval timer configuration on MS-DOS.
 * @return 0 on success, or -1 with errno=EINVAL.
 */
int setitimer(int which, const struct itimerval *value,
              struct itimerval *ovalue) {
  if (which < ITIMER_REAL || which > ITIMER_PROF || !value) {
    errno = EINVAL;
    return -1;
  }
  if (ovalue) {
    *ovalue = g_dos_timers[which];
  }
  g_dos_timers[which] = *value;
  return 0;
}

/**
 * @brief Validates file existence for utimes on MS-DOS.
 * @param[in] filename Path to file to validate.
 * @param[in] times Optional access and modification time array.
 * @return 0 if file exists, or -1 with errno set.
 */
int utimes(const char *filename, const struct timeval times[2]) {
  FILE *f;
  if (filename == NULL) {
    errno = EINVAL;
    return -1;
  }
  (void)times;
#if defined(_MSC_VER)
  f = NULL;
  if (fopen_s(&f, filename, "rb") != 0) {
    f = NULL;
  }
#else
  f = fopen(filename, "rb");
#endif
  if (!f) {
    errno = ENOENT;
    return -1;
  }
  fclose(f);
  return 0;
}

/**
 * @brief Queries current clock time on MS-DOS using time() and clock().
 * @return 0 on success, or -1 with errno=EINVAL.
 */
int clock_gettime(int clk_id, struct timespec *tp) {
  if (tp == NULL) {
    errno = EINVAL;
    return -1;
  }
  if (clk_id == CLOCK_REALTIME) {
    clock_t c = clock();
    tp->tv_sec = time(NULL);
    tp->tv_nsec = (long)((c % CLOCKS_PER_SEC) * (1000000000L / CLOCKS_PER_SEC));
    return 0;
  } else if (clk_id == CLOCK_MONOTONIC) {
    clock_t c = clock();
    tp->tv_sec = (time_t)(c / CLOCKS_PER_SEC);
    tp->tv_nsec = (long)((c % CLOCKS_PER_SEC) * (1000000000L / CLOCKS_PER_SEC));
    return 0;
  }
  errno = EINVAL;
  return -1;
}

/**
 * @brief Validates clock_settime parameters on MS-DOS.
 * @return -1 with errno set to EINVAL or EPERM.
 */
int clock_settime(int clk_id, const struct timespec *tp) {
  if (tp == NULL || tp->tv_nsec < 0 || tp->tv_nsec >= 1000000000L) {
    errno = EINVAL;
    return -1;
  }
  if (clk_id != CLOCK_REALTIME) {
    errno = EINVAL;
    return -1;
  }
  errno = EPERM;
  return -1;
}

/**
 * @brief Validates nanosleep duration on MS-DOS.
 * @return 0 on valid request, or -1 with errno=EINVAL.
 */
int nanosleep(const struct timespec *req, struct timespec *rem) {
  if (req == NULL || (long)req->tv_sec < 0 || req->tv_nsec < 0 ||
      req->tv_nsec >= 1000000000L) {
    errno = EINVAL;
    return -1;
  }
  if (rem != NULL) {
    rem->tv_sec = 0;
    rem->tv_nsec = 0;
  }
  return 0;
}

/**
 * @brief Thread-safe localtime populating BSD tm_gmtoff and tm_zone on
 * DOS/Watcom.
 * @return Pointer to result on success, or NULL on error.
 */
struct posix_tm *posix_localtime_r(const time_t *timep,
                                   struct posix_tm *result) {
  posix_crt_tm_t *res;
  if (!timep || !result) {
    return NULL;
  }
  res = localtime(timep);
  if (!res) {
    return NULL;
  }
  posix_tm_copy_from_crt(result, res);
  posix_populate_local_bsd_fields(result, *timep);
  return result;
}

/**
 * @brief Thread-safe gmtime populating BSD tm_gmtoff (0) and tm_zone ("UTC") on
 * DOS/Watcom.
 * @return Pointer to result on success, or NULL on error.
 */
struct posix_tm *posix_gmtime_r(const time_t *timep, struct posix_tm *result) {
  posix_crt_tm_t *res;
  if (!timep || !result) {
    return NULL;
  }
  res = gmtime(timep);
  if (!res) {
    return NULL;
  }
  posix_tm_copy_from_crt(result, res);
  result->tm_isdst = 0;
  result->tm_gmtoff = 0L;
  result->tm_zone = "UTC";
  return result;
}

/**
 * @brief Unprefixed POSIX localtime_r symbol forwarding to posix_localtime_r on
 * DOS/Watcom.
 * @return Pointer to result on success, or NULL on error.
 */
struct posix_tm *localtime_r(const time_t *timep, struct posix_tm *result) {
  return posix_localtime_r(timep, result);
}

/**
 * @brief Unprefixed POSIX gmtime_r symbol forwarding to posix_gmtime_r on
 * DOS/Watcom.
 * @return Pointer to result on success, or NULL on error.
 */
struct posix_tm *gmtime_r(const time_t *timep, struct posix_tm *result) {
  return posix_gmtime_r(timep, result);
}

/**
 * @brief Unprefixed POSIX strptime symbol forwarding to posix_strptime on
 * DOS/Watcom.
 * @param[in] buf Input character buffer to parse.
 * @param[in] fmt Format string specification.
 * @param[in,out] tm_ptr Destination broken-down time structure.
 * @return Pointer to first unprocessed character in buf, or NULL on error.
 */
char *strptime(const char *buf, const char *fmt, struct posix_tm *tm_ptr) {
  return posix_strptime(buf, fmt, tm_ptr);
}

#elif defined(__CYGWIN__)
#undef clock_settime
/**
 * @brief Cygwin clock_settime wrapper validating tv_nsec bounds per POSIX.
 * @return 0 on success, or -1 on error.
 */
int posix_cygwin_clock_settime(clockid_t clk_id, const struct timespec *tp) {
  if (tp == NULL || tp->tv_nsec < 0 || tp->tv_nsec >= 1000000000L) {
    errno = EINVAL;
    return -1;
  }
  return clock_settime(clk_id, tp);
}

#endif /* _WIN32 */

/**
 * @brief Portable settimeofday validation helper.
 * @return 0 if both tv and tz are NULL, or -1 with errno set (EINVAL or EPERM).
 */
int posix_settimeofday(const struct timeval *tv, const struct timezone *tz) {
  if (tv != NULL && (tv->tv_usec < 0 || tv->tv_usec >= 1000000L)) {
    errno = EINVAL;
    return -1;
  }
  if (tv == NULL && tz == NULL) {
    return 0;
  }
  errno = EPERM;
  return -1;
}

/**
 * @brief Retrieves information on posix-time module availability.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t posix_time_get_info(int *out_available) {
  if (out_available == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_available = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Dummy symbol ensuring non-empty translation unit across linkers.
 * @return Always returns 0.
 */
NO_DISCARD auto_win_msvc_error_t dummy_posix_time(void);
NO_DISCARD auto_win_msvc_error_t dummy_posix_time(void) {
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Translation unit sentinel typedef for strict ISO C89 compilers. */
typedef int make_iso_compilers_happy_tu_posix_time;

#endif /* !AUTO_WIN_MSVC_MEGA_LIBRARY || _WIN32 || DOS || __WATCOMC__ ||       \
          __CYGWIN__ */

/** @brief Thread-local time_t slot backing posix_tv_sec_to_timep /
 * __awm_tv_timep. */
POSIX_TIME_STATIC_TLS time_t s_posix_tv_sec_slot;

/**
 * @brief Reads the BSD tm_gmtoff value (seconds east of UTC) from a broken-down
 * time.
 * @return Offset in seconds east of UTC, or 0L if tp is NULL.
 */
long posix_tm_get_gmtoff(const posix_tm_t *tp) {
  if (tp == NULL) {
    return 0L;
  }
  return (long)tp->tm_gmtoff;
}

/**
 * @brief Reads the BSD tm_zone abbreviation string from a broken-down time.
 * @return Non-NULL timezone abbreviation string ("UTC" if tp or tm_zone is
 * NULL).
 */
const char *posix_tm_get_zone(const posix_tm_t *tp) {
  if (tp == NULL || tp->tm_zone == NULL) {
    return "UTC";
  }
  return tp->tm_zone;
}

/**
 * @brief Widens an epoch seconds value into a thread-local time_t slot for
 * LLP64 Win64.
 * @return Pointer to thread-local time_t holding sec.
 */
const time_t *posix_tv_sec_to_timep(time_t sec) {
  s_posix_tv_sec_slot = sec;
  return &s_posix_tv_sec_slot;
}

/**
 * @brief Safely converts struct timeval::tv_sec to time_t across LP64 and LLP64
 * Win64.
 * @return tv->tv_sec widened to time_t, or (time_t)0 with errno=EINVAL if tv is
 * NULL.
 */
time_t posix_timeval_to_time_t(const struct timeval *tv) {
  if (tv == NULL) {
    errno = EINVAL;
    return (time_t)0;
  }
  return (time_t)tv->tv_sec;
}

/**
 * @brief Safely populates a struct timeval from a 64-bit/native time_t and
 * microseconds.
 */
void posix_timeval_from_time_t(struct timeval *tv, time_t sec, long usec) {
  if (tv == NULL) {
    errno = EINVAL;
    return;
  }
#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  tv->tv_sec = (long)sec;
  tv->tv_usec = usec;
#else
  tv->tv_sec = sec;
  tv->tv_usec = (suseconds_t)usec;
#endif
}

/**
 * @brief Win64-safe localtime wrapper accepting const struct timeval *
 * directly.
 * @return Pointer to thread-local broken-down local time, or NULL on error.
 */
posix_tm_t *posix_localtime_tv(const struct timeval *tv) {
  time_t sec;
  if (tv == NULL) {
    errno = EINVAL;
    return NULL;
  }
  sec = (time_t)tv->tv_sec;
#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  return posix_localtime(&sec);
#else
  return localtime(&sec);
#endif
}

/**
 * @brief Win64-safe localtime_r wrapper accepting const struct timeval *
 * directly.
 * @return Pointer to result on success, or NULL on error.
 */
posix_tm_t *posix_localtime_tv_r(const struct timeval *tv, posix_tm_t *result) {
  time_t sec;
  if (tv == NULL || result == NULL) {
    errno = EINVAL;
    return NULL;
  }
  sec = (time_t)tv->tv_sec;
#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  return posix_localtime_r(&sec, result);
#else
  return localtime_r(&sec, result);
#endif
}

/**
 * @brief Win64-safe gmtime wrapper accepting const struct timeval * directly.
 * @return Pointer to thread-local broken-down UTC time, or NULL on error.
 */
posix_tm_t *posix_gmtime_tv(const struct timeval *tv) {
  time_t sec;
  if (tv == NULL) {
    errno = EINVAL;
    return NULL;
  }
  sec = (time_t)tv->tv_sec;
#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  return posix_gmtime(&sec);
#else
  return gmtime(&sec);
#endif
}

/**
 * @brief Win64-safe gmtime_r wrapper accepting const struct timeval * directly.
 * @return Pointer to result on success, or NULL on error.
 */
posix_tm_t *posix_gmtime_tv_r(const struct timeval *tv, posix_tm_t *result) {
  time_t sec;
  if (tv == NULL || result == NULL) {
    errno = EINVAL;
    return NULL;
  }
  sec = (time_t)tv->tv_sec;
#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  return posix_gmtime_r(&sec, result);
#else
  return gmtime_r(&sec, result);
#endif
}

/**
 * @brief Win64-safe ctime wrapper accepting const struct timeval * directly.
 * @return Pointer to 26-byte timestamp string, or NULL on error.
 */
char *posix_ctime_tv(const struct timeval *tv) {
  time_t sec;
  if (tv == NULL) {
    errno = EINVAL;
    return NULL;
  }
  sec = (time_t)tv->tv_sec;
#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  return posix_ctime(&sec);
#else
  return ctime(&sec);
#endif
}

/**
 * @brief Win64-safe ctime_r wrapper accepting const struct timeval * directly.
 * @return Pointer to buf on success, or NULL on error.
 */
char *posix_ctime_tv_r(const struct timeval *tv, char *buf) {
  time_t sec;
  if (tv == NULL || buf == NULL) {
    errno = EINVAL;
    return NULL;
  }
  sec = (time_t)tv->tv_sec;
#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  return posix_ctime_r(&sec, buf);
#else
  return ctime_r(&sec, buf);
#endif
}

/** @brief Mega-library sentinel typedef for strict ISO C89 compilers. */
typedef int make_iso_compilers_happy_mega_batch3_22;
