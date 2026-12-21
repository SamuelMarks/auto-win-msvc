/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <bsd-malloc-np.h> */
#ifndef BSD_MALLOC_NP_H
#define BSD_MALLOC_NP_H

/**
 * @file bsd-malloc-np.h
 * @brief Polyfill for BSD/jemalloc malloc_np.h.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<bsd-malloc-np.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <stddef.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Validates or initializes the bsd-malloc-np module.
 * @param[out] out_status Pointer to an integer that receives the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 *         AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if out_status is NULL.
 */
NO_DISCARD auto_win_msvc_error_t bsd_malloc_np_init(int *out_status);

/**
 * @brief jemalloc stats print polyfill function.
 * @param[in] write_cb Callback function to write output strings, or NULL.
 * @param[in] cbopaque Opaque context pointer passed to write_cb.
 * @param[in] opts Formatting options string (optional).
 */
void je_malloc_stats_print(void (*write_cb)(void *, const char *),
                           void *cbopaque, const char *opts);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_MALLOC_NP_H */
