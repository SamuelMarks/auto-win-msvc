/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-pwdgrp.h> */
/* posix-pwdgrp.h - Strict C89 Header */
#ifndef POSIX_PWDGRP_H
#define POSIX_PWDGRP_H

/**
 * @file posix-pwdgrp.h
 * @brief POSIX user and group database access (pwd.h and grp.h) ported to MSVC.
 *
 * Provides polyfills and structures for reading user (passwd) and group
 * information on Windows systems, mimicking POSIX systems.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-pwdgrp.h>`).
 */

/* clang-format off */
#if defined(_WIN32)
#include <stddef.h>
#elif defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
#include <stddef.h>
#if defined(__WATCOMC__)
#include <../h/sys/types.h>
#include <../h/sys/stat.h>
#undef gid_t
#define gid_t uid_t
#endif
#include <sys/types.h>
#else
#include <grp.h>
#include <pwd.h>
#include <stddef.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#endif
#include "auto-win-msvc-error.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(__WATCOMC__) || defined(__MSDOS__) ||           \
    defined(__DOS__)

#if !defined(_UID_T_DEFINED) && !defined(__WATCOMC__)
#define _UID_T_DEFINED
/** @brief POSIX user identifier type */
typedef unsigned int uid_t;
#endif

#if !defined(_GID_T_DEFINED) && !defined(__WATCOMC__)
#define _GID_T_DEFINED
/** @brief POSIX group identifier type */
typedef unsigned int gid_t;
#endif

#ifndef _POSIX_PWDGRP_PASSWD_DEFINED
#define _POSIX_PWDGRP_PASSWD_DEFINED
#ifndef _STRUCT_PASSWD_DEFINED
#define _STRUCT_PASSWD_DEFINED
#endif
/* ABI_INCOMPATIBLE(STRUCT_LAYOUT): Win32 struct passwd includes FreeBSD
 * pw_change, pw_class, pw_expire, and pw_fields alongside standard POSIX/XSI
 * fields. */
/**
 * @struct passwd
 * @brief Structure containing user account information.
 */
struct passwd {
  char *pw_name;   /**< User's login name. */
  char *pw_passwd; /**< Unencrypted password (always empty or dummy on Windows).
                    */
  uid_t pw_uid;    /**< Numerical user ID (maps to Windows SID RID). */
  gid_t pw_gid;    /**< Numerical group ID. */
  long pw_change;  /**< Password change time. */
  char *pw_class;  /**< User access class. */
  char *pw_gecos;  /**< User name or comment. */
  char *pw_dir;    /**< Initial working directory (user profile path). */
  char *pw_shell;  /**< Program to use as shell. */
  long pw_expire;  /**< Account expiration time. */
  int pw_fields;   /**< Internal: fields filled in. */
};
#endif

#ifndef _POSIX_PWDGRP_GROUP_DEFINED
#define _POSIX_PWDGRP_GROUP_DEFINED
#ifndef _STRUCT_GROUP_DEFINED
#define _STRUCT_GROUP_DEFINED
#endif
/**
 * @struct group
 * @brief Structure containing group account information.
 */
struct group {
  char *gr_name;   /**< The name of the group. */
  char *gr_passwd; /**< The password of the group (always empty or dummy). */
  gid_t gr_gid;    /**< Numerical group ID (maps to Windows SID RID). */
  char **gr_mem;   /**< Pointer to a null-terminated array of member names. */
};
#endif

/**
 * @brief Closes the group database.
 */
void endgrent(void);

/**
 * @brief Reads the next entry from the group database.
 * @return Pointer to a statically allocated group structure, or NULL on error
 * or EOF.
 */
struct group *getgrent(void);

/**
 * @brief Searches the group database for a group with the given ID.
 * @param gid The group ID to search for.
 * @return Pointer to a statically allocated group structure, or NULL on error.
 */
struct group *getgrgid(gid_t gid);

/**
 * @brief Thread-safe version of getgrgid.
 * @param gid The group ID to search for.
 * @param grp Pointer to the group structure to populate.
 * @param buffer Working buffer for strings.
 * @param bufsize Size of the working buffer.
 * @param result Pointer to the returned group pointer (NULL on error).
 * @return 0 on success, or an error number on failure.
 */
