#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__WATCOMC__) || defined(__DOS__) || defined(__MSDOS__) ||          \
    defined(__linux__) || defined(__CYGWIN__)
/**
 * @file bsd-sys-sysctl.c
 * @brief Strict C89 implementation of BSD <sys/sysctl.h>.
 */

/* clang-format off */
/** @brief Internal export indicator for bsd-sys-sysctl DLL builds. */
#define BSD_SYS_SYSCTL_EXPORTS
#include "bsd-sys-sysctl.h"
#include <errno.h>
#include <string.h>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
/** @brief Exclude rarely-used Windows headers. */
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#elif !defined(__WATCOMC__) && !defined(__DOS__) && !defined(__MSDOS__)
#include <unistd.h>
#endif
/* clang-format on */

#if defined(_MSC_VER)
/** @brief Test hook forcing processor-count fallback paths. */
#define BSD_SYSCTL_EXPORT __declspec(dllexport)
#else
/** @brief Symbol export helper macro. */
#define BSD_SYSCTL_EXPORT
#endif
/** @brief Test hook forcing processor-count fallback paths. */
BSD_SYSCTL_EXPORT int g_mock_sysconf_fail = 0;

#if !defined(__APPLE__) && !defined(__FreeBSD__) && !defined(__OpenBSD__) &&   \
    !defined(__NetBSD__)

/**
 * @brief Writes an integer sysctl value into the caller buffer.
 * @param[in] val Integer value to write.
 * @param[out] oldp Destination buffer, or NULL to query size only.
 * @param[in,out] oldlenp Pointer to buffer capacity; receives required size.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY if oldlenp is NULL or smaller than
 * sizeof(int).
 */
