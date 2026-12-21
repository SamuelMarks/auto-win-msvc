/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 | <sys/eventfd.h> */
/**
 * @file eventfd.h
 * @brief Portability declarations for eventfd.h (linux-sys-eventfd).
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<sys/eventfd.h>`).
 */

/* clang-format off */
#if !defined(SYS_EVENTFD_H_) && !defined(_WIN32) &&                            \
    !defined(DEFINED_WIN32_FOR_TEST) && !defined(DEFINED_MSC_VER_FOR_TEST)
#if defined(__has_include_next)
#if __has_include_next(<sys/eventfd.h>)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#endif
#include_next <sys/eventfd.h>
#ifndef SYS_EVENTFD_H_
/** @brief Indicates the host provides a native <sys/eventfd.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_EVENTFD_H 1
#endif
#endif
#elif defined(__linux__) && (defined(__GNUC__) || defined(__clang__))
#pragma GCC system_header
#include_next <sys/eventfd.h>
#ifndef SYS_EVENTFD_H_
/** @brief Indicates the host provides a native <sys/eventfd.h> header. */
#define AUTO_WIN_MSVC_HAS_NEXT_EVENTFD_H 1
#endif
#endif
#endif

#ifndef SYS_EVENTFD_H_
/** @brief Header guard for <sys/eventfd.h>. */
#define SYS_EVENTFD_H_

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_EVENTFD_H)
#include <sys/types.h>
#if defined(_MSC_VER) && !defined(DEFINED_MSC_VER_FOR_TEST) && _MSC_VER < 1600
#include "posix-stdint.h"
#else
#include <stdint.h>
#endif
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(AUTO_WIN_MSVC_HAS_NEXT_EVENTFD_H)

/** @brief 64-bit unsigned counter type for eventfd_read/eventfd_write. */
typedef uint64_t eventfd_t;

#ifndef EFD_SEMAPHORE
/** @brief Provide semaphore-like semantics for reads from the new fd. */
#define EFD_SEMAPHORE 0x00000001
#endif
#ifndef EFD_CLOEXEC
/** @brief Set the close-on-exec (FD_CLOEXEC) flag on the new fd. */
#if defined(__I86__) || defined(_M_I86)
#define EFD_CLOEXEC 0x4000
#else
#define EFD_CLOEXEC 0x00080000
#endif
#endif
#ifndef EFD_NONBLOCK
/** @brief Set the O_NONBLOCK file status flag on the open file description. */
#define EFD_NONBLOCK 0x00000800
#endif

/**
 * @brief Creates an eventfd object for event wait/notify signaling.
 * @param initval Initial 64-bit counter value.
 * @param flags Bitwise OR of EFD_CLOEXEC, EFD_NONBLOCK, EFD_SEMAPHORE.
 * @return Non-negative file descriptor on success, or -1 on error.
 */
int eventfd(unsigned int initval, int flags);

/**
 * @brief Reads the 8-byte counter from an eventfd file descriptor.
 * @param fd Eventfd file descriptor.
 * @param value Output pointer receiving the 64-bit counter value.
 * @return 0 on success, or -1 on error.
 */
int eventfd_read(int fd, eventfd_t *value);

/**
 * @brief Adds a 64-bit value to an eventfd file descriptor counter.
 * @param fd Eventfd file descriptor.
 * @param value 64-bit value to add (must not be 0xffffffffffffffff).
 * @return 0 on success, or -1 on error.
 */
int eventfd_write(int fd, eventfd_t value);

#endif /* !AUTO_WIN_MSVC_HAS_NEXT_EVENTFD_H */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_EVENTFD_H_ */

/* API Contract symbols: __dependencies__ */
