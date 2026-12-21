/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpc/pmap_prot.h> */
#ifndef RPC_PMAP_PROT_H
#define RPC_PMAP_PROT_H

/**
 * @file pmap_prot.h
 * @brief SunRPC portmapper protocol (<rpc/pmap_prot.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpc/pmap_prot.h>`).
 */

/* clang-format off */
#include <rpc/xdr.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro PMAPPORT. */
#define PMAPPORT 111
/** @brief Macro PMAPPROG. */
#define PMAPPROG 100000UL
/** @brief Macro PMAPVERS. */
#define PMAPVERS 2UL
/** @brief Macro PMAPPROC_NULL. */
#define PMAPPROC_NULL 0UL
/** @brief Macro PMAPPROC_SET. */
#define PMAPPROC_SET 1UL
/** @brief Macro PMAPPROC_UNSET. */
#define PMAPPROC_UNSET 2UL
/** @brief Macro PMAPPROC_GETPORT. */
#define PMAPPROC_GETPORT 3UL
/** @brief Macro PMAPPROC_DUMP. */
#define PMAPPROC_DUMP 4UL
/** @brief Macro PMAPPROC_CALLIT. */
#define PMAPPROC_CALLIT 5UL

/** @brief Type pmap. */
struct pmap {
  /** @brief Field pm_prog. */
  unsigned long pm_prog;
  /** @brief Field pm_vers. */
  unsigned long pm_vers;
  /** @brief Field pm_prot. */
  unsigned long pm_prot;
  /** @brief Field pm_port. */
  unsigned long pm_port;
};

/** @brief Type pmaplist. */
struct pmaplist {
  /** @brief Field pml_map. */
  struct pmap pml_map;
  /** @brief Field pml_next. */
  struct pmaplist *pml_next;
};

/**
 * @brief Function xdr_pmap.
 * @param xdrs Parameter xdrs.
 * @param regs Parameter regs.
 * @return Resulting status or value.
 */
bool_t xdr_pmap(XDR *xdrs, struct pmap *regs);
/**
 * @brief Function xdr_pmaplist.
 * @param xdrs Parameter xdrs.
 * @param rp Parameter rp.
 * @return Resulting status or value.
 */
bool_t xdr_pmaplist(XDR *xdrs, struct pmaplist **rp);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPC_PMAP_PROT_H */
