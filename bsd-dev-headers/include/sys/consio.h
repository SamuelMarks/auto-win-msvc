/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/consio.h> */
#ifndef SYS_CONSIO_H
#define SYS_CONSIO_H

/**
 * @file consio.h
 * @brief FreeBSD console ioctl commands (<sys/consio.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/consio.h>`).
 */

/* clang-format off */
#include <sys/ioccom.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro VT_OPENQRY. */
#define VT_OPENQRY _IOR('v', 1, int)
/** @brief Macro VT_SETMODE. */
#define VT_SETMODE _IOW('v', 2, struct vt_mode)
/** @brief Macro VT_GETMODE. */
#define VT_GETMODE _IOR('v', 3, struct vt_mode)
/** @brief Macro VT_RELDISP. */
#define VT_RELDISP _IOW('v', 4, int)
/** @brief Macro VT_ACTIVATE. */
#define VT_ACTIVATE _IOW('v', 5, int)
/** @brief Macro VT_WAITACTIVE. */
#define VT_WAITACTIVE _IOW('v', 6, int)
/** @brief Macro VT_GETACTIVE. */
#define VT_GETACTIVE _IOR('v', 7, int)
/** @brief Macro VT_LOCKSWITCH. */
#define VT_LOCKSWITCH _IOW('v', 8, int)

/** @brief Type vt_mode. */
struct vt_mode {
  /** @brief Field mode. */
  char mode;
  /** @brief Field waitv. */
  char waitv;
  /** @brief Field relsig. */
  short relsig;
  /** @brief Field acqsig. */
  short acqsig;
  /** @brief Field frsig. */
  short frsig;
};

/** @brief Macro VT_AUTO. */
#define VT_AUTO 0
/** @brief Macro VT_PROCESS. */
#define VT_PROCESS 1
/** @brief Macro VT_ACKACQ. */
#define VT_ACKACQ 2

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_CONSIO_H */
