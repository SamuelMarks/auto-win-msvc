/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpc/rpcb_prot.h> */
#ifndef RPC_RPCB_PROT_H
#define RPC_RPCB_PROT_H

/**
 * @file rpcb_prot.h
 * @brief SunRPC rpcbind v3/v4 protocol (<rpc/rpcb_prot.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpc/rpcb_prot.h>`).
 */

/* clang-format off */
#include <rpc/types.h>
#include <rpc/xdr.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro RPCBPROG. */
#define RPCBPROG 100000UL
/** @brief Macro RPCBVERS. */
#define RPCBVERS 3UL
/** @brief Macro RPCBVERS4. */
#define RPCBVERS4 4UL
/** @brief Macro RPCBVERS_3. */
#define RPCBVERS_3 RPCBVERS
/** @brief Macro RPCBVERS_4. */
#define RPCBVERS_4 RPCBVERS4

/** @brief Macro RPCBPROC_NULL. */
#define RPCBPROC_NULL 0UL
/** @brief Macro RPCBPROC_SET. */
#define RPCBPROC_SET 1UL
/** @brief Macro RPCBPROC_UNSET. */
#define RPCBPROC_UNSET 2UL
/** @brief Macro RPCBPROC_GETADDR. */
#define RPCBPROC_GETADDR 3UL
/** @brief Macro RPCBPROC_DUMP. */
#define RPCBPROC_DUMP 4UL
/** @brief Macro RPCBPROC_CALLIT. */
#define RPCBPROC_CALLIT 5UL
/** @brief Macro RPCBPROC_BCAST. */
#define RPCBPROC_BCAST RPCBPROC_CALLIT
/** @brief Macro RPCBPROC_GETTIME. */
#define RPCBPROC_GETTIME 6UL
/** @brief Macro RPCBPROC_UADDR2TADDR. */
#define RPCBPROC_UADDR2TADDR 7UL
/** @brief Macro RPCBPROC_TADDR2UADDR. */
#define RPCBPROC_TADDR2UADDR 8UL
/** @brief Macro RPCBPROC_GETVERSADDR. */
#define RPCBPROC_GETVERSADDR 9UL
/** @brief Macro RPCBPROC_INDIRECT. */
#define RPCBPROC_INDIRECT 10UL
/** @brief Macro RPCBPROC_GETADDRLIST. */
#define RPCBPROC_GETADDRLIST 11UL
/** @brief Macro RPCBPROC_GETSTAT. */
#define RPCBPROC_GETSTAT 12UL

/** @brief Macro rpcb_highproc_2. */
#define rpcb_highproc_2 RPCBPROC_CALLIT
/** @brief Macro rpcb_highproc_3. */
#define rpcb_highproc_3 RPCBPROC_TADDR2UADDR
/** @brief Macro rpcb_highproc_4. */
#define rpcb_highproc_4 RPCBPROC_GETSTAT
/** @brief Macro RPCBSTAT_HIGHPROC. */
#define RPCBSTAT_HIGHPROC 13
/** @brief Macro RPCBVERS_STAT. */
#define RPCBVERS_STAT 3
/** @brief Macro RPCBVERS_4_STAT. */
#define RPCBVERS_4_STAT 2
/** @brief Macro RPCBVERS_3_STAT. */
#define RPCBVERS_3_STAT 1
/** @brief Macro RPCBVERS_2_STAT. */
#define RPCBVERS_2_STAT 0

#ifndef _PATH_RPCBINDSOCK
/** @brief Macro _PATH_RPCBINDSOCK. */
#define _PATH_RPCBINDSOCK "/var/run/rpcbind.sock"
#endif

/** @brief Type rpcb. */
struct rpcb {
  /** @brief Field r_prog. */
  rpcprog_t r_prog;
  /** @brief Field r_vers. */
  rpcvers_t r_vers;
  /** @brief Field r_netid. */
  char *r_netid;
  /** @brief Field r_addr. */
  char *r_addr;
  /** @brief Field r_owner. */
  char *r_owner;
};
/** @brief Typedef RPCB. */
typedef struct rpcb RPCB;
/** @brief Typedef rpcb. */
typedef struct rpcb rpcb;

/** @brief Type rpcblist. */
struct rpcblist {
  /** @brief Field rpcb_map. */
  RPCB rpcb_map;
  /** @brief Field rpcb_next. */
  struct rpcblist *rpcb_next;
};
/** @brief Typedef RPCBLIST. */
typedef struct rpcblist RPCBLIST;
/** @brief Typedef rpcblist. */
typedef struct rpcblist rpcblist;
/** @brief Typedef rpcblist_ptr. */
typedef struct rpcblist *rpcblist_ptr;

/** @brief Type rpcb_rmtcallargs. */
struct rpcb_rmtcallargs {
  /** @brief Field prog. */
  rpcprog_t prog;
  /** @brief Field vers. */
  rpcvers_t vers;
  /** @brief Field proc. */
  rpcproc_t proc;
  /** @brief Field arglen. */
  uint32_t arglen;
  /** @brief Field args_ptr. */
  caddr_t args_ptr;
  /** @brief Field xdr_args. */
  xdrproc_t xdr_args;
};
/** @brief Typedef rpcb_rmtcallargs. */
typedef struct rpcb_rmtcallargs rpcb_rmtcallargs;

