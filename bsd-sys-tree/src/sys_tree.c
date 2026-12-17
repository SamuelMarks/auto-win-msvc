/**
 * @file sys_tree.c
 * @brief Portability implementation for sys_tree.c (bsd-sys-tree).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/* clang-format off */
#include "sys/tree.h"
#if defined(_MSC_VER) || defined(_WIN32)
#include <errno.h>
#endif /* _MSC_VER || _WIN32 */
#include "auto-win-msvc-error.h"
/* clang-format on */

/**
 * @brief Coverage helper for bsd-sys-tree.
 * @return AUTO_WIN_MSVC_SUCCESS.
 */
NO_DISCARD auto_win_msvc_error_t sys_tree_dummy_for_coverage(void);
NO_DISCARD auto_win_msvc_error_t sys_tree_dummy_for_coverage(void) {
  return AUTO_WIN_MSVC_SUCCESS;
}

/* Prevent empty translation unit */
/** @brief Typedef make_iso_compilers_happy_sys_tree_c. */
typedef int make_iso_compilers_happy_sys_tree_c;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_13. */
typedef int make_iso_compilers_happy_mega_batch2_13;
