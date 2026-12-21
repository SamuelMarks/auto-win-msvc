/* UPSTREAM_REFERENCE: Solaris | Oracle Solaris 11.4 / illumos-gate |
 * <solaris-sys-byteorder.h> */
#ifndef SOLARIS_SYS_BYTEORDER_H
#define SOLARIS_SYS_BYTEORDER_H

/**
 * @file solaris-sys-byteorder.h
 * @brief Polyfill for Solaris <sys/byteorder.h>.
 * @par Upstream Standard:
 * Solaris: Oracle Solaris 11.4 / illumos-gate (`<solaris-sys-byteorder.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include "byteswap.h"
#include "linux-endian.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef BSWAP_16
/** @brief Unconditionally byte-swaps a 16-bit integer. */
#define BSWAP_16(x) bswap_16((x))
#endif

#ifndef BSWAP_32
/** @brief Unconditionally byte-swaps a 32-bit integer. */
#define BSWAP_32(x) bswap_32((x))
#endif

#ifndef BSWAP_64
/** @brief Unconditionally byte-swaps a 64-bit integer. */
#define BSWAP_64(x) bswap_64((x))
#endif

#ifndef BE_16
/** @brief Converts a 16-bit integer between host and big-endian order. */
#define BE_16(x) htobe16((x))
#endif

#ifndef BE_32
/** @brief Converts a 32-bit integer between host and big-endian order. */
#define BE_32(x) htobe32((x))
#endif

#ifndef BE_64
/** @brief Converts a 64-bit integer between host and big-endian order. */
#define BE_64(x) htobe64((x))
#endif

#ifndef LE_16
/** @brief Converts a 16-bit integer between host and little-endian order. */
#define LE_16(x) htole16((x))
#endif

#ifndef LE_32
/** @brief Converts a 32-bit integer between host and little-endian order. */
#define LE_32(x) htole32((x))
#endif

#ifndef LE_64
/** @brief Converts a 64-bit integer between host and little-endian order. */
#define LE_64(x) htole64((x))
#endif

/**
 * @brief Retrieves the current host byte order.
 * @param[out] out_byte_order Pointer to an integer that receives the byte
 * order.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on
 * failure.
 */
NO_DISCARD auto_win_msvc_error_t
solaris_sys_byteorder_get_byte_order(int *out_byte_order);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SOLARIS_SYS_BYTEORDER_H */