/** @brief Type rpcb_rmtcallres. */
struct rpcb_rmtcallres {
  /** @brief Field addr_ptr. */
  char *addr_ptr;
  /** @brief Field resultslen. */
  uint32_t resultslen;
  /** @brief Field results_ptr. */
  caddr_t results_ptr;
  /** @brief Field xdr_results. */
  xdrproc_t xdr_results;
};
/** @brief Typedef rpcb_rmtcallres. */
typedef struct rpcb_rmtcallres rpcb_rmtcallres;

/** @brief Type rpcb_entry. */
struct rpcb_entry {
  /** @brief Field r_maddr. */
  char *r_maddr;
  /** @brief Field r_nc_netid. */
  char *r_nc_netid;
  /** @brief Field r_nc_semantics. */
  unsigned int r_nc_semantics;
  /** @brief Field r_nc_protofmly. */
  char *r_nc_protofmly;
  /** @brief Field r_nc_proto. */
  char *r_nc_proto;
};
/** @brief Typedef rpcb_entry. */
typedef struct rpcb_entry rpcb_entry;

/** @brief Type rpcb_entry_list. */
struct rpcb_entry_list {
  /** @brief Field rpcb_entry_map. */
  rpcb_entry rpcb_entry_map;
  /** @brief Field rpcb_entry_next. */
  struct rpcb_entry_list *rpcb_entry_next;
};
/** @brief Typedef rpcb_entry_list. */
typedef struct rpcb_entry_list rpcb_entry_list;
/** @brief Typedef rpcb_entry_list_ptr. */
typedef rpcb_entry_list *rpcb_entry_list_ptr;

/** @brief Type rpcbs_addrlist. */
struct rpcbs_addrlist {
  /** @brief Field prog. */
  rpcprog_t prog;
  /** @brief Field vers. */
  rpcvers_t vers;
  /** @brief Field success. */
  int success;
  /** @brief Field failure. */
  int failure;
  /** @brief Field netid. */
  char *netid;
  /** @brief Field next. */
  struct rpcbs_addrlist *next;
};
/** @brief Typedef rpcbs_addrlist. */
typedef struct rpcbs_addrlist rpcbs_addrlist;
/** @brief Typedef rpcbs_addrlist_ptr. */
typedef rpcbs_addrlist *rpcbs_addrlist_ptr;

/** @brief Type rpcbs_rmtcalllist. */
struct rpcbs_rmtcalllist {
  /** @brief Field prog. */
  rpcprog_t prog;
  /** @brief Field vers. */
  rpcvers_t vers;
  /** @brief Field proc. */
  rpcproc_t proc;
  /** @brief Field success. */
  int success;
  /** @brief Field failure. */
  int failure;
  /** @brief Field indirect. */
  int indirect;
  /** @brief Field netid. */
  char *netid;
  /** @brief Field next. */
  struct rpcbs_rmtcalllist *next;
};
/** @brief Typedef rpcbs_rmtcalllist. */
typedef struct rpcbs_rmtcalllist rpcbs_rmtcalllist;
/** @brief Typedef rpcbs_rmtcalllist_ptr. */
typedef rpcbs_rmtcalllist *rpcbs_rmtcalllist_ptr;

/** @brief Typedef rpcbs_proc. */
typedef int rpcbs_proc[RPCBSTAT_HIGHPROC];

/** @brief Type rpcb_stat. */
struct rpcb_stat {
  /** @brief Field info. */
  rpcbs_proc info;
  /** @brief Field setinfo. */
  int setinfo;
  /** @brief Field unsetinfo. */
  int unsetinfo;
  /** @brief Field addrinfo. */
  rpcbs_addrlist_ptr addrinfo;
  /** @brief Field rmtinfo. */
  rpcbs_rmtcalllist_ptr rmtinfo;
};
/** @brief Typedef rpcb_stat. */
typedef struct rpcb_stat rpcb_stat;
/** @brief Typedef rpcb_stat_byvers. */
typedef rpcb_stat rpcb_stat_byvers[RPCBVERS_STAT];

/**
 * @brief Function xdr_rpcb.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_rpcb(XDR *xdrs, RPCB *objp);
/**
 * @brief Function xdr_rpcblist_ptr.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_rpcblist_ptr(XDR *xdrs, rpcblist_ptr *objp);
/**
 * @brief Function xdr_rpcb_rmtcallargs.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_rpcb_rmtcallargs(XDR *xdrs, rpcb_rmtcallargs *objp);
/**
 * @brief Function xdr_rpcb_rmtcallres.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_rpcb_rmtcallres(XDR *xdrs, rpcb_rmtcallres *objp);
/**
 * @brief Function xdr_rpcb_entry_list_ptr.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_rpcb_entry_list_ptr(XDR *xdrs, rpcb_entry_list_ptr *objp);
/**
 * @brief Function xdr_rpcb_stat_byvers.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_rpcb_stat_byvers(XDR *xdrs, rpcb_stat_byvers objp);
/**
 * @brief Function xdr_netbuf.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_netbuf(XDR *xdrs, struct netbuf *objp);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPC_RPCB_PROT_H */
