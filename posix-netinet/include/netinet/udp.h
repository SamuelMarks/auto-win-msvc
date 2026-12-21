/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <netinet/udp.h> */
#ifndef NETINET_UDP_H
#define NETINET_UDP_H

/**
 * @file udp.h
 * @brief BSD UDP packet header (<netinet/udp.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<netinet/udp.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type udphdr. */
struct udphdr {
  /** @brief Field uh_sport. */
  uint16_t uh_sport;
  /** @brief Field uh_dport. */
  uint16_t uh_dport;
  /** @brief Field uh_ulen. */
  uint16_t uh_ulen;
  /** @brief Field uh_sum. */
  uint16_t uh_sum;
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NETINET_UDP_H */