int getgrgid_r(gid_t gid, struct group *grp, char *buffer, size_t bufsize,
               struct group **result);

/**
 * @brief Searches the group database for a group with the given name.
 * @param name The group name to search for.
 * @return Pointer to a statically allocated group structure, or NULL on error.
 */
struct group *getgrnam(const char *name);

/**
 * @brief Thread-safe version of getgrnam.
 * @param name The group name to search for.
 * @param grp Pointer to the group structure to populate.
 * @param buffer Working buffer for strings.
 * @param bufsize Size of the working buffer.
 * @param result Pointer to the returned group pointer (NULL on error).
 * @return 0 on success, or an error number on failure.
 */
int getgrnam_r(const char *name, struct group *grp, char *buffer,
               size_t bufsize, struct group **result);

/**
 * @brief Rewinds the group database to the beginning.
 */
void setgrent(void);

/**
 * @brief Calculate supplementary group access list.
 * @param[in] user Username to get groups for.
 * @param[in] group Primary group ID to include.
 * @param[out] groups Buffer to store group IDs.
 * @param[in,out] ngroups Size of groups buffer on input, count of groups on
 * output.
 * @return Number of groups on success, or -1 if the buffer was too small.
 */
int getgrouplist(const char *user, gid_t group, gid_t *groups, int *ngroups);

/**
 * @brief Initialize the supplementary group access list.
 * @param[in] user Username whose supplementary groups are loaded.
 * @param[in] group Additional primary group ID.
 * @return 0 on success, or -1 on error with errno set.
 */
int initgroups(const char *user, gid_t group);

/**
 * @brief Closes the user database.
 */
void endpwent(void);

/**
 * @brief Reads the next entry from the user database.
 * @return Pointer to a statically allocated passwd structure, or NULL on error
 * or EOF.
 */
struct passwd *getpwent(void);

/**
 * @brief Searches the user database for a user with the given name.
 * @param name The user name to search for.
 * @return Pointer to a statically allocated passwd structure, or NULL on error.
 */
struct passwd *getpwnam(const char *name);

/**
 * @brief Thread-safe version of getpwnam.
 * @param name The user name to search for.
 * @param pwd Pointer to the passwd structure to populate.
 * @param buffer Working buffer for strings.
 * @param bufsize Size of the working buffer.
 * @param result Pointer to the returned passwd pointer (NULL on error).
 * @return 0 on success, or an error number on failure.
 */
int getpwnam_r(const char *name, struct passwd *pwd, char *buffer,
               size_t bufsize, struct passwd **result);

/**
 * @brief Searches the user database for a user with the given ID.
 * @param uid The user ID to search for.
 * @return Pointer to a statically allocated passwd structure, or NULL on error.
 */
struct passwd *getpwuid(uid_t uid);

/**
 * @brief Thread-safe version of getpwuid.
 * @param uid The user ID to search for.
 * @param pwd Pointer to the passwd structure to populate.
 * @param buffer Working buffer for strings.
 * @param bufsize Size of the working buffer.
 * @param result Pointer to the returned passwd pointer (NULL on error).
 * @return 0 on success, or an error number on failure.
 */
int getpwuid_r(uid_t uid, struct passwd *pwd, char *buffer, size_t bufsize,
               struct passwd **result);

/**
 * @brief Rewinds the user database to the beginning.
 */
void setpwent(void);

#if defined(_WIN32)
/**
 * @brief Hook table for deterministic Win32 and OOM testing in posix-pwdgrp.
 */
