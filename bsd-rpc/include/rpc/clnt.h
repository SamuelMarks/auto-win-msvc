/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpc/clnt.h> */
#ifndef RPC_CLNT_H
#define RPC_CLNT_H

/**
 * @file clnt.h
 * @brief SunRPC client interface (<rpc/clnt.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpc/clnt.h>`).
 */

/* clang-format off */
#include <rpc/types.h>
#include <rpc/xdr.h>
#include <rpc/auth.h>
#include <sys/socket.h>
#include <netinet/in.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* ABI_INCOMPATIBLE(LLP64_WIDTH): clntudp_create and clnttcp_create take u_long
 * program/version arguments (32-bit on Win64 LLP64 vs 64-bit on LP64 FreeBSD).
 */
/* ABI_INCOMPATIBLE(SYMBOL_LINKAGE): clnt_call, clnt_freeres, clnt_destroy,
 * clnt_control, and clnt_geterr dispatch via vtable preprocessor macros. */
/** @brief Macro CLSET_TIMEOUT. */
#define CLSET_TIMEOUT 1
/** @brief Macro CLGET_TIMEOUT. */
#define CLGET_TIMEOUT 2
/** @brief Macro CLGET_SERVER_ADDR. */
#define CLGET_SERVER_ADDR 3
/** @brief Macro CLGET_FD. */
#define CLGET_FD 6
/** @brief Macro CLGET_SVC_ADDR. */
#define CLGET_SVC_ADDR 7
/** @brief Macro CLSET_FD_CLOSE. */
#define CLSET_FD_CLOSE 8
/** @brief Macro CLSET_FD_NCLOSE. */
#define CLSET_FD_NCLOSE 9

/** @brief Enumeration clnt_stat. */
enum clnt_stat {
  /** @brief Enumerator RPC_SUCCESS. */ RPC_SUCCESS = 0,
  /** @brief Enumerator RPC_CANTENCODEARGS. */ RPC_CANTENCODEARGS = 1,
  /** @brief Enumerator RPC_CANTDECODERES. */ RPC_CANTDECODERES = 2,
  /** @brief Enumerator RPC_CANTSEND. */ RPC_CANTSEND = 3,
  /** @brief Enumerator RPC_CANTRECV. */ RPC_CANTRECV = 4,
  /** @brief Enumerator RPC_TIMEDOUT. */ RPC_TIMEDOUT = 5,
  /** @brief Enumerator RPC_VERSMISMATCH. */ RPC_VERSMISMATCH = 6,
  /** @brief Enumerator RPC_AUTHERROR. */ RPC_AUTHERROR = 7,
  /** @brief Enumerator RPC_PROGUNAVAIL. */ RPC_PROGUNAVAIL = 8,
  /** @brief Enumerator RPC_PROGVERSMISMATCH. */ RPC_PROGVERSMISMATCH = 9,
  /** @brief Enumerator RPC_PROCUNAVAIL. */ RPC_PROCUNAVAIL = 10,
  /** @brief Enumerator RPC_CANTDECODEARGS. */ RPC_CANTDECODEARGS = 11,
  /** @brief Enumerator RPC_SYSTEMERROR. */ RPC_SYSTEMERROR = 12,
  /** @brief Enumerator RPC_UNKNOWNHOST. */ RPC_UNKNOWNHOST = 13,
  /** @brief Enumerator RPC_PMAPFAILURE. */ RPC_PMAPFAILURE = 14,
  /** @brief Enumerator RPC_PROGNOTREGISTERED. */ RPC_PROGNOTREGISTERED = 15,
  /** @brief Enumerator RPC_FAILED. */ RPC_FAILED = 16,
  /** @brief Enumerator RPC_UNKNOWNPROTO. */ RPC_UNKNOWNPROTO = 17
};

/** @brief Macro RPC_ANYSOCK. */
#define RPC_ANYSOCK -1
/** @brief Macro RPC_ANYFD. */
#define RPC_ANYFD RPC_ANYSOCK

/** @brief Type rpc_err. */
struct rpc_err {
  /** @brief Field re_status. */
  enum clnt_stat re_status;
  /** @brief Field re_errno. */
  int re_errno;
  struct {
    /** @brief Field low. */
    rpcvers_t low;
    /** @brief Field high. */
    rpcvers_t high;
  } re_vers; /**< Field re_vers. */
};

struct netconfig;
struct netbuf;

/** @brief Type rpc_createerr. */
struct rpc_createerr {
  /** @brief Field cf_stat. */
  enum clnt_stat cf_stat;
  struct rpc_err cf_error; /**< Field cf_error. */
};
/** @brief Variable rpc_createerr. */
extern struct rpc_createerr rpc_createerr;

/** @brief Typedef CLIENT. */
typedef struct __rpc_client CLIENT;

