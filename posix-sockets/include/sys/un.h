/**
 * @file un.h
 * @brief Portability declarations for un.h (posix-sockets).
 */
#if defined(__GNUC__)
#endif
/* clang-format off */
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__MSDOS__) &&        \
    !defined(__DOS__)
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC system_header
#include_next <sys/un.h>
#else
#include <sys/un.h>
#endif
#else
#include "../posix-sys-un.h"
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */
