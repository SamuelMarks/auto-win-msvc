/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpc/rpc.h> */
#ifndef RPC_RPC_H
#define RPC_RPC_H

/**
 * @file rpc.h
 * @brief Top-level SunRPC header (<rpc/rpc.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpc/rpc.h>`).
 */

/* clang-format off */
#include <rpc/types.h>
#include <netinet/in.h>
#include <rpc/xdr.h>
#include <rpc/auth.h>
#include <rpc/clnt.h>
#include <rpc/pmap_clnt.h>
#include <rpc/pmap_prot.h>
#include <rpc/rpcb_prot.h>
#include <rpc/rpcent.h>
/* clang-format on */

#ifndef RPC_TLIERROR
/** @brief Macro RPC_TLIERROR. */
#define RPC_TLIERROR ((enum clnt_stat)20)
#endif
#ifndef RPC_N2AXLATEFAILURE
/** @brief Macro RPC_N2AXLATEFAILURE. */
#define RPC_N2AXLATEFAILURE ((enum clnt_stat)22)
#endif
#ifndef RPC_RPCBFAILURE
/** @brief Macro RPC_RPCBFAILURE. */
#define RPC_RPCBFAILURE RPC_PMAPFAILURE
#endif
#ifndef CLSET_FD_CLOSE
/** @brief Macro CLSET_FD_CLOSE. */
#define CLSET_FD_CLOSE 8
#endif
#ifndef CLSET_FD_NCLOSE
/** @brief Macro CLSET_FD_NCLOSE. */
#define CLSET_FD_NCLOSE 9
#endif
#ifndef CLSET_VERS
/** @brief Macro CLSET_VERS. */
#define CLSET_VERS 10
#endif
#ifndef xdr_pmaplist_ptr
/** @brief Macro xdr_pmaplist_ptr. */
#define xdr_pmaplist_ptr xdr_pmaplist
#endif

#ifdef __cplusplus
extern "C" {
#endif

struct netconfig;
struct netbuf;

/**
 * @brief Convert transport-specific address to universal address string.
 * @param nconf Parameter nconf.
 * @param nbuf Parameter nbuf.
 * @return Resulting status or value.
 */
char *taddr2uaddr(const struct netconfig *nconf, const struct netbuf *nbuf);
/**
 * @brief Convert universal address string to transport-specific address.
 * @param nconf Parameter nconf.
 * @param uaddr Parameter uaddr.
 * @return Resulting status or value.
 */
struct netbuf *uaddr2taddr(const struct netconfig *nconf, const char *uaddr);
/**
 * @brief Broadcast an RPC call to all network transports of the given type.
 * @param prog Parameter prog.
 * @param vers Parameter vers.
 * @param proc Parameter proc.
 * @param xargs Parameter xargs.
 * @param argsp Parameter argsp.
 * @param xresults Parameter xresults.
 * @param resultsp Parameter resultsp.
 * @param eachresult Parameter eachresult.
 * @param nettype Parameter nettype.
 * @return Resulting status or value.
 */
enum clnt_stat rpc_broadcast(rpcprog_t prog, rpcvers_t vers, rpcproc_t proc,
                             xdrproc_t xargs, caddr_t argsp, xdrproc_t xresults,
                             caddr_t resultsp, resultproc_t eachresult,
                             const char *nettype);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPC_RPC_H */
