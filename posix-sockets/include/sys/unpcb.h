/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/unpcb.h> */
#ifndef SYS_UNPCB_H
#define SYS_UNPCB_H

/**
 * @file unpcb.h
 * @brief FreeBSD UNIX domain protocol control block (<sys/unpcb.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/unpcb.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <sys/un.h>
#include <sys/socketvar.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type xunpcb. */
struct xunpcb {
  /** @brief Field xu_len. */
  size_t xu_len;
  /** @brief Field xu_unpp. */
  kvaddr_t xu_unpp;
  /** @brief Field xu_next. */
  kvaddr_t xu_next;
  /** @brief Field xu_socket. */
  kvaddr_t xu_socket;
  /** @brief Field xu_vnode. */
  kvaddr_t xu_vnode;
  /** @brief Field xu_conn. */
  kvaddr_t xu_conn;
  /** @brief Field xu_socket_data. */
  struct xsocket xu_socket_data;
  /** @brief Field xu_addr. */
  struct sockaddr_un xu_addr;
  /** @brief Field xu_caddr. */
  struct sockaddr_un xu_caddr;
};

/** @brief Type xunpgen. */
struct xunpgen {
  /** @brief Field xug_len. */
  size_t xug_len;
  /** @brief Field xug_count. */
  unsigned int xug_count;
  /** @brief Field xug_gen. */
  uint64_t xug_gen;
  /** @brief Field xug_sogen. */
  uint64_t xug_sogen;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_UNPCB_H */
