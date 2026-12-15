/**
 * @file sys_queue.c
 * @brief Portability implementation for sys_queue.c (bsd-sys-queue).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32)
/* clang-format off */
#include "sys/queue.h"
#if defined(_MSC_VER) || defined(_WIN32)
#include <errno.h>
#endif /* _MSC_VER || _WIN32 */
/* clang-format on */

int sys_queue_dummy_for_coverage(void) { return 0; }

/* Prevent empty translation unit */
/** @brief Typedef make_iso_compilers_happy_sys_queue_c. */
typedef int make_iso_compilers_happy_sys_queue_c;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch2_11. */
typedef int make_iso_compilers_happy_mega_batch2_11;
