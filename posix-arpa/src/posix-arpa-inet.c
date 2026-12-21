/**
 * @file posix-arpa-inet.c
 * @brief Portability implementation for posix-arpa-inet.c (posix-arpa).
 */
/* clang-format off */
#include "posix-arpa-inet.h"
#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
/* clang-format on */

#ifndef EAFNOSUPPORT
/** @brief Fallback address-family-not-supported errno value. */
#define EAFNOSUPPORT EINVAL
#endif
#ifndef ENOSPC
/** @brief Fallback no-space-left errno value. */
#define ENOSPC EINVAL
#endif
#ifdef AF_INET
/** @brief IPv4 address family constant. */
#define AWM_AF_INET AF_INET
#else
/** @brief IPv4 address family constant fallback. */
#define AWM_AF_INET 2
#endif
#ifdef AF_INET6
/** @brief IPv6 address family constant. */
#define AWM_AF_INET6 AF_INET6
#elif defined(_WIN32) || defined(__WATCOMC__) || defined(__MSDOS__) ||         \
    defined(__DOS__)
/** @brief IPv6 address family constant fallback for Windows/DOS. */
#define AWM_AF_INET6 23
#else
/** @brief IPv6 address family constant fallback. */
#define AWM_AF_INET6 10
#endif

/**
 * @brief Parses a strict dotted-quad IPv4 address (no leading zeros, octal, or
 * hex) into 4 network-order bytes per POSIX inet_pton(AF_INET).
 * @param[in] src Null-terminated IPv4 text string.
 * @param[out] dst 4-byte destination buffer.
 * @return AUTO_WIN_MSVC_SUCCESS on valid dotted-quad, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT otherwise.
 */
