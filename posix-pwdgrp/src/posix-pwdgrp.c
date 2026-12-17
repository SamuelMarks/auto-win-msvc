/* posix-pwdgrp.c - Strict C89 Implementation */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__WATCOMC__) || defined(__DOS__) || defined(__MSDOS__) ||          \
    defined(__linux__) || defined(__CYGWIN__) || defined(__APPLE__) ||         \
    defined(__EMSCRIPTEN__)

/**
 * @file posix-pwdgrp.c
 * @brief Implementation of POSIX pwd.h and grp.h user/group database polyfills.
 */

/* clang-format off */
#if !defined(_WIN32)
#ifndef _DEFAULT_SOURCE
/** @brief Macro _DEFAULT_SOURCE. */
#define _DEFAULT_SOURCE 1
#endif
#ifndef _BSD_SOURCE
/** @brief Macro _BSD_SOURCE. */
#define _BSD_SOURCE 1
#endif
#ifndef _XOPEN_SOURCE
/** @brief Macro _XOPEN_SOURCE. */
#define _XOPEN_SOURCE 700
#endif
#endif

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <errno.h>
#include <lm.h>
#include <sddl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winnls.h>
#include "posix-pwdgrp.h"
#elif defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "posix-pwdgrp.h"
#else
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "posix-pwdgrp.h"
#endif
/* clang-format on */

#ifndef PWDGRP_U_FMT
/** @brief Macro PWDGRP_U_FMT. */
#define PWDGRP_U_FMT "%u"
#endif

#ifdef _WIN32

#ifndef ENOENT
#define ENOENT 2
#endif
#ifndef ERANGE
#define ERANGE 34
#endif
#ifndef EINVAL
#define EINVAL 22
#endif
#ifndef ENOMEM
#define ENOMEM 12
#endif
#ifndef EIO
#define EIO 5
#endif

#if defined(_MSC_VER)
#define PWDGRP_THREAD_LOCAL __declspec(thread)
#elif defined(__GNUC__) || defined(__clang__)
#define PWDGRP_THREAD_LOCAL __thread
#else
#define PWDGRP_THREAD_LOCAL
#endif

static void *default_pwdgrp_malloc(size_t sz) { return malloc(sz); }

static int default_is_valid_sid(void *sid) {
  return (int)IsValidSid((PSID)sid);
}

static unsigned char *default_sid_sub_auth_count(void *sid) {
  return (unsigned char *)GetSidSubAuthorityCount((PSID)sid);
}

static unsigned long *default_sid_sub_auth(void *sid, unsigned long idx) {
  return (unsigned long *)GetSidSubAuthority((PSID)sid, (DWORD)idx);
}

static int default_lookup_account(const char *name, void *sid,
                                  unsigned long *cb_sid, char *dom,
                                  unsigned long *cb_dom, int *pe_use) {
  SID_NAME_USE u = SidTypeUnknown;
  BOOL ok = LookupAccountNameA(NULL, name, (PSID)sid, (LPDWORD)cb_sid, dom,
                               (LPDWORD)cb_dom, &u);
  *pe_use = (int)u;
  return (int)ok;
}

static unsigned long default_get_last_error(void) {
  return (unsigned long)GetLastError();
}

static int default_wide_to_utf8(const unsigned short *wstr, char *out,
                                int out_sz) {
  return WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)wstr, -1, out, out_sz, NULL,
                             NULL);
}

static int default_utf8_to_wide(const char *str, unsigned short *out,
                                int out_sz) {
  return MultiByteToWideChar(CP_UTF8, 0, str, -1, (LPWSTR)out, out_sz);
}

static unsigned long default_net_group_enum(unsigned char **buf,
                                            unsigned long *entries_read,
                                            unsigned long *total_entries,
                                            size_t *resume) {
  DWORD_PTR res = (DWORD_PTR)(*resume);
  NET_API_STATUS st =
      NetLocalGroupEnum(NULL, 0, buf, MAX_PREFERRED_LENGTH,
                        (LPDWORD)entries_read, (LPDWORD)total_entries, &res);
  *resume = (size_t)res;
  return (unsigned long)st;
}

static unsigned long default_net_user_enum(unsigned char **buf,
                                           unsigned long *entries_read,
                                           unsigned long *total_entries,
                                           size_t *resume) {
  DWORD res = (DWORD)(*resume);
  NET_API_STATUS st =
      NetUserEnum(NULL, 0, FILTER_NORMAL_ACCOUNT, buf, MAX_PREFERRED_LENGTH,
                  (LPDWORD)entries_read, (LPDWORD)total_entries, &res);
  *resume = (size_t)res;
  return (unsigned long)st;
}

static unsigned long default_net_user_get_info(const unsigned short *wname,
                                               unsigned char **buf) {
  return (unsigned long)NetUserGetInfo(NULL, (LPCWSTR)wname, 4, buf);
}

static unsigned long default_net_buf_free(void *buf) {
  return (unsigned long)NetApiBufferFree(buf);
}

static void *(*g_pwdgrp_malloc)(size_t) = default_pwdgrp_malloc;
static int (*g_is_valid_sid)(void *) = default_is_valid_sid;
static unsigned char *(*g_sid_sub_auth_count)(void *) =
    default_sid_sub_auth_count;
static unsigned long *(*g_sid_sub_auth)(void *,
                                        unsigned long) = default_sid_sub_auth;
static int (*g_lookup_account)(const char *, void *, unsigned long *, char *,
                               unsigned long *, int *) = default_lookup_account;
static unsigned long (*g_get_last_error)(void) = default_get_last_error;
static int (*g_wide_to_utf8)(const unsigned short *, char *,
                             int) = default_wide_to_utf8;
static int (*g_utf8_to_wide)(const char *, unsigned short *,
                             int) = default_utf8_to_wide;
static unsigned long (*g_net_group_enum)(unsigned char **, unsigned long *,
                                         unsigned long *,
                                         size_t *) = default_net_group_enum;
static unsigned long (*g_net_user_enum)(unsigned char **, unsigned long *,
                                        unsigned long *,
                                        size_t *) = default_net_user_enum;
static unsigned long (*g_net_user_get_info)(
    const unsigned short *, unsigned char **) = default_net_user_get_info;
static unsigned long (*g_net_buf_free)(void *) = default_net_buf_free;

