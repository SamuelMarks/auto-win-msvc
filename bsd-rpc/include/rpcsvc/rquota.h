/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpcsvc/rquota.h> */
#ifndef RPCSVC_RQUOTA_H
#define RPCSVC_RQUOTA_H

/**
 * @file rquota.h
 * @brief Remote quota RPC protocol (<rpcsvc/rquota.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpcsvc/rquota.h>`).
 */

/* clang-format off */
#include <rpc/rpc.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro RQUOTAPROG. */
#define RQUOTAPROG 100011UL
/** @brief Macro RQUOTAVERS. */
#define RQUOTAVERS 1UL
/** @brief Macro EXT_RQUOTAVERS. */
#define EXT_RQUOTAVERS 2UL
/** @brief Macro RQUOTAPROC_GETQUOTA. */
#define RQUOTAPROC_GETQUOTA 1UL
/** @brief Macro RQUOTAPROC_GETACTIVEQUOTA. */
#define RQUOTAPROC_GETACTIVEQUOTA 2UL

/** @brief Type getquota_args. */
struct getquota_args {
  /** @brief Field gqa_pathp. */
  char *gqa_pathp;
  /** @brief Field gqa_uid. */
  int gqa_uid;
};

/** @brief Type ext_getquota_args. */
struct ext_getquota_args {
  /** @brief Field gqa_pathp. */
  char *gqa_pathp;
  /** @brief Field gqa_type. */
  int gqa_type;
  /** @brief Field gqa_id. */
  int gqa_id;
};

/** @brief Type rquota. */
struct rquota {
  /** @brief Field rq_bsize. */
  int rq_bsize;
  /** @brief Field rq_active. */
  bool_t rq_active;
  /** @brief Field rq_bhardlimit. */
  u_int rq_bhardlimit;
  /** @brief Field rq_bsoftlimit. */
  u_int rq_bsoftlimit;
  /** @brief Field rq_curblocks. */
  u_int rq_curblocks;
  /** @brief Field rq_fhardlimit. */
  u_int rq_fhardlimit;
  /** @brief Field rq_fsoftlimit. */
  u_int rq_fsoftlimit;
  /** @brief Field rq_curfiles. */
  u_int rq_curfiles;
  /** @brief Field rq_btimeleft. */
  u_int rq_btimeleft;
  /** @brief Field rq_ftimeleft. */
  u_int rq_ftimeleft;
};

/** @brief Enumeration gqr_status. */
enum gqr_status { /** @brief Enumerator Q_OK. */ Q_OK = 1,
                  /** @brief Enumerator Q_NOQUOTA. */ Q_NOQUOTA = 2,
                  /** @brief Enumerator Q_EPERM. */ Q_EPERM = 3 };

/** @brief Type getquota_rslt. */
struct getquota_rslt {
  /** @brief Field status. */
  enum gqr_status status;
  union {
    /** @brief Field gqr_rquota. */
    struct rquota gqr_rquota;
  } getquota_rslt_u; /**< Field getquota_rslt_u. */
};

/**
 * @brief Function xdr_getquota_args.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_getquota_args(XDR *xdrs, struct getquota_args *objp);
/**
 * @brief Function xdr_ext_getquota_args.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_ext_getquota_args(XDR *xdrs, struct ext_getquota_args *objp);
/**
 * @brief Function xdr_getquota_rslt.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_getquota_rslt(XDR *xdrs, struct getquota_rslt *objp);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPCSVC_RQUOTA_H */