struct posix_pwdgrp_win32_hooks {
  void *(*malloc_fn)(size_t sz);     /**< Heap allocator hook. */
  int (*is_valid_sid_fn)(void *sid); /**< IsValidSid hook. */
  unsigned char *(*sid_sub_auth_count_fn)(
      void *sid); /**< GetSidSubAuthorityCount hook. */
  unsigned long *(*sid_sub_auth_fn)(
      void *sid, unsigned long idx); /**< GetSidSubAuthority hook. */
  int (*lookup_account_fn)(const char *name, void *sid, unsigned long *cb_sid,
                           char *dom, unsigned long *cb_dom,
                           int *pe_use);    /**< LookupAccountNameA hook. */
  unsigned long (*get_last_error_fn)(void); /**< GetLastError hook. */
  int (*wide_to_utf8_fn)(const unsigned short *wstr, char *out,
                         int out_sz); /**< WideCharToMultiByte hook. */
  int (*utf8_to_wide_fn)(const char *str, unsigned short *out,
                         int out_sz); /**< MultiByteToWideChar hook. */
  unsigned long (*net_group_enum_fn)(
      unsigned char **buf, unsigned long *entries_read,
      unsigned long *total_entries,
      size_t *resume); /**< NetLocalGroupEnum hook. */
  unsigned long (*net_user_enum_fn)(unsigned char **buf,
                                    unsigned long *entries_read,
                                    unsigned long *total_entries,
                                    size_t *resume); /**< NetUserEnum hook. */
  unsigned long (*net_user_get_info_fn)(
      const unsigned short *wname,
      unsigned char **buf);                    /**< NetUserGetInfo hook. */
  unsigned long (*net_buf_free_fn)(void *buf); /**< NetApiBufferFree hook. */
};

/**
 * @brief Installs or resets Win32 and allocator hooks for posix-pwdgrp tests.
 * @param[in] hooks Pointer to hook table, or NULL to restore real Win32 APIs.
 */
void posix_pwdgrp_set_win32_hooks(const struct posix_pwdgrp_win32_hooks *hooks);
#endif

#else /* !_WIN32 */

/**
 * @struct posix_bsd_passwd
 * @brief BSD-compatible passwd record extending POSIX struct passwd with
 * pw_change, pw_class, pw_expire, and pw_fields.
 */
struct posix_bsd_passwd {
  char *pw_name;    /**< User's login name. */
  char *pw_passwd;  /**< Encrypted password string. */
  uid_t pw_uid;     /**< Numerical user ID. */
  gid_t pw_gid;     /**< Numerical group ID. */
  time_t pw_change; /**< Password change time. */
  char *pw_class;   /**< User access class. */
  char *pw_gecos;   /**< User real name or comment. */
  char *pw_dir;     /**< Initial working directory. */
  char *pw_shell;   /**< Program to use as shell. */
  time_t pw_expire; /**< Account expiration time. */
  int pw_fields;    /**< Bitmask of populated fields. */
};

#if defined(AUTO_WIN_MSVC_BSD_PASSWD) && !defined(__FreeBSD__) &&              \
    !defined(__OpenBSD__) && !defined(__NetBSD__)
/**
 * @struct passwd
 * @brief BSD-compatible struct passwd definition active under
 * AUTO_WIN_MSVC_BSD_PASSWD on non-BSD POSIX systems.
 */
struct passwd {
  char *pw_name;    /**< User's login name. */
  char *pw_passwd;  /**< Encrypted password string. */
  uid_t pw_uid;     /**< Numerical user ID. */
  gid_t pw_gid;     /**< Numerical group ID. */
  time_t pw_change; /**< Password change time. */
  char *pw_class;   /**< User access class. */
  char *pw_gecos;   /**< User real name or comment. */
  char *pw_dir;     /**< Initial working directory. */
  char *pw_shell;   /**< Program to use as shell. */
  time_t pw_expire; /**< Account expiration time. */
  int pw_fields;    /**< Bitmask of populated fields. */
};

/**
 * @brief Look up BSD-extended passwd entry by user name.
 * @param[in] name Login name to search for.
 * @return Pointer to static BSD passwd record, or NULL if not found.
 */
struct passwd *posix_bsd_getpwnam(const char *name);

/**
 * @brief Look up BSD-extended passwd entry by UID.
 * @param[in] uid Numerical user ID to search for.
 * @return Pointer to static BSD passwd record, or NULL if not found.
 */
struct passwd *posix_bsd_getpwuid(uid_t uid);

