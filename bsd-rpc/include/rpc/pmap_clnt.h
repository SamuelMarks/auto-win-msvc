/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpc/pmap_clnt.h> */
#ifndef RPC_PMAP_CLNT_H
#define RPC_PMAP_CLNT_H

/**
 * @file pmap_clnt.h
 * @brief SunRPC portmapper client (<rpc/pmap_clnt.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpc/pmap_clnt.h>`).
 */

/* clang-format off */
#include <rpc/types.h>
#include <rpc/xdr.h>
#include <rpc/clnt.h>
#include <rpc/pmap_prot.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Typedef resultproc_t. */
typedef bool_t (*resultproc_t)(caddr_t, struct sockaddr_in *);
/** @brief Typedef clnt_broadcast_resultproc_t. */
typedef resultproc_t clnt_broadcast_resultproc_t;

/**
 * @brief Function pmap_set.
 * @param program Parameter program.
 * @param version Parameter version.
 * @param protocol Parameter protocol.
 * @param port Parameter port.
 * @return Resulting status or value.
 */
bool_t pmap_set(u_long program, u_long version, int protocol, u_short port);
/**
 * @brief Function pmap_unset.
 * @param program Parameter program.
 * @param version Parameter version.
 * @return Resulting status or value.
 */
bool_t pmap_unset(u_long program, u_long version);
/**
 * @brief Function pmap_getmaps.
 * @param address Parameter address.
 * @return Resulting status or value.
 */
struct pmaplist *pmap_getmaps(struct sockaddr_in *address);
/**
 * @brief Function pmap_getport.
 * @param address Parameter address.
 * @param program Parameter program.
 * @param version Parameter version.
 * @param protocol Parameter protocol.
 * @return Resulting status or value.
 */
u_short pmap_getport(struct sockaddr_in *address, u_long program,
                     u_long version, u_int protocol);
/**
 * @brief Function clnt_broadcast.
 * @param prog Parameter prog.
 * @param vers Parameter vers.
 * @param proc Parameter proc.
 * @param xargs Parameter xargs.
 * @param argsp Parameter argsp.
 * @param xresults Parameter xresults.
 * @param resultsp Parameter resultsp.
 * @param eachresult Parameter eachresult.
 * @return Resulting status or value.
 */
enum clnt_stat clnt_broadcast(u_long prog, u_long vers, u_long proc,
                              xdrproc_t xargs, void *argsp, xdrproc_t xresults,
                              void *resultsp, resultproc_t eachresult);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPC_PMAP_CLNT_H */
