/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <stropts.h>
 */
#ifndef STROPTS_H
#define STROPTS_H

/**
 * @file stropts.h
 * @brief Polyfill for POSIX stropts.h STREAMS interface.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<stropts.h>`).
 */

/* clang-format off */
#include <sys/types.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* ABI_INCOMPATIBLE(CONSTANT_VALUE): STREAMS I_* ioctl command numbers are
 * synthetic polyfill constants on non-STREAMS platforms. */
/* ABI_INCOMPATIBLE(SYMBOL_LINKAGE): isastream redirects via #define macro to
 * posix_isastream. */
/** @brief Basic ioctl commands for STREAMS. */
#define I_PUSH 1
/** @brief Macro I_POP. */
#define I_POP 2
/** @brief Macro I_LOOK. */
#define I_LOOK 3
/** @brief Macro I_FLUSH. */
#define I_FLUSH 4
/** @brief Macro I_SRDOPT. */
#define I_SRDOPT 5
/** @brief Macro I_GRDOPT. */
#define I_GRDOPT 6
/** @brief Macro I_STR. */
#define I_STR 7
/** @brief Macro I_SETSIG. */
#define I_SETSIG 8
/** @brief Macro I_GETSIG. */
#define I_GETSIG 9
/** @brief Macro I_FIND. */
#define I_FIND 10
/** @brief Macro I_LINK. */
#define I_LINK 11
/** @brief Macro I_UNLINK. */
#define I_UNLINK 12

/**
 * @struct strbuf
 * @brief Buffer structure for STREAMS messages.
 */
struct strbuf {
  /** @brief Maximum buffer length. */
  int maxlen;
  /** @brief Length of data. */
  int len;
  /** @brief Pointer to buffer. */
  char *buf;
};

/** @brief Macro isastream. */
#define isastream posix_isastream

/**
 * @brief Determines if a file descriptor is associated with a STREAMS device.
 * @param fildes File descriptor.
 * @return 1 if STREAMS device, 0 if not, -1 on error.
 */
int posix_isastream(int fildes);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* STROPTS_H */
