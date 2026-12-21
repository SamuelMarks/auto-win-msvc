/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpc/rpcent.h> */
#ifndef RPC_RPCENT_H
#define RPC_RPCENT_H

/**
 * @file rpcent.h
 * @brief SunRPC program number database (<rpc/rpcent.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpc/rpcent.h>`).
 */

/* clang-format off */
#if defined(__APPLE__)
#include <netdb.h>
#elif defined(__GLIBC__) && defined(__has_include)
#if __has_include(<rpc/netdb.h>)
#include <rpc/netdb.h>
#endif
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(__APPLE__) && !defined(_RPC_NETDB_H)
/** @brief Type rpcent. */
struct rpcent {
  /** @brief Field r_name. */
  char *r_name;
  /** @brief Field r_aliases. */
  char **r_aliases;
  /** @brief Field r_number. */
  int r_number;
};

/**
 * @brief Function getrpcbyname.
 * @param rpc_name Parameter rpc_name.
 * @return Resulting status or value.
 */
struct rpcent *getrpcbyname(const char *rpc_name);
/**
 * @brief Function getrpcbynumber.
 * @param number Parameter number.
 * @return Resulting status or value.
 */
struct rpcent *getrpcbynumber(int number);
/**
 * @brief Function getrpcent.
 * @return Resulting status or value.
 */
struct rpcent *getrpcent(void);
/**
 * @brief Function setrpcent.
 * @param stayopen Parameter stayopen.
 */
void setrpcent(int stayopen);
/**
 * @brief Function endrpcent.
 */
void endrpcent(void);
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPC_RPCENT_H */
