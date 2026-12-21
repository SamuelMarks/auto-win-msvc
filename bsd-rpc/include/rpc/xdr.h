/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpc/xdr.h> */
#ifndef RPC_XDR_H
#define RPC_XDR_H

/**
 * @file xdr.h
 * @brief SunRPC External Data Representation (<rpc/xdr.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpc/xdr.h>`).
 */

/* clang-format off */
#include <rpc/types.h>
#include <stdio.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Enumeration xdr_op. */
enum xdr_op { /** @brief Enumerator XDR_ENCODE. */ XDR_ENCODE = 0,
              /** @brief Enumerator XDR_DECODE. */ XDR_DECODE = 1,
              /** @brief Enumerator XDR_FREE. */ XDR_FREE = 2 };

/** @brief Typedef XDR. */
typedef struct __rpc_xdr XDR;
/** @brief Typedef xdrproc_t. */
typedef bool_t (*xdrproc_t)(XDR *, ...);

/** @brief Type xdr_ops. */
struct xdr_ops {
  /** @brief Field x_getlong. */
  bool_t (*x_getlong)(XDR *, long *);
  /** @brief Field x_putlong. */
  bool_t (*x_putlong)(XDR *, const long *);
  /** @brief Field x_getbytes. */
  bool_t (*x_getbytes)(XDR *, caddr_t, u_int);
  /** @brief Field x_putbytes. */
  bool_t (*x_putbytes)(XDR *, const char *, u_int);
  /** @brief Field x_getpostn. */
  u_int (*x_getpostn)(XDR *);
  /** @brief Field x_setpostn. */
  bool_t (*x_setpostn)(XDR *, u_int);
  /** @brief Field x_inline. */
  int32_t *(*x_inline)(XDR *, u_int);
  /** @brief Field x_destroy. */
  void (*x_destroy)(XDR *);
};

/** @brief Type __rpc_xdr. */
struct __rpc_xdr {
  /** @brief Field x_op. */
  enum xdr_op x_op;
  /** @brief Field x_ops. */
  const struct xdr_ops *x_ops;
  /** @brief Field x_public. */
  caddr_t x_public;
  /** @brief Field x_private. */
  caddr_t x_private;
  /** @brief Field x_base. */
  caddr_t x_base;
  /** @brief Field x_handy. */
  u_int x_handy;
};

/** @brief Type xdr_discrim. */
struct xdr_discrim {
  /** @brief Field value. */
  int value;
  /** @brief Field proc. */
  xdrproc_t proc;
};

/**
 * @brief Function xdr_void.
 * @return Resulting status or value.
 */
bool_t xdr_void(void);
/**
 * @brief Function xdr_int.
 * @param xdrs Parameter xdrs.
 * @param ip Parameter ip.
 * @return Resulting status or value.
 */
bool_t xdr_int(XDR *xdrs, int *ip);
/**
 * @brief Function xdr_u_int.
 * @param xdrs Parameter xdrs.
 * @param up Parameter up.
 * @return Resulting status or value.
 */
bool_t xdr_u_int(XDR *xdrs, u_int *up);
/**
 * @brief Function xdr_long.
 * @param xdrs Parameter xdrs.
 * @param lp Parameter lp.
 * @return Resulting status or value.
 */
bool_t xdr_long(XDR *xdrs, long *lp);
/**
 * @brief Function xdr_u_long.
 * @param xdrs Parameter xdrs.
 * @param ulp Parameter ulp.
 * @return Resulting status or value.
 */
bool_t xdr_u_long(XDR *xdrs, u_long *ulp);
/**
 * @brief Function xdr_short.
 * @param xdrs Parameter xdrs.
 * @param sp Parameter sp.
 * @return Resulting status or value.
 */
bool_t xdr_short(XDR *xdrs, short *sp);
/**
 * @brief Function xdr_u_short.
 * @param xdrs Parameter xdrs.
 * @param usp Parameter usp.
 * @return Resulting status or value.
 */
bool_t xdr_u_short(XDR *xdrs, u_short *usp);
/**
 * @brief Function xdr_int16_t.
 * @param xdrs Parameter xdrs.
 * @param ip Parameter ip.
 * @return Resulting status or value.
 */
bool_t xdr_int16_t(XDR *xdrs, int16_t *ip);
/**
 * @brief Function xdr_uint16_t.
 * @param xdrs Parameter xdrs.
 * @param up Parameter up.
 * @return Resulting status or value.
 */
bool_t xdr_uint16_t(XDR *xdrs, uint16_t *up);
/**
 * @brief Function xdr_int32_t.
 * @param xdrs Parameter xdrs.
 * @param ip Parameter ip.
 * @return Resulting status or value.
 */
bool_t xdr_int32_t(XDR *xdrs, int32_t *ip);
/**
 * @brief Function xdr_uint32_t.
 * @param xdrs Parameter xdrs.
 * @param up Parameter up.
 * @return Resulting status or value.
 */
bool_t xdr_uint32_t(XDR *xdrs, uint32_t *up);
/**
 * @brief Function xdr_int64_t.
 * @param xdrs Parameter xdrs.
 * @param ip Parameter ip.
 * @return Resulting status or value.
 */
bool_t xdr_int64_t(XDR *xdrs, int64_t *ip);
/**
 * @brief Function xdr_uint64_t.
 * @param xdrs Parameter xdrs.
 * @param up Parameter up.
 * @return Resulting status or value.
 */
bool_t xdr_uint64_t(XDR *xdrs, uint64_t *up);
/**
 * @brief Function xdr_bool.
 * @param xdrs Parameter xdrs.
 * @param bp Parameter bp.
 * @return Resulting status or value.
 */
