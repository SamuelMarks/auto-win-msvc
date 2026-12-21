/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/disk.h> */
#ifndef SYS_DISK_H
#define SYS_DISK_H

/**
 * @file disk.h
 * @brief FreeBSD disk device ioctl commands (<sys/disk.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/disk.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <sys/ioccom.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro DIOCGSECTORSIZE. */
#define DIOCGSECTORSIZE _IOR('d', 128, unsigned int)
/** @brief Macro DIOCGMEDIASIZE. */
#define DIOCGMEDIASIZE _IOR('d', 129, off_t)
/** @brief Macro DIOCGFWSECTORS. */
#define DIOCGFWSECTORS _IOR('d', 130, unsigned int)
/** @brief Macro DIOCGFWHEADS. */
#define DIOCGFWHEADS _IOR('d', 131, unsigned int)
/** @brief Macro DIOCGFLUSH. */
#define DIOCGFLUSH _IO('d', 135)
/** @brief Macro DIOCGIDENT. */
#define DIOCGIDENT _IOR('d', 137, char[256])
/** @brief Macro DIOCGSTRIPESIZE. */
#define DIOCGSTRIPESIZE _IOR('d', 139, off_t)
/** @brief Macro DIOCGSTRIPEOFFSET. */
#define DIOCGSTRIPEOFFSET _IOR('d', 140, off_t)

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_DISK_H */
