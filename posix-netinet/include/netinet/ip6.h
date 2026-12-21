/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <netinet/ip6.h> */
#ifndef NETINET_IP6_H
#define NETINET_IP6_H

/**
 * @file ip6.h
 * @brief BSD IPv6 packet header definitions (<netinet/ip6.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<netinet/ip6.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <netinet/in.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro IPV6_VERSION. */
#define IPV6_VERSION 0x60
/** @brief Macro IPV6_VERSION_MASK. */
#define IPV6_VERSION_MASK 0xf0

/** @brief Type ip6_hdr. */
struct ip6_hdr {
  union {
    struct ip6_hdrctl {
      /** @brief Field ip6_un1_flow. */
      uint32_t ip6_un1_flow;
      /** @brief Field ip6_un1_plen. */
      uint16_t ip6_un1_plen;
      /** @brief Field ip6_un1_nxt. */
      uint8_t ip6_un1_nxt;
      /** @brief Field ip6_un1_hlim. */
      uint8_t ip6_un1_hlim;
    } ip6_un1; /**< Field ip6_un1. */
    /** @brief Field ip6_un2_vfc. */
    uint8_t ip6_un2_vfc;
  } ip6_ctlun; /**< Field ip6_ctlun. */
  /** @brief Field ip6_src. */
  struct in6_addr ip6_src;
  /** @brief Field ip6_dst. */
  struct in6_addr ip6_dst;
};

/** @brief Macro ip6_vfc. */
#define ip6_vfc ip6_ctlun.ip6_un2_vfc
/** @brief Macro ip6_flow. */
#define ip6_flow ip6_ctlun.ip6_un1.ip6_un1_flow
/** @brief Macro ip6_plen. */
#define ip6_plen ip6_ctlun.ip6_un1.ip6_un1_plen
/** @brief Macro ip6_nxt. */
#define ip6_nxt ip6_ctlun.ip6_un1.ip6_un1_nxt
/** @brief Macro ip6_hlim. */
#define ip6_hlim ip6_ctlun.ip6_un1.ip6_un1_hlim
/** @brief Macro ip6_hops. */
#define ip6_hops ip6_ctlun.ip6_un1.ip6_un1_hlim

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NETINET_IP6_H */