void posix_pwdgrp_set_win32_hooks(
    const struct posix_pwdgrp_win32_hooks *hooks) {
  if (hooks == NULL) {
    g_pwdgrp_malloc = default_pwdgrp_malloc;
    g_is_valid_sid = default_is_valid_sid;
    g_sid_sub_auth_count = default_sid_sub_auth_count;
    g_sid_sub_auth = default_sid_sub_auth;
    g_lookup_account = default_lookup_account;
    g_get_last_error = default_get_last_error;
    g_wide_to_utf8 = default_wide_to_utf8;
    g_utf8_to_wide = default_utf8_to_wide;
    g_net_group_enum = default_net_group_enum;
    g_net_user_enum = default_net_user_enum;
    g_net_user_get_info = default_net_user_get_info;
    g_net_buf_free = default_net_buf_free;
  } else {
    g_pwdgrp_malloc = hooks->malloc_fn;
    g_is_valid_sid = hooks->is_valid_sid_fn;
    g_sid_sub_auth_count = hooks->sid_sub_auth_count_fn;
    g_sid_sub_auth = hooks->sid_sub_auth_fn;
    g_lookup_account = hooks->lookup_account_fn;
    g_get_last_error = hooks->get_last_error_fn;
    g_wide_to_utf8 = hooks->wide_to_utf8_fn;
    g_utf8_to_wide = hooks->utf8_to_wide_fn;
    g_net_group_enum = hooks->net_group_enum_fn;
    g_net_user_enum = hooks->net_user_enum_fn;
    g_net_user_get_info = hooks->net_user_get_info_fn;
    g_net_buf_free = hooks->net_buf_free_fn;
  }
}

static PWDGRP_THREAD_LOCAL struct passwd static_pwd;
static PWDGRP_THREAD_LOCAL char static_pwd_buffer[2048];

static PWDGRP_THREAD_LOCAL struct group static_grp;
static PWDGRP_THREAD_LOCAL char static_grp_buffer[2048];

static PWDGRP_THREAD_LOCAL size_t pwd_enum_resume_handle = 0;
static PWDGRP_THREAD_LOCAL LPUSER_INFO_0 current_pwd_info = NULL;
static PWDGRP_THREAD_LOCAL unsigned long current_pwd_entries_read = 0;
static PWDGRP_THREAD_LOCAL unsigned long current_pwd_entry_index = 0;

static PWDGRP_THREAD_LOCAL size_t grp_enum_resume_handle = 0;
static PWDGRP_THREAD_LOCAL LPLOCALGROUP_INFO_0 current_grp_info = NULL;
static PWDGRP_THREAD_LOCAL unsigned long current_grp_entries_read = 0;
static PWDGRP_THREAD_LOCAL unsigned long current_grp_entry_index = 0;

/**
 * @brief Copies a NUL-terminated string into a caller-supplied scratch buffer.
 * @param[in,out] buffer Pointer to current write cursor in scratch buffer.
 * @param[in,out] bufsize Pointer to remaining byte capacity in scratch buffer.
 * @param[in] src Source NUL-terminated string to copy.
 * @param[out] out_res Receives pointer to copied string inside buffer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY if buffer is too small.
 */
