/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpcsvc/yp_prot.h> */
#ifndef RPCSVC_YP_PROT_H
#define RPCSVC_YP_PROT_H

/**
 * @file yp_prot.h
 * @brief NIS/YP protocol definitions (<rpcsvc/yp_prot.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpcsvc/yp_prot.h>`).
 */

/* clang-format off */
#include <rpc/rpc.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro YPPROG. */
#define YPPROG 100004UL
/** @brief Macro YPVERS. */
#define YPVERS 2UL
/** @brief Macro YPPROC_NULL. */
#define YPPROC_NULL 0UL
/** @brief Macro YPPROC_DOMAIN. */
#define YPPROC_DOMAIN 1UL
/** @brief Macro YPPROC_DOMAIN_NONACK. */
#define YPPROC_DOMAIN_NONACK 2UL
/** @brief Macro YPPROC_MATCH. */
#define YPPROC_MATCH 3UL
/** @brief Macro YPPROC_FIRST. */
#define YPPROC_FIRST 4UL
/** @brief Macro YPPROC_NEXT. */
#define YPPROC_NEXT 5UL
/** @brief Macro YPPROC_XFR. */
#define YPPROC_XFR 6UL
/** @brief Macro YPPROC_CLEAR. */
#define YPPROC_CLEAR 7UL
/** @brief Macro YPPROC_ALL. */
#define YPPROC_ALL 8UL
/** @brief Macro YPPROC_MASTER. */
#define YPPROC_MASTER 9UL
/** @brief Macro YPPROC_ORDER. */
#define YPPROC_ORDER 10UL
/** @brief Macro YPPROC_MAPLIST. */
#define YPPROC_MAPLIST 11UL

/** @brief Macro YPBINDPROG. */
#define YPBINDPROG 100007UL
/** @brief Macro YPBINDVERS. */
#define YPBINDVERS 2UL
/** @brief Macro YPBINDPROC_DOMAIN. */
#define YPBINDPROC_DOMAIN 2UL
/** @brief Macro YPBIND_SUCC_VAL. */
#define YPBIND_SUCC_VAL 1
/** @brief Macro YPBIND_FAIL_VAL. */
#define YPBIND_FAIL_VAL 2

/** @brief Macro YP_FALSE. */
#define YP_FALSE 0
/** @brief Macro YP_TRUE. */
#define YP_TRUE 1
/** @brief Macro YP_NOMORE. */
#define YP_NOMORE 2

/** @brief Macro YPMAXRECORD. */
#define YPMAXRECORD 1024
/** @brief Macro YPMAXDOMAIN. */
#define YPMAXDOMAIN 64
/** @brief Macro YPMAXMAP. */
#define YPMAXMAP 64
/** @brief Macro YPMAXPEER. */
#define YPMAXPEER 256

/** @brief Type ypmaplist. */
struct ypmaplist {
  /** @brief Field map. */
  char *map;
  /** @brief Field ypml_name. */
  char ypml_name[YPMAXMAP + 1];
  /** @brief Field next. */
  struct ypmaplist *next;
  /** @brief Field ypml_next. */
  struct ypmaplist *ypml_next;
};

/** @brief Type ypresp_maplist. */
struct ypresp_maplist {
  /** @brief Field status. */
  unsigned int status;
  /** @brief Field list. */
  struct ypmaplist *list;
};

/** @brief Type ypbind_binding. */
struct ypbind_binding {
  /** @brief Field ypbind_binding_addr. */
  struct in_addr ypbind_binding_addr;
  /** @brief Field ypbind_binding_port. */
  unsigned short ypbind_binding_port;
};

/** @brief Type ypbind_resp. */
struct ypbind_resp {
  /** @brief Field ypbind_status. */
  int ypbind_status;
  union {
    /** @brief Field ypbind_error. */
    int ypbind_error;
    /** @brief Field ypbind_bindinfo. */
    struct ypbind_binding ypbind_bindinfo;
  } ypbind_resp_u; /**< Field ypbind_resp_u. */
};

/** @brief Type keydat_t. */
struct keydat_t {
  /** @brief Field keydat_len. */
  unsigned int keydat_len;
  /** @brief Field keydat_val. */
  char *keydat_val;
};

/** @brief Type valdat_t. */
struct valdat_t {
  /** @brief Field valdat_len. */
  unsigned int valdat_len;
  /** @brief Field valdat_val. */
  char *valdat_val;
};

/** @brief Type ypreq_key. */
struct ypreq_key {
  /** @brief Field domain. */
  char *domain;
  /** @brief Field map. */
  char *map;
  /** @brief Field key. */
  struct keydat_t key;
  /** @brief Field keydat. */
  struct keydat_t keydat;
};

/** @brief Type ypresp_val. */
struct ypresp_val {
  /** @brief Field status. */
  int status;
  /** @brief Field stat. */
  int stat;
  /** @brief Field val. */
  struct valdat_t val;
  /** @brief Field valdat. */
  struct valdat_t valdat;
};

/**
 * @brief Function xdr_domainname.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_domainname(XDR *xdrs, char **objp);
/**
 * @brief Function xdr_ypbind_resp.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_ypbind_resp(XDR *xdrs, struct ypbind_resp *objp);
/**
 * @brief Function xdr_ypreq_key.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_ypreq_key(XDR *xdrs, struct ypreq_key *objp);
/**
 * @brief Function xdr_ypresp_val.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_ypresp_val(XDR *xdrs, struct ypresp_val *objp);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPCSVC_YP_PROT_H */
