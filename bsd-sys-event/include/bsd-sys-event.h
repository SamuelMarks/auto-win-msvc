/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/event.h> */
#ifndef BSD_SYS_EVENT_H
#define BSD_SYS_EVENT_H

/**
 * @file bsd-sys-event.h
 * @brief Polyfill for BSD <sys/event.h>.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/event.h>`), with optional
 * `AUTO_WIN_MSVC_KEVENT_FREEBSD11` compatibility mode for the 6-field
 * FreeBSD 11.4-RELEASE / Darwin `struct kevent` layout.
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <stddef.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__)
#include <sys/event.h>
#include <sys/time.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_MSC_VER) && _MSC_VER < 1600
#ifndef _A_W_M_STDINT_TYPES_DEFINED
#define _A_W_M_STDINT_TYPES_DEFINED
typedef __int8 int8_t;
typedef unsigned __int8 uint8_t;
typedef __int16 int16_t;
typedef unsigned __int16 uint16_t;
typedef __int32 int32_t;
typedef unsigned __int32 uint32_t;
typedef __int64 int64_t;
typedef unsigned __int64 uint64_t;
#ifdef _WIN64
typedef int64_t intptr_t;
typedef uint64_t uintptr_t;
#else
typedef int32_t intptr_t;
typedef uint32_t uintptr_t;
#endif
#endif
#endif

/**
 * @brief Retrieves whether kqueue is natively supported on the host platform.
 * @param[out] out_supported Pointer to an integer receiving 1 if supported, 0
 * otherwise.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t bsd_sys_event_get_support(int *out_supported);

#if !defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) &&   \
    !defined(__NetBSD__)

#if defined(AUTO_WIN_MSVC_KEVENT_FREEBSD11)
/**
 * @brief Legacy 6-field FreeBSD 11 / Darwin structure describing a kqueue
 * event.
 */
struct kevent {
  /** @brief Identifier for this event. */
  uintptr_t ident;
  /** @brief Filter for event. */
  short filter;
  /** @brief Action flags for kqueue. */
  unsigned short flags;
  /** @brief Filter-specific flag bits. */
  unsigned int fflags;
  /** @brief Filter-specific data. */
  intptr_t data;
  /** @brief Opaque user data. */
  void *udata;
};

#ifndef EV_SET
/** @brief Helper macro populating a 6-field FreeBSD 11 struct kevent entry. */
#define EV_SET(kev, a, b, c, d, e, f)                                          \
  do {                                                                         \
    struct kevent *_awm_kev = (kev);                                           \
    _awm_kev->ident = (uintptr_t)(a);                                          \
    _awm_kev->filter = (short)(b);                                             \
    _awm_kev->flags = (unsigned short)(c);                                     \
    _awm_kev->fflags = (unsigned int)(d);                                      \
    _awm_kev->data = (intptr_t)(e);                                            \
    _awm_kev->udata = (void *)(f);                                             \
  } while (0)
#endif
#else
/**
 * @brief FreeBSD 12+/14.2 64-bit structure describing an event in kqueue.
 */
struct kevent {
  /** @brief Identifier for this event. */
  uintptr_t ident;
  /** @brief Filter for event. */
  int16_t filter;
  /** @brief Action flags for kqueue. */
  uint16_t flags;
  /** @brief Filter-specific flag bits. */
  uint32_t fflags;
  /** @brief Filter-specific data. */
  int64_t data;
  /** @brief Opaque user data. */
  void *udata;
  /** @brief Filter-specific extensions. */
  uint64_t ext[4];
};

#ifndef EV_SET
/** @brief Helper macro populating a FreeBSD 14.2 struct kevent entry. */
#define EV_SET(kev, a, b, c, d, e, f)                                          \
  do {                                                                         \
    struct kevent *_awm_kev = (kev);                                           \
    _awm_kev->ident = (uintptr_t)(a);                                          \
    _awm_kev->filter = (int16_t)(b);                                           \
    _awm_kev->flags = (uint16_t)(c);                                           \
    _awm_kev->fflags = (uint32_t)(d);                                          \
    _awm_kev->data = (int64_t)(e);                                             \
    _awm_kev->udata = (void *)(f);                                             \
    _awm_kev->ext[0] = (uint64_t)0;                                            \
    _awm_kev->ext[1] = (uint64_t)0;                                            \
    _awm_kev->ext[2] = (uint64_t)0;                                            \
    _awm_kev->ext[3] = (uint64_t)0;                                            \
  } while (0)
#endif
#endif /* AUTO_WIN_MSVC_KEVENT_FREEBSD11 */

