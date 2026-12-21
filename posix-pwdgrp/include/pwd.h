/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) | <pwd.h> */
#ifndef POSIX_PWDGRP_PWD_H
#if defined(__GNUC__)
#endif
#define POSIX_PWDGRP_PWD_H

/**
 * @file pwd.h
 * @brief POSIX pwd.h redirection header.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<pwd.h>`).
 */

/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(AUTO_WIN_MSVC_BSD_PASSWD) && !defined(__FreeBSD__) &&              \
    !defined(__OpenBSD__) && !defined(__NetBSD__)
#define passwd __awm_sys_passwd
#define getpwnam __awm_sys_getpwnam
#define getpwuid __awm_sys_getpwuid
#define getpwent __awm_sys_getpwent
#define getpwnam_r __awm_sys_getpwnam_r
#define getpwuid_r __awm_sys_getpwuid_r
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <pwd.h>
#else
#include <pwd.h>
#endif
#undef passwd
#undef getpwnam
#undef getpwuid
#undef getpwent
#undef getpwnam_r
#undef getpwuid_r
#else
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <pwd.h>
#else
#include <pwd.h>
#endif
#endif
#endif
#include "posix-pwdgrp.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_PWDGRP_PWD_H */
