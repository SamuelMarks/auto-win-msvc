/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <casper/cap_netdb.h> */
#ifndef CASPER_CAP_NETDB_H
#define CASPER_CAP_NETDB_H

/**
 * @file cap_netdb.h
 * @brief FreeBSD Casper system.netdb service passthrough shim.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<casper/cap_netdb.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <libcasper.h>
#include <netdb.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Look up protocol entry by name via Casper netdb channel.
 * @param chan Parameter chan.
 * @param name Parameter name.
 * @return Resulting status or value.
 */
static AUTO_WIN_MSVC_ERROR_INLINE struct protoent *
cap_getprotobyname(cap_channel_t *chan, const char *name) {
  (void)chan;
  return getprotobyname(name);
}

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* CASPER_CAP_NETDB_H */
