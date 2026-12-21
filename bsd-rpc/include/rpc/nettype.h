/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpc/nettype.h> */
#ifndef RPC_NETTYPE_H
#define RPC_NETTYPE_H

/**
 * @file nettype.h
 * @brief TI-RPC network type helpers (<rpc/nettype.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpc/nettype.h>`).
 */

/* clang-format off */
#include <netconfig.h>
#include <rpc/rpc.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro _RPC_NONE. */
#define _RPC_NONE 0
/** @brief Macro _RPC_NETPATH. */
#define _RPC_NETPATH 1
/** @brief Macro _RPC_VISIBLE. */
#define _RPC_VISIBLE 2
/** @brief Macro _RPC_CIRCUIT_V. */
#define _RPC_CIRCUIT_V 3
/** @brief Macro _RPC_DATAGRAM_V. */
#define _RPC_DATAGRAM_V 4
/** @brief Macro _RPC_CIRCUIT_N. */
#define _RPC_CIRCUIT_N 5
/** @brief Macro _RPC_DATAGRAM_N. */
#define _RPC_DATAGRAM_N 6
/** @brief Macro _RPC_TCP. */
#define _RPC_TCP 7
/** @brief Macro _RPC_UDP. */
#define _RPC_UDP 8

/**
 * @brief Open network type configuration iteration handle.
 * @return Resulting status or value.
 * @param nettype Parameter nettype.
 */
void *__rpc_setconf(const char *nettype);
/**
 * @brief Close network type configuration iteration handle.
 * @param vhandle Parameter vhandle.
 */
void __rpc_endconf(void *vhandle);
/**
 * @brief Retrieve next matching netconfig entry for nettype handle.
 * @return Resulting status or value.
 * @param vhandle Parameter vhandle.
 */
struct netconfig *__rpc_getconf(void *vhandle);
/**
 * @brief Retrieve preferred IPv4/IPv6 netconfig entry for nettype.
 * @return Resulting status or value.
 * @param nettype Parameter nettype.
 */
struct netconfig *__rpc_getconfip(const char *nettype);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPC_NETTYPE_H */
