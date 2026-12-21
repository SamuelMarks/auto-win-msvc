/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpcsvc/ypclnt.h> */
#ifndef RPCSVC_YPCLNT_H
#define RPCSVC_YPCLNT_H

/**
 * @file ypclnt.h
 * @brief NIS/YP client interface (<rpcsvc/ypclnt.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpcsvc/ypclnt.h>`).
 */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro YPERR_BADARGS. */
#define YPERR_BADARGS 1
/** @brief Macro YPERR_RPC. */
#define YPERR_RPC 2
/** @brief Macro YPERR_DOMAIN. */
#define YPERR_DOMAIN 3
/** @brief Macro YPERR_MAP. */
#define YPERR_MAP 4
/** @brief Macro YPERR_KEY. */
#define YPERR_KEY 5
/** @brief Macro YPERR_YPERR. */
#define YPERR_YPERR 6
/** @brief Macro YPERR_RESRC. */
#define YPERR_RESRC 7
/** @brief Macro YPERR_NOMORE. */
#define YPERR_NOMORE 8
/** @brief Macro YPERR_PMAP. */
#define YPERR_PMAP 9
/** @brief Macro YPERR_YPBIND. */
#define YPERR_YPBIND 10
/** @brief Macro YPERR_YPSERV. */
#define YPERR_YPSERV 11
/** @brief Macro YPERR_NODOM. */
#define YPERR_NODOM 12
/** @brief Macro YPERR_BADDB. */
#define YPERR_BADDB 13
/** @brief Macro YPERR_VERS. */
#define YPERR_VERS 14
/** @brief Macro YPERR_ACCESS. */
#define YPERR_ACCESS 15
/** @brief Macro YPERR_BUSY. */
#define YPERR_BUSY 16

/** @brief Type ypall_callback. */
struct ypall_callback {
  /** @brief Field foreach. */
  int (*foreach)(int status, char *key, int keylen, char *val, int vallen,
                 char *data);
  /** @brief Field data. */
  char *data;
};

struct ypmaplist;

/**
 * @brief Function yp_bind.
 * @param indomain Parameter indomain.
 * @return Resulting status or value.
 */
int yp_bind(const char *indomain);
/**
 * @brief Function yp_unbind.
 * @param indomain Parameter indomain.
 */
void yp_unbind(const char *indomain);
/**
 * @brief Function yp_get_default_domain.
 * @param outdomain Parameter outdomain.
 * @return Resulting status or value.
 */
int yp_get_default_domain(char **outdomain);
/**
 * @brief Function yp_match.
 * @param indomain Parameter indomain.
 * @param inmap Parameter inmap.
 * @param inkey Parameter inkey.
 * @param inkeylen Parameter inkeylen.
 * @param outval Parameter outval.
 * @param outvallen Parameter outvallen.
 * @return Resulting status or value.
 */
int yp_match(const char *indomain, const char *inmap, const char *inkey,
             int inkeylen, char **outval, int *outvallen);
/**
 * @brief Function yp_first.
 * @param indomain Parameter indomain.
 * @param inmap Parameter inmap.
 * @param outkey Parameter outkey.
 * @param outkeylen Parameter outkeylen.
 * @param outval Parameter outval.
 * @param outvallen Parameter outvallen.
 * @return Resulting status or value.
 */
int yp_first(const char *indomain, const char *inmap, char **outkey,
             int *outkeylen, char **outval, int *outvallen);
/**
 * @brief Function yp_next.
 * @param indomain Parameter indomain.
 * @param inmap Parameter inmap.
 * @param inkey Parameter inkey.
 * @param inkeylen Parameter inkeylen.
 * @param outkey Parameter outkey.
 * @param outkeylen Parameter outkeylen.
 * @param outval Parameter outval.
 * @param outvallen Parameter outvallen.
 * @return Resulting status or value.
 */
int yp_next(const char *indomain, const char *inmap, const char *inkey,
            int inkeylen, char **outkey, int *outkeylen, char **outval,
            int *outvallen);
/**
 * @brief Function yp_master.
 * @param indomain Parameter indomain.
 * @param inmap Parameter inmap.
 * @param outname Parameter outname.
 * @return Resulting status or value.
 */
int yp_master(const char *indomain, const char *inmap, char **outname);
/**
 * @brief Function yp_order.
 * @param indomain Parameter indomain.
 * @param inmap Parameter inmap.
 * @param outorder Parameter outorder.
 * @return Resulting status or value.
 */
int yp_order(const char *indomain, const char *inmap, int *outorder);
/**
 * @brief Function yp_all.
 * @param indomain Parameter indomain.
 * @param inmap Parameter inmap.
 * @param incallback Parameter incallback.
 * @return Resulting status or value.
 */
int yp_all(const char *indomain, const char *inmap,
           struct ypall_callback *incallback);
/**
 * @brief Function yperr_string.
 * @param incode Parameter incode.
 * @return Resulting status or value.
 */
const char *yperr_string(int incode);
/**
 * @brief Function ypprot_err.
 * @param incode Parameter incode.
 * @return Resulting status or value.
 */
int ypprot_err(unsigned int incode);
/**
 * @brief Function yp_maplist.
 * @param indomain Parameter indomain.
 * @param outmaplist Parameter outmaplist.
 * @return Resulting status or value.
 */
int yp_maplist(const char *indomain, struct ypmaplist **outmaplist);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPCSVC_YPCLNT_H */
