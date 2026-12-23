/* UPSTREAM_REFERENCE: AutoWinMSVC | Internal Runtime Bridge 1.0 |
 * <auto-win-msvc-error.h> */
#ifndef AUTO_WIN_MSVC_ERROR_H
#define AUTO_WIN_MSVC_ERROR_H

/**
 * @file auto-win-msvc-error.h
 * @brief Central error enumeration for auto-win-msvc.
 * @par Upstream Standard:
 * AutoWinMSVC: Internal Runtime Bridge 1.0 (`<auto-win-msvc-error.h>`).
 */

/* clang-format off */
#include <errno.h>
#if defined(_MSC_VER) && _MSC_VER >= 1700
#include <sal.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NO_DISCARD
#if defined(__cplusplus) && __cplusplus >= 201703L
#define NO_DISCARD [[nodiscard]]
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#define NO_DISCARD [[nodiscard]]
#elif defined(__clang__) || defined(__GNUC__)
#define NO_DISCARD __attribute__((warn_unused_result))
#elif defined(_MSC_VER) && _MSC_VER >= 1700
#define NO_DISCARD _Check_return_
#else
/** @brief Macro NO_DISCARD. */
#define NO_DISCARD
#endif
#endif

#ifndef NO_DISCARD_TYPE
#if defined(__cplusplus) && __cplusplus >= 201703L
/** @brief Type-level nodiscard attribute for C++17+. */
#define NO_DISCARD_TYPE [[nodiscard]]
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
/** @brief Type-level nodiscard attribute for C23+. */
#define NO_DISCARD_TYPE [[nodiscard]]
#elif defined(__clang__)
/** @brief Enum-level warn_unused_result attribute for Clang. */
#define NO_DISCARD_TYPE __attribute__((warn_unused_result))
#else
/** @brief Empty enum-level nodiscard attribute for GCC/MSVC/Watcom C89. */
#define NO_DISCARD_TYPE
#endif
#endif

#ifndef AUTO_WIN_MSVC_ERROR_INLINE
#if defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief Portable C89 inline keyword for header-only error helpers. */
#define AUTO_WIN_MSVC_ERROR_INLINE __inline
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Portable C89 inline keyword for header-only error helpers. */
#define AUTO_WIN_MSVC_ERROR_INLINE __inline__
#else
/** @brief Fallback empty inline keyword for strict C89 compilers. */
#define AUTO_WIN_MSVC_ERROR_INLINE
#endif
#endif

/**
 * @brief Branchless C89 first-error preservation macro for status variables.
 * @param[in] primary Primary status variable (auto_win_msvc_error_t).
 * @param[in] cleanup_rc Cleanup status expression (auto_win_msvc_error_t).
 */
#define AUTO_WIN_MSVC_FIRST_ERR(primary, cleanup_rc)                           \
  ((auto_win_msvc_error_t)((int)(cleanup_rc) +                                 \
                           ((int)((primary) != AUTO_WIN_MSVC_SUCCESS)) *       \
                               ((int)(primary) - (int)(cleanup_rc))))

#ifndef ETIMEDOUT
/** @brief Macro ETIMEDOUT. */
#define ETIMEDOUT 138
#endif
#ifndef EWOULDBLOCK
#ifdef EAGAIN
#define EWOULDBLOCK EAGAIN
#else
/** @brief Macro EWOULDBLOCK. */
#define EWOULDBLOCK 140
#endif
#endif

/**
 * @brief Suppresses MSVC Debug CRT modal assertion/error/warning dialogs.
 *
 * Under static Debug CRT (/MTd), _CrtSetReportMode is statically linked and
 * always safe to invoke. Under dynamic Debug CRT (/MDd, _DLL), Wine's builtin
 * ucrtbased.dll (marked "Wine builtin DLL" at DOS-stub offset 0x40) leaves
 * _CrtSetReportMode unimplemented and aborts if called, whereas native
 * Microsoft ucrtbased.dll (on native Windows or loaded via WINEPATH under Wine)
 * implements _CrtSetReportMode and requires it to prevent modal MessageBoxW
 * dialogs on invalid-fd probes.
 */
#if defined(_MSC_VER) && _MSC_VER >= 1400 && defined(_DEBUG)
#if defined(_DLL)
#define AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT()                                    \
  do {                                                                         \
    static int awm_wine_builtin_ucrt = -1;                                     \
    if (awm_wine_builtin_ucrt < 0) {                                           \
      union {                                                                  \
        int(__cdecl * fn)(int, int);                                           \
        size_t addr;                                                           \
      } awm_fn_u;                                                              \
      size_t awm_base;                                                         \
      int awm_step;                                                            \
      int awm_builtin = 0;                                                     \
      awm_fn_u.fn = &_CrtSetReportMode;                                        \
      awm_base = awm_fn_u.addr & ~((size_t)0xFFFFU);                           \
      for (awm_step = 0; awm_step < 32 && awm_base > (size_t)0x10000U;         \
           ++awm_step, awm_base -= (size_t)0x10000U) {                         \
        const unsigned char *awm_p = (const unsigned char *)awm_base;          \
        if (awm_p[0] == (unsigned char)'M' &&                                  \
            awm_p[1] == (unsigned char)'Z') {                                  \
          unsigned long awm_lf = (unsigned long)awm_p[0x3CU] |                 \
                                 ((unsigned long)awm_p[0x3DU] << 8) |          \
                                 ((unsigned long)awm_p[0x3EU] << 16) |         \
                                 ((unsigned long)awm_p[0x3FU] << 24);          \
          if (awm_lf >= 0x40UL && awm_lf <= 0x0F00UL &&                        \
              awm_p[awm_lf] == (unsigned char)'P' &&                           \
              awm_p[awm_lf + 1UL] == (unsigned char)'E' &&                     \
              awm_p[awm_lf + 2UL] == 0U && awm_p[awm_lf + 3UL] == 0U) {        \
            static const char awm_sig[17] = "Wine builtin DLL";                \
            int awm_k = 0;                                                     \
            while (awm_k < 16 &&                                               \
                   awm_p[0x40U + awm_k] == (unsigned char)awm_sig[awm_k]) {    \
              ++awm_k;                                                         \
            }                                                                  \
            awm_builtin = (awm_k == 16) ? 1 : 0;                               \
            break;                                                             \
          }                                                                    \
        }                                                                      \
      }                                                                        \
      awm_wine_builtin_ucrt = awm_builtin;                                     \
    }                                                                          \
    if (!awm_wine_builtin_ucrt) {                                              \
      _CrtSetReportMode(2, 0);                                                 \
      _CrtSetReportMode(1, 0);                                                 \
      _CrtSetReportMode(0, 0);                                                 \
    }                                                                          \
  } while ((void)0, 0)
