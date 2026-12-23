/* UPSTREAM_REFERENCE: POSIX | IEEE Std 1003.1-2017 (POSIX.1-2017) |
 * <posix-netinet-tcp.h> */
#ifndef POSIX_NETINET_TCP_H
#define POSIX_NETINET_TCP_H

/**
 * @file posix-netinet-tcp.h
 * @brief POSIX netinet/tcp.h compatibility layer for MSVC.
 * @par Upstream Standard:
 * POSIX: IEEE Std 1003.1-2017 (POSIX.1-2017) (`<posix-netinet-tcp.h>`).
 */

/* clang-format off */
#if defined(_MSC_VER) || defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
#elif defined(__MSDOS__) || defined(__WATCOMC__) || defined(__DOS__)
#include <stddef.h>
#include <stdint.h>
#else
#include <netinet/tcp.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_MSC_VER) || defined(_WIN32) || defined(__MSDOS__) ||              \
    defined(__WATCOMC__) || defined(__DOS__)
#ifndef _TCP_SEQ_DEFINED
/** @brief Guard macro indicating tcp_seq is defined. */
#define _TCP_SEQ_DEFINED 1
/** @brief TCP 32-bit sequence number type (RFC 793). */
typedef uint32_t tcp_seq;
#endif

#ifndef _POSIX_NETINET_TCP_BF_EXT
#if defined(__GNUC__) || defined(__clang__)
/** @brief GNU C89 extension qualifier for byte-sized wire bit-fields. */
#define _POSIX_NETINET_TCP_BF_EXT __extension__
#else
/** @brief Empty bit-field qualifier on MSVC and OpenWatcom. */
#define _POSIX_NETINET_TCP_BF_EXT
#endif
#endif

#ifndef _STRUCT_TCPHDR_DEFINED
/** @brief Guard macro indicating struct tcphdr is defined. */
#define _STRUCT_TCPHDR_DEFINED 1
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4214)
#endif
/**
 * @brief BSD/POSIX 20-byte TCP segment header structure (RFC 793).
 */
struct tcphdr {
  unsigned short th_sport; /**< Source port */
  unsigned short th_dport; /**< Destination port */
  tcp_seq th_seq;          /**< Sequence number */
  tcp_seq th_ack;          /**< Acknowledgement number */
#if defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) &&                \
    (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
  _POSIX_NETINET_TCP_BF_EXT unsigned char th_off
      : 4; /**< Data offset in 32-bit words */
  _POSIX_NETINET_TCP_BF_EXT unsigned char th_x2 : 4; /**< Reserved (unused) */
#else
  _POSIX_NETINET_TCP_BF_EXT unsigned char th_x2 : 4; /**< Reserved (unused) */
  _POSIX_NETINET_TCP_BF_EXT unsigned char th_off
      : 4; /**< Data offset in 32-bit words */
#endif
  unsigned char th_flags; /**< Control flags bitmask */
  unsigned short th_win;  /**< Window size */
  unsigned short th_sum;  /**< Checksum */
  unsigned short th_urp;  /**< Urgent pointer */
};
#if defined(_MSC_VER)
#pragma warning(pop)
#endif
#endif /* _STRUCT_TCPHDR_DEFINED */

#ifndef TH_FIN
/** @brief TCP FIN control flag. */
#define TH_FIN 0x01
#endif
#ifndef TH_SYN
/** @brief TCP SYN control flag. */
#define TH_SYN 0x02
#endif
#ifndef TH_RST
/** @brief TCP RST control flag. */
#define TH_RST 0x04
#endif
#ifndef TH_PUSH
/** @brief TCP PSH control flag. */
#define TH_PUSH 0x08
#endif
#ifndef TH_ACK
/** @brief TCP ACK control flag. */
#define TH_ACK 0x10
#endif
#ifndef TH_URG
/** @brief TCP URG control flag. */
#define TH_URG 0x20
#endif
#ifndef TH_ECE
/** @brief TCP ECN-Echo control flag. */
#define TH_ECE 0x40
#endif
#ifndef TH_CWR
/** @brief TCP Congestion Window Reduced control flag. */
#define TH_CWR 0x80
#endif
#endif /* _WIN32 || DOS || WATCOMC */

#ifndef TCP_NODELAY
/** @brief Turn off Nagle's algorithm. */
#define TCP_NODELAY 1
#endif

#ifndef TCP_MAXSEG
/** @brief Limit maximum segment size. */
#define TCP_MAXSEG 2
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_NETINET_TCP_H */
