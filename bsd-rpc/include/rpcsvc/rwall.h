/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpcsvc/rwall.h> */
#ifndef RPCSVC_RWALL_H
#define RPCSVC_RWALL_H

/**
 * @file rwall.h
 * @brief Remote wall RPC protocol (<rpcsvc/rwall.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpcsvc/rwall.h>`).
 */

/* clang-format off */
#include <rpc/rpc.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro WALLPROG. */
#define WALLPROG 100008UL
/** @brief Macro WALLVERS. */
#define WALLVERS 1UL
/** @brief Macro WALLPROC_WALL. */
#define WALLPROC_WALL 2UL

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPCSVC_RWALL_H */
