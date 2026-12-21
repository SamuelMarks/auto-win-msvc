/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <sys/time.h> */
/**
 * @file time.h
 * @brief Portability declarations for time.h (posix-time).
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<sys/time.h>`).
 */
#ifndef POSIX_TIME_SYS_TIME_H
#define POSIX_TIME_SYS_TIME_H

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/time.h>
#else
#include <sys/time.h>
#endif
#else
#include "posix-time.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* API Contract symbols: getitimer, gettimeofday, utimes, __dependencies__,
 * __include_next__ */

#ifndef timespecclear
/**
 * @brief Macro timespecclear.
 * @param tvp Macro parameter tvp.
 */
#define timespecclear(tvp) ((tvp)->tv_sec = (tvp)->tv_nsec = 0)
#endif
#ifndef timespecisset
/**
 * @brief Macro timespecisset.
 * @param tvp Macro parameter tvp.
 */
#define timespecisset(tvp) ((tvp)->tv_sec || (tvp)->tv_nsec)
#endif
#ifndef timespeccmp
/**
 * @brief Macro timespeccmp.
 * @param tvp Macro parameter tvp.
 * @param uvp Macro parameter uvp.
 * @param cmp Macro parameter cmp.
 */
#define timespeccmp(tvp, uvp, cmp)                                             \
  (((tvp)->tv_sec == (uvp)->tv_sec) ? ((tvp)->tv_nsec cmp(uvp)->tv_nsec)       \
                                    : ((tvp)->tv_sec cmp(uvp)->tv_sec))
#endif
#ifndef timespecadd
/**
 * @brief Macro timespecadd.
 * @param tsp Macro parameter tsp.
 * @param usp Macro parameter usp.
 * @param vsp Macro parameter vsp.
 */
#define timespecadd(tsp, usp, vsp)                                             \
  do {                                                                         \
    (vsp)->tv_sec = (tsp)->tv_sec + (usp)->tv_sec;                             \
    (vsp)->tv_nsec = (tsp)->tv_nsec + (usp)->tv_nsec;                          \
    if ((vsp)->tv_nsec >= 1000000000L) {                                       \
      (vsp)->tv_sec++;                                                         \
      (vsp)->tv_nsec -= 1000000000L;                                           \
    }                                                                          \
  } while (0)
#endif
#ifndef timespecsub
/**
 * @brief Macro timespecsub.
 * @param tsp Macro parameter tsp.
 * @param usp Macro parameter usp.
 * @param vsp Macro parameter vsp.
 */
#define timespecsub(tsp, usp, vsp)                                             \
  do {                                                                         \
    (vsp)->tv_sec = (tsp)->tv_sec - (usp)->tv_sec;                             \
    (vsp)->tv_nsec = (tsp)->tv_nsec - (usp)->tv_nsec;                          \
    if ((vsp)->tv_nsec < 0) {                                                  \
      (vsp)->tv_sec--;                                                         \
      (vsp)->tv_nsec += 1000000000L;                                           \
    }                                                                          \
  } while (0)
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_TIME_SYS_TIME_H */
