/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-sys-ioctl.h> */
#ifndef POSIX_SYS_IOCTL_H
#define POSIX_SYS_IOCTL_H

/**
 * @file posix-sys-ioctl.h
 * @brief POSIX sys/ioctl.h implementation for MSVC.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-sys-ioctl.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#if defined(_MSC_VER) || defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#elif defined(__MSDOS__) || defined(__DOS__) || defined(__WATCOMC__)
#include <stddef.h>
#else
#include <sys/ioctl.h>
#endif
#include <stddef.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* ABI_INCOMPATIBLE(CONSTANT_VALUE): Terminal and socket ioctl request codes
 * (TIOCGWINSZ, FIONREAD, FIONBIO) use synthetic/Winsock encodings on Windows.
 */
/* ABI_INCOMPATIBLE(LLP64_WIDTH): posix_ioctl accepts intptr_t fd on Win64 so
 * raw Winsock SOCKET handles and CRT file descriptors are both accepted. */
/* ABI_INCOMPATIBLE(SYMBOL_LINKAGE): ioctl redirects via #define macro to
 * posix_ioctl rather than exporting an unprefixed ioctl symbol. */
#ifndef TIOCGWINSZ
/** @brief Get window size. */
#define TIOCGWINSZ 0x5413
#endif

#ifndef TIOCSWINSZ
/** @brief Set window size. */
#define TIOCSWINSZ 0x5414
#endif

#ifndef TIOCNOTTY
/** @brief Void tty association. */
#define TIOCNOTTY 0x5422
#endif

#ifndef TIOCSCTTY
/** @brief Make the given terminal the controlling terminal of the process. */
#define TIOCSCTTY 0x540E
#endif

#ifndef FIONREAD
/** @brief Get number of bytes available to read. */
#define FIONREAD 0x4004667f
#endif

#ifndef FIONBIO
/** @brief Set/clear non-blocking I/O. */
#define FIONBIO 0x8004667e
#endif

#ifndef ENOTSOCK
/** @brief Socket operation on non-socket fallback error code. */
#define ENOTSOCK 128
#endif

#if defined(_MSC_VER) || defined(_WIN32) || defined(__MSDOS__) ||              \
    defined(__DOS__) || defined(__WATCOMC__)
/**
 * @brief Window size structure for terminal/console ioctl operations.
 */
struct winsize {
  /** @brief Rows, in characters. */
  unsigned short ws_row;
  /** @brief Columns, in characters. */
  unsigned short ws_col;
  /** @brief Horizontal size, in pixels. */
  unsigned short ws_xpixel;
  /** @brief Vertical size, in pixels. */
  unsigned short ws_ypixel;
};
#endif

/**
 * @brief Retrieves information on posix-sys-ioctl availability.
 * @param[out] out_available Pointer to integer receiving availability status
 * (1).
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t posix_sys_ioctl_get_info(int *out_available);

/**
 * @brief Performs device-specific control functions on a socket or file.
 * @param fd The file descriptor or socket.
 * @param request The operation code to perform.
 * @param ... Additional arguments.
 * @return 0 on success, or -1 on error.
 */
int posix_ioctl(intptr_t fd, unsigned long request, ...);

#ifndef ioctl
#define ioctl posix_ioctl
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_SYS_IOCTL_H */
