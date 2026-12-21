/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <rpcsvc/mount.h> */
#ifndef RPCSVC_MOUNT_H
#define RPCSVC_MOUNT_H

/**
 * @file mount.h
 * @brief NFS mount protocol definitions (<rpcsvc/mount.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<rpcsvc/mount.h>`).
 */

/* clang-format off */
#include <rpc/rpc.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro MOUNTPROG. */
#define MOUNTPROG 100005UL
/** @brief Macro MOUNTVERS. */
#define MOUNTVERS 1UL
/** @brief Macro MOUNTVERS3. */
#define MOUNTVERS3 3UL
/** @brief Macro MOUNTPROC_NULL. */
#define MOUNTPROC_NULL 0UL
/** @brief Macro MOUNTPROC_MNT. */
#define MOUNTPROC_MNT 1UL
/** @brief Macro MOUNTPROC_DUMP. */
#define MOUNTPROC_DUMP 2UL
/** @brief Macro MOUNTPROC_UMNT. */
#define MOUNTPROC_UMNT 3UL
/** @brief Macro MOUNTPROC_UMNTALL. */
#define MOUNTPROC_UMNTALL 4UL
/** @brief Macro MOUNTPROC_EXPORT. */
#define MOUNTPROC_EXPORT 5UL

/** @brief Macro MNTPATHLEN. */
#define MNTPATHLEN 1024
/** @brief Macro MNTNAMLEN. */
#define MNTNAMLEN 255

/** @brief Typedef dirpath. */
typedef char *dirpath;
/** @brief Typedef name. */
typedef char *name;

/** @brief Type mountbody. */
struct mountbody {
  /** @brief Field ml_hostname. */
  name ml_hostname;
  /** @brief Field ml_directory. */
  dirpath ml_directory;
  /** @brief Field ml_next. */
  struct mountbody *ml_next;
};
/** @brief Typedef mountlist. */
typedef struct mountbody *mountlist;

/** @brief Type groupnode. */
struct groupnode {
  /** @brief Field gr_name. */
  name gr_name;
  /** @brief Field gr_next. */
  struct groupnode *gr_next;
};
/** @brief Typedef groups. */
typedef struct groupnode *groups;

/** @brief Type exportnode. */
struct exportnode {
  /** @brief Field ex_dir. */
  dirpath ex_dir;
  /** @brief Field ex_groups. */
  groups ex_groups;
  /** @brief Field ex_next. */
  struct exportnode *ex_next;
};
/** @brief Typedef exports. */
typedef struct exportnode *exports;

/**
 * @brief Function xdr_dirpath.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_dirpath(XDR *xdrs, dirpath *objp);
/**
 * @brief Function xdr_mountlist.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_mountlist(XDR *xdrs, mountlist *objp);
/**
 * @brief Function xdr_exports.
 * @param xdrs Parameter xdrs.
 * @param objp Parameter objp.
 * @return Resulting status or value.
 */
bool_t xdr_exports(XDR *xdrs, exports *objp);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RPCSVC_MOUNT_H */
