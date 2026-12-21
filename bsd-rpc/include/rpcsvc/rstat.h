/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpcsvc/rstat.h> */
#ifndef RPCSVC_RSTAT_H
#define RPCSVC_RSTAT_H

/**
 * @file rstat.h
 * @brief Remote statistics RPC protocol (<rpcsvc/rstat.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpcsvc/rstat.h>`).
 */

/* clang-format off */
#include <rpc/rpc.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro RSTATPROG. */
#define RSTATPROG 100001UL
/** @brief Macro RSTATVERS_TIME. */
#define RSTATVERS_TIME 3UL
/** @brief Macro RSTATPROC_STATS. */
#define RSTATPROC_STATS 1UL

/** @brief Type rstat_timeval. */
struct rstat_timeval {
  /** @brief Field tv_sec. */
  u_int tv_sec;
  /** @brief Field tv_usec. */
  u_int tv_usec;
};

/** @brief Type statstime. */
struct statstime {
  /** @brief Field cp_time. */
  int cp_time[4];
  /** @brief Field dk_xfer. */
  int dk_xfer[4];
  /** @brief Field v_pgpgin. */
  u_int v_pgpgin;
  /** @brief Field v_pgpgout. */
  u_int v_pgpgout;
  /** @brief Field v_pswpin. */
  u_int v_pswpin;
  /** @brief Field v_pswpout. */
  u_int v_pswpout;
  /** @brief Field v_intr. */
  u_int v_intr;
  /** @brief Field if_ipackets. */
  int if_ipackets;
  /** @brief Field if_ierrors. */
  int if_ierrors;
  /** @brief Field if_oerrors. */
  int if_oerrors;
  /** @brief Field if_collisions. */
  int if_collisions;
  /** @brief Field v_swtch. */
  u_int v_swtch;
  /** @brief Field avenrun. */
  int avenrun[3];
  /** @brief Field boottime. */
  struct rstat_timeval boottime;
  /** @brief Field curtime. */
  struct rstat_timeval curtime;
  /** @brief Field if_opackets. */
  int if_opackets;
};

/** @brief Typedef statstime. */
typedef struct statstime statstime;
#ifndef FSCALE
/** @brief Macro FSCALE. */
#define FSCALE (1 << 8)
#endif

/**
 * @brief Function xdr_statstime.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_statstime(XDR *xdrs, struct statstime *objp);
/**
 * @brief Function rstat.
 * @param host Parameter host.
 * @param statp Parameter statp.
 * @return Resulting status or value.
 */
int rstat(const char *host, struct statstime *statp);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPCSVC_RSTAT_H */
