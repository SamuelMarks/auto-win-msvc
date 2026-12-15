/**
 * @file linux_magic.c
 * @brief Portability implementation for linux_magic.c (linux-magic).
 */
/* clang-format off */
#include "linux/magic.h"
#if defined(_MSC_VER) || defined(_WIN32)
#include <errno.h>
#endif /* _MSC_VER || _WIN32 */
/* clang-format on */

/* Prevent empty translation unit */
/** @brief Typedef make_iso_compilers_happy_linux_magic_c. */
typedef int make_iso_compilers_happy_linux_magic_c;