#else
#define AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT()                                    \
  do {                                                                         \
    _CrtSetReportMode(2, 0);                                                   \
    _CrtSetReportMode(1, 0);                                                   \
    _CrtSetReportMode(0, 0);                                                   \
  } while ((void)0, 0)
#endif
#else
#define AUTO_WIN_MSVC_SUPPRESS_CRT_REPORT()                                    \
  do {                                                                         \
  } while (0)
#endif

/**
 * @brief Central error codes returned by auto-win-msvc operations.
 */
typedef enum NO_DISCARD_TYPE auto_win_msvc_error {
  /** @brief Operation succeeded. */
  AUTO_WIN_MSVC_SUCCESS = 0,
  /** @brief Invalid or NULL argument supplied. */
  AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT = 1,
  /** @brief Memory allocation failed. */
  AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY = 2,
  /** @brief Requested feature is not implemented on this platform. */
  AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED = 3,
  /** @brief Underlying operating system call failed. */
  AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED = 4,
  /** @brief Input/output failure. */
  AUTO_WIN_MSVC_ERROR_IO = 5,
  /** @brief Caller lacks required permissions. */
  AUTO_WIN_MSVC_ERROR_PERMISSION_DENIED = 6,
  /** @brief Requested resource was not found. */
  AUTO_WIN_MSVC_ERROR_NOT_FOUND = 7,
  /** @brief Target resource already exists. */
  AUTO_WIN_MSVC_ERROR_ALREADY_EXISTS = 8,
  /** @brief Operation timed out. */
  AUTO_WIN_MSVC_ERROR_TIMEOUT = 9,
  /** @brief Non-blocking operation would block. */
  AUTO_WIN_MSVC_ERROR_WOULD_BLOCK = 10,
  /** @brief Unclassified or unknown error. */
  AUTO_WIN_MSVC_ERROR_UNKNOWN = 11
} auto_win_msvc_error_t;

/**
 * @brief Returns a string representation of the error code.
 * @param err The error code.
 * @return String representation of the error.
 */
static AUTO_WIN_MSVC_ERROR_INLINE const char *
auto_win_msvc_error_string(auto_win_msvc_error_t err) {
  switch (err) {
  case AUTO_WIN_MSVC_SUCCESS:
    return "Success";
  case AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT:
    return "Invalid argument";
  case AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY:
    return "Out of memory";
  case AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED:
    return "Not implemented";
  case AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED:
    return "OS call failed";
  case AUTO_WIN_MSVC_ERROR_IO:
    return "I/O error";
  case AUTO_WIN_MSVC_ERROR_PERMISSION_DENIED:
    return "Permission denied";
  case AUTO_WIN_MSVC_ERROR_NOT_FOUND:
    return "Not found";
  case AUTO_WIN_MSVC_ERROR_ALREADY_EXISTS:
    return "Already exists";
  case AUTO_WIN_MSVC_ERROR_TIMEOUT:
    return "Timeout";
  case AUTO_WIN_MSVC_ERROR_WOULD_BLOCK:
    return "Would block";
  case AUTO_WIN_MSVC_ERROR_UNKNOWN:
  default:
    return "Unknown error";
  }
}

/**
 * @brief Translates an auto_win_msvc_error_t to a standard errno value.
 * @param err The error code.
 * @return The standard errno value.
 */
static AUTO_WIN_MSVC_ERROR_INLINE int
auto_win_msvc_error_to_errno(auto_win_msvc_error_t err) {
  switch (err) {
  case AUTO_WIN_MSVC_SUCCESS:
    return 0;
  case AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT:
    return EINVAL;
  case AUTO_WIN_MSVC_ERROR_OUT_OF_MEMORY:
    return ENOMEM;
  case AUTO_WIN_MSVC_ERROR_NOT_IMPLEMENTED:
    return ENOSYS;
  case AUTO_WIN_MSVC_ERROR_OS_CALL_FAILED:
  case AUTO_WIN_MSVC_ERROR_UNKNOWN:
    return EFAULT;
  case AUTO_WIN_MSVC_ERROR_IO:
    return EIO;
  case AUTO_WIN_MSVC_ERROR_PERMISSION_DENIED:
    return EACCES;
  case AUTO_WIN_MSVC_ERROR_NOT_FOUND:
    return ENOENT;
  case AUTO_WIN_MSVC_ERROR_ALREADY_EXISTS:
    return EEXIST;
  case AUTO_WIN_MSVC_ERROR_TIMEOUT:
    return ETIMEDOUT;
  case AUTO_WIN_MSVC_ERROR_WOULD_BLOCK:
    return EWOULDBLOCK;
  default:
    return EINVAL;
  }
}

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* AUTO_WIN_MSVC_ERROR_H */
