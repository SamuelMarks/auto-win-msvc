/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/jail.h> */
#ifndef SYS_JAIL_H
#define SYS_JAIL_H

/**
 * @file jail.h
 * @brief FreeBSD <sys/jail.h> definitions.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/jail.h>`).
 */

/* clang-format off */
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro JAIL_API_VERSION. */
#define JAIL_API_VERSION 2

/** @brief Macro JAIL_CREATE. */
#define JAIL_CREATE 0x01
/** @brief Macro JAIL_UPDATE. */
#define JAIL_UPDATE 0x02
/** @brief Macro JAIL_ATTACH. */
#define JAIL_ATTACH 0x04
/** @brief Macro JAIL_DYING. */
#define JAIL_DYING 0x08

struct iovec;

/**
 * @brief Function jail_get.
 * @param iov Parameter iov.
 * @param niov Parameter niov.
 * @param flags Parameter flags.
 * @return Resulting status or value.
 */
int jail_get(struct iovec *iov, unsigned int niov, int flags);
/**
 * @brief Function jail_set.
 * @param iov Parameter iov.
 * @param niov Parameter niov.
 * @param flags Parameter flags.
 * @return Resulting status or value.
 */
int jail_set(struct iovec *iov, unsigned int niov, int flags);
/**
 * @brief Function jail_attach.
 * @param jid Parameter jid.
 * @return Resulting status or value.
 */
int jail_attach(int jid);
/**
 * @brief Function jail_remove.
 * @param jid Parameter jid.
 * @return Resulting status or value.
 */
int jail_remove(int jid);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_JAIL_H */