/** @brief Type clnt_ops. */
struct clnt_ops {
  /** @brief Field cl_call. */
  enum clnt_stat (*cl_call)(CLIENT *, rpcproc_t, xdrproc_t, void *, xdrproc_t,
                            void *, struct timeval);
  /** @brief Field cl_abort. */
  void (*cl_abort)(CLIENT *);
  /** @brief Field cl_geterr. */
  void (*cl_geterr)(CLIENT *, struct rpc_err *);
  /** @brief Field cl_freeres. */
  bool_t (*cl_freeres)(CLIENT *, xdrproc_t, void *);
  /** @brief Field cl_destroy. */
  void (*cl_destroy)(CLIENT *);
  /** @brief Field cl_control. */
  bool_t (*cl_control)(CLIENT *, u_int, void *);
};

/** @brief Type __rpc_client. */
struct __rpc_client {
  /** @brief Field cl_auth. */
  AUTH *cl_auth;
  /** @brief Field cl_ops. */
  const struct clnt_ops *cl_ops;
  /** @brief Field cl_private. */
  void *cl_private;
  /** @brief Field cl_netid. */
  char *cl_netid;
  /** @brief Field cl_tp. */
  char *cl_tp;
};

/** @brief Macro CLSET_TIMEOUT. */
#define CLSET_TIMEOUT 1
/** @brief Macro CLGET_TIMEOUT. */
#define CLGET_TIMEOUT 2
/** @brief Macro CLSET_RETRY_TIMEOUT. */
#define CLSET_RETRY_TIMEOUT 4
/** @brief Macro CLGET_RETRY_TIMEOUT. */
#define CLGET_RETRY_TIMEOUT 5

/** @brief Macro NULLPROC. */
#define NULLPROC ((rpcproc_t)0)

/**
 * @brief Function clnt_create.
 * @param hostname Parameter hostname.
 * @param prog Parameter prog.
 * @param vers Parameter vers.
 * @param proto Parameter proto.
 * @return Resulting status or value.
 */
CLIENT *clnt_create(const char *hostname, rpcprog_t prog, rpcvers_t vers,
                    const char *proto);
/**
 * @brief Function clnt_tp_create.
 * @param hostname Parameter hostname.
 * @param prog Parameter prog.
 * @param vers Parameter vers.
 * @param nconf Parameter nconf.
 * @return Resulting status or value.
 */
CLIENT *clnt_tp_create(const char *hostname, rpcprog_t prog, rpcvers_t vers,
                       const struct netconfig *nconf);
/**
 * @brief Function clnt_tli_create.
 * @param fd Parameter fd.
 * @param nconf Parameter nconf.
 * @param bindaddr Parameter bindaddr.
 * @param prog Parameter prog.
 * @param vers Parameter vers.
 * @param sendsz Parameter sendsz.
 * @param recvsz Parameter recvsz.
 * @return Resulting status or value.
 */
CLIENT *clnt_tli_create(int fd, const struct netconfig *nconf,
                        struct netbuf *bindaddr, rpcprog_t prog, rpcvers_t vers,
                        u_int sendsz, u_int recvsz);
/**
 * @brief Function clnt_vc_create.
 * @param fd Parameter fd.
 * @param raddr Parameter raddr.
 * @param prog Parameter prog.
 * @param vers Parameter vers.
 * @param sendsz Parameter sendsz.
 * @param recvsz Parameter recvsz.
 * @return Resulting status or value.
 */
CLIENT *clnt_vc_create(int fd, const struct netbuf *raddr, rpcprog_t prog,
                       rpcvers_t vers, u_int sendsz, u_int recvsz);
/**
 * @brief Function clnt_dg_create.
 * @param fd Parameter fd.
 * @param svcaddr Parameter svcaddr.
 * @param program Parameter program.
 * @param version Parameter version.
 * @param sendsz Parameter sendsz.
 * @param recvsz Parameter recvsz.
 * @return Resulting status or value.
 */
CLIENT *clnt_dg_create(int fd, const struct netbuf *svcaddr, rpcprog_t program,
                       rpcvers_t version, u_int sendsz, u_int recvsz);
/**
 * @brief Function clnt_raw_create.
 * @param prog Parameter prog.
 * @param vers Parameter vers.
 * @return Resulting status or value.
 */
CLIENT *clnt_raw_create(rpcprog_t prog, rpcvers_t vers);
/**
 * @brief Function rpcb_unset.
 * @param program Parameter program.
 * @param version Parameter version.
 * @param nconf Parameter nconf.
 * @return Resulting status or value.
 */
bool_t rpcb_unset(rpcprog_t program, rpcvers_t version,
                  const struct netconfig *nconf);
/**
 * @brief Function rpcb_getaddr.
 * @param program Parameter program.
 * @param version Parameter version.
 * @param nconf Parameter nconf.
 * @param address Parameter address.
 * @param host Parameter host.
 * @return Resulting status or value.
 */
