/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/acl.h> */
#ifndef SYS_ACL_H
#define SYS_ACL_H

/**
 * @file acl.h
 * @brief FreeBSD POSIX.1e / NFSv4 Access Control Lists (<sys/acl.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/acl.h>`).
 */

/* clang-format off */
#include <sys/types.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Typedef acl_type_t. */
typedef int acl_type_t;
/** @brief Typedef acl_tag_t. */
typedef int acl_tag_t;
/** @brief Typedef acl_t. */
typedef void *acl_t;
/** @brief Typedef acl_entry_t. */
typedef void *acl_entry_t;
/** @brief Typedef acl_permset_t. */
typedef void *acl_permset_t;
/** @brief Typedef acl_perm_t. */
typedef int acl_perm_t;

/** @brief Macro ACL_TYPE_ACCESS. */
#define ACL_TYPE_ACCESS 0x00000002
/** @brief Macro ACL_TYPE_DEFAULT. */
#define ACL_TYPE_DEFAULT 0x00000001
/** @brief Macro ACL_TYPE_NFS4. */
#define ACL_TYPE_NFS4 0x00000004

/** @brief Macro ACL_FIRST_ENTRY. */
#define ACL_FIRST_ENTRY 0
/** @brief Macro ACL_NEXT_ENTRY. */
#define ACL_NEXT_ENTRY 1

/** @brief Macro ACL_USER_OBJ. */
#define ACL_USER_OBJ 0x00000001
/** @brief Macro ACL_USER. */
#define ACL_USER 0x00000002
/** @brief Macro ACL_GROUP_OBJ. */
#define ACL_GROUP_OBJ 0x00000004
/** @brief Macro ACL_GROUP. */
#define ACL_GROUP 0x00000008
/** @brief Macro ACL_MASK. */
#define ACL_MASK 0x00000010
/** @brief Macro ACL_OTHER. */
#define ACL_OTHER 0x00000020

/**
 * @brief Function acl_get_file.
 * @param path_p Parameter path_p.
 * @param type Parameter type.
 * @return Resulting status or value.
 */
acl_t acl_get_file(const char *path_p, acl_type_t type);
/**
 * @brief Function acl_get_link_np.
 * @param path_p Parameter path_p.
 * @param type Parameter type.
 * @return Resulting status or value.
 */
acl_t acl_get_link_np(const char *path_p, acl_type_t type);
/**
 * @brief Function acl_get_fd.
 * @param fd Parameter fd.
 * @return Resulting status or value.
 */
acl_t acl_get_fd(int fd);
/**
 * @brief Function acl_get_fd_np.
 * @param fd Parameter fd.
 * @param type Parameter type.
 * @return Resulting status or value.
 */
acl_t acl_get_fd_np(int fd, acl_type_t type);
/**
 * @brief Function acl_get_entry.
 * @param acl Parameter acl.
 * @param entry_id Parameter entry_id.
 * @param entry_p Parameter entry_p.
 * @return Resulting status or value.
 */
int acl_get_entry(acl_t acl, int entry_id, acl_entry_t *entry_p);
/**
 * @brief Function acl_get_tag_type.
 * @param entry_d Parameter entry_d.
 * @param tag_type_p Parameter tag_type_p.
 * @return Resulting status or value.
 */
int acl_get_tag_type(acl_entry_t entry_d, acl_tag_t *tag_type_p);
/**
 * @brief Function acl_free.
 * @param obj_p Parameter obj_p.
 * @return Resulting status or value.
 */
int acl_free(void *obj_p);
/**
 * @brief Function acl_is_trivial_np.
 * @param acl Parameter acl.
 * @param trivialp Parameter trivialp.
 * @return Resulting status or value.
 */
int acl_is_trivial_np(const acl_t acl, int *trivialp);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_ACL_H */