/**
 * @brief Read next BSD-extended passwd entry from password database.
 * @return Pointer to static BSD passwd record, or NULL on EOF or error.
 */
struct passwd *posix_bsd_getpwent(void);

/**
 * @brief Thread-safe BSD-extended password lookup by user name.
 * @param[in] name Login name to search for.
 * @param[out] pwd Destination BSD passwd structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Size of buffer in bytes.
 * @param[out] result Receives pwd on match or NULL if not found or on error.
 * @return 0 on success, or errno code on error.
 */
int posix_bsd_getpwnam_r(const char *name, struct passwd *pwd, char *buffer,
                         size_t bufsize, struct passwd **result);

/**
 * @brief Thread-safe BSD-extended password lookup by UID.
 * @param[in] uid Numerical user ID to search for.
 * @param[out] pwd Destination BSD passwd structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Size of buffer in bytes.
 * @param[out] result Receives pwd on match or NULL if not found or on error.
 * @return 0 on success, or errno code on error.
 */
int posix_bsd_getpwuid_r(uid_t uid, struct passwd *pwd, char *buffer,
                         size_t bufsize, struct passwd **result);

/** @brief Redirect getpwnam to BSD-extended posix_bsd_getpwnam. */
#define getpwnam posix_bsd_getpwnam
/** @brief Redirect getpwuid to BSD-extended posix_bsd_getpwuid. */
#define getpwuid posix_bsd_getpwuid
/** @brief Redirect getpwent to BSD-extended posix_bsd_getpwent. */
#define getpwent posix_bsd_getpwent
/** @brief Redirect getpwnam_r to BSD-extended posix_bsd_getpwnam_r. */
#define getpwnam_r posix_bsd_getpwnam_r
/** @brief Redirect getpwuid_r to BSD-extended posix_bsd_getpwuid_r. */
#define getpwuid_r posix_bsd_getpwuid_r
#else
/**
 * @brief Look up BSD-extended passwd entry by user name.
 * @param[in] name Login name to search for.
 * @return Pointer to static BSD passwd record, or NULL if not found.
 */
struct posix_bsd_passwd *posix_bsd_getpwnam(const char *name);

/**
 * @brief Look up BSD-extended passwd entry by UID.
 * @param[in] uid Numerical user ID to search for.
 * @return Pointer to static BSD passwd record, or NULL if not found.
 */
struct posix_bsd_passwd *posix_bsd_getpwuid(uid_t uid);

/**
 * @brief Read next BSD-extended passwd entry from password database.
 * @return Pointer to static BSD passwd record, or NULL on EOF or error.
 */
struct posix_bsd_passwd *posix_bsd_getpwent(void);

/**
 * @brief Thread-safe BSD-extended password lookup by user name.
 * @param[in] name Login name to search for.
 * @param[out] pwd Destination BSD passwd structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Size of buffer in bytes.
 * @param[out] result Receives pwd on match or NULL if not found or on error.
 * @return 0 on success, or errno code on error.
 */
int posix_bsd_getpwnam_r(const char *name, struct posix_bsd_passwd *pwd,
                         char *buffer, size_t bufsize,
                         struct posix_bsd_passwd **result);

/**
 * @brief Thread-safe BSD-extended password lookup by UID.
 * @param[in] uid Numerical user ID to search for.
 * @param[out] pwd Destination BSD passwd structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Size of buffer in bytes.
 * @param[out] result Receives pwd on match or NULL if not found or on error.
 * @return 0 on success, or errno code on error.
 */
int posix_bsd_getpwuid_r(uid_t uid, struct posix_bsd_passwd *pwd, char *buffer,
                         size_t bufsize, struct posix_bsd_passwd **result);
#endif

#if defined(__EMSCRIPTEN__)
/**
 * @brief Calculate supplementary group access list on Emscripten.
 * @param[in] user Username to get groups for.
 * @param[in] group Primary group ID to include.
 * @param[out] groups Buffer to store group IDs.
 * @param[in,out] ngroups Size of groups buffer on input, count of groups on
 * output.
 * @return Number of groups on success, or -1 if the buffer was too small.
 */
