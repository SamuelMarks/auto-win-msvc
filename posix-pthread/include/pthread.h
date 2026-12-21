/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <pthread.h>
 */
/* pthread.h - Strict C89 Header */
#ifndef AUTO_WIN_MSVC_PTHREAD_SHIM_H
#define AUTO_WIN_MSVC_PTHREAD_SHIM_H

/**
 * @file pthread.h
 * @brief POSIX <pthread.h> passthrough on Unix and portable polyfill on
 * Windows/DOS.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<pthread.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) && !defined(__DOS__)
#if (defined(__GLIBC__) || defined(__linux__)) && defined(__unused)
#pragma push_macro("__unused")
#undef __unused
#pragma GCC system_header
#include_next <pthread.h>
#pragma pop_macro("__unused")
#elif defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <pthread.h>
#else
#include <pthread.h>
#endif
#if defined(__CYGWIN__) && !defined(__cplusplus) && (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 199901L)
#undef pthread_cleanup_push
#define pthread_cleanup_push(_fn, _arg) do { __pthread_cleanup_handler __cleanup_handler; __cleanup_handler.function = (_fn); __cleanup_handler.arg = (_arg); __cleanup_handler.next = NULL; _pthread_cleanup_push(&__cleanup_handler)
#endif
#else
#include "posix-pthread.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* AUTO_WIN_MSVC_PTHREAD_SHIM_H */

/* API Contract symbols: pthread_atfork, pthread_attr_destroy,
 * pthread_attr_getdetachstate, pthread_attr_init, pthread_attr_setdetachstate,
 * pthread_attr_setguardsize, pthread_attr_setinheritsched,
 * pthread_attr_setschedpolicy, pthread_attr_setscope, pthread_attr_setstack,
 * pthread_attr_setstacksize, pthread_cancel, pthread_cond_broadcast,
 * pthread_cond_destroy, pthread_cond_signal, pthread_condattr_destroy,
 * pthread_condattr_init, pthread_condattr_setclock,
 * pthread_condattr_setpshared, pthread_detach, pthread_equal,
 * pthread_getconcurrency, pthread_getcpuclockid, pthread_getspecific,
 * pthread_join, pthread_key_create, pthread_key_delete,
 * pthread_mutex_consistent, pthread_mutex_destroy, pthread_mutex_lock,
 * pthread_mutex_trylock, pthread_mutex_unlock, pthread_mutexattr_destroy,
 * pthread_mutexattr_init, pthread_mutexattr_setprioceiling,
 * pthread_mutexattr_setprotocol, pthread_mutexattr_setpshared,
 * pthread_mutexattr_setrobust, pthread_mutexattr_settype, pthread_once,
 * pthread_rwlock_destroy, pthread_rwlock_rdlock, pthread_rwlock_tryrdlock,
 * pthread_rwlock_trywrlock, pthread_rwlock_unlock, pthread_rwlock_wrlock,
 * pthread_rwlockattr_destroy, pthread_rwlockattr_init,
 * pthread_rwlockattr_setpshared, pthread_setcancelstate, pthread_setcanceltype,
 * pthread_setconcurrency, pthread_setschedprio, pthread_setspecific,
 * pthread_testcancel, __dependencies__, __include_next__, pthread_exit,
 * pthread_self */
