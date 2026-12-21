/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-arpa-inet.h> */
#ifndef POSIX_ARPA_INET_H
#define POSIX_ARPA_INET_H

/**
 * @file posix-arpa-inet.h
 * @brief POSIX arpa/inet.h implementation and polyfills for MSVC.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-arpa-inet.h>`).
 */

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <stddef.h>
#if defined(_MSC_VER) || defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
#elif defined(__MSDOS__) || defined(__WATCOMC__) || defined(__DOS__)
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
#ifndef _IN_ADDR_DEFINED
#define _IN_ADDR_DEFINED
struct in_addr {
  unsigned long s_addr;
};
#endif
#else
#include <sys/types.h>
#include <netinet/in.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* ABI_INCOMPATIBLE(LLP64_WIDTH): On _WIN32, struct in_addr.s_addr comes from
 * <winsock2.h> as unsigned long (u_long) rather than typedef uint32_t
 * in_addr_t. */

#if defined(_MSC_VER) && _MSC_VER < 1600
#ifndef _A_W_M_STDINT_TYPES_DEFINED
#define _A_W_M_STDINT_TYPES_DEFINED
typedef __int8 int8_t;
typedef unsigned __int8 uint8_t;
typedef __int16 int16_t;
typedef unsigned __int16 uint16_t;
typedef __int32 int32_t;
typedef unsigned __int32 uint32_t;
typedef __int64 int64_t;
typedef unsigned __int64 uint64_t;
#ifdef _WIN64
typedef int64_t intptr_t;
typedef uint64_t uintptr_t;
#else
typedef int32_t intptr_t;
typedef uint32_t uintptr_t;
#endif
#endif
#endif

#if defined(_MSC_VER) || defined(_WIN32) || defined(__MSDOS__) ||              \
    defined(__WATCOMC__) || defined(__DOS__)
#if !defined(_IN_PORT_T_DEFINED) && !defined(__in_port_t_defined)
#define _IN_PORT_T_DEFINED
/** @brief 16-bit TCP/UDP network port type. */
typedef uint16_t in_port_t;
#endif
#if !defined(_IN_ADDR_T_DEFINED) && !defined(__in_addr_t_defined)
#define _IN_ADDR_T_DEFINED
/** @brief 32-bit IPv4 network address type. */
typedef uint32_t in_addr_t;
#endif
#ifndef _SOCKLEN_T_DEFINED
#define _SOCKLEN_T_DEFINED
#if !defined(_WS2TCPIP_H_) && !defined(_WS2TCPIP_H)
/** @brief Socket address length type. */
typedef int socklen_t;
#endif
#endif
#endif

#ifndef INADDR_NONE
/** @brief Constant indicating an invalid IP address. */
#define INADDR_NONE ((in_addr_t)0xffffffffUL)
#endif

#if defined(_MSC_VER) || defined(__WATCOMC__)
/** @brief Portable C89 inline keyword for posix-arpa-inet __cdecl wrappers. */
#define AWM_ARPA_INLINE static __inline
#elif defined(__GNUC__) || defined(__clang__)
/** @brief Portable C89 inline keyword for posix-arpa-inet __cdecl wrappers. */
#define AWM_ARPA_INLINE static __inline__
#else
/** @brief Portable C89 inline keyword for posix-arpa-inet __cdecl wrappers. */
#define AWM_ARPA_INLINE static
#endif

/**
 * @brief Converts a 32-bit unsigned integer from host to network byte order
 * using standard C (__cdecl) calling convention and POSIX uint32_t types.
 * @param[in] hostlong 32-bit value in host byte order.
 * @return 32-bit value in network (big-endian) byte order.
 */
