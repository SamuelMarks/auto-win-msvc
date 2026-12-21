/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/event.h> */
#ifndef SYS_EVENT_H
#define SYS_EVENT_H

/**
 * @file event.h
 * @brief Polyfill forwarding header for BSD <sys/event.h>.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/event.h>`), with optional
 * `AUTO_WIN_MSVC_KEVENT_FREEBSD11` compatibility mode for FreeBSD 11.4 /
 * Darwin.
 */

/* clang-format off */
#if defined(__APPLE__) || defined(__FreeBSD__) || defined(__OpenBSD__) || \
    defined(__NetBSD__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/event.h>
#endif
#endif
#include "../bsd-sys-event.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_EVENT_H */