static NO_DISCARD auto_win_msvc_error_t
parse_strict_ipv4_octets(const char *src, unsigned char *dst) {
  int octets = 0;
  int saw_digit = 0;
  unsigned int cur = 0;
  const char *p = src;

  while (*p != '\0') {
    char ch = *p++;
    if (ch >= '0' && ch <= '9') {
      unsigned int next_val = cur * 10U + (unsigned int)(ch - '0');
      if (saw_digit && cur == 0U) {
        return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
      }
      if (next_val > 255U) {
        return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
      }
      cur = next_val;
      if (!saw_digit) {
        octets++;
        saw_digit = 1;
      }
    } else if (ch == '.' && saw_digit) {
      if (octets == 4) {
        return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
      }
      dst[octets - 1] = (unsigned char)cur;
      cur = 0U;
      saw_digit = 0;
    } else {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
  }
  if (octets != 4) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  dst[3] = (unsigned char)cur;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Parses an RFC 4291 IPv6 text address into 16 network-order bytes.
 * @param[in] src Null-terminated IPv6 text string.
 * @param[out] dst 16-byte destination buffer.
 * @return AUTO_WIN_MSVC_SUCCESS on valid IPv6 address, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT otherwise.
 */
static NO_DISCARD auto_win_msvc_error_t parse_ipv6_octets(const char *src,
                                                          unsigned char *dst) {
  unsigned char tmp[16];
  unsigned char *tp;
  unsigned char *endp;
  unsigned char *colonp;
  const char *curtok;
  int seen_xdigits;
  unsigned int val;

  memset(tmp, 0, sizeof(tmp));
  tp = tmp;
  endp = tmp + 16;
  colonp = NULL;

  if (*src == ':') {
    src++;
    if (*src != ':') {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
  }
  curtok = src;
  seen_xdigits = 0;
  val = 0U;

  while (*src != '\0') {
    char ch = *src++;
    int hv = -1;
    if (ch >= '0' && ch <= '9') {
      hv = ch - '0';
    } else if (ch >= 'a' && ch <= 'f') {
      hv = ch - 'a' + 10;
    } else if (ch >= 'A' && ch <= 'F') {
      hv = ch - 'A' + 10;
    }
    if (hv >= 0) {
      val = (val << 4) | (unsigned int)hv;
      seen_xdigits++;
      if (seen_xdigits > 4) {
        return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
      }
    } else if (ch == ':') {
      curtok = src;
      if (!seen_xdigits) {
        if (colonp != NULL) {
          return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
        }
        colonp = tp;
      } else if (*src == '\0') {
        return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
      } else {
        if (tp + 2 > endp) {
          return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
        }
        *tp++ = (unsigned char)((val >> 8) & 0xffU);
        *tp++ = (unsigned char)(val & 0xffU);
        seen_xdigits = 0;
        val = 0U;
      }
    } else if (ch == '.' && (tp + 4 <= endp)) {
      if (parse_strict_ipv4_octets(curtok, tp) != AUTO_WIN_MSVC_SUCCESS) {
        return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
      }
      tp += 4;
      seen_xdigits = 0;
      break;
    } else {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
  }

  if (seen_xdigits) {
    if (tp + 2 > endp) {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
    *tp++ = (unsigned char)((val >> 8) & 0xffU);
    *tp++ = (unsigned char)(val & 0xffU);
  }
  if (colonp != NULL) {
    ptrdiff_t n = tp - colonp;
    ptrdiff_t i;
    if (tp == endp) {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
    for (i = 1; i <= n; i++) {
      endp[-i] = colonp[n - i];
      colonp[n - i] = 0U;
    }
    tp = endp;
  }
  if (tp != endp) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  memcpy(dst, tmp, 16);
  return AUTO_WIN_MSVC_SUCCESS;
}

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
    val = parts[0];
  } else if (pp == 1) {
    if (parts[0] > 0xffUL || parts[1] > 0xffffffUL) {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
    val = (parts[0] << 24) | (parts[1] & 0xffffffUL);
  } else if (pp == 2) {
    if (parts[0] > 0xffUL || parts[1] > 0xffUL || parts[2] > 0xffffUL) {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
    val = (parts[0] << 24) | (parts[1] << 16) | (parts[2] & 0xffffUL);
  } else {
    if (parts[0] > 0xffUL || parts[1] > 0xffUL || parts[2] > 0xffUL ||
        parts[3] > 0xffUL) {
      return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
    }
    val = (parts[0] << 24) | (parts[1] << 16) | (parts[2] << 8) | parts[3];
  }

#if defined(_WIN32) || defined(__DOS__) || defined(__MSDOS__) ||               \
    defined(__WATCOMC__)
  out_addr->s_addr = (unsigned long)posix_htonl((uint32_t)val);
#else
  out_addr->s_addr = (in_addr_t)posix_htonl((uint32_t)val);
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
in_addr_t posix_inet_addr(const char *cp) {
  struct in_addr val;
  auto_win_msvc_error_t rc;

  rc = posix_arpa_inet_parse_ipv4(cp, &val);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    return (in_addr_t)0xffffffffUL;
  }
  return (in_addr_t)val.s_addr;
}

/**
 * @brief Convert Internet host address to numbers-and-dots string (__cdecl).
 */
char *posix_inet_ntoa(struct in_addr in) {
  static char buf[16];
  const unsigned char *b = (const unsigned char *)&in.s_addr;
#if defined(_MSC_VER)
  sprintf_s(buf, sizeof(buf), "%u.%u.%u.%u", (unsigned int)b[0],
            (unsigned int)b[1], (unsigned int)b[2], (unsigned int)b[3]);
#else
  sprintf(buf, "%u.%u.%u.%u", (unsigned int)b[0], (unsigned int)b[1],
          (unsigned int)b[2], (unsigned int)b[3]);
#endif
  return buf;
}

/**
 * @brief Convert IPv4 and IPv6 addresses from text to binary form (__cdecl).
 */
int posix_inet_pton(int af, const char *src, void *dst) {
  auto_win_msvc_error_t rc;
  if (src == NULL || dst == NULL) {
    errno = EINVAL;
    return -1;
  }
  if (af == AWM_AF_INET) {
    rc = parse_strict_ipv4_octets(src, (unsigned char *)dst);
    return (rc == AUTO_WIN_MSVC_SUCCESS) ? 1 : 0;
  }
  if (af == AWM_AF_INET6) {
    rc = parse_ipv6_octets(src, (unsigned char *)dst);
    return (rc == AUTO_WIN_MSVC_SUCCESS) ? 1 : 0;
  }
  errno = EAFNOSUPPORT;
  return -1;
}

/**
 * @brief Convert IPv4 and IPv6 addresses from binary to text form (__cdecl,
 * POSIX socklen_t size).
 */
const char *posix_inet_ntop(int af, const void *src, char *dst,
                            socklen_t size) {
  char tmp[46];
  size_t len;

  if (src == NULL || dst == NULL || size <= (socklen_t)0) {
    errno = ENOSPC;
    return NULL;
  }
  if (af == AWM_AF_INET) {
    const unsigned char *b = (const unsigned char *)src;
#if defined(_MSC_VER)
    sprintf_s(tmp, sizeof(tmp), "%u.%u.%u.%u", (unsigned int)b[0],
              (unsigned int)b[1], (unsigned int)b[2], (unsigned int)b[3]);
#else
    sprintf(tmp, "%u.%u.%u.%u", (unsigned int)b[0], (unsigned int)b[1],
            (unsigned int)b[2], (unsigned int)b[3]);
#endif
  } else if (af == AWM_AF_INET6) {
    const unsigned char *b = (const unsigned char *)src;
    unsigned int words[8];
    int best_base = -1;
    int best_len = 0;
    int cur_base = -1;
    int cur_len = 0;
    int i;
    char *tp = tmp;

    for (i = 0; i < 8; i++) {
      words[i] = ((unsigned int)b[i * 2] << 8) | (unsigned int)b[i * 2 + 1];
      if (words[i] == 0U) {
        if (cur_base == -1) {
          cur_base = i;
          cur_len = 1;
        } else {
          cur_len++;
        }
      } else {
        if (cur_base != -1) {
          if (cur_len >= 2 && cur_len > best_len) {
            best_base = cur_base;
            best_len = cur_len;
          }
          cur_base = -1;
        }
      }
    }
    if (cur_base != -1 && cur_len >= 2 && cur_len > best_len) {
      best_base = cur_base;
      best_len = cur_len;
    }

    for (i = 0; i < 8; i++) {
      if (best_base != -1 && i >= best_base && i < (best_base + best_len)) {
        if (i == best_base) {
          *tp++ = ':';
        }
        continue;
      }
      if (i > 0) {
        *tp++ = ':';
      }
#if defined(_MSC_VER)
      tp += sprintf_s(tp, sizeof(tmp) - (size_t)(tp - tmp), "%x", words[i]);
#else
      tp += sprintf(tp, "%x", words[i]);
#endif
    }
    if (best_base != -1 && (best_base + best_len) == 8) {
      *tp++ = ':';
    }
    *tp = '\0';
  } else {
    errno = EAFNOSUPPORT;
    return NULL;
  }

  len = strlen(tmp) + 1U;
  if ((size_t)size < len) {
    errno = ENOSPC;
    return NULL;
  }
#if defined(_MSC_VER)
  strcpy_s(dst, (size_t)size, tmp);
#else
  memcpy(dst, tmp, len);
#endif
  return dst;
}

/** @brief Typedef make_iso_compilers_happy_tu_posix_arpa_inet. */
typedef int make_iso_compilers_happy_tu_posix_arpa_inet;
