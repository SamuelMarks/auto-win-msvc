/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <semaphore.h> */
#ifndef POSIX_SEMAPHORE_H
#define POSIX_SEMAPHORE_H

/**
 * @file semaphore.h
 * @brief POSIX <semaphore.h> passthrough on Unix and portable polyfill on
 * Windows/DOS.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<semaphore.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) && !defined(__DOS__) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC system_header
#include_next <semaphore.h>
#if defined(__CYGWIN__)
#include <errno.h>
#endif
#else
#include <sys/types.h>
#include <time.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__CYGWIN__) && !defined(_AWM_CYGWIN_SEM_TIMEDWAIT_SHIM)
#define _AWM_CYGWIN_SEM_TIMEDWAIT_SHIM 1
/** @brief Normalize Cygwin sem_timedwait positive error codes to -1 + errno. */
static __inline__ int
posix_cygwin_sem_timedwait(sem_t *sem, const struct timespec *abs_timeout) {
  int rc = (sem_timedwait)(sem, abs_timeout);
  if (rc > 0) {
    errno = rc;
    return -1;
  }
  return rc;
}
#undef sem_timedwait
#define sem_timedwait posix_cygwin_sem_timedwait
#endif

#if defined(_WIN32) || defined(__WATCOMC__) || defined(__MSDOS__) ||           \
    defined(__DOS__) || !(defined(__GNUC__) || defined(__clang__))

/** @brief Type awm_sem_s. */
typedef struct awm_sem_s {
  /** @brief Field handle. */
  void *handle;
  /** @brief Field p. */
  void *p;
  /** @brief Field count. */
  long count;
} sem_t;

#ifndef SEM_FAILED
/** @brief Macro SEM_FAILED. */
#define SEM_FAILED ((sem_t *)0)
#endif
#ifndef SEM_VALUE_MAX
/** @brief Macro SEM_VALUE_MAX. */
#define SEM_VALUE_MAX 32767
#endif

/**
 * @brief Initialize an unnamed semaphore.
 * @param sem Parameter sem.
 * @param pshared Parameter pshared.
 * @param value Parameter value.
 * @return Resulting status or value.
 */
int sem_init(sem_t *sem, int pshared, unsigned int value);
/**
 * @brief Destroy an unnamed semaphore.
 * @param sem Parameter sem.
 * @return Resulting status or value.
 */
int sem_destroy(sem_t *sem);
/**
 * @brief Lock a semaphore.
 * @param sem Parameter sem.
 * @return Resulting status or value.
 */
int sem_wait(sem_t *sem);
/**
 * @brief Attempt to lock a semaphore without blocking.
 * @param sem Parameter sem.
 * @return Resulting status or value.
 */
int sem_trywait(sem_t *sem);
/**
 * @brief Lock a semaphore with timeout.
 * @param sem Parameter sem.
 * @param abs_timeout Parameter abs_timeout.
 * @return Resulting status or value.
 */
int sem_timedwait(sem_t *sem, const struct timespec *abs_timeout);
/**
 * @brief Unlock a semaphore.
 * @param sem Parameter sem.
 * @return Resulting status or value.
 */
int sem_post(sem_t *sem);
/**
 * @brief Query current value of a semaphore.
 * @param sem Parameter sem.
 * @param sval Parameter sval.
 * @return Resulting status or value.
 */
int sem_getvalue(sem_t *sem, int *sval);
/**
 * @brief Open or create a named semaphore.
 * @param name Parameter name.
 * @param oflag Parameter oflag.
 * @param ... Parameter ....
 * @return Resulting status or value.
 */
sem_t *sem_open(const char *name, int oflag, ...);
/**
 * @brief Close a named semaphore.
 * @param sem Parameter sem.
 * @return Resulting status or value.
 */
int sem_close(sem_t *sem);
/**
 * @brief Unlink a named semaphore.
 * @param name Parameter name.
 * @return Resulting status or value.
 */
int sem_unlink(const char *name);

#endif /* POSIX vs Windows/DOS */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SEMAPHORE_H */
/* API Contract symbols: __dependencies__, __include_next__ */