AWM_ARPA_INLINE uint32_t posix_htonl(uint32_t hostlong) {
#if defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) &&                \
    (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
  return hostlong;
#else
  return ((hostlong & (uint32_t)0xff000000UL) >> 24) |
         ((hostlong & (uint32_t)0x00ff0000UL) >> 8) |
         ((hostlong & (uint32_t)0x0000ff00UL) << 8) |
         ((hostlong & (uint32_t)0x000000ffUL) << 24);
#endif
}

/**
 * @brief Converts a 32-bit unsigned integer from network to host byte order
 * using standard C (__cdecl) calling convention and POSIX uint32_t types.
 * @param[in] netlong 32-bit value in network byte order.
 * @return 32-bit value in host byte order.
 */
AWM_ARPA_INLINE uint32_t posix_ntohl(uint32_t netlong) {
  return posix_htonl(netlong);
}

/**
 * @brief Converts a 16-bit unsigned integer from host to network byte order
 * using standard C (__cdecl) calling convention and POSIX uint16_t types.
 * @param[in] hostshort 16-bit value in host byte order.
 * @return 16-bit value in network (big-endian) byte order.
 */
AWM_ARPA_INLINE uint16_t posix_htons(uint16_t hostshort) {
#if defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) &&                \
    (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
  return hostshort;
#else
  return (uint16_t)((((unsigned int)hostshort & 0xff00U) >> 8) |
                    (((unsigned int)hostshort & 0x00ffU) << 8));
#endif
}

/**
 * @brief Converts a 16-bit unsigned integer from network to host byte order
 * using standard C (__cdecl) calling convention and POSIX uint16_t types.
 * @param[in] netshort 16-bit value in network byte order.
 * @return 16-bit value in host byte order.
 */
AWM_ARPA_INLINE uint16_t posix_ntohs(uint16_t netshort) {
  return posix_htons(netshort);
}

/**
 * @brief Parses an IPv4 address in numbers-and-dots notation into binary form.
 * @param[in] cp The input IP address string.
 * @param[out] out_addr Pointer to struct in_addr receiving the parsed binary
 * address.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
NO_DISCARD auto_win_msvc_error_t
posix_arpa_inet_parse_ipv4(const char *cp, struct in_addr *out_addr);

/**
 * @brief Converts IPv4 numbers-and-dots notation into binary form in network
 * byte order.
 * @param[in] cp The input IP address string.
 * @param[out] inp Pointer to struct in_addr where the result is stored.
 * @return 1 if the address is valid, or 0 if invalid.
 */
int posix_inet_aton(const char *cp, struct in_addr *inp);

/**
 * @brief Converts IPv4 numbers-and-dots notation into binary data in network
 * byte order.
 * @param[in] cp The input IP address string.
 * @return The IP address in network byte order, or INADDR_NONE if invalid.
 */
in_addr_t posix_inet_addr(const char *cp);

/**
 * @brief Convert Internet host address to numbers-and-dots string (__cdecl).
 * @param[in] in IPv4 address in network byte order.
 * @return Pointer to static string buffer containing dotted-quad string.
 */
char *posix_inet_ntoa(struct in_addr in);

/**
 * @brief Convert IPv4 and IPv6 addresses from text to binary form (__cdecl).
 * @param[in] af Address family (AF_INET or AF_INET6).
 * @param[in] src Source text representation.
 * @param[out] dst Destination binary buffer.
 * @return 1 on success, 0 if unparseable, or -1 on unsupported af with errno
 * set.
 */
int posix_inet_pton(int af, const char *src, void *dst);

/**
 * @brief Convert IPv4 and IPv6 addresses from binary to text form (__cdecl,
 * POSIX socklen_t size).
 * @param[in] af Address family (AF_INET or AF_INET6).
 * @param[in] src Binary network address structure.
 * @param[out] dst Destination text buffer.
 * @param[in] size Capacity of dst in bytes (socklen_t).
 * @return Pointer to dst on success, or NULL on error with errno set.
 */
const char *posix_inet_ntop(int af, const void *src, char *dst, socklen_t size);

/** @brief Compatibility alias for Win32 POSIX socklen_t inet_ntop wrapper. */
#define posix_win_inet_ntop posix_inet_ntop

#if defined(_MSC_VER) || defined(_WIN32) || defined(__MSDOS__) ||              \
    defined(__WATCOMC__) || defined(__DOS__)
#ifndef AUTO_WIN_MSVC_NO_FUNCTION_MACROS
#undef htonl
/** @brief POSIX __cdecl uint32_t htonl wrapper on Windows/DOS. */
#define htonl posix_htonl
#undef ntohl
/** @brief POSIX __cdecl uint32_t ntohl wrapper on Windows/DOS. */
#define ntohl posix_ntohl
#undef htons
/** @brief POSIX __cdecl uint16_t htons wrapper on Windows/DOS. */
#define htons posix_htons
#undef ntohs
/** @brief POSIX __cdecl uint16_t ntohs wrapper on Windows/DOS. */
#define ntohs posix_ntohs
#undef inet_aton
/** @brief Macro mapping inet_aton to posix_inet_aton on Windows/DOS. */
#define inet_aton posix_inet_aton
#undef inet_addr
/** @brief Macro mapping inet_addr to posix_inet_addr on Windows/DOS. */
#define inet_addr posix_inet_addr
#undef inet_ntoa
/** @brief POSIX __cdecl inet_ntoa wrapper on Windows/DOS. */
#define inet_ntoa posix_inet_ntoa
#undef inet_pton
/** @brief POSIX __cdecl inet_pton wrapper on Windows/DOS. */
#define inet_pton posix_inet_pton
#undef inet_ntop
/** @brief POSIX __cdecl socklen_t inet_ntop wrapper on Windows/DOS. */
#define inet_ntop posix_inet_ntop
#endif
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_ARPA_INET_H */
