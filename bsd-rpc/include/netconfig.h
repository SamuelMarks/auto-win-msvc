/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <netconfig.h> */
#ifndef BSD_RPC_NETCONFIG_H
#define BSD_RPC_NETCONFIG_H

/**
 * @file netconfig.h
 * @brief TI-RPC network configuration (<netconfig.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<netconfig.h>`).
 */

/* clang-format off */
#include <rpc/types.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro NC_TPI_CLTS. */
#define NC_TPI_CLTS 1
/** @brief Macro NC_TPI_COTS. */
#define NC_TPI_COTS 2
/** @brief Macro NC_TPI_COTS_ORD. */
#define NC_TPI_COTS_ORD 3
/** @brief Macro NC_TPI_RAW. */
#define NC_TPI_RAW 4
/** @brief Macro NC_VISIBLE. */
#define NC_VISIBLE 0x0001
/** @brief Macro NC_BROADCAST. */
#define NC_BROADCAST 0x0002
/** @brief Macro NC_INET. */
#define NC_INET "inet"
/** @brief Macro NC_INET6. */
#define NC_INET6 "inet6"
/** @brief Macro NC_LOOPBACK. */
#define NC_LOOPBACK "loopback"

/**
 * @brief Initialize iteration over /etc/netconfig entries.
 * @return Resulting status or value.
 */
void *setnetconfig(void);
/**
 * @brief Retrieve next network configuration entry from handlep.
 * @return Resulting status or value.
 * @param handlep Parameter handlep.
 */
struct netconfig *getnetconfig(void *handlep);
/**
 * @brief Release iteration handle opened with setnetconfig.
 * @return Resulting status or value.
 * @param handlep Parameter handlep.
 */
int endnetconfig(void *handlep);
/**
 * @brief Look up a network configuration entry by network ID.
 * @return Resulting status or value.
 * @param netid Parameter netid.
 */
struct netconfig *getnetconfigent(const char *netid);
/**
 * @brief Free a netconfig structure returned by getnetconfigent.
 * @param netconfigp Parameter netconfigp.
 */
void freenetconfigent(struct netconfig *netconfigp);
/**
 * @brief Print netconfig error message prefixed with s to stderr.
 * @param s Parameter s.
 */
void nc_perror(const char *s);
/**
 * @brief Return string describing the most recent netconfig error.
 * @return Resulting status or value.
 */
char *nc_sperror(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_RPC_NETCONFIG_H */