int getgrouplist(const char *user, gid_t group, gid_t *groups, int *ngroups);
#endif

#if !defined(__USE_MISC) && !defined(__USE_XOPEN)
/**
 * @brief Function setgrent.
 */
extern void setgrent(void);
/**
 * @brief Function getgrent.
 * @return Resulting status or value.
 */
extern struct group *getgrent(void);
/**
 * @brief Function endgrent.
 */
extern void endgrent(void);
/**
 * @brief Function setpwent.
 */
extern void setpwent(void);
/**
 * @brief Function getpwent.
 * @return Resulting status or value.
 */
extern struct passwd *getpwent(void);
/**
 * @brief Function endpwent.
 */
extern void endpwent(void);
#endif

#if !defined(__USE_POSIX)
/**
 * @brief Function getgrgid_r.
 * @param gid Parameter gid.
 * @param grp Parameter grp.
 * @param buf Parameter buf.
 * @param buflen Parameter buflen.
 * @param result Parameter result.
 * @return Resulting status or value.
 */
extern int getgrgid_r(gid_t gid, struct group *grp, char *buf, size_t buflen,
                      struct group **result);
/**
 * @brief Function getgrnam_r.
 * @param name Parameter name.
 * @param grp Parameter grp.
 * @param buf Parameter buf.
 * @param buflen Parameter buflen.
 * @param result Parameter result.
 * @return Resulting status or value.
 */
extern int getgrnam_r(const char *name, struct group *grp, char *buf,
                      size_t buflen, struct group **result);
/**
 * @brief Function getpwuid_r.
 * @param uid Parameter uid.
 * @param pwd Parameter pwd.
 * @param buf Parameter buf.
 * @param buflen Parameter buflen.
 * @param result Parameter result.
 * @return Resulting status or value.
 */
extern int getpwuid_r(uid_t uid, struct passwd *pwd, char *buf, size_t buflen,
                      struct passwd **result);
/**
 * @brief Function getpwnam_r.
 * @param name Parameter name.
 * @param pwd Parameter pwd.
 * @param buf Parameter buf.
 * @param buflen Parameter buflen.
 * @param result Parameter result.
 * @return Resulting status or value.
 */
extern int getpwnam_r(const char *name, struct passwd *pwd, char *buf,
                      size_t buflen, struct passwd **result);
#endif

#endif /* _WIN32 */

#if !defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) &&   \
    !defined(__NetBSD__)
/**
 * @brief Return user name for a given UID.
 * @param[in] uid User ID.
 * @param[in] nouser If non-zero, return NULL if UID is unknown, otherwise
 * numeric string.
 * @return User name string or NULL.
 */
const char *user_from_uid(uid_t uid, int nouser);

/**
 * @brief Return group name for a given GID.
 * @param[in] gid Group ID.
 * @param[in] nogroup If non-zero, return NULL if GID is unknown, otherwise
 * numeric string.
 * @return Group name string or NULL.
 */
const char *group_from_gid(gid_t gid, int nogroup);

/**
 * @brief Rewind password database and optionally keep open.
 * @param[in] stayopen Non-zero to keep database open.
 * @return Always 1.
 */
int setpassent(int stayopen);

/**
 * @brief Rewind group database and optionally keep open.
 * @param[in] stayopen Non-zero to keep database open.
 * @return Always 1.
 */
int setgroupent(int stayopen);
#endif

#if !defined(__FreeBSD__) && !defined(__OpenBSD__) && !defined(__NetBSD__)
/**
 * @brief Look up UID for a given user name.
 * @param[in] name User name.
 * @param[out] uid Pointer receiving UID.
 * @return 0 on success, -1 if not found.
 */
int uid_from_user(const char *name, uid_t *uid);

/**
 * @brief Look up GID for a given group name.
 * @param[in] name Group name.
 * @param[out] gid Pointer receiving GID.
 * @return 0 on success, -1 if not found.
 */
int gid_from_group(const char *name, gid_t *gid);

