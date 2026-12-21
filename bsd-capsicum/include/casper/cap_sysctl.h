/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <casper/cap_sysctl.h> */
#ifndef CASPER_CAP_SYSCTL_H
#define CASPER_CAP_SYSCTL_H

/**
 * @file cap_sysctl.h
 * @brief FreeBSD Casper system.sysctl service passthrough shim.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<casper/cap_sysctl.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <libcasper.h>
#include <sys/sysctl.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Allow reading sysctl variable. */
#define CAP_SYSCTL_READ 0x01
/** @brief Allow writing sysctl variable. */
#define CAP_SYSCTL_WRITE 0x02
/** @brief Allow reading and writing sysctl variable. */
#define CAP_SYSCTL_RDWR (CAP_SYSCTL_READ | CAP_SYSCTL_WRITE)
/** @brief Apply sysctl limit recursively to subtree. */
#define CAP_SYSCTL_RECURSIVE 0x04

/** @brief Opaque Casper sysctl limit structure. */
struct cap_sysctl_limit;
/** @brief Opaque Casper sysctl limit handle. */
typedef struct cap_sysctl_limit cap_sysctl_limit_t;

/**
 * @brief Query or set sysctl MIB variable via Casper channel.
 * @param chan Parameter chan.
 * @param name Parameter name.
 * @param namelen Parameter namelen.
 * @param oldp Parameter oldp.
 * @param oldlenp Parameter oldlenp.
 * @param newp Parameter newp.
 * @param newlen Parameter newlen.
 * @return Resulting status or value.
 */
static AUTO_WIN_MSVC_ERROR_INLINE int
cap_sysctl(cap_channel_t *chan, const int *name, unsigned int namelen,
           void *oldp, size_t *oldlenp, const void *newp, size_t newlen) {
  (void)chan;
#if defined(__APPLE__)
  {
    union {
      const int *ci;
      int *mi;
    } un;
    union {
      const void *cv;
      void *mv;
    } uw;
    un.ci = name;
    uw.cv = newp;
    return sysctl(un.mi, namelen, oldp, oldlenp, uw.mv, newlen);
  }
#else
  return sysctl(name, namelen, oldp, oldlenp, newp, newlen);
#endif
}

/**
 * @brief Query or set sysctl variable by name via Casper channel.
 * @param chan Parameter chan.
 * @param name Parameter name.
 * @param oldp Parameter oldp.
 * @param oldlenp Parameter oldlenp.
 * @param newp Parameter newp.
 * @param newlen Parameter newlen.
 * @return Resulting status or value.
 */
static AUTO_WIN_MSVC_ERROR_INLINE int
cap_sysctlbyname(cap_channel_t *chan, const char *name, void *oldp,
                 size_t *oldlenp, const void *newp, size_t newlen) {
  (void)chan;
#if defined(__APPLE__)
  {
    union {
      const void *cv;
      void *mv;
    } uw;
    uw.cv = newp;
    return sysctlbyname(name, oldp, oldlenp, uw.mv, newlen);
  }
#else
  return sysctlbyname(name, oldp, oldlenp, newp, newlen);
#endif
}

/**
 * @brief Translate sysctl variable name to MIB array via Casper channel.
 * @param chan Parameter chan.
 * @param name Parameter name.
 * @param mibp Parameter mibp.
 * @param sizep Parameter sizep.
 * @return Resulting status or value.
 */
static AUTO_WIN_MSVC_ERROR_INLINE int cap_sysctlnametomib(cap_channel_t *chan,
                                                          const char *name,
                                                          int *mibp,
                                                          size_t *sizep) {
  (void)chan;
  return sysctlnametomib(name, mibp, sizep);
}

/**
 * @brief Initialize Casper sysctl limit builder.
 * @param chan Parameter chan.
 * @return Resulting status or value.
 */
static AUTO_WIN_MSVC_ERROR_INLINE cap_sysctl_limit_t *
cap_sysctl_limit_init(cap_channel_t *chan) {
  return (cap_sysctl_limit_t *)chan;
}

/**
 * @brief Add named sysctl variable constraint to limit builder.
 * @param limit Parameter limit.
 * @param name Parameter name.
 * @param flags Parameter flags.
 * @return Resulting status or value.
 */
static AUTO_WIN_MSVC_ERROR_INLINE cap_sysctl_limit_t *
cap_sysctl_limit_name(cap_sysctl_limit_t *limit, const char *name, int flags) {
  (void)name;
  (void)flags;
  return limit;
}

/**
 * @brief Add MIB sysctl variable constraint to limit builder.
 * @param limit Parameter limit.
 * @param mibp Parameter mibp.
 * @param miblen Parameter miblen.
 * @param flags Parameter flags.
 * @return Resulting status or value.
 */
static AUTO_WIN_MSVC_ERROR_INLINE cap_sysctl_limit_t *
cap_sysctl_limit_mib(cap_sysctl_limit_t *limit, const int *mibp,
                     unsigned int miblen, int flags) {
  (void)mibp;
  (void)miblen;
  (void)flags;
  return limit;
}

/**
 * @brief Apply accumulated sysctl limits to Casper channel.
 * @param limit Parameter limit.
 * @return Resulting status or value.
 */
static AUTO_WIN_MSVC_ERROR_INLINE int
cap_sysctl_limit(cap_sysctl_limit_t *limit) {
  (void)limit;
  return 0;
}

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* CASPER_CAP_SYSCTL_H */
