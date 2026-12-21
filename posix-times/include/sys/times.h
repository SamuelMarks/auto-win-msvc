/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <sys/times.h> */
#ifndef POSIX_SYS_TIMES_H
#if defined(__GNUC__)
#endif
#define POSIX_SYS_TIMES_H

/**
 * @file sys/times.h
 * @brief POSIX <sys/times.h> compatibility definitions and functions.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<sys/times.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/times.h>
#else
#include <sys/times.h>
#endif
#else
#include <time.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_MSC_VER) || defined(_WIN32) || defined(__WATCOMC__) ||            \
    defined(__MSDOS__) || defined(__DOS__)

/* ABI_INCOMPATIBLE(LLP64_WIDTH): struct tms fields use 32-bit long clock_t on
 * Win64 LLP64 vs 64-bit clock_t on LP64 Unix targets. */
/* ABI_INCOMPATIBLE(SYMBOL_LINKAGE): times redirects via #define macro to
 * posix_times on Windows and DOS. */
#ifndef _STRUCT_TMS_DEFINED
#define _STRUCT_TMS_DEFINED
/**
 * @struct tms
 * @brief Structure containing process execution timing information.
 */
struct tms {
  /** @brief User CPU time. */
  clock_t tms_utime;
  /** @brief System CPU time. */
  clock_t tms_stime;
  /** @brief User CPU time of terminated children. */
  clock_t tms_cutime;
  /** @brief System CPU time of terminated children. */
  clock_t tms_cstime;
};
#endif /* _STRUCT_TMS_DEFINED */

/**
 * @brief Retrieves process and child execution times.
 * @param buf Pointer to a struct tms to receive process times.
 * @return Elapsed real time in clock ticks on success, or (clock_t)-1 on error.
 */
clock_t posix_times(struct tms *buf);

#ifndef times
/** @brief Macro mapping times to posix_times. */
#define times posix_times
#endif

#endif /* defined(_MSC_VER) || defined(_WIN32) */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SYS_TIMES_H */
