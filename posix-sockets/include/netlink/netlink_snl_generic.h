/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE |
 * <netlink/netlink_snl_generic.h> */
#ifndef NETLINK_NETLINK_SNL_GENERIC_H
#define NETLINK_NETLINK_SNL_GENERIC_H

/**
 * @file netlink_snl_generic.h
 * @brief FreeBSD Simple Netlink Generic (<netlink/netlink_snl_generic.h>)
 * polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE
 * (`<netlink/netlink_snl_generic.h>`).
 */

/* clang-format off */
#include <netlink/netlink_snl.h>
#include <netlink/netlink_generic.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Resolves Generic Netlink family ID by name (stub).
 * @param ss Parameter ss.
 * @param family_name Parameter family_name.
 * @return Resulting status or value.
 */
static __inline uint16_t snl_get_genl_family(struct snl_state *ss,
                                             const char *family_name) {
  (void)ss;
  (void)family_name;
  return 0;
}

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NETLINK_NETLINK_SNL_GENERIC_H */