/**
 * @brief Register custom user database lookup callbacks.
 * @return Always 0.
 * @param a_setpassent Parameter a_setpassent.
 * @param a_endpwent Parameter a_endpwent.
 * @param a_getpwnam Parameter a_getpwnam.
 * @param a_getpwuid Parameter a_getpwuid.
 */
int pwcache_userdb(int (*a_setpassent)(int), void (*a_endpwent)(void),
                   struct passwd *(*a_getpwnam)(const char *),
                   struct passwd *(*a_getpwuid)(uid_t));

/**
 * @brief Register custom group database lookup callbacks.
 * @return Always 0.
 * @param a_setgroupent Parameter a_setgroupent.
 * @param a_endgrent Parameter a_endgrent.
 * @param a_getgrnam Parameter a_getgrnam.
 * @param a_getgrgid Parameter a_getgrgid.
 */
int pwcache_groupdb(int (*a_setgroupent)(int), void (*a_endgrent)(void),
                    struct group *(*a_getgrnam)(const char *),
                    struct group *(*a_getgrgid)(gid_t));
#endif

#ifndef _PASSWORD_EFMT1
/** @brief Extended password encryption format prefix character. */
#define _PASSWORD_EFMT1 '_'
#endif

#ifndef _PASSWORD_LEN
/** @brief Maximum password length excluding terminating NUL byte. */
#define _PASSWORD_LEN 128
#endif

#ifndef _PWF
/**
 * @brief Bitmask constructor for FreeBSD struct passwd pw_fields flags.
 * @param x Zero-based field bit index.
 */
#define _PWF(x) (1 << (x))
#endif

#ifndef _PWF_NAME
/** @brief Bitmask indicating pw_name was populated. */
#define _PWF_NAME _PWF(0)
#endif
#ifndef _PWF_PASSWD
/** @brief Bitmask indicating pw_passwd was populated. */
#define _PWF_PASSWD _PWF(1)
#endif
#ifndef _PWF_UID
/** @brief Bitmask indicating pw_uid was populated. */
#define _PWF_UID _PWF(2)
#endif
#ifndef _PWF_GID
/** @brief Bitmask indicating pw_gid was populated. */
#define _PWF_GID _PWF(3)
#endif
#ifndef _PWF_CHANGE
/** @brief Bitmask indicating pw_change was populated. */
#define _PWF_CHANGE _PWF(4)
#endif
#ifndef _PWF_CLASS
/** @brief Bitmask indicating pw_class was populated. */
#define _PWF_CLASS _PWF(5)
#endif
#ifndef _PWF_GECOS
/** @brief Bitmask indicating pw_gecos was populated. */
#define _PWF_GECOS _PWF(6)
#endif
#ifndef _PWF_DIR
/** @brief Bitmask indicating pw_dir was populated. */
#define _PWF_DIR _PWF(7)
#endif
#ifndef _PWF_SHELL
/** @brief Bitmask indicating pw_shell was populated. */
#define _PWF_SHELL _PWF(8)
#endif
#ifndef _PWF_EXPIRE
/** @brief Bitmask indicating pw_expire was populated. */
#define _PWF_EXPIRE _PWF(9)
#endif
#ifndef _PWF_SOURCE
/** @brief Bitmask covering the password database source bits in pw_fields. */
#define _PWF_SOURCE 0x3000
#endif
#ifndef _PWF_FILES
/** @brief Bitmask indicating entry originated from local /etc/passwd files. */
#define _PWF_FILES 0x1000
#endif
#ifndef _PWF_NIS
/** @brief Bitmask indicating entry originated from NIS/YP. */
#define _PWF_NIS 0x2000
#endif
#ifndef _PWF_HESIOD
/** @brief Bitmask indicating entry originated from Hesiod. */
#define _PWF_HESIOD 0x3000
#endif

/**
 * @brief Portable initgroups stub validating user pointer.
 * @param[in] user Username whose supplementary groups are loaded.
 * @param[in] group Additional primary group ID.
 * @return 0 on success, or -1 with errno=EINVAL if user is NULL.
 */
int posix_initgroups(const char *user, gid_t group);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_PWDGRP_H */
