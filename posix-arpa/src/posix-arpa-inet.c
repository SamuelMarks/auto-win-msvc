/**
 * @file posix-arpa-inet.c
 * @brief Portability implementation for posix-arpa-inet.c (posix-arpa).
 */
#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__WATCOMC__) || defined(__DOS__) || defined(__MSDOS__)
/* clang-format off */
#include "posix-arpa-inet.h"
#include <limits.h>
#include <stddef.h>
#if defined(__MSDOS__) || defined(__WATCOMC__) || defined(__DOS__)
#include <errno.h>
#include <stdio.h>
#include <string.h>
#endif

/* Redefine htonl locally to avoid system header inline branching (e.g. __builtin_constant_p) in coverage */
#if defined(htonl) && !defined(_WIN32)
#undef htonl
#define posix_arpa_inet_htonl_mock(x) \
    ((((x) & 0xff000000UL) >> 24) | (((x) & 0x00ff0000UL) >> 8) | \
     (((x) & 0x0000ff00UL) << 8) | (((x) & 0x000000ffUL) << 24))
#define htonl(x) posix_arpa_inet_htonl_mock(x)
#endif
/* clang-format on */

/**
 * @brief Parses an IPv4 address in numbers-and-dots notation into binary form.
 */
NO_DISCARD auto_win_msvc_error_t
posix_arpa_inet_parse_ipv4(const char *cp, struct in_addr *out_addr) {
  unsigned long val;
  int base;
  char c;
  unsigned long parts[4];
  int pp;
  int n_digits;
  int digit_val;

  if (cp == NULL || out_addr == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  pp = 0;
  for (;;) {
    val = 0;
    base = 10;
    n_digits = 0;

    if (*cp == '0') {
      if (*(cp + 1) == 'x' || *(cp + 1) == 'X') {
        base = 16;
        cp += 2;
      } else {
        base = 8;
        cp++;
        n_digits = 1;
      }
    }

    while ((c = *cp) != '\0') {
      digit_val = -1;
      if (c >= '0' && c <= '9') {
        digit_val = c - '0';
      } else if (base == 16 && c >= 'a' && c <= 'f') {
        digit_val = c - 'a' + 10;
      } else if (base == 16 && c >= 'A' && c <= 'F') {
        digit_val = c - 'A' + 10;
      }

      if (digit_val < 0 || digit_val >= base) {
        break;
      }

      if (val >
          (0xffffffffUL - (unsigned long)digit_val) / (unsigned long)base) {
        return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
      }

      val = (val * (unsigned long)base) + (unsigned long)digit_val;
      cp++;
      n_digits++;
    }

    if (n_digits == 0) {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }

    if (*cp == '.') {
      if (pp >= 3) {
        return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
      }
      parts[pp++] = val;
      cp++;
    } else {
      break;
    }
  }

  if (*cp != '\0') {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }

  parts[pp] = val;

  if (pp == 0) {
    /* 1 part (a): 32-bit direct value */
    val = parts[0];
  } else if (pp == 1) {
    /* 2 parts (a.b): a is 8 bits, b is 24 bits */
    if (parts[0] > 0xffUL || parts[1] > 0xffffffUL) {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
    val = (parts[0] << 24) | (parts[1] & 0xffffffUL);
  } else if (pp == 2) {
    /* 3 parts (a.b.c): a is 8 bits, b is 8 bits, c is 16 bits */
    if (parts[0] > 0xffUL || parts[1] > 0xffUL || parts[2] > 0xffffUL) {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
    val = (parts[0] << 24) | (parts[1] << 16) | (parts[2] & 0xffffUL);
  } else {
    /* 4 parts (a.b.c.d): each is 8 bits */
    if (parts[0] > 0xffUL || parts[1] > 0xffUL || parts[2] > 0xffUL ||
        parts[3] > 0xffUL) {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
    val = (parts[0] << 24) | (parts[1] << 16) | (parts[2] << 8) | parts[3];
  }

#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  out_addr->s_addr = (unsigned long)htonl((unsigned long)val);
#else
  out_addr->s_addr = (in_addr_t)htonl((uint32_t)val);
#endif
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Converts IPv4 numbers-and-dots notation into binary form in network
 * byte order.
 */
int posix_inet_aton(const char *cp, struct in_addr *inp) {
  struct in_addr dummy;
  auto_win_msvc_error_t rc;

  rc = posix_arpa_inet_parse_ipv4(cp, inp != NULL ? inp : &dummy);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return 0;
  }
  return 1;
}

/**
 * @brief Converts IPv4 numbers-and-dots notation into binary data in network
 * byte order.
 * @return The IP address in network byte order, or INADDR_NONE if invalid.
 */
unsigned long posix_inet_addr(const char *cp) {
  struct in_addr val;
  auto_win_msvc_error_t rc;

  rc = posix_arpa_inet_parse_ipv4(cp, &val);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return 0xffffffffUL; /* INADDR_NONE */
  }
  return val.s_addr;
}

#if defined(__MSDOS__) || defined(__WATCOMC__) || defined(__DOS__)
#ifndef EAFNOSUPPORT
#define EAFNOSUPPORT EINVAL
#endif
#ifndef ENOSPC
#define ENOSPC EINVAL
#endif

/**
 * @brief Convert Internet host address to numbers-and-dots string.
 * @param[in] in IPv4 address in network byte order.
 * @return Pointer to static string buffer, or NULL on formatting failure.
 */
char *posix_inet_ntoa(struct in_addr in) {
  static char buf[16];
  unsigned long a = ntohl(in.s_addr);
#if defined(_MSC_VER)
  if (sprintf_s(buf, sizeof(buf), "%lu.%lu.%lu.%lu", (a >> 24) & 0xffUL,
                (a >> 16) & 0xffUL, (a >> 8) & 0xffUL, a & 0xffUL) < 0) {
    return NULL;
  }
#else
  if (sprintf(buf, "%lu.%lu.%lu.%lu", (a >> 24) & 0xffUL, (a >> 16) & 0xffUL,
              (a >> 8) & 0xffUL, a & 0xffUL) < 0) {
    return NULL;
  }
#endif
  return buf;
}

/**
 * @brief Convert IPv4 and IPv6 addresses from text to binary form.
 * @param[in] af Address family.
 * @param[in] src Source text representation.
 * @param[out] dst Destination binary buffer.
 * @return 1 on success, 0 if unparseable, or -1 on error with errno set.
 */
int posix_inet_pton(int af, const char *src, void *dst) {
  if (src == NULL || dst == NULL) {
    errno = EINVAL;
    return -1;
  }
  if (af == 2) { /* AF_INET */
    struct in_addr addr;
    if (posix_inet_aton(src, &addr) == 1) {
      memcpy(dst, &addr, sizeof(addr));
      return 1;
    }
    return 0;
  }
  errno = EAFNOSUPPORT;
  return -1;
}

/**
 * @brief Convert IPv4 and IPv6 addresses from binary to text form.
 * @param[in] af Address family.
 * @param[in] src Binary network address structure.
 * @param[out] dst Destination text buffer.
 * @param[in] size Capacity of dst in bytes.
 * @return Pointer to dst on success, or NULL on error with errno set.
 */
const char *posix_inet_ntop(int af, const void *src, char *dst, size_t size) {
  if (src == NULL || dst == NULL || size < 16) {
    errno = ENOSPC;
    return NULL;
  }
  if (af == 2) { /* AF_INET */
    struct in_addr in;
    unsigned long a;
    memcpy(&in, src, sizeof(in));
    a = ntohl(in.s_addr);
#if defined(_MSC_VER)
    if (sprintf_s(dst, size, "%lu.%lu.%lu.%lu", (a >> 24) & 0xffUL,
                  (a >> 16) & 0xffUL, (a >> 8) & 0xffUL, a & 0xffUL) < 0) {
      errno = ENOSPC;
      return NULL;
    }
#else
    if (sprintf(dst, "%lu.%lu.%lu.%lu", (a >> 24) & 0xffUL, (a >> 16) & 0xffUL,
                (a >> 8) & 0xffUL, a & 0xffUL) < 0) {
      errno = ENOSPC;
      return NULL;
    }
#endif
    return dst;
  }
  errno = EAFNOSUPPORT;
  return NULL;
}
#endif

/** @brief Typedef make_iso_compilers_happy_tu_posix_arpa_inet. */
typedef int make_iso_compilers_happy_tu_posix_arpa_inet;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch3_1. */
typedef int make_iso_compilers_happy_mega_batch3_1;