bool_t rpcb_getaddr(const rpcprog_t program, const rpcvers_t version,
                    const struct netconfig *nconf, struct netbuf *address,
                    const char *host);
/**
 * @brief Function clntudp_create.
 * @param raddr Parameter raddr.
 * @param program Parameter program.
 * @param version Parameter version.
 * @param wait Parameter wait.
 * @param sockp Parameter sockp.
 * @return Resulting status or value.
 */
CLIENT *clntudp_create(struct sockaddr_in *raddr, u_long program,
                       u_long version, struct timeval wait, int *sockp);
/**
 * @brief Function clnttcp_create.
 * @param raddr Parameter raddr.
 * @param prog Parameter prog.
 * @param vers Parameter vers.
 * @param sockp Parameter sockp.
 * @param sendsz Parameter sendsz.
 * @param recvsz Parameter recvsz.
 * @return Resulting status or value.
 */
CLIENT *clnttcp_create(struct sockaddr_in *raddr, u_long prog, u_long vers,
                       int *sockp, u_int sendsz, u_int recvsz);
/**
 * @brief Function clnt_pcreateerror.
 * @param s Parameter s.
 */
void clnt_pcreateerror(const char *s);
/**
 * @brief Function clnt_spcreateerror.
 * @param s Parameter s.
 * @return Resulting status or value.
 */
char *clnt_spcreateerror(const char *s);
/**
 * @brief Function clnt_perrno.
 * @param num Parameter num.
 */
void clnt_perrno(enum clnt_stat num);
/**
 * @brief Function clnt_perror.
 * @param rpch Parameter rpch.
 * @param s Parameter s.
 */
void clnt_perror(CLIENT *rpch, const char *s);
/**
 * @brief Function clnt_sperror.
 * @param rpch Parameter rpch.
 * @param s Parameter s.
 * @return Resulting status or value.
 */
char *clnt_sperror(CLIENT *rpch, const char *s);
/**
 * @brief Function clnt_sperrno.
 * @param stat Parameter stat.
 * @return Resulting status or value.
 */
char *clnt_sperrno(enum clnt_stat stat);
/**
 * @brief Function callrpc.
 * @param host Parameter host.
 * @param prognum Parameter prognum.
 * @param versnum Parameter versnum.
 * @param procnum Parameter procnum.
 * @param inproc Parameter inproc.
 * @param in Parameter in.
 * @param outproc Parameter outproc.
 * @param out Parameter out.
 * @return Resulting status or value.
 */
int callrpc(const char *host, int prognum, int versnum, int procnum,
            xdrproc_t inproc, void *in, xdrproc_t outproc, void *out);

/**
 * @brief Macro clnt_call.
 * @param rh Macro parameter rh.
 * @param proc Macro parameter proc.
 * @param xargs Macro parameter xargs.
 * @param argsp Macro parameter argsp.
 * @param xres Macro parameter xres.
 * @param resp Macro parameter resp.
 * @param secs Macro parameter secs.
 */
#define clnt_call(rh, proc, xargs, argsp, xres, resp, secs)                    \
  ((*(rh)->cl_ops->cl_call)(rh, proc, xargs, argsp, xres, resp, secs))
/**
 * @brief Macro clnt_freeres.
 * @param rh Macro parameter rh.
 * @param xres Macro parameter xres.
 * @param resp Macro parameter resp.
 */
#define clnt_freeres(rh, xres, resp)                                           \
  ((*(rh)->cl_ops->cl_freeres)(rh, xres, resp))
/**
 * @brief Macro clnt_destroy.
 * @param rh Macro parameter rh.
 */
#define clnt_destroy(rh) ((*(rh)->cl_ops->cl_destroy)(rh))
/**
 * @brief Macro clnt_control.
 * @param cl Macro parameter cl.
 * @param rq Macro parameter rq.
 * @param in Macro parameter in.
 */
#define clnt_control(cl, rq, in) ((*(cl)->cl_ops->cl_control)(cl, rq, in))
/**
 * @brief Macro clnt_geterr.
 * @param rh Macro parameter rh.
 * @param errp Macro parameter errp.
 */
#define clnt_geterr(rh, errp) ((*(rh)->cl_ops->cl_geterr)(rh, errp))
/** @brief Macro CLNT_CALL. */
#define CLNT_CALL clnt_call
/** @brief Macro CLNT_FREERES. */
#define CLNT_FREERES clnt_freeres
/** @brief Macro CLNT_DESTROY. */
#define CLNT_DESTROY clnt_destroy
/** @brief Macro CLNT_CONTROL. */
#define CLNT_CONTROL clnt_control
/** @brief Macro CLNT_GETERR. */
#define CLNT_GETERR clnt_geterr

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPC_CLNT_H */