static NO_DISCARD auto_win_msvc_error_t copy_string(char **buffer,
                                                    size_t *bufsize,
                                                    const char *src,
                                                    char **out_res) {
  size_t len = strlen(src);
  char *res;
  if (len + 1 > *bufsize) {
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  res = *buffer;
  if (len > 0) {
#if defined(_MSC_VER)
    if (memcpy_s(res, *bufsize, src, len) != 0) {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
#else
    memcpy(res, src, len);
#endif
  }
  res[len] = '\0';
  *buffer += (len + 1);
  *bufsize -= (len + 1);
  *out_res = res;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Extracts the Relative Identifier (RID) from a Windows SID.
 * @param[in] sid Pointer to the Windows SID structure.
 * @param[out] out_rid Receives the extracted numeric UID/GID RID.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if the SID is invalid.
 */
static NO_DISCARD auto_win_msvc_error_t sid_to_rid(PSID sid, uid_t *out_rid) {
  unsigned char *count;
  if (!g_is_valid_sid(sid)) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  count = g_sid_sub_auth_count(sid);
  if (count == NULL || *count == 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_rid = (uid_t)(*g_sid_sub_auth(sid, (unsigned long)(*count - 1)));
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Resolves a Windows account name into a heap-allocated SID.
 * @param[in] name Account name to look up.
 * @param[out] peUse Receives the SID_NAME_USE account classification.
 * @param[out] out_sid Receives the heap-allocated SID pointer on success.
 * @return AUTO_WIN_MSVC_SUCCESS on success, AUTO_WIN_MSVC_ERROR_NOT_FOUND if
 * the account cannot be mapped, or AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY on
 * allocation failure.
 */
static NO_DISCARD auto_win_msvc_error_t get_sid_from_name(const char *name,
                                                          int *peUse,
                                                          PSID *out_sid) {
  unsigned long cbSid = 0;
  unsigned long cbDomain = 0;
  PSID sid = NULL;
  char *domain = NULL;

  if (!g_lookup_account(name, NULL, &cbSid, NULL, &cbDomain, peUse)) {
    if (g_get_last_error() != ERROR_INSUFFICIENT_BUFFER) {
      return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
    }
  }
  sid = (PSID)g_pwdgrp_malloc((size_t)cbSid);
  if (sid == NULL) {
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  domain = (char *)g_pwdgrp_malloc((size_t)cbDomain);
  if (domain == NULL) {
    free(sid);
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  if (!g_lookup_account(name, sid, &cbSid, domain, &cbDomain, peUse)) {
    free(sid);
    free(domain);
    return AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  }
  free(domain);
  *out_sid = sid;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Converts a UTF-16 string into a newly allocated UTF-8 string.
 * @param[in] wstr Source NUL-terminated UTF-16 string.
 * @param[out] out_str Receives the newly allocated UTF-8 string on success.
 * @return AUTO_WIN_MSVC_SUCCESS on success,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if wstr is NULL or invalid,
 * AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY on allocation failure, or
 * AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED if conversion fails.
 */
static NO_DISCARD auto_win_msvc_error_t
utf16_to_utf8(const unsigned short *wstr, char **out_str) {
  int size_needed;
  char *strTo;
  if (wstr == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  size_needed = g_wide_to_utf8(wstr, NULL, 0);
  if (size_needed <= 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  strTo = (char *)g_pwdgrp_malloc((size_t)size_needed);
  if (strTo == NULL) {
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  if (g_wide_to_utf8(wstr, strTo, size_needed) <= 0) {
    free(strTo);
    return AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED;
  }
  *out_str = strTo;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Populates a POSIX group structure using a caller-provided scratch
 * buffer.
 * @param[out] grp Group structure to populate.
 * @param[in] gid Numeric group identifier.
 * @param[in] name Group name string.
 * @param[out] buffer Scratch buffer for string and member-pointer storage.
 * @param[in] bufsize Capacity of buffer in bytes.
 * @param[out] result Receives grp on success.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY if buffer is too small.
 */
static NO_DISCARD auto_win_msvc_error_t
populate_group_record(struct group *grp, gid_t gid, const char *name,
                      char *buffer, size_t bufsize, struct group **result) {
  size_t align_offset;
  auto_win_msvc_error_t rc;
  grp->gr_gid = gid;
  rc = copy_string(&buffer, &bufsize, name, &grp->gr_name);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return rc;
  }
  rc = copy_string(&buffer, &bufsize, "*", &grp->gr_passwd);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return rc;
  }
  align_offset = (size_t)buffer % sizeof(char *);
  if (align_offset != 0) {
    align_offset = sizeof(char *) - align_offset;
    if (bufsize < align_offset) {
      return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
    }
    buffer += align_offset;
    bufsize -= align_offset;
  }
  if (bufsize < sizeof(char *)) {
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  grp->gr_mem = (char **)buffer;
  grp->gr_mem[0] = NULL;
  *result = grp;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Populates a POSIX passwd structure using a caller-provided scratch
 * buffer.
 * @param[out] pwd Passwd structure to populate.
 * @param[in] uid Numeric user identifier.
 * @param[in] name Login name string.
 * @param[in] gecos User full name or comment string.
 * @param[in] dir Home directory path string.
 * @param[out] buffer Scratch buffer for string storage.
 * @param[in] bufsize Capacity of buffer in bytes.
 * @param[out] result Receives pwd on success.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY if buffer is too small.
 */
static NO_DISCARD auto_win_msvc_error_t populate_passwd_record(
    struct passwd *pwd, uid_t uid, const char *name, const char *gecos,
    const char *dir, char *buffer, size_t bufsize, struct passwd **result) {
  auto_win_msvc_error_t rc;
  pwd->pw_uid = uid;
  pwd->pw_gid = uid;
  pwd->pw_change = 0;
  pwd->pw_expire = 0;
  pwd->pw_fields = _PWF_NAME | _PWF_PASSWD | _PWF_UID | _PWF_GID | _PWF_DIR |
                   _PWF_GECOS | _PWF_SHELL | _PWF_FILES;
  rc = copy_string(&buffer, &bufsize, name, &pwd->pw_name);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return rc;
  }
  rc = copy_string(&buffer, &bufsize, "*", &pwd->pw_passwd);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return rc;
  }
  pwd->pw_class = pwd->pw_passwd + 1;
  rc = copy_string(&buffer, &bufsize, dir, &pwd->pw_dir);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return rc;
  }
  rc = copy_string(&buffer, &bufsize, gecos, &pwd->pw_gecos);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return rc;
  }
  rc = copy_string(&buffer, &bufsize, "cmd.exe", &pwd->pw_shell);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return rc;
  }
  *result = pwd;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Closes the group database and releases enumeration buffers.
 */
void endgrent(void) {
  if (current_grp_info != NULL) {
    if (g_net_buf_free(current_grp_info) != NERR_Success) {
      errno = EIO;
    }
    current_grp_info = NULL;
  }
  current_grp_entries_read = 0;
  current_grp_entry_index = 0;
  grp_enum_resume_handle = 0;
}

/**
 * @brief Rewinds the group database enumeration cursor.
 */
void setgrent(void) { endgrent(); }

/**
 * @brief Reads the next entry from the group database.
 * @return Pointer to a thread-local group structure, or NULL on EOF or error.
 */
struct group *getgrent(void) {
  unsigned long total_entries = 0;
  unsigned long nStatus;
  char *utf8_name = NULL;
  struct group *res;
  auto_win_msvc_error_t rc;

  if (current_grp_entry_index >= current_grp_entries_read) {
    if (current_grp_info != NULL) {
      unsigned long free_st = g_net_buf_free(current_grp_info);
      current_grp_info = NULL;
      if (free_st != NERR_Success) {
        errno = EIO;
        return NULL;
      }
    }
    current_grp_entries_read = 0;
    current_grp_entry_index = 0;

    nStatus = g_net_group_enum((unsigned char **)&current_grp_info,
                               &current_grp_entries_read, &total_entries,
                               &grp_enum_resume_handle);
    if (nStatus != NERR_Success && nStatus != ERROR_MORE_DATA) {
      return NULL;
    }
    if (current_grp_entries_read == 0) {
      return NULL;
    }
  }

  rc = utf16_to_utf8(
      (const unsigned short *)current_grp_info[current_grp_entry_index]
          .lgrpi0_name,
      &utf8_name);
  current_grp_entry_index++;
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return NULL;
  }
  res = getgrnam(utf8_name);
  free(utf8_name);
  return res;
}

/**
 * @brief Thread-safe group lookup by name.
 * @param[in] name Group name to search for.
 * @param[out] grp Destination group structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Capacity of buffer in bytes.
 * @param[out] result Receives grp on match or NULL on failure.
 * @return 0 on success, or an errno value on error.
 */
int getgrnam_r(const char *name, struct group *grp, char *buffer,
               size_t bufsize, struct group **result) {
  int peUse = 0;
  PSID sid = NULL;
  gid_t gid = 0;

  if (!name || !grp || !buffer || !result) {
    return EINVAL;
  }
  *result = NULL;

  if (get_sid_from_name(name, &peUse, &sid) != AUTO_WIN_MSVC_SUCCESS) {
    if (strcmp(name, "root") == 0 || strcmp(name, "wheel") == 0 ||
        strcmp(name, "users") == 0) {
      gid = (strcmp(name, "users") == 0) ? (gid_t)100 : (gid_t)0;
      return (populate_group_record(grp, gid, name, buffer, bufsize, result) ==
              AUTO_WIN_MSVC_SUCCESS)
                 ? 0
                 : ERANGE;
    }
    return ENOENT;
  }

  if (peUse != SidTypeAlias && peUse != SidTypeGroup &&
      peUse != SidTypeWellKnownGroup) {
    free(sid);
    return ENOENT;
  }
  if (sid_to_rid(sid, &gid) != AUTO_WIN_MSVC_SUCCESS) {
    free(sid);
    return EINVAL;
  }
  free(sid);
  return (populate_group_record(grp, gid, name, buffer, bufsize, result) ==
          AUTO_WIN_MSVC_SUCCESS)
             ? 0
             : ERANGE;
}

/**
 * @brief Searches the group database for a group with the given name.
 * @param[in] name Group name to search for.
 * @return Pointer to thread-local group structure, or NULL if not found.
 */
struct group *getgrnam(const char *name) {
  struct group *res = NULL;
  if (getgrnam_r(name, &static_grp, static_grp_buffer,
                 sizeof(static_grp_buffer), &res) == 0) {
    return res;
  }
  return NULL;
}

/**
 * @brief Thread-safe group lookup by numeric GID.
 * @param[in] gid Group ID to search for.
 * @param[out] grp Destination group structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Capacity of buffer in bytes.
 * @param[out] result Receives grp on match or NULL on failure.
 * @return 0 on success, or an errno value on error.
 */
int getgrgid_r(gid_t gid, struct group *grp, char *buffer, size_t bufsize,
               struct group **result) {
  LPLOCALGROUP_INFO_0 groupInfo = NULL;
  unsigned long entriesRead = 0;
  unsigned long totalEntries = 0;
  size_t resumeHandle = 0;
  unsigned long nStatus;
  unsigned long i;
  char *found_name = NULL;

  if (!grp || !buffer || !result) {
    return EINVAL;
  }
  *result = NULL;

  do {
    nStatus = g_net_group_enum((unsigned char **)&groupInfo, &entriesRead,
                               &totalEntries, &resumeHandle);
    if (nStatus == NERR_Success || nStatus == ERROR_MORE_DATA) {
      for (i = 0; i < entriesRead && found_name == NULL; ++i) {
        char *utf8_name = NULL;
        if (utf16_to_utf8((const unsigned short *)groupInfo[i].lgrpi0_name,
                          &utf8_name) == AUTO_WIN_MSVC_SUCCESS) {
          int peUse = 0;
          PSID sid = NULL;
          if (get_sid_from_name(utf8_name, &peUse, &sid) ==
              AUTO_WIN_MSVC_SUCCESS) {
            uid_t r_uid = 0;
            if (sid_to_rid(sid, &r_uid) == AUTO_WIN_MSVC_SUCCESS &&
                r_uid == gid) {
              found_name = utf8_name;
            }
            free(sid);
          }
          if (found_name == NULL) {
            free(utf8_name);
          }
        }
      }
      if (groupInfo != NULL) {
        unsigned long free_st = g_net_buf_free(groupInfo);
        groupInfo = NULL;
        if (free_st != NERR_Success) {
          if (found_name != NULL) {
            free(found_name);
          }
          return EIO;
        }
      }
    }
  } while (nStatus == ERROR_MORE_DATA && found_name == NULL);

  if (found_name != NULL) {
    int res = getgrnam_r(found_name, grp, buffer, bufsize, result);
    free(found_name);
    return res;
  }

  if ((unsigned int)gid < 65536U) {
    const char *fb_grp = (gid == 0) ? "root" : "users";
    int r = getgrnam_r(fb_grp, grp, buffer, bufsize, result);
    if (r == 0) {
      grp->gr_gid = gid;
    }
    return r;
  }
  return ENOENT;
}

/**
 * @brief Searches the group database for a group with the given GID.
 * @param[in] gid Numeric group ID to search for.
 * @return Pointer to thread-local group structure, or NULL if not found.
 */
struct group *getgrgid(gid_t gid) {
  struct group *res = NULL;
  if (getgrgid_r(gid, &static_grp, static_grp_buffer, sizeof(static_grp_buffer),
                 &res) == 0) {
    return res;
  }
  return NULL;
}

/**
 * @brief Closes the user database and releases enumeration buffers.
 */
void endpwent(void) {
  if (current_pwd_info != NULL) {
    if (g_net_buf_free(current_pwd_info) != NERR_Success) {
      errno = EIO;
    }
    current_pwd_info = NULL;
  }
  current_pwd_entries_read = 0;
  current_pwd_entry_index = 0;
  pwd_enum_resume_handle = 0;
}

/**
 * @brief Rewinds the user database enumeration cursor.
 */
void setpwent(void) { endpwent(); }

/**
 * @brief Reads the next entry from the user database.
 * @return Pointer to thread-local passwd structure, or NULL on EOF or error.
 */
struct passwd *getpwent(void) {
  unsigned long total_entries = 0;
  unsigned long nStatus;
  char *utf8_name = NULL;
  struct passwd *res;
  auto_win_msvc_error_t rc;

  if (current_pwd_entry_index >= current_pwd_entries_read) {
    if (current_pwd_info != NULL) {
      unsigned long free_st = g_net_buf_free(current_pwd_info);
      current_pwd_info = NULL;
      if (free_st != NERR_Success) {
        errno = EIO;
        return NULL;
      }
    }
    current_pwd_entries_read = 0;
    current_pwd_entry_index = 0;

    nStatus = g_net_user_enum((unsigned char **)&current_pwd_info,
                              &current_pwd_entries_read, &total_entries,
                              &pwd_enum_resume_handle);
    if (nStatus != NERR_Success && nStatus != ERROR_MORE_DATA) {
      return NULL;
    }
    if (current_pwd_entries_read == 0) {
      return NULL;
    }
  }

  rc = utf16_to_utf8(
      (const unsigned short *)current_pwd_info[current_pwd_entry_index]
          .usri0_name,
      &utf8_name);
  current_pwd_entry_index++;
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return NULL;
  }
  res = getpwnam(utf8_name);
  free(utf8_name);
  return res;
}

/**
 * @brief Thread-safe user lookup by login name.
 * @param[in] name Login name to search for.
 * @param[out] pwd Destination passwd structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Capacity of buffer in bytes.
 * @param[out] result Receives pwd on match or NULL on failure.
 * @return 0 on success, or an errno value on error.
 */
int getpwnam_r(const char *name, struct passwd *pwd, char *buffer,
               size_t bufsize, struct passwd **result) {
  int peUse = 0;
  PSID sid = NULL;
  LPUSER_INFO_4 userInfo = NULL;
  int wlen;
  uid_t uid = 0;
  char *dir = NULL;
  char *gecos = NULL;
  auto_win_msvc_error_t pop_rc;

  if (!name || !pwd || !buffer || !result) {
    return EINVAL;
  }
  *result = NULL;

  if (get_sid_from_name(name, &peUse, &sid) != AUTO_WIN_MSVC_SUCCESS) {
    if (strcmp(name, "root") == 0) {
      return (populate_passwd_record(pwd, (uid_t)0, "root", "root",
                                     "C:", buffer, bufsize,
                                     result) == AUTO_WIN_MSVC_SUCCESS)
                 ? 0
                 : ERANGE;
    }
    return ENOENT;
  }

  if (peUse != SidTypeUser) {
    free(sid);
    return ENOENT;
  }

  wlen = g_utf8_to_wide(name, NULL, 0);
  if (wlen > 0) {
    unsigned short *wname = (unsigned short *)g_pwdgrp_malloc(
        (size_t)wlen * sizeof(unsigned short));
    if (wname != NULL) {
      if (g_utf8_to_wide(name, wname, wlen) > 0) {
        unsigned long net_st =
            g_net_user_get_info(wname, (unsigned char **)&userInfo);
        free(wname);
        if (net_st == NERR_UserNotFound) {
          free(sid);
          return ENOENT;
        }
      } else {
        free(wname);
      }
    }
  }

  if (sid_to_rid(sid, &uid) != AUTO_WIN_MSVC_SUCCESS) {
    free(sid);
    if (userInfo != NULL && g_net_buf_free(userInfo) != NERR_Success) {
      return EIO;
    }
    return EINVAL;
  }
  free(sid);

  if (userInfo != NULL) {
    if (userInfo->usri4_home_dir != NULL &&
        utf16_to_utf8((const unsigned short *)userInfo->usri4_home_dir, &dir) !=
            AUTO_WIN_MSVC_SUCCESS) {
      if (g_net_buf_free(userInfo) != NERR_Success) {
        return EIO;
      }
      return ENOMEM;
    }
    if (userInfo->usri4_full_name != NULL &&
        utf16_to_utf8((const unsigned short *)userInfo->usri4_full_name,
                      &gecos) != AUTO_WIN_MSVC_SUCCESS) {
      if (dir != NULL) {
        free(dir);
      }
      if (g_net_buf_free(userInfo) != NERR_Success) {
        return EIO;
      }
      return ENOMEM;
    }
    if (g_net_buf_free(userInfo) != NERR_Success) {
      if (dir != NULL) {
        free(dir);
      }
      if (gecos != NULL) {
        free(gecos);
      }
      return EIO;
    }
  }

  pop_rc = populate_passwd_record(pwd, uid, name, (gecos != NULL) ? gecos : "",
                                  (dir != NULL) ? dir : "C:", buffer, bufsize,
                                  result);
  if (dir != NULL) {
    free(dir);
  }
  if (gecos != NULL) {
    free(gecos);
  }
  return (pop_rc == AUTO_WIN_MSVC_SUCCESS) ? 0 : ERANGE;
}

/**
 * @brief Searches the user database for a user with the given login name.
 * @param[in] name Login name to search for.
 * @return Pointer to thread-local passwd structure, or NULL if not found.
 */
struct passwd *getpwnam(const char *name) {
  struct passwd *res = NULL;
  if (getpwnam_r(name, &static_pwd, static_pwd_buffer,
                 sizeof(static_pwd_buffer), &res) == 0) {
    return res;
  }
  return NULL;
}

/**
 * @brief Thread-safe user lookup by numeric UID.
 * @param[in] uid User ID to search for.
 * @param[out] pwd Destination passwd structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Capacity of buffer in bytes.
 * @param[out] result Receives pwd on match or NULL on failure.
 * @return 0 on success, or an errno value on error.
 */
int getpwuid_r(uid_t uid, struct passwd *pwd, char *buffer, size_t bufsize,
               struct passwd **result) {
  LPUSER_INFO_0 userInfo = NULL;
  unsigned long entriesRead = 0;
  unsigned long totalEntries = 0;
  size_t resumeHandle = 0;
  unsigned long nStatus;
  unsigned long i;
  char *found_name = NULL;

  if (!pwd || !buffer || !result) {
    return EINVAL;
  }
  *result = NULL;

  do {
    nStatus = g_net_user_enum((unsigned char **)&userInfo, &entriesRead,
                              &totalEntries, &resumeHandle);
    if (nStatus == NERR_Success || nStatus == ERROR_MORE_DATA) {
      for (i = 0; i < entriesRead && found_name == NULL; ++i) {
        char *utf8_name = NULL;
        if (utf16_to_utf8((const unsigned short *)userInfo[i].usri0_name,
                          &utf8_name) == AUTO_WIN_MSVC_SUCCESS) {
          int peUse = 0;
          PSID sid = NULL;
          if (get_sid_from_name(utf8_name, &peUse, &sid) ==
              AUTO_WIN_MSVC_SUCCESS) {
            uid_t r_uid = 0;
            if (sid_to_rid(sid, &r_uid) == AUTO_WIN_MSVC_SUCCESS &&
                r_uid == uid) {
              found_name = utf8_name;
            }
            free(sid);
          }
          if (found_name == NULL) {
            free(utf8_name);
          }
        }
      }
      if (userInfo != NULL) {
        unsigned long free_st = g_net_buf_free(userInfo);
        userInfo = NULL;
        if (free_st != NERR_Success) {
          if (found_name != NULL) {
            free(found_name);
          }
          return EIO;
        }
      }
    }
  } while (nStatus == ERROR_MORE_DATA && found_name == NULL);

  if (found_name != NULL) {
    int res = getpwnam_r(found_name, pwd, buffer, bufsize, result);
    free(found_name);
    return res;
  }

  if ((unsigned int)uid < 65536U) {
    int r = getpwnam_r("root", pwd, buffer, bufsize, result);
    if (r == 0) {
      pwd->pw_uid = uid;
    }
    return r;
  }
  return ENOENT;
}

struct passwd *getpwuid(uid_t uid) {
  struct passwd *res = NULL;
  if (getpwuid_r(uid, &static_pwd, static_pwd_buffer, sizeof(static_pwd_buffer),
                 &res) == 0) {
    return res;
  }
  return NULL;
}

int getgrouplist(const char *user, gid_t group, gid_t *groups, int *ngroups) {
  if (user == NULL || ngroups == NULL) {
    return -1;
  }
  if (*ngroups < 1) {
    *ngroups = 1;
    return -1;
  }
  if (groups != NULL) {
    groups[0] = group;
  }
  *ngroups = 1;
  return 1;
}

/** @brief Initialize the supplementary group access list on Windows. */
int initgroups(const char *user, gid_t group) {
  return posix_initgroups(user, group);
}

#elif defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)

static int s_dos_pw_idx = 0;
static int s_dos_gr_idx = 0;
static struct passwd s_dos_pwd;
static char s_dos_pwd_buf[256];
static struct group s_dos_grp;
static char s_dos_grp_buf[256];

/**
 * @brief Populates a synthetic DOS passwd entry for root.
 * @param[out] pwd Destination passwd structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Capacity of buffer in bytes.
 * @param[out] result Receives pwd on success or NULL on failure.
 * @return AUTO_WIN_MSVC_SUCCESS on success,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if arguments are NULL, or
 * AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY if bufsize is smaller than 64 bytes.
 */
static NO_DISCARD auto_win_msvc_error_t fill_dos_passwd(
    struct passwd *pwd, char *buffer, size_t bufsize, struct passwd **result) {
  if (!pwd || !buffer || !result) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *result = NULL;
  if (bufsize < 64) {
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
#if defined(_MSC_VER)
  if (strcpy_s(buffer, bufsize, "root") != 0 ||
      strcpy_s(buffer + 5, bufsize - 5U, "*") != 0 ||
      strcpy_s(buffer + 7, bufsize - 7U, "root") != 0 ||
      strcpy_s(buffer + 12, bufsize - 12U, "C:\134") != 0 ||
      strcpy_s(buffer + 16, bufsize - 16U, "COMMAND.COM") != 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
#else
  strcpy(buffer, "root");
  strcpy(buffer + 5, "*");
  strcpy(buffer + 7, "root");
  strcpy(buffer + 12, "C:\134");
  strcpy(buffer + 16, "COMMAND.COM");
#endif
  pwd->pw_name = buffer;
  pwd->pw_passwd = buffer + 5;
  pwd->pw_gecos = buffer + 7;
  pwd->pw_dir = buffer + 12;
  pwd->pw_shell = buffer + 16;
  pwd->pw_uid = 0;
  pwd->pw_gid = 0;
  pwd->pw_change = 0;
  pwd->pw_class = pwd->pw_passwd + 1;
  pwd->pw_expire = 0;
  pwd->pw_fields = _PWF_NAME | _PWF_PASSWD | _PWF_UID | _PWF_GID | _PWF_DIR |
                   _PWF_GECOS | _PWF_SHELL | _PWF_FILES;
  *result = pwd;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Populates a synthetic DOS group entry for root.
 * @param[out] grp Destination group structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Capacity of buffer in bytes.
 * @param[out] result Receives grp on success or NULL on failure.
 * @return AUTO_WIN_MSVC_SUCCESS on success,
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if arguments are NULL, or
 * AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY if bufsize is smaller than 64 bytes.
 */
static NO_DISCARD auto_win_msvc_error_t fill_dos_group(struct group *grp,
                                                       char *buffer,
                                                       size_t bufsize,
                                                       struct group **result) {
  size_t align_off;
  if (!grp || !buffer || !result) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *result = NULL;
  if (bufsize < 64) {
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
#if defined(_MSC_VER)
  if (strcpy_s(buffer, bufsize, "root") != 0 ||
      strcpy_s(buffer + 5, bufsize - 5U, "*") != 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
#else
  strcpy(buffer, "root");
  strcpy(buffer + 5, "*");
#endif
  grp->gr_name = buffer;
  grp->gr_passwd = buffer + 5;
  grp->gr_gid = 0;
  align_off = ((size_t)(buffer + 8)) % sizeof(char *);
  if (align_off != 0) {
    align_off = sizeof(char *) - align_off;
  }
  grp->gr_mem = (char **)(buffer + 8 + align_off);
  grp->gr_mem[0] = NULL;
  *result = grp;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Rewinds the DOS user database cursor. */
void setpwent(void) { s_dos_pw_idx = 0; }
/** @brief Closes the DOS user database cursor. */
void endpwent(void) { s_dos_pw_idx = 0; }
/**
 * @brief Reads the next entry from the synthetic DOS user database.
 * @return Pointer to static passwd record, or NULL on EOF.
 */
struct passwd *getpwent(void) {
  struct passwd *res = NULL;
  if (s_dos_pw_idx++ == 0) {
    if (fill_dos_passwd(&s_dos_pwd, s_dos_pwd_buf, sizeof(s_dos_pwd_buf),
                        &res) != AUTO_WIN_MSVC_SUCCESS) {
      return NULL;
    }
  }
  return res;
}

/**
 * @brief Thread-safe DOS user lookup by login name.
 * @param[in] name Login name to search for.
 * @param[out] pwd Destination passwd structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Capacity of buffer in bytes.
 * @param[out] result Receives pwd on match or NULL if not found.
 * @return 0 on success, or an errno value on error.
 */
int getpwnam_r(const char *name, struct passwd *pwd, char *buffer,
               size_t bufsize, struct passwd **result) {
  auto_win_msvc_error_t rc;
  if (!name || !pwd || !buffer || !result) {
    return EINVAL;
  }
  *result = NULL;
  if (strcmp(name, "root") == 0 || strcmp(name, "dos") == 0) {
    rc = fill_dos_passwd(pwd, buffer, bufsize, result);
    if (rc == AUTO_WIN_MSVC_SUCCESS) {
      return 0;
    }
    return (rc == AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY) ? ERANGE : EINVAL;
  }
  return 0;
}

/**
 * @brief Searches the DOS user database by login name.
 * @param[in] name Login name to search for.
 * @return Pointer to static passwd structure, or NULL if not found.
 */
struct passwd *getpwnam(const char *name) {
  struct passwd *res = NULL;
  if (name && (strcmp(name, "root") == 0 || strcmp(name, "dos") == 0)) {
    if (fill_dos_passwd(&s_dos_pwd, s_dos_pwd_buf, sizeof(s_dos_pwd_buf),
                        &res) != AUTO_WIN_MSVC_SUCCESS) {
      return NULL;
    }
  }
  return res;
}

/**
 * @brief Thread-safe DOS user lookup by numeric UID.
 * @param[in] uid User ID to search for.
 * @param[out] pwd Destination passwd structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Capacity of buffer in bytes.
 * @param[out] result Receives pwd on match or NULL if not found.
 * @return 0 on success, or an errno value on error.
 */
int getpwuid_r(uid_t uid, struct passwd *pwd, char *buffer, size_t bufsize,
               struct passwd **result) {
  auto_win_msvc_error_t rc;
  if (!pwd || !buffer || !result) {
    return EINVAL;
  }
  *result = NULL;
  if (uid == 0) {
    rc = fill_dos_passwd(pwd, buffer, bufsize, result);
    if (rc == AUTO_WIN_MSVC_SUCCESS) {
      return 0;
    }
    return (rc == AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY) ? ERANGE : EINVAL;
  }
  return 0;
}

/**
 * @brief Searches the DOS user database by numeric UID.
 * @param[in] uid User ID to search for.
 * @return Pointer to static passwd structure, or NULL if not found.
 */
struct passwd *getpwuid(uid_t uid) {
  struct passwd *res = NULL;
  if (uid == 0) {
    if (fill_dos_passwd(&s_dos_pwd, s_dos_pwd_buf, sizeof(s_dos_pwd_buf),
                        &res) != AUTO_WIN_MSVC_SUCCESS) {
      return NULL;
    }
  }
  return res;
}

/** @brief Rewinds the DOS group database cursor. */
void setgrent(void) { s_dos_gr_idx = 0; }
/** @brief Closes the DOS group database cursor. */
void endgrent(void) { s_dos_gr_idx = 0; }
/**
 * @brief Reads the next entry from the synthetic DOS group database.
 * @return Pointer to static group record, or NULL on EOF.
 */
struct group *getgrent(void) {
  struct group *res = NULL;
  if (s_dos_gr_idx++ == 0) {
    if (fill_dos_group(&s_dos_grp, s_dos_grp_buf, sizeof(s_dos_grp_buf),
                       &res) != AUTO_WIN_MSVC_SUCCESS) {
      return NULL;
    }
  }
  return res;
}

/**
 * @brief Thread-safe DOS group lookup by name.
 * @param[in] name Group name to search for.
 * @param[out] grp Destination group structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Capacity of buffer in bytes.
 * @param[out] result Receives grp on match or NULL if not found.
 * @return 0 on success, or an errno value on error.
 */
int getgrnam_r(const char *name, struct group *grp, char *buffer,
               size_t bufsize, struct group **result) {
  auto_win_msvc_error_t rc;
  if (!name || !grp || !buffer || !result) {
    return EINVAL;
  }
  *result = NULL;
  if (strcmp(name, "root") == 0 || strcmp(name, "wheel") == 0 ||
      strcmp(name, "users") == 0) {
    rc = fill_dos_group(grp, buffer, bufsize, result);
    if (rc == AUTO_WIN_MSVC_SUCCESS) {
      return 0;
    }
    return (rc == AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY) ? ERANGE : EINVAL;
  }
  return 0;
}

/**
 * @brief Searches the DOS group database by name.
 * @param[in] name Group name to search for.
 * @return Pointer to static group structure, or NULL if not found.
 */
struct group *getgrnam(const char *name) {
  struct group *res = NULL;
  if (name && (strcmp(name, "root") == 0 || strcmp(name, "wheel") == 0 ||
               strcmp(name, "users") == 0)) {
    if (fill_dos_group(&s_dos_grp, s_dos_grp_buf, sizeof(s_dos_grp_buf),
                       &res) != AUTO_WIN_MSVC_SUCCESS) {
      return NULL;
    }
  }
  return res;
}

/**
 * @brief Thread-safe DOS group lookup by numeric GID.
 * @param[in] gid Group ID to search for.
 * @param[out] grp Destination group structure.
 * @param[out] buffer Scratch string buffer.
 * @param[in] bufsize Capacity of buffer in bytes.
 * @param[out] result Receives grp on match or NULL if not found.
 * @return 0 on success, or an errno value on error.
 */
int getgrgid_r(gid_t gid, struct group *grp, char *buffer, size_t bufsize,
               struct group **result) {
  auto_win_msvc_error_t rc;
  if (!grp || !buffer || !result) {
    return EINVAL;
  }
  *result = NULL;
  if (gid == 0) {
    rc = fill_dos_group(grp, buffer, bufsize, result);
    if (rc == AUTO_WIN_MSVC_SUCCESS) {
      return 0;
    }
    return (rc == AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY) ? ERANGE : EINVAL;
  }
  return 0;
}

/**
 * @brief Searches the DOS group database by numeric GID.
 * @param[in] gid Group ID to search for.
 * @return Pointer to static group structure, or NULL if not found.
 */
struct group *getgrgid(gid_t gid) {
  struct group *res = NULL;
  if (gid == 0) {
    if (fill_dos_group(&s_dos_grp, s_dos_grp_buf, sizeof(s_dos_grp_buf),
                       &res) != AUTO_WIN_MSVC_SUCCESS) {
      return NULL;
    }
  }
  return res;
}

int getgrouplist(const char *user, gid_t group, gid_t *groups, int *ngroups) {
  if (user == NULL || ngroups == NULL) {
    return -1;
  }
  if (*ngroups < 1) {
    *ngroups = 1;
    return -1;
  }
  if (groups != NULL) {
    groups[0] = group;
  }
  *ngroups = 1;
  return 1;
}

/** @brief Initialize the supplementary group access list on DOS. */
int initgroups(const char *user, gid_t group) {
  return posix_initgroups(user, group);
}

#elif defined(__EMSCRIPTEN__)

/**
 * @brief Calculate supplementary group access list on Emscripten.
 * @param[in] user Username to get groups for.
 * @param[in] group Primary group ID to include.
 * @param[out] groups Buffer to store group IDs.
 * @param[in,out] ngroups Size of groups buffer on input, count of groups on
 * output.
 * @return Number of groups on success, or -1 if the buffer was too small.
 */
int getgrouplist(const char *user, gid_t group, gid_t *groups, int *ngroups) {
  if (user == NULL || ngroups == NULL) {
    return -1;
  }
  if (*ngroups < 1) {
    *ngroups = 1;
    return -1;
  }
  if (groups != NULL) {
    groups[0] = group;
  }
  *ngroups = 1;
  return 1;
}

#else /* _WIN32 */

/** @brief Typedef dummy_posix_pwdgrp_c_typedef. */
typedef int dummy_posix_pwdgrp_c_typedef;

#endif /* _WIN32 */

#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)

/** @brief Variable s_posix_bsd_pwd. */
static struct posix_bsd_passwd s_posix_bsd_pwd;
/** @brief Variable s_posix_bsd_empty_cls. */
static char s_posix_bsd_empty_cls[1];

/**
 * @brief Function posix_bsd_copy_from_native.
 * @param dst Parameter dst.
 * @param src Parameter src.
 * @param empty_cls Parameter empty_cls.
 */
static void posix_bsd_copy_from_native(struct posix_bsd_passwd *dst,
                                       const struct passwd *src,
                                       char *empty_cls) {
  empty_cls[0] = '\0';
  dst->pw_name = src->pw_name;
  dst->pw_passwd = src->pw_passwd;
  dst->pw_uid = src->pw_uid;
  dst->pw_gid = src->pw_gid;
  dst->pw_change = (time_t)0;
  dst->pw_class = empty_cls;
  dst->pw_gecos = src->pw_gecos;
  dst->pw_dir = src->pw_dir;
  dst->pw_shell = src->pw_shell;
  dst->pw_expire = (time_t)0;
  dst->pw_fields = _PWF_NAME | _PWF_PASSWD | _PWF_UID | _PWF_GID | _PWF_GECOS |
                   _PWF_DIR | _PWF_SHELL | _PWF_FILES;
}

/** @brief Look up BSD-extended passwd entry by user name. */
struct posix_bsd_passwd *posix_bsd_getpwnam(const char *name) {
  struct passwd *pw = getpwnam(name);
  if (pw == NULL) {
    return NULL;
  }
  posix_bsd_copy_from_native(&s_posix_bsd_pwd, pw, s_posix_bsd_empty_cls);
  return &s_posix_bsd_pwd;
}

/** @brief Look up BSD-extended passwd entry by UID. */
struct posix_bsd_passwd *posix_bsd_getpwuid(uid_t uid) {
  struct passwd *pw = getpwuid(uid);
  if (pw == NULL) {
    return NULL;
  }
  posix_bsd_copy_from_native(&s_posix_bsd_pwd, pw, s_posix_bsd_empty_cls);
  return &s_posix_bsd_pwd;
}

/** @brief Read next BSD-extended passwd entry from password database. */
struct posix_bsd_passwd *posix_bsd_getpwent(void) {
  struct passwd *pw = getpwent();
  if (pw == NULL) {
    return NULL;
  }
  posix_bsd_copy_from_native(&s_posix_bsd_pwd, pw, s_posix_bsd_empty_cls);
  return &s_posix_bsd_pwd;
}

/** @brief Thread-safe BSD-extended password lookup by user name. */
int posix_bsd_getpwnam_r(const char *name, struct posix_bsd_passwd *pwd,
                         char *buffer, size_t bufsize,
                         struct posix_bsd_passwd **result) {
  struct passwd nat_pwd;
  struct passwd *nat_res = NULL;
  int rc;

  if (result == NULL) {
    return EINVAL;
  }
  *result = NULL;
  if (name == NULL || pwd == NULL || buffer == NULL) {
    return EINVAL;
  }
  if (bufsize < 2U) {
    return ERANGE;
  }
  rc = getpwnam_r(name, &nat_pwd, buffer + 1, bufsize - 1U, &nat_res);
#if defined(__EMSCRIPTEN__)
  if (rc == ENOENT || rc == ESRCH || rc == ENOSYS) {
    return 0;
  }
#endif
  if (rc != 0) {
    return rc;
  }
  if (nat_res == NULL) {
    return 0;
  }
  posix_bsd_copy_from_native(pwd, nat_res, buffer);
  *result = pwd;
  return 0;
}

/** @brief Thread-safe BSD-extended password lookup by UID. */
int posix_bsd_getpwuid_r(uid_t uid, struct posix_bsd_passwd *pwd, char *buffer,
                         size_t bufsize, struct posix_bsd_passwd **result) {
  struct passwd nat_pwd;
  struct passwd *nat_res = NULL;
  int rc;

  if (result == NULL) {
    return EINVAL;
  }
  *result = NULL;
  if (pwd == NULL || buffer == NULL) {
    return EINVAL;
  }
  if (bufsize < 2U) {
    return ERANGE;
  }
  rc = getpwuid_r(uid, &nat_pwd, buffer + 1, bufsize - 1U, &nat_res);
#if defined(__EMSCRIPTEN__)
  if (rc == ENOENT || rc == ESRCH || rc == ENOSYS) {
    return 0;
  }
#endif
  if (rc != 0) {
    return rc;
  }
  if (nat_res == NULL) {
    return 0;
  }
  posix_bsd_copy_from_native(pwd, nat_res, buffer);
  *result = pwd;
  return 0;
}

#endif /* !_WIN32 && !DOS */

#if !defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) &&   \
    !defined(__NetBSD__)

/** @brief Variable g_uid_num_buf. */
static char g_uid_num_buf[32];
/** @brief Variable g_gid_num_buf. */
static char g_gid_num_buf[32];

/**
 * @brief Return user name for a given UID.
 * @param[in] uid User ID.
 * @param[in] nouser If non-zero, return NULL if UID is unknown, otherwise
 * numeric string.
 * @return User name string or NULL.
 */
const char *user_from_uid(uid_t uid, int nouser) {
  struct passwd *pw = getpwuid(uid);
  if (pw != NULL) {
    return pw->pw_name;
  }
  if (nouser) {
    return NULL;
  }
#if defined(_MSC_VER)
  if (sprintf_s(g_uid_num_buf, sizeof(g_uid_num_buf), PWDGRP_U_FMT,
                (unsigned int)uid) < 0) {
    return NULL;
  }
#else
  if (sprintf(g_uid_num_buf, PWDGRP_U_FMT, (unsigned int)uid) < 0) {
    return NULL;
  }
#endif
  return g_uid_num_buf;
}

/**
 * @brief Return group name for a given GID.
 * @param[in] gid Group ID.
 * @param[in] nogroup If non-zero, return NULL if GID is unknown, otherwise
 * numeric string.
 * @return Group name string or NULL.
 */
const char *group_from_gid(gid_t gid, int nogroup) {
  struct group *gr = getgrgid(gid);
  if (gr != NULL) {
    return gr->gr_name;
  }
  if (nogroup) {
    return NULL;
  }
#if defined(_MSC_VER)
  if (sprintf_s(g_gid_num_buf, sizeof(g_gid_num_buf), PWDGRP_U_FMT,
                (unsigned int)gid) < 0) {
    return NULL;
  }
#else
  if (sprintf(g_gid_num_buf, PWDGRP_U_FMT, (unsigned int)gid) < 0) {
    return NULL;
  }
#endif
  return g_gid_num_buf;
}

int setpassent(int stayopen) {
  (void)stayopen;
  setpwent();
  return 1;
}

int setgroupent(int stayopen) {
  (void)stayopen;
  setgrent();
  return 1;
}

#endif /* !__APPLE__ && !BSD */

#if !defined(__FreeBSD__) && !defined(__OpenBSD__) && !defined(__NetBSD__)

int uid_from_user(const char *name, uid_t *uid) {
  struct passwd *pw;
  if (name == NULL || uid == NULL) {
    return -1;
  }
  pw = getpwnam(name);
  if (pw == NULL) {
    return -1;
  }
  *uid = pw->pw_uid;
  return 0;
}

int gid_from_group(const char *name, gid_t *gid) {
  struct group *gr;
  if (name == NULL || gid == NULL) {
    return -1;
  }
  gr = getgrnam(name);
  if (gr == NULL) {
    return -1;
  }
  *gid = gr->gr_gid;
  return 0;
}

int pwcache_userdb(int (*a_setpassent)(int), void (*a_endpwent)(void),
                   struct passwd *(*a_getpwnam)(const char *),
                   struct passwd *(*a_getpwuid)(uid_t)) {
  (void)a_setpassent;
  (void)a_endpwent;
  (void)a_getpwnam;
  (void)a_getpwuid;
  return 0;
}

int pwcache_groupdb(int (*a_setgroupent)(int), void (*a_endgrent)(void),
                    struct group *(*a_getgrnam)(const char *),
                    struct group *(*a_getgrgid)(gid_t)) {
  (void)a_setgroupent;
  (void)a_endgrent;
  (void)a_getgrnam;
  (void)a_getgrgid;
  return 0;
}

#endif /* !BSD */

#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
/** @brief Portable initgroups stub validating user pointer. */
int posix_initgroups(const char *user, gid_t group) {
  (void)group;
  if (user == NULL) {
    errno = EINVAL;
    return -1;
  }
  return 0;
}
#endif

/**
 * @brief No-op helper preventing empty translation unit warnings.
 * @return Always 0.
 */
NO_DISCARD auto_win_msvc_error_t dummy_posix_pwdgrp(void);
NO_DISCARD auto_win_msvc_error_t dummy_posix_pwdgrp(void) {
  return AUTO_WIN_MSVC_SUCCESS;
}
/** @brief Typedef make_iso_compilers_happy_tu_posix_pwdgrp. */
typedef int make_iso_compilers_happy_tu_posix_pwdgrp;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch3_11. */
typedef int make_iso_compilers_happy_mega_batch3_11;
