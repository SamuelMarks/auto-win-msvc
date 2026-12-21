/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/conf.h> */
#ifndef BSD_SYS_CONF_H
#define BSD_SYS_CONF_H

/**
 * @file conf.h
 * @brief BSD <sys/conf.h> device flag constants polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/conf.h>`).
 */

/* clang-format off */
#include <sys/types.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro D_TAPE. */
#define D_TAPE 0x0001
/** @brief Macro D_DISK. */
#define D_DISK 0x0002
/** @brief Macro D_TTY. */
#define D_TTY 0x0004
/** @brief Macro D_MEM. */
#define D_MEM 0x0008

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_SYS_CONF_H */