bool_t xdr_bool(XDR *xdrs, bool_t *bp);
/**
 * @brief Function xdr_enum.
 * @param xdrs Parameter xdrs.
 * @param ep Parameter ep.
 * @return Resulting status or value.
 */
bool_t xdr_enum(XDR *xdrs, enum_t *ep);
/**
 * @brief Function xdr_array.
 * @param xdrs Parameter xdrs.
 * @param addrp Parameter addrp.
 * @param sizep Parameter sizep.
 * @param maxsize Parameter maxsize.
 * @param elsize Parameter elsize.
 * @param elproc Parameter elproc.
 * @return Resulting status or value.
 */
bool_t xdr_array(XDR *xdrs, caddr_t *addrp, u_int *sizep, u_int maxsize,
                 u_int elsize, xdrproc_t elproc);
/**
 * @brief Function xdr_bytes.
 * @param xdrs Parameter xdrs.
 * @param cpp Parameter cpp.
 * @param sizep Parameter sizep.
 * @param maxsize Parameter maxsize.
 * @return Resulting status or value.
 */
bool_t xdr_bytes(XDR *xdrs, char **cpp, u_int *sizep, u_int maxsize);
/**
 * @brief Function xdr_opaque.
 * @param xdrs Parameter xdrs.
 * @param cp Parameter cp.
 * @param cnt Parameter cnt.
 * @return Resulting status or value.
 */
bool_t xdr_opaque(XDR *xdrs, caddr_t cp, u_int cnt);
/**
 * @brief Function xdr_string.
 * @param xdrs Parameter xdrs.
 * @param cpp Parameter cpp.
 * @param maxsize Parameter maxsize.
 * @return Resulting status or value.
 */
bool_t xdr_string(XDR *xdrs, char **cpp, u_int maxsize);
/**
 * @brief Function xdr_union.
 * @param xdrs Parameter xdrs.
 * @param dscmp Parameter dscmp.
 * @param unp Parameter unp.
 * @param choices Parameter choices.
 * @param dfault Parameter dfault.
 * @return Resulting status or value.
 */
bool_t xdr_union(XDR *xdrs, enum_t *dscmp, char *unp,
                 const struct xdr_discrim *choices, xdrproc_t dfault);
/**
 * @brief Function xdr_char.
 * @param xdrs Parameter xdrs.
 * @param cp Parameter cp.
 * @return Resulting status or value.
 */
bool_t xdr_char(XDR *xdrs, char *cp);
/**
 * @brief Function xdr_u_char.
 * @param xdrs Parameter xdrs.
 * @param cp Parameter cp.
 * @return Resulting status or value.
 */
bool_t xdr_u_char(XDR *xdrs, u_char *cp);
/**
 * @brief Function xdr_vector.
 * @param xdrs Parameter xdrs.
 * @param basep Parameter basep.
 * @param nelem Parameter nelem.
 * @param elemsize Parameter elemsize.
 * @param xdr_elem Parameter xdr_elem.
 * @return Resulting status or value.
 */
bool_t xdr_vector(XDR *xdrs, char *basep, u_int nelem, u_int elemsize,
                  xdrproc_t xdr_elem);
/**
 * @brief Function xdr_float.
 * @param xdrs Parameter xdrs.
 * @param fp Parameter fp.
 * @return Resulting status or value.
 */
bool_t xdr_float(XDR *xdrs, float *fp);
/**
 * @brief Function xdr_double.
 * @param xdrs Parameter xdrs.
 * @param dp Parameter dp.
 * @return Resulting status or value.
 */
bool_t xdr_double(XDR *xdrs, double *dp);
/**
 * @brief Function xdr_reference.
 * @param xdrs Parameter xdrs.
 * @param pp Parameter pp.
 * @param size Parameter size.
 * @param proc Parameter proc.
 * @return Resulting status or value.
 */
bool_t xdr_reference(XDR *xdrs, caddr_t *pp, u_int size, xdrproc_t proc);
/**
 * @brief Function xdr_pointer.
 * @param xdrs Parameter xdrs.
 * @param objpp Parameter objpp.
 * @param objsize Parameter objsize.
 * @param xdr_obj Parameter xdr_obj.
 * @return Resulting status or value.
 */
bool_t xdr_pointer(XDR *xdrs, char **objpp, u_int objsize, xdrproc_t xdr_obj);
/**
 * @brief Function xdr_wrapstring.
 * @param xdrs Parameter xdrs.
 * @param cpp Parameter cpp.
 * @return Resulting status or value.
 */
bool_t xdr_wrapstring(XDR *xdrs, char **cpp);
/**
 * @brief Function xdr_free.
 * @param proc Parameter proc.
 * @param objp Parameter objp.
 */
void xdr_free(xdrproc_t proc, void *objp);
/**
 * @brief Function xdrmem_create.
 * @param xdrs Parameter xdrs.
 * @param addr Parameter addr.
 * @param size Parameter size.
 * @param op Parameter op.
 */
void xdrmem_create(XDR *xdrs, char *addr, u_int size, enum xdr_op op);
/**
 * @brief Function xdrstdio_create.
 * @param xdrs Parameter xdrs.
 * @param file Parameter file.
 * @param op Parameter op.
 */
void xdrstdio_create(XDR *xdrs, FILE *file, enum xdr_op op);

/**
 * @brief Macro xdr_destroy.
 * @param xdrs Macro parameter xdrs.
 */
#define xdr_destroy(xdrs)                                                      \
  ((void)((xdrs)->x_ops && (xdrs)->x_ops->x_destroy                            \
              ? ((*(xdrs)->x_ops->x_destroy)(xdrs), 0)                         \
              : 0))

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPC_XDR_H */
