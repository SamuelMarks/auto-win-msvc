/* UPSTREAM_REFERENCE: Mach | macOS 15 (Darwin 24 / XNU-11215) |
 * <mach/mach_time.h> */
#ifndef MACH_MACH_TIME_H
#define MACH_MACH_TIME_H

/**
 * @file mach_time.h
 * @brief Polyfill for macOS <mach/mach_time.h> (forwards to system header on
 * Apple).
 * @par Upstream Standard:
 * Mach: macOS 15 (Darwin 24 / XNU-11215) (`<mach/mach_time.h>`).
 */

/* clang-format off */
#if defined(__APPLE__) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC system_header
#include_next <mach/mach_time.h>
#else
#include <stddef.h>
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if !(defined(__APPLE__) && (defined(__GNUC__) || defined(__clang__)))

#ifndef _MACH_KERN_RETURN_T_DEFINED
/** @brief Guard macro indicating kern_return_t is defined. */
#define _MACH_KERN_RETURN_T_DEFINED
/** @brief Mach kernel status return type. */
typedef int kern_return_t;
#endif

#ifndef KERN_SUCCESS
/** @brief Mach kernel operation succeeded. */
#define KERN_SUCCESS 0
#endif

/**
 * @brief Numerator and denominator converting Mach absolute time ticks to
 * nanoseconds.
 */
struct mach_timebase_info {
  /** @brief Numerator of Mach tick-to-nanosecond scale factor. */
  uint32_t numer;
  /** @brief Denominator of Mach tick-to-nanosecond scale factor. */
  uint32_t denom;
};

/** @brief Pointer to struct mach_timebase_info. */
typedef struct mach_timebase_info *mach_timebase_info_t;
/** @brief Value alias for struct mach_timebase_info. */
typedef struct mach_timebase_info mach_timebase_info_data_t;

/**
 * @brief Returns current monotonic Mach absolute time ticks.
 * @return Monotonic Mach absolute time in nanoseconds, or 0 on fallback.
 */
uint64_t mach_absolute_time(void);

/**
 * @brief Populates Mach absolute time tick-to-nanosecond conversion factors.
 * @param[out] info Pointer to mach_timebase_info structure to populate.
 * @return KERN_SUCCESS on success, or -1 on error with errno set.
 */
kern_return_t mach_timebase_info(mach_timebase_info_t info);

#endif /* !__APPLE__ */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MACH_MACH_TIME_H */
