/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/extattr.h> */
#ifndef SYS_EXTATTR_H
#define SYS_EXTATTR_H

/**
 * @file extattr.h
 * @brief FreeBSD extended attributes (<sys/extattr.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/extattr.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <stddef.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro EXTATTR_NAMESPACE_EMPTY. */
#define EXTATTR_NAMESPACE_EMPTY 0x00000000
/** @brief Macro EXTATTR_NAMESPACE_USER. */
#define EXTATTR_NAMESPACE_USER 0x00000001
/** @brief Macro EXTATTR_NAMESPACE_SYSTEM. */
#define EXTATTR_NAMESPACE_SYSTEM 0x00000002
#ifndef EXTATTR_NAMESPACE_NAMES
/** @brief Macro EXTATTR_NAMESPACE_NAMES. */
#define EXTATTR_NAMESPACE_NAMES {"empty", "user", "system"}
#endif

/**
 * @brief Function extattr_get_fd.
 * @param fd Parameter fd.
 * @param attrnamespace Parameter attrnamespace.
 * @param attrname Parameter attrname.
 * @param data Parameter data.
 * @param nbytes Parameter nbytes.
 * @return Resulting status or value.
 */
ssize_t extattr_get_fd(int fd, int attrnamespace, const char *attrname,
                       void *data, size_t nbytes);
/**
 * @brief Function extattr_get_file.
 * @param path Parameter path.
 * @param attrnamespace Parameter attrnamespace.
 * @param attrname Parameter attrname.
 * @param data Parameter data.
 * @param nbytes Parameter nbytes.
 * @return Resulting status or value.
 */
ssize_t extattr_get_file(const char *path, int attrnamespace,
                         const char *attrname, void *data, size_t nbytes);
/**
 * @brief Function extattr_get_link.
 * @param path Parameter path.
 * @param attrnamespace Parameter attrnamespace.
 * @param attrname Parameter attrname.
 * @param data Parameter data.
 * @param nbytes Parameter nbytes.
 * @return Resulting status or value.
 */
ssize_t extattr_get_link(const char *path, int attrnamespace,
                         const char *attrname, void *data, size_t nbytes);
/**
 * @brief Function extattr_list_fd.
 * @param fd Parameter fd.
 * @param attrnamespace Parameter attrnamespace.
 * @param data Parameter data.
 * @param nbytes Parameter nbytes.
 * @return Resulting status or value.
 */
ssize_t extattr_list_fd(int fd, int attrnamespace, void *data, size_t nbytes);
/**
 * @brief Function extattr_list_file.
 * @param path Parameter path.
 * @param attrnamespace Parameter attrnamespace.
 * @param data Parameter data.
 * @param nbytes Parameter nbytes.
 * @return Resulting status or value.
 */
ssize_t extattr_list_file(const char *path, int attrnamespace, void *data,
                          size_t nbytes);
/**
 * @brief Function extattr_list_link.
 * @param path Parameter path.
 * @param attrnamespace Parameter attrnamespace.
 * @param data Parameter data.
 * @param nbytes Parameter nbytes.
 * @return Resulting status or value.
 */
ssize_t extattr_list_link(const char *path, int attrnamespace, void *data,
                          size_t nbytes);
/**
 * @brief Function extattr_set_fd.
 * @param fd Parameter fd.
 * @param attrnamespace Parameter attrnamespace.
 * @param attrname Parameter attrname.
 * @param data Parameter data.
 * @param nbytes Parameter nbytes.
 * @return Resulting status or value.
 */
int extattr_set_fd(int fd, int attrnamespace, const char *attrname,
                   const void *data, size_t nbytes);
/**
 * @brief Function extattr_set_file.
 * @param path Parameter path.
 * @param attrnamespace Parameter attrnamespace.
 * @param attrname Parameter attrname.
 * @param data Parameter data.
 * @param nbytes Parameter nbytes.
 * @return Resulting status or value.
 */
int extattr_set_file(const char *path, int attrnamespace, const char *attrname,
                     const void *data, size_t nbytes);
/**
 * @brief Function extattr_set_link.
 * @param path Parameter path.
 * @param attrnamespace Parameter attrnamespace.
 * @param attrname Parameter attrname.
 * @param data Parameter data.
 * @param nbytes Parameter nbytes.
 * @return Resulting status or value.
 */
int extattr_set_link(const char *path, int attrnamespace, const char *attrname,
                     const void *data, size_t nbytes);
/**
 * @brief Function extattr_delete_fd.
 * @param fd Parameter fd.
 * @param attrnamespace Parameter attrnamespace.
 * @param attrname Parameter attrname.
 * @return Resulting status or value.
 */
int extattr_delete_fd(int fd, int attrnamespace, const char *attrname);
/**
 * @brief Function extattr_delete_file.
 * @param path Parameter path.
 * @param attrnamespace Parameter attrnamespace.
 * @param attrname Parameter attrname.
 * @return Resulting status or value.
 */
int extattr_delete_file(const char *path, int attrnamespace,
                        const char *attrname);
/**
 * @brief Function extattr_delete_link.
 * @param path Parameter path.
 * @param attrnamespace Parameter attrnamespace.
 * @param attrname Parameter attrname.
 * @return Resulting status or value.
 */
int extattr_delete_link(const char *path, int attrnamespace,
                        const char *attrname);
/**
 * @brief Function extattr_namespace_to_string.
 * @param attrnamespace Parameter attrnamespace.
 * @param string Parameter string.
 * @return Resulting status or value.
 */
int extattr_namespace_to_string(int attrnamespace, char **string);
/**
 * @brief Function extattr_string_to_namespace.
 * @param string Parameter string.
 * @param attrnamespace Parameter attrnamespace.
 * @return Resulting status or value.
 */
int extattr_string_to_namespace(const char *string, int *attrnamespace);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_EXTATTR_H */
