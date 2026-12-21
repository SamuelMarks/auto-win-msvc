/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpcsvc/rnusers.h> */
#ifndef RPCSVC_RNUSERS_H
#define RPCSVC_RNUSERS_H

/**
 * @file rnusers.h
 * @brief Remote users RPC protocol (<rpcsvc/rnusers.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpcsvc/rnusers.h>`).
 */

/* clang-format off */
#include <rpc/rpc.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro RUSERSPROG. */
#define RUSERSPROG 100002UL
/** @brief Macro RUSERSVERS_IDLE. */
#define RUSERSVERS_IDLE 2UL
/** @brief Macro RUSERSVERS_3. */
#define RUSERSVERS_3 3UL
/** @brief Macro RUSERSPROC_NAMES. */
#define RUSERSPROC_NAMES 1UL
/** @brief Macro RUSERSPROC_ALLNAMES. */
#define RUSERSPROC_ALLNAMES 2UL
/** @brief Macro MAXUSERS. */
#define MAXUSERS 100

#ifdef ut_time
#undef ut_time
#endif
/** @brief Type ru_utmp. */
struct ru_utmp {
  /** @brief Field ut_line. */
  char ut_line[8];
  /** @brief Field ut_name. */
  char ut_name[8];
  /** @brief Field ut_host. */
  char ut_host[16];
  /** @brief Field ut_time. */
  int ut_time;
};

/** @brief Type utmpidle. */
struct utmpidle {
  /** @brief Field ui_utmp. */
  struct ru_utmp ui_utmp;
  /** @brief Field ui_idle. */
  u_int ui_idle;
};
/** @brief Typedef utmpidle. */
typedef struct utmpidle utmpidle;

/** @brief Type rusers_utmp. */
struct rusers_utmp {
  /** @brief Field ut_user. */
  char *ut_user;
  /** @brief Field ut_line. */
  char *ut_line;
  /** @brief Field ut_host. */
  char *ut_host;
  /** @brief Field ut_type. */
  int ut_type;
  /** @brief Field ut_time. */
  int ut_time;
  /** @brief Field ut_idle. */
  u_int ut_idle;
};
/** @brief Typedef rusers_utmp. */
typedef struct rusers_utmp rusers_utmp;

/** @brief Type utmp_array. */
struct utmp_array {
  /** @brief Field utmp_array_len. */
  u_int utmp_array_len;
  /** @brief Field utmp_array_val. */
  rusers_utmp *utmp_array_val;
};
/** @brief Typedef utmp_array. */
typedef struct utmp_array utmp_array;

/** @brief Type utmpidlearr. */
struct utmpidlearr {
  /** @brief Field uia_arr. */
  struct utmpidle **uia_arr;
  /** @brief Field uia_cnt. */
  int uia_cnt;
  /** @brief Field utmpidlearr_len. */
  u_int utmpidlearr_len;
  /** @brief Field utmpidlearr_val. */
  utmpidle *utmpidlearr_val;
};
/** @brief Typedef utmpidlearr. */
typedef struct utmpidlearr utmpidlearr;

/**
 * @brief Function xdr_utmpidlearr.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_utmpidlearr(XDR *xdrs, struct utmpidlearr *objp);
/**
 * @brief Function xdr_utmp_array.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_utmp_array(XDR *xdrs, struct utmp_array *objp);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPCSVC_RNUSERS_H */
