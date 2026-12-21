/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <termios.h>
 */
/**
 * @file termios.h
 * @brief Portability declarations for termios.h (posix-termios).
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<termios.h>`).
 */
#ifndef POSIX_TERMIOS_TERMIOS_H
#define POSIX_TERMIOS_TERMIOS_H

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <termios.h>
#else
#include <termios.h>
#endif
#else
#include "posix-termios.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_TERMIOS_TERMIOS_H */

/* API Contract symbols: cfgetispeed, cfgetospeed, cfsetispeed, cfsetospeed,
 * tcdrain, tcflow, tcflush, tcgetattr, tcgetsid, tcsendbreak, tcsetattr,
 * __dependencies__, __include_next__ */
