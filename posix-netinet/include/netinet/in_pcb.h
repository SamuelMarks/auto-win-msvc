/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <netinet/in_pcb.h> */
#ifndef NETINET_IN_PCB_H
#define NETINET_IN_PCB_H

/**
 * @file in_pcb.h
 * @brief FreeBSD Internet Protocol Control Block (<netinet/in_pcb.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<netinet/in_pcb.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <sys/socketvar.h>
#include <netinet/in.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type in_endpoints. */
struct in_endpoints {
  /** @brief Field ie_fport. */
  uint16_t ie_fport;
  /** @brief Field ie_lport. */
  uint16_t ie_lport;
  union {
    /** @brief Field ie46_foreign. */
    struct in_addr ie46_foreign;
    /** @brief Field ie6_foreign. */
    struct in6_addr ie6_foreign;
  } ie_dependfaddr; /**< Field ie_dependfaddr. */
  union {
    /** @brief Field ie46_local. */
    struct in_addr ie46_local;
    /** @brief Field ie6_local. */
    struct in6_addr ie6_local;
  } ie_dependladdr; /**< Field ie_dependladdr. */
};

/** @brief Type in_conninfo. */
struct in_conninfo {
  /** @brief Field inc_flags. */
  uint8_t inc_flags;
  /** @brief Field inc_len. */
  uint8_t inc_len;
  /** @brief Field inc_fibnum. */
  uint16_t inc_fibnum;
  /** @brief Field inc_ie. */
  struct in_endpoints inc_ie;
};

/** @brief Macro inc_fport. */
#define inc_fport inc_ie.ie_fport
/** @brief Macro inc_lport. */
#define inc_lport inc_ie.ie_lport
/** @brief Macro inc_faddr. */
#define inc_faddr inc_ie.ie_dependfaddr.ie46_foreign
/** @brief Macro inc_laddr. */
#define inc_laddr inc_ie.ie_dependladdr.ie46_local
/** @brief Macro inc6_faddr. */
#define inc6_faddr inc_ie.ie_dependfaddr.ie6_foreign
/** @brief Macro inc6_laddr. */
#define inc6_laddr inc_ie.ie_dependladdr.ie6_local

/** @brief Macro INC_ISIPV6. */
#define INC_ISIPV6 0x01

/** @brief Type xinpcb. */
struct xinpcb {
  /** @brief Field xi_len. */
  size_t xi_len;
  /** @brief Field inp_ppcb. */
  kvaddr_t inp_ppcb;
  /** @brief Field inp_inc. */
  struct in_conninfo inp_inc;
  /** @brief Field inp_flags. */
  int inp_flags;
  /** @brief Field inp_flags2. */
  int inp_flags2;
  /** @brief Field inp_gencnt. */
  uint64_t inp_gencnt;
  /** @brief Field xi_socket. */
  struct xsocket xi_socket;
};

/** @brief Type xinpgen. */
struct xinpgen {
  /** @brief Field xig_len. */
  size_t xig_len;
  /** @brief Field xig_count. */
  unsigned int xig_count;
  /** @brief Field xig_gen. */
  uint64_t xig_gen;
  /** @brief Field xig_sogen. */
  uint64_t xig_sogen;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NETINET_IN_PCB_H */
