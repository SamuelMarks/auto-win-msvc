/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <jail.h> */
#ifndef BSD_JAIL_H
#define BSD_JAIL_H

/**
 * @file jail.h
 * @brief FreeBSD userland jail library (<jail.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<jail.h>`).
 */

/* clang-format off */
#include <sys/jail.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Variable jail_errmsg. */
extern char jail_errmsg[];

/**
 * @brief Look up jail ID by name or numeric string.
 * @param name Parameter name.
 * @return Resulting status or value.
 */
int jail_getid(const char *name);
/**
 * @brief Look up jail name by jail ID.
 * @param jid Parameter jid.
 * @return Resulting status or value.
 */
char *jail_getname(int jid);
/**
 * @brief Retrieve jail parameters by variadic key/value pairs.
 * @param flags Parameter flags.
 * @param ... Parameter ....
 * @return Resulting status or value.
 */
int jail_getv(int flags, ...);
/**
 * @brief Set jail parameters by variadic key/value pairs.
 * @param flags Parameter flags.
 * @param ... Parameter ....
 * @return Resulting status or value.
 */
int jail_setv(int flags, ...);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_JAIL_H */