static NO_DISCARD auto_win_msvc_error_t sysctl_write_int(int val, void *oldp,
                                                         size_t *oldlenp) {
  if (oldp == NULL) {
    if (oldlenp != NULL) {
      *oldlenp = sizeof(int);
    }
    return AUTO_WIN_MSVC_SUCCESS;
  }
  if (oldlenp == NULL || *oldlenp < sizeof(int)) {
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  memcpy(oldp, &val, sizeof(int));
  *oldlenp = sizeof(int);
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Writes a NUL-terminated string sysctl value into the caller buffer.
 * @param[in] str Source NUL-terminated string.
 * @param[out] oldp Destination buffer (may be NULL to query size).
 * @param[in,out] oldlenp Pointer to buffer capacity / written length.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY if buffer is too small.
 */
static NO_DISCARD auto_win_msvc_error_t sysctl_write_str(const char *str,
                                                         void *oldp,
                                                         size_t *oldlenp) {
  size_t slen = strlen(str) + 1;
  if (oldp == NULL) {
    if (oldlenp != NULL) {
      *oldlenp = slen;
    }
    return AUTO_WIN_MSVC_SUCCESS;
  }
  if (oldlenp == NULL || *oldlenp < slen) {
    return AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY;
  }
  memcpy(oldp, str, slen);
  *oldlenp = slen;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Queries or sets a sysctl parameter by integer MIB vector.
 */
int sysctl(const int *name, unsigned int namelen, void *oldp, size_t *oldlenp,
           const void *newp, size_t newlen) {
  auto_win_msvc_error_t rc = AUTO_WIN_MSVC_ERROR_NOT_FOUND;
  int matched = 0;

  (void)newp;
  (void)newlen;
  if (name == NULL || namelen < 2 || namelen > CTL_MAXNAME) {
    errno = EINVAL;
    return -1;
  }
  if (name[0] == CTL_HW) {
    if (name[1] == HW_NCPU) {
      int ncpu = 1;
      rc = bsd_sys_sysctl_get_ncpu(&ncpu);
      rc = AUTO_WIN_MSVC_FIRST_ERR(rc, sysctl_write_int(ncpu, oldp, oldlenp));
      matched = 1;
    } else if (name[1] == HW_PAGESIZE) {
      rc = sysctl_write_int(4096, oldp, oldlenp);
      matched = 1;
    } else if (name[1] == HW_BYTEORDER) {
      rc = sysctl_write_int(1234, oldp, oldlenp);
      matched = 1;
    } else if (name[1] == HW_MACHINE || name[1] == HW_MACHINE_ARCH) {
#if defined(_M_X64) || defined(__x86_64__)
      rc = sysctl_write_str("amd64", oldp, oldlenp);
#elif defined(_M_ARM64) || defined(__aarch64__)
      rc = sysctl_write_str("arm64", oldp, oldlenp);
#else
      rc = sysctl_write_str("i386", oldp, oldlenp);
#endif
      matched = 1;
    } else if (name[1] == HW_MODEL) {
      rc = sysctl_write_str("Generic x86 Processor", oldp, oldlenp);
      matched = 1;
    }
  } else if (name[0] == CTL_KERN) {
    if (name[1] == KERN_OSTYPE) {
      rc = sysctl_write_str("FreeBSD", oldp, oldlenp);
      matched = 1;
    } else if (name[1] == KERN_OSRELEASE) {
      rc = sysctl_write_str("15.0-CURRENT", oldp, oldlenp);
      matched = 1;
    } else if (name[1] == KERN_OSRELDATE) {
#if defined(__I86__)
      rc = sysctl_write_int(15000, oldp, oldlenp);
#else
      rc = sysctl_write_int(1500000, oldp, oldlenp);
#endif
      matched = 1;
    } else if (name[1] == KERN_ARGMAX) {
#if defined(__I86__)
      rc = sysctl_write_int(4096, oldp, oldlenp);
#else
      rc = sysctl_write_int(262144, oldp, oldlenp);
#endif
      matched = 1;
    } else if (name[1] == KERN_NGROUPS) {
      rc = sysctl_write_int(1024, oldp, oldlenp);
      matched = 1;
    } else if (name[1] == KERN_HOSTNAME) {
      rc = sysctl_write_str("localhost", oldp, oldlenp);
      matched = 1;
    }
  }
  if (!matched || rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
    return -1;
  }
  return 0;
}

/**
 * @brief Translates an ASCII sysctl parameter name to a MIB array.
 */
int sysctlnametomib(const char *name, int *mibp, size_t *sizep) {
  if (name == NULL || mibp == NULL || sizep == NULL || *sizep < 2) {
    errno = EINVAL;
    return -1;
  }
  if (strcmp(name, "hw.ncpu") == 0) {
    mibp[0] = CTL_HW;
    mibp[1] = HW_NCPU;
    *sizep = 2;
    return 0;
  }
  if (strcmp(name, "hw.pagesize") == 0) {
    mibp[0] = CTL_HW;
    mibp[1] = HW_PAGESIZE;
    *sizep = 2;
    return 0;
  }
  if (strcmp(name, "kern.ostype") == 0) {
    mibp[0] = CTL_KERN;
    mibp[1] = KERN_OSTYPE;
    *sizep = 2;
    return 0;
  }
  if (strcmp(name, "kern.osrelease") == 0) {
    mibp[0] = CTL_KERN;
    mibp[1] = KERN_OSRELEASE;
    *sizep = 2;
    return 0;
  }
  if (strcmp(name, "kern.osreldate") == 0) {
    mibp[0] = CTL_KERN;
    mibp[1] = KERN_OSRELDATE;
    *sizep = 2;
    return 0;
  }
  errno = ENOENT;
  return -1;
}

/**
 * @brief Queries or sets a sysctl parameter by ASCII name.
 */
int sysctlbyname(const char *name, void *oldp, size_t *oldlenp,
                 const void *newp, size_t newlen) {
  int mib[CTL_MAXNAME];
  size_t miblen = CTL_MAXNAME;
  if (name == NULL) {
    errno = EINVAL;
    return -1;
  }
  if (strcmp(name, "hw.ncpu") == 0) {
    int ncpu = 1;
    auto_win_msvc_error_t rc;
#if defined(_WIN32)
    SYSTEM_INFO sysinfo;
    GetSystemInfo(&sysinfo);
    ncpu = g_mock_sysconf_fail ? 0 : (int)sysinfo.dwNumberOfProcessors;
    if (ncpu < 1) {
      ncpu = 1;
    }
#elif defined(_SC_NPROCESSORS_ONLN)
    long count = -1;
    if (!g_mock_sysconf_fail) {
      count = sysconf(_SC_NPROCESSORS_ONLN);
    }
    if (count > 0) {
      ncpu = (int)count;
    }
#endif
    rc = sysctl_write_int(ncpu, oldp, oldlenp);
    if (rc != AUTO_WIN_MSVC_SUCCESS) {
      errno = auto_win_msvc_error_to_errno(rc);
      return -1;
    }
    return 0;
  }
  if (sysctlnametomib(name, mib, &miblen) == 0) {
    return sysctl(mib, (unsigned int)miblen, oldp, oldlenp, newp, newlen);
  }
  errno = ENOENT;
  return -1;
}
#endif /* !BSD && !__APPLE__ */

/**
 * @brief Initializes and validates the bsd-sys-sysctl module.
 */
NO_DISCARD auto_win_msvc_error_t bsd_sys_sysctl_init(int *out_status) {
  if (out_status == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_status = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Queries the number of online processors.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 *         AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if out_ncpu is NULL.
 */
NO_DISCARD auto_win_msvc_error_t bsd_sys_sysctl_get_ncpu(int *out_ncpu) {
#if defined(_WIN32) || defined(__WATCOMC__) || defined(__DOS__) ||             \
    defined(__MSDOS__)
  int ncpu = 1;
  size_t len = sizeof(ncpu);
#elif defined(_SC_NPROCESSORS_ONLN)
  long count = -1;
#endif
  if (out_ncpu == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
#if defined(_WIN32) || defined(__WATCOMC__) || defined(__DOS__) ||             \
    defined(__MSDOS__)
  if (sysctlbyname(g_mock_sysconf_fail ? "hw.invalid" : "hw.ncpu", &ncpu, &len,
                   NULL, 0) == 0) {
    *out_ncpu = ncpu;
    return AUTO_WIN_MSVC_SUCCESS;
  }
#elif defined(_SC_NPROCESSORS_ONLN)
  if (!g_mock_sysconf_fail) {
    count = sysconf(_SC_NPROCESSORS_ONLN);
  }
  if (count > 0) {
    *out_ncpu = (int)count;
    return AUTO_WIN_MSVC_SUCCESS;
  }
#endif
  *out_ncpu = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Dummy typedef preventing empty translation unit warnings. */
typedef int make_iso_compilers_happy_tu_bsd_sys_sysctl;

#endif
/** @brief Dummy typedef preventing empty mega translation unit warnings. */
typedef int make_iso_compilers_happy_mega_batch2_12;
