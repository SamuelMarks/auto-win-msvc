/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpc/rpc_com.h> */
#ifndef RPC_COM_H
#define RPC_COM_H

/**
 * @file rpc_com.h
 * @brief SunRPC/TI-RPC internal helper declarations (<rpc/rpc_com.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpc/rpc_com.h>`).
 */

/* clang-format off */
#include <netconfig.h>
#include <rpc/rpc.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef RPC_MAXDATASIZE
/** @brief Macro RPC_MAXDATASIZE. */
#define RPC_MAXDATASIZE 9000
#endif

/** @brief Type __rpc_sockinfo. */
struct __rpc_sockinfo {
  /** @brief Field si_af. */
  int si_af;
  /** @brief Field si_proto. */
  int si_proto;
  /** @brief Field si_socktype. */
  int si_socktype;
  /** @brief Field si_alen. */
  int si_alen;
};

/**
 * @brief Create a socket file descriptor matching a netconfig entry.
 * @return Resulting status or value.
 * @param nconf Parameter nconf.
 */
int __rpc_nconf2fd(const struct netconfig *nconf);
/**
 * @brief Populate socket family/type/protocol info from a netconfig entry.
 * @return Resulting status or value.
 * @param nconf Parameter nconf.
 * @param sip Parameter sip.
 */
int __rpc_nconf2sockinfo(const struct netconfig *nconf,
                         struct __rpc_sockinfo *sip);
/**
 * @brief Convert universal address string to netbuf for address family af.
 * @param af Parameter af.
 * @return Resulting status or value.
 * @param uaddr Parameter uaddr.
 */
struct netbuf *__rpc_uaddr2taddr_af(int af, const char *uaddr);
/**
 * @brief Convert netbuf to universal address string for address family af.
 * @param af Parameter af.
 * @return Resulting status or value.
 * @param nbuf Parameter nbuf.
 */
char *__rpc_taddr2uaddr_af(int af, const struct netbuf *nbuf);
/** @brief Broadcast RPC call with explicit initial and maximum wait timeouts.
 * @param prog Parameter prog.
 * @param vers Parameter vers.
 * @param proc Parameter proc.
 * @param xargs Parameter xargs.
 * @param argsp Parameter argsp.
 * @param xresults Parameter xresults.
 * @param resultsp Parameter resultsp.
 * @param eachresult Parameter eachresult.
 * @param inittime Parameter inittime.
 * @param waittime Parameter waittime.
 * @param nettype Parameter nettype.
 * @return Resulting status or value.
 */
enum clnt_stat rpc_broadcast_exp(rpcprog_t prog, rpcvers_t vers, rpcproc_t proc,
                                 xdrproc_t xargs, caddr_t argsp,
                                 xdrproc_t xresults, caddr_t resultsp,
                                 resultproc_t eachresult, int inittime,
                                 int waittime, const char *nettype);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPC_COM_H */
