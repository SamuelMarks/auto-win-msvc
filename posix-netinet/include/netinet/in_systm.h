/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <netinet/in_systm.h> */
#ifndef NETINET_IN_SYSTM_H
#define NETINET_IN_SYSTM_H

/**
 * @file in_systm.h
 * @brief BSD network system types (<netinet/in_systm.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<netinet/in_systm.h>`).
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

/** @brief Typedef n_short. */
typedef uint16_t n_short;
/** @brief Typedef n_long. */
typedef uint32_t n_long;
/** @brief Typedef n_time. */
typedef uint32_t n_time;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NETINET_IN_SYSTM_H */
