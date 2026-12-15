/**
 * @file features.c
 * @brief Portability implementation for features.c (linux-features).
 */
/* clang-format off */
#include "features.h"
#if defined(_MSC_VER) || defined(_WIN32)
#include <errno.h>
#endif /* _MSC_VER || _WIN32 */
/* clang-format on */

/* Prevent empty translation unit */
/** @brief Typedef make_iso_compilers_happy_features_c. */
typedef int make_iso_compilers_happy_features_c;
