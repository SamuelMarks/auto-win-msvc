/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <netlink/netlink_generic.h>
 */
#ifndef NETLINK_NETLINK_GENERIC_H
#define NETLINK_NETLINK_GENERIC_H

/**
 * @file netlink_generic.h
 * @brief FreeBSD Generic Netlink (<netlink/netlink_generic.h>) definitions.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<netlink/netlink_generic.h>`).
 */

/* clang-format off */
#include <netlink/netlink.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type genlmsghdr. */
struct genlmsghdr {
  /** @brief Field cmd. */
  uint8_t cmd;
  /** @brief Field version. */
  uint8_t version;
  /** @brief Field reserved. */
  uint16_t reserved;
};

/** @brief Macro GENL_ID_CTRL. */
#define GENL_ID_CTRL 0x10

enum {
  /** @brief Enumerator CTRL_CMD_UNSPEC. */ CTRL_CMD_UNSPEC,
  /** @brief Enumerator CTRL_CMD_NEWFAMILY. */ CTRL_CMD_NEWFAMILY,
  /** @brief Enumerator CTRL_CMD_DELFAMILY. */ CTRL_CMD_DELFAMILY,
  /** @brief Enumerator CTRL_CMD_GETFAMILY. */ CTRL_CMD_GETFAMILY,
  /** @brief Enumerator CTRL_CMD_NEWOPS. */ CTRL_CMD_NEWOPS,
  /** @brief Enumerator CTRL_CMD_DELOPS. */ CTRL_CMD_DELOPS,
  /** @brief Enumerator CTRL_CMD_GETOPS. */ CTRL_CMD_GETOPS,
  /** @brief Enumerator CTRL_CMD_NEWMCAST_GRP. */ CTRL_CMD_NEWMCAST_GRP,
  /** @brief Enumerator CTRL_CMD_DELMCAST_GRP. */ CTRL_CMD_DELMCAST_GRP,
  /** @brief Enumerator CTRL_CMD_GETMCAST_GRP. */ CTRL_CMD_GETMCAST_GRP
};

enum {
  /** @brief Enumerator CTRL_ATTR_UNSPEC. */ CTRL_ATTR_UNSPEC,
  /** @brief Enumerator CTRL_ATTR_FAMILY_ID. */ CTRL_ATTR_FAMILY_ID,
  /** @brief Enumerator CTRL_ATTR_FAMILY_NAME. */ CTRL_ATTR_FAMILY_NAME,
  /** @brief Enumerator CTRL_ATTR_VERSION. */ CTRL_ATTR_VERSION,
  /** @brief Enumerator CTRL_ATTR_HDRSIZE. */ CTRL_ATTR_HDRSIZE,
  /** @brief Enumerator CTRL_ATTR_MAXATTR. */ CTRL_ATTR_MAXATTR,
  /** @brief Enumerator CTRL_ATTR_OPS. */ CTRL_ATTR_OPS,
  /** @brief Enumerator CTRL_ATTR_MCAST_GROUPS. */ CTRL_ATTR_MCAST_GROUPS
};

enum { /** @brief Enumerator CTRL_ATTR_OP_UNSPEC. */ CTRL_ATTR_OP_UNSPEC,
       /** @brief Enumerator CTRL_ATTR_OP_ID. */ CTRL_ATTR_OP_ID,
       /** @brief Enumerator CTRL_ATTR_OP_FLAGS. */ CTRL_ATTR_OP_FLAGS };

enum {
  /** @brief Enumerator CTRL_ATTR_MCAST_GRP_UNSPEC. */
  CTRL_ATTR_MCAST_GRP_UNSPEC,
  /** @brief Enumerator CTRL_ATTR_MCAST_GRP_NAME. */ CTRL_ATTR_MCAST_GRP_NAME,
  /** @brief Enumerator CTRL_ATTR_MCAST_GRP_ID. */ CTRL_ATTR_MCAST_GRP_ID
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* NETLINK_NETLINK_GENERIC_H */
