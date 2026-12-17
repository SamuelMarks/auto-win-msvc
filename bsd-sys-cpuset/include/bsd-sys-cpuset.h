#ifndef BSD_SYS_CPUSET_H
#define BSD_SYS_CPUSET_H

/**
 * @file bsd-sys-cpuset.h
 * @brief Polyfill for BSD <sys/cpuset.h>.
 */

/* clang-format off */
#if defined(__linux__)
#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE 1
#endif
#ifndef _XOPEN_SOURCE
#define _XOPEN_SOURCE 700
#endif
#endif
#include "auto-win-msvc-error.h"
#include <stddef.h>
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) || \
    defined(__NetBSD__) || defined(__linux__) || defined(__CYGWIN__)
#include <sys/types.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes and validates the bsd-sys-cpuset module.
 * @param[out] out_status Pointer to an integer receiving the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 *         AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if out_status is NULL.
 */
NO_DISCARD auto_win_msvc_error_t bsd_sys_cpuset_init(int *out_status);

#ifndef CPU_SETSIZE
/** @brief Maximum number of CPUs in a cpuset. */
#define CPU_SETSIZE 64
#endif

/** @brief Number of bits in an unsigned long. */
#define _CPU_SET_ULONG_BITS (sizeof(unsigned long) * 8)

/**
 * @brief CPU set structure
 */
typedef struct {
  /** @brief Bit array representing CPUs. */
  unsigned long __bits[CPU_SETSIZE / (sizeof(unsigned long) * 8)];
} cpuset_t;

/** @brief Number of unsigned long words in cpuset_t. */
#define _CPU_SET_NWORDS (CPU_SETSIZE / (sizeof(unsigned long) * 8))

/**
 * @brief Initialize CPU set to zero
 * @param set Pointer to cpuset_t
 */
#undef CPU_ZERO
#define CPU_ZERO(set)                                                          \
  do {                                                                         \
    size_t _i;                                                                 \
    for (_i = 0; _i < _CPU_SET_NWORDS; _i++)                                   \
      (set)->__bits[_i] = 0;                                                   \
  } while ((void)0, 0)

/**
 * @brief Set a CPU in the set
 * @param cpu CPU index
 * @param set Pointer to cpuset_t
 */
#undef CPU_SET
#define CPU_SET(cpu, set)                                                      \
  do {                                                                         \
    size_t _cpu_idx = (size_t)(cpu);                                           \
    if (_cpu_idx < (size_t)CPU_SETSIZE)                                        \
      (set)->__bits[(_cpu_idx / _CPU_SET_ULONG_BITS) % _CPU_SET_NWORDS] |=     \
          (1UL << (_cpu_idx % _CPU_SET_ULONG_BITS));                           \
  } while ((void)0, 0)

/**
 * @brief Clear a CPU from the set
 * @param cpu CPU index
 * @param set Pointer to cpuset_t
 */
#undef CPU_CLR
#define CPU_CLR(cpu, set)                                                      \
  do {                                                                         \
    size_t _cpu_idx = (size_t)(cpu);                                           \
    if (_cpu_idx < (size_t)CPU_SETSIZE)                                        \
      (set)->__bits[(_cpu_idx / _CPU_SET_ULONG_BITS) % _CPU_SET_NWORDS] &=     \
          ~(1UL << (_cpu_idx % _CPU_SET_ULONG_BITS));                          \
  } while ((void)0, 0)

/**
 * @brief Check if a CPU is in the set
 * @param cpu CPU index
 * @param set Pointer to cpuset_t
 * @return 1 if set, 0 otherwise
 */
#undef CPU_ISSET
#define CPU_ISSET(cpu, set)                                                    \
  (((size_t)(cpu) < (size_t)CPU_SETSIZE)                                       \
       ? (((set)->__bits[(((size_t)(cpu)) / _CPU_SET_ULONG_BITS) %             \
                         _CPU_SET_NWORDS] &                                    \
           (1UL << (((size_t)(cpu)) % _CPU_SET_ULONG_BITS))) != 0)             \
       : 0)

#ifndef _CPULEVEL_T_DEFINED
/** @brief Macro _CPULEVEL_T_DEFINED. */
#define _CPULEVEL_T_DEFINED
/** @brief CPU level type. */
typedef int cpulevel_t;
/** @brief CPU target which type. */
typedef int cpuwhich_t;
#endif

#if !defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) &&   \
    !defined(__NetBSD__) && !defined(__linux__) && !defined(__CYGWIN__)
#if !defined(__id_t_defined) && !defined(_ID_T) && !defined(_DEFINED_id_t) &&  \
    !defined(_ID_T_DEFINED)
/** @brief Macro _ID_T. */
#define _ID_T
/** @brief Macro _ID_T_DEFINED. */
#define _ID_T_DEFINED
/** @brief Macro __id_t_defined. */
#define __id_t_defined
/** @brief Macro _DEFINED_id_t. */
#define _DEFINED_id_t
/** @brief Identifier type. */
typedef int id_t;
#endif
#endif

/** @brief Root affinity level. */
#define CPU_LEVEL_ROOT 1
/** @brief CPU set affinity level. */
#define CPU_LEVEL_CPUSET 2
/** @brief Which affinity level. */
#define CPU_LEVEL_WHICH 3

/** @brief Target is a thread ID. */
#define CPU_WHICH_TID 1
/** @brief Target is a process ID. */
#define CPU_WHICH_PID 2
/** @brief Target is a cpuset ID. */
#define CPU_WHICH_CPUSET 3
/** @brief Target is an IRQ. */
#define CPU_WHICH_IRQ 4
/** @brief Target is a jail ID. */
#define CPU_WHICH_JAIL 5
/** @brief Target is a NUMA domain. */
#define CPU_WHICH_DOMAIN 6
/** @brief Target is an interrupt handler. */
#define CPU_WHICH_INTRHANDLER 7
/** @brief Target is an interrupt thread. */
#define CPU_WHICH_ITHREAD 8

/**
 * @brief Get CPU affinity mask.
 * @param[in] level The cpulevel_t selector.
 * @param[in] which The cpuwhich_t target selector.
 * @param[in] id The target id_t.
 * @param[in] setsize Size of mask in bytes.
 * @param[out] mask Pointer to cpuset_t receiving the affinity mask.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an auto_win_msvc_error_t code
 *         with errno set on failure.
 */
NO_DISCARD auto_win_msvc_error_t cpuset_getaffinity(cpulevel_t level,
                                                    cpuwhich_t which, id_t id,
                                                    size_t setsize,
                                                    cpuset_t *mask);

/**
 * @brief Set CPU affinity mask.
 * @param[in] level The cpulevel_t selector.
 * @param[in] which The cpuwhich_t target selector.
 * @param[in] id The target id_t.
 * @param[in] setsize Size of mask in bytes.
 * @param[in] mask Pointer to cpuset_t specifying the new affinity mask.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an auto_win_msvc_error_t code
 *         with errno set on failure.
 */
NO_DISCARD auto_win_msvc_error_t cpuset_setaffinity(cpulevel_t level,
                                                    cpuwhich_t which, id_t id,
                                                    size_t setsize,
                                                    const cpuset_t *mask);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_SYS_CPUSET_H */
