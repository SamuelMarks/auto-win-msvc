/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <netipsec/ipsec.h> */
#ifndef NETIPSEC_IPSEC_H
#define NETIPSEC_IPSEC_H

/**
 * @file ipsec.h
 * @brief FreeBSD IPsec policy management (<netipsec/ipsec.h>) compatibility
 * header.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<netipsec/ipsec.h>`).
 */

/* clang-format off */
#include <stddef.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef IP_IPSEC_POLICY
/** @brief Macro IP_IPSEC_POLICY. */
#define IP_IPSEC_POLICY 21
#endif
#ifndef IPV6_IPSEC_POLICY
/** @brief Macro IPV6_IPSEC_POLICY. */
#define IPV6_IPSEC_POLICY 28
#endif
#ifndef IPSEC_POLICY_IPSEC
/** @brief Macro IPSEC_POLICY_IPSEC. */
#define IPSEC_POLICY_IPSEC 2
#endif

/** @brief Parse textual IPsec policy specification into binary policy buffer.
 * @param policy Parameter policy.
 * @param policylen Parameter policylen.
 * @return Resulting status or value.
 */
char *ipsec_set_policy(const char *policy, int policylen);
/**
 * @brief Return byte length of compiled IPsec policy buffer.
 * @param buf Parameter buf.
 * @return Resulting status or value.
 */
int ipsec_get_policylen(const char *buf);
/**
 * @brief Return human-readable error message for last libipsec failure.
 * @return Resulting status or value.
 */
const char *ipsec_strerror(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NETIPSEC_IPSEC_H */