/* kqueue actions */
#ifndef EV_ADD
/** @brief Add event to kq (implies enable). */
#define EV_ADD 0x0001
#endif
#ifndef EV_DELETE
/** @brief Delete event from kq. */
#define EV_DELETE 0x0002
#endif
#ifndef EV_ENABLE
/** @brief Enable event. */
#define EV_ENABLE 0x0004
#endif
#ifndef EV_DISABLE
/** @brief Disable event (not reported). */
#define EV_DISABLE 0x0008
#endif

/* kqueue flags */
#ifndef EV_ONESHOT
/** @brief Only report one occurrence. */
#define EV_ONESHOT 0x0010
#endif
#ifndef EV_CLEAR
/** @brief Clear event state after reporting. */
#define EV_CLEAR 0x0020
#endif
#ifndef EV_RECEIPT
/** @brief Force EV_ERROR on success, data == 0. */
#define EV_RECEIPT 0x0040
#endif
#ifndef EV_DISPATCH
/** @brief Disable event after reporting. */
#define EV_DISPATCH 0x0080
#endif
#ifndef EV_EOF
/** @brief EOF detected. */
#define EV_EOF 0x8000
#endif
#ifndef EV_ERROR
/** @brief Error, data contains errno. */
#define EV_ERROR 0x4000
#endif

/* kqueue filter types */
#ifndef EVFILT_READ
/** @brief Descriptor read readiness filter. */
#define EVFILT_READ (-1)
#endif
#ifndef EVFILT_WRITE
/** @brief Descriptor write readiness filter. */
#define EVFILT_WRITE (-2)
#endif
#ifndef EVFILT_AIO
/** @brief Attached to aio requests. */
#define EVFILT_AIO (-3)
#endif
#ifndef EVFILT_VNODE
/** @brief Attached to vnodes. */
#define EVFILT_VNODE (-4)
#endif
#ifndef EVFILT_PROC
/** @brief Attached to struct proc. */
#define EVFILT_PROC (-5)
#endif
#ifndef EVFILT_SIGNAL
/** @brief Attached to struct proc for signals. */
#define EVFILT_SIGNAL (-6)
#endif
#ifndef EVFILT_TIMER
/** @brief Timers filter. */
#define EVFILT_TIMER (-7)
#endif
#ifndef EVFILT_USER
/** @brief User events filter. */
#define EVFILT_USER (-11)
#endif

/* kqueue filter-specific flags */
#ifndef NOTE_FFNOP
/** @brief Ignore input fflags. */
#define NOTE_FFNOP 0x00000000U
#endif
#ifndef NOTE_TRIGGER
/** @brief Cause EVFILT_USER event to be triggered. */
#define NOTE_TRIGGER 0x01000000U
#endif
#ifndef NOTE_DELETE
/** @brief Vnode was removed. */
#define NOTE_DELETE 0x00000001U
#endif
#ifndef NOTE_WRITE
/** @brief Data contents changed. */
#define NOTE_WRITE 0x00000002U
#endif
#ifndef NOTE_EXTEND
/** @brief Size increased. */
#define NOTE_EXTEND 0x00000004U
#endif
#ifndef NOTE_ATTRIB
/** @brief Attributes changed. */
#define NOTE_ATTRIB 0x00000008U
#endif
#ifndef NOTE_LINK
/** @brief Link count changed. */
#define NOTE_LINK 0x00000010U
#endif
#ifndef NOTE_RENAME
/** @brief Vnode was renamed. */
#define NOTE_RENAME 0x00000020U
#endif
#ifndef NOTE_REVOKE
/** @brief Access to vnode was revoked. */
#define NOTE_REVOKE 0x00000040U
#endif
#ifndef NOTE_EXIT
/** @brief Process exited. */
#define NOTE_EXIT 0x80000000U
#endif
#ifndef NOTE_FORK
/** @brief Process forked. */
#define NOTE_FORK 0x40000000U
#endif
#ifndef NOTE_EXEC
/** @brief Process exec'd. */
#define NOTE_EXEC 0x20000000U
#endif

struct timespec;

/**
 * @brief Creates a new kernel event queue.
 * @return File descriptor of new kqueue, or -1 on error with errno set.
 */
int kqueue(void);

/**
 * @brief Registers events with queue and returns pending events.
 * @param kq Kernel event queue descriptor.
 * @param changelist Array of kevent structures to change.
 * @param nchanges Number of entries in changelist.
 * @param eventlist Array of kevent structures for returned events.
 * @param nevents Maximum number of events to return.
 * @param timeout Maximum time to wait.
 * @return Number of events placed in eventlist, or -1 on error with errno set.
 */
int kevent(int kq, const struct kevent *changelist, int nchanges,
           struct kevent *eventlist, int nevents,
           const struct timespec *timeout);

#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_SYS_EVENT_H */
