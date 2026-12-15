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
/* clang-format on */

int sys_tree_dummy_for_coverage(void) { return 0; }

/* Prevent empty translation unit */
/** @brief Typedef make_iso_compilers_happy_sys_tree_c. */
typedef int make_iso_compilers_happy_sys_tree_c;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_13. */
typedef int make_iso_compilers_happy_mega_batch2_13;
