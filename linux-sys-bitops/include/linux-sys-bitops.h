/**
 * @file linux-sys-bitops.h
 * @brief Portability declarations for linux-sys-bitops.h (linux-sys-bitops).
 */
/* linux-sys-bitops/include/linux-sys-bitops.h - Strict C89 Implementation */
#ifndef LINUX_SYS_BITOPS_H
#define LINUX_SYS_BITOPS_H

/* clang-format off */
#include "auto-win-msvc-error.h"
#if defined(_MSC_VER)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <intrin.h>
#endif
/* clang-format on */

#ifndef _ERROR_TYPE_T_DEFINED
/** @brief Macro _ERROR_TYPE_T_DEFINED. */
#define _ERROR_TYPE_T_DEFINED
typedef int error_type_t;
/** @brief Macro ERR_NONE. */
#define ERR_NONE 0
#endif

#if defined(_MSC_VER)
#pragma intrinsic(_BitScanForward)
#pragma intrinsic(_BitScanReverse)
#if defined(_WIN64)
#pragma intrinsic(_BitScanForward64)
#pragma intrinsic(_BitScanReverse64)
#endif
#pragma intrinsic(_bittest)
#pragma intrinsic(_bittestandset)
#pragma intrinsic(_bittestandreset)
#pragma intrinsic(_bittestandcomplement)

#ifdef __cplusplus
extern "C" {
#endif

#define LINUX_SYS_BITOPS_INLINE static __inline

LINUX_SYS_BITOPS_INLINE int posix_ffs(int x) {
  unsigned long index;
  if (!x)
    return 0;
  if (_BitScanForward(&index, (unsigned long)x))
    return (int)index + 1;
  return 0;
}

LINUX_SYS_BITOPS_INLINE int posix_fls(int x) {
  unsigned long index;
  if (!x)
    return 0;
  if (_BitScanReverse(&index, (unsigned long)x))
    return (int)index + 1;
  return 0;
}

LINUX_SYS_BITOPS_INLINE int posix_fls64(unsigned __int64 x) {
  unsigned long index;
  if (!x)
    return 0;
#if defined(_WIN64)
  if (_BitScanReverse64(&index, x))
    return (int)index + 1;
#else
  if ((unsigned long)(x >> 32)) {
    if (_BitScanReverse(&index, (unsigned long)(x >> 32)))
      return (int)index + 33;
  } else {
    if (_BitScanReverse(&index, (unsigned long)x))
      return (int)index + 1;
  }
#endif
  return 0;
}

LINUX_SYS_BITOPS_INLINE error_type_t posix___ffs(unsigned long word,
                                                 unsigned long *out_index) {
  unsigned long index;
  unsigned char res = _BitScanForward(&index, word);
  (void)res;
  if (out_index) {
    *out_index = index;
  }
  return ERR_NONE;
}

LINUX_SYS_BITOPS_INLINE error_type_t posix_ffz(unsigned long word,
                                               unsigned long *out_index) {
  unsigned long index;
  unsigned char res = _BitScanForward(&index, ~word);
  (void)res;
  if (out_index) {
    *out_index = index;
  }
  return ERR_NONE;
}

LINUX_SYS_BITOPS_INLINE void posix_set_bit(int nr,
                                           volatile unsigned long *addr) {
  volatile long *p = (volatile long *)addr + (nr / 32);
  long mask = 1L << (nr % 32);
  long old, prev;
  do {
    prev = *p;
    old = InterlockedCompareExchange(p, prev | mask, prev);
  } while (old != prev);
}

LINUX_SYS_BITOPS_INLINE void posix_clear_bit(int nr,
                                             volatile unsigned long *addr) {
  volatile long *p = (volatile long *)addr + (nr / 32);
  long mask = ~(1L << (nr % 32));
  long old, prev;
  do {
    prev = *p;
    old = InterlockedCompareExchange(p, prev & mask, prev);
  } while (old != prev);
}

LINUX_SYS_BITOPS_INLINE void posix_change_bit(int nr,
                                              volatile unsigned long *addr) {
  volatile long *p = (volatile long *)addr + (nr / 32);
  long mask = 1L << (nr % 32);
  long old, prev;
  do {
    prev = *p;
    old = InterlockedCompareExchange(p, prev ^ mask, prev);
  } while (old != prev);
}

LINUX_SYS_BITOPS_INLINE int
posix_test_and_set_bit(int nr, volatile unsigned long *addr) {
  volatile long *p = (volatile long *)addr + (nr / 32);
  long mask = 1L << (nr % 32);
  long old, prev;
  do {
    prev = *p;
    old = InterlockedCompareExchange(p, prev | mask, prev);
  } while (old != prev);
  return (old & mask) != 0;
}

LINUX_SYS_BITOPS_INLINE int
posix_test_and_clear_bit(int nr, volatile unsigned long *addr) {
  volatile long *p = (volatile long *)addr + (nr / 32);
  long mask = ~(1L << (nr % 32));
  long bit_mask = 1L << (nr % 32);
  long old, prev;
  do {
    prev = *p;
    old = InterlockedCompareExchange(p, prev & mask, prev);
  } while (old != prev);
  return (old & bit_mask) != 0;
}

LINUX_SYS_BITOPS_INLINE int
posix_test_and_change_bit(int nr, volatile unsigned long *addr) {
  volatile long *p = (volatile long *)addr + (nr / 32);
  long mask = 1L << (nr % 32);
  long old, prev;
  do {
    prev = *p;
    old = InterlockedCompareExchange(p, prev ^ mask, prev);
  } while (old != prev);
  return (old & mask) != 0;
}

LINUX_SYS_BITOPS_INLINE error_type_t
posix___set_bit(int nr, volatile unsigned long *addr) {
  unsigned char res = _bittestandset((long *)addr, nr);
  (void)res;
  return ERR_NONE;
}

LINUX_SYS_BITOPS_INLINE error_type_t
posix___clear_bit(int nr, volatile unsigned long *addr) {
  unsigned char res = _bittestandreset((long *)addr, nr);
  (void)res;
  return ERR_NONE;
}

LINUX_SYS_BITOPS_INLINE error_type_t
posix___change_bit(int nr, volatile unsigned long *addr) {
  unsigned char res = _bittestandcomplement((long *)addr, nr);
  (void)res;
  return ERR_NONE;
}

LINUX_SYS_BITOPS_INLINE int
posix___test_and_set_bit(int nr, volatile unsigned long *addr) {
  return _bittestandset((long *)addr, nr) != 0;
}

LINUX_SYS_BITOPS_INLINE int
posix___test_and_clear_bit(int nr, volatile unsigned long *addr) {
  return _bittestandreset((long *)addr, nr) != 0;
}

LINUX_SYS_BITOPS_INLINE int
posix___test_and_change_bit(int nr, volatile unsigned long *addr) {
  return _bittestandcomplement((long *)addr, nr) != 0;
}

LINUX_SYS_BITOPS_INLINE int posix_test_bit(int nr,
                                           const volatile unsigned long *addr) {
  return _bittest((const long *)addr, nr) != 0;
}

#else /* !_MSC_VER */

#if defined(__GNUC__) || defined(__clang__)
#define LINUX_SYS_BITOPS_INLINE static __inline__
#elif defined(__WATCOMC__)
#define LINUX_SYS_BITOPS_INLINE static __inline
#else
/** @brief Macro LINUX_SYS_BITOPS_INLINE. */
#define LINUX_SYS_BITOPS_INLINE static
#endif

/**
 * @brief Function posix_ffs.
 * @param x Parameter x.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE int posix_ffs(int x) {
#if defined(__GNUC__) || defined(__clang__)
  /** \brief __builtin_ffs function. */
  return __builtin_ffs(x);
#else
  int i;
  if (!x)
    return 0;
  for (i = 0; i < (int)(sizeof(unsigned int) * 8); i++) {
    if ((unsigned int)x & (1U << i))
      return i + 1;
  }
  return 0;
#endif
}

/**
 * @brief Function posix_fls.
 * @param x Parameter x.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE int posix_fls(int x) {
#if defined(__GNUC__) || defined(__clang__)
  if (!x)
    return 0;
  return 32 - __builtin_clz((unsigned int)x);
#else
  int i;
  if (!x)
    return 0;
  for (i = (int)(sizeof(unsigned int) * 8) - 1; i >= 0; i--) {
    if ((unsigned int)x & (1U << i))
      return i + 1;
  }
  return 0;
#endif
}

#if defined(__GNUC__) || defined(__clang__)
#define LINUX_SYS_BITOPS_EXTENSION __extension__
#else
/** @brief Macro LINUX_SYS_BITOPS_EXTENSION. */
#define LINUX_SYS_BITOPS_EXTENSION
#endif

/**
 * @brief Function posix_fls64.
 * @param x Parameter x.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_EXTENSION LINUX_SYS_BITOPS_INLINE int
posix_fls64(unsigned long long x) {
#if defined(__GNUC__) || defined(__clang__)
  if (!x)
    return 0;
  return 64 - __builtin_clzll(x);
#else
  int i;
  if (!x)
    return 0;
  for (i = 63; i >= 0; i--) {
    if (x & (1ULL << i))
      return i + 1;
  }
  return 0;
#endif
}

/**
 * @brief Function posix___ffs.
 * @param word Parameter word.
 * @param out_index Parameter out_index.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE error_type_t posix___ffs(unsigned long word,
                                                 unsigned long *out_index) {
#if defined(__GNUC__) || defined(__clang__)
  if (out_index)
    *out_index = (unsigned long)__builtin_ctzl(word);
  return ERR_NONE;
#else
  int i;
  if (!out_index)
    return -1;
  for (i = 0; i < (int)(sizeof(unsigned long) * 8); i++) {
    if (word & (1UL << i)) {
      *out_index = (unsigned long)i;
      return ERR_NONE;
    }
  }
  *out_index = 0;
  return ERR_NONE;
#endif
}

/**
 * @brief Function posix_ffz.
 * @param word Parameter word.
 * @param out_index Parameter out_index.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE error_type_t posix_ffz(unsigned long word,
                                               unsigned long *out_index) {
  return posix___ffs(~word, out_index);
}

/**
 * @brief Function posix_set_bit.
 * @param nr Parameter nr.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE error_type_t
posix_set_bit(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx = (unsigned long)nr;
  unsigned long mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  volatile unsigned long *p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
#if defined(__GNUC__) || defined(__clang__)
  unsigned long old = __sync_fetch_and_or(p, mask);
  (void)old;
#else
  *p |= mask;
#endif
  return ERR_NONE;
}

/**
 * @brief Function posix_clear_bit.
 * @param nr Parameter nr.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE error_type_t
posix_clear_bit(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx = (unsigned long)nr;
  unsigned long mask = ~(1UL << (bit_idx % (sizeof(unsigned long) * 8U)));
  volatile unsigned long *p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
#if defined(__GNUC__) || defined(__clang__)
  unsigned long old = __sync_fetch_and_and(p, mask);
  (void)old;
#else
  *p &= mask;
#endif
  return ERR_NONE;
}

/**
 * @brief Function posix_change_bit.
 * @param nr Parameter nr.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE error_type_t
posix_change_bit(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx = (unsigned long)nr;
  unsigned long mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  volatile unsigned long *p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
#if defined(__GNUC__) || defined(__clang__)
  unsigned long old = __sync_fetch_and_xor(p, mask);
  (void)old;
#else
  *p ^= mask;
#endif
  return ERR_NONE;
}

/**
 * @brief Function posix_test_and_set_bit.
 * @param nr Parameter nr.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE int
posix_test_and_set_bit(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx = (unsigned long)nr;
  unsigned long mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  volatile unsigned long *p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
#if defined(__GNUC__) || defined(__clang__)
  unsigned long old = __sync_fetch_and_or(p, mask);
  return (old & mask) != 0;
#else
  unsigned long old = *p;
  *p |= mask;
  return (old & mask) != 0;
#endif
}

/**
 * @brief Function posix_test_and_clear_bit.
 * @param nr Parameter nr.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE int
posix_test_and_clear_bit(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx = (unsigned long)nr;
  unsigned long mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  volatile unsigned long *p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
#if defined(__GNUC__) || defined(__clang__)
  unsigned long old = __sync_fetch_and_and(p, ~mask);
  return (old & mask) != 0;
#else
  unsigned long old = *p;
  *p &= ~mask;
  return (old & mask) != 0;
#endif
}

/**
 * @brief Function posix_test_and_change_bit.
 * @param nr Parameter nr.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE int
posix_test_and_change_bit(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx = (unsigned long)nr;
  unsigned long mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  volatile unsigned long *p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
#if defined(__GNUC__) || defined(__clang__)
  unsigned long old = __sync_fetch_and_xor(p, mask);
  return (old & mask) != 0;
#else
  unsigned long old = *p;
  *p ^= mask;
  return (old & mask) != 0;
#endif
}

/**
 * @brief Function posix___set_bit.
 * @param nr Parameter nr.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE error_type_t
posix___set_bit(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx = (unsigned long)nr;
  unsigned long mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  volatile unsigned long *p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
  *p |= mask;
  return ERR_NONE;
}

/**
 * @brief Function posix___clear_bit.
 * @param nr Parameter nr.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE error_type_t
posix___clear_bit(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx = (unsigned long)nr;
  unsigned long mask = ~(1UL << (bit_idx % (sizeof(unsigned long) * 8U)));
  volatile unsigned long *p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
  *p &= mask;
  return ERR_NONE;
}

/**
 * @brief Function posix___change_bit.
 * @param nr Parameter nr.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE error_type_t
posix___change_bit(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx = (unsigned long)nr;
  unsigned long mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  volatile unsigned long *p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
  *p ^= mask;
  return ERR_NONE;
}

/**
 * @brief Function posix___test_and_set_bit.
 * @param nr Parameter nr.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE int
posix___test_and_set_bit(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx = (unsigned long)nr;
  unsigned long mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  volatile unsigned long *p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
  unsigned long old = *p;
  *p |= mask;
  return (old & mask) != 0;
}

/**
 * @brief Function posix___test_and_clear_bit.
 * @param nr Parameter nr.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE int
posix___test_and_clear_bit(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx = (unsigned long)nr;
  unsigned long mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  volatile unsigned long *p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
  unsigned long old = *p;
  *p &= ~mask;
  return (old & mask) != 0;
}

/**
 * @brief Function posix___test_and_change_bit.
 * @param nr Parameter nr.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE int
posix___test_and_change_bit(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx = (unsigned long)nr;
  unsigned long mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  volatile unsigned long *p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
  unsigned long old = *p;
  *p ^= mask;
  return (old & mask) != 0;
}

/**
 * @brief Function posix_test_bit.
 * @param nr Parameter nr.
 * @param addr Parameter addr.
 * @return Resulting status or value.
 */
LINUX_SYS_BITOPS_INLINE int posix_test_bit(int nr,
                                           const volatile unsigned long *addr) {
  unsigned long bit_idx = (unsigned long)nr;
  unsigned long mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  const volatile unsigned long *p =
      addr + (bit_idx / (sizeof(unsigned long) * 8U));
  return (*p & mask) != 0;
}

#endif /* !_MSC_VER */

/* Map POSIX names to our posix_* implementations */
#ifndef ffs
/** @brief Macro ffs. */
#define ffs posix_ffs
#endif
#ifndef fls
/** @brief Macro fls. */
#define fls posix_fls
#endif
#ifndef fls64
/** @brief Macro fls64. */
#define fls64 posix_fls64
#endif
#ifndef __ffs
/** @brief Macro __ffs. */
#define __ffs posix___ffs
#endif
#ifndef ffz
/** @brief Macro ffz. */
#define ffz posix_ffz
#endif
#ifndef set_bit
/** @brief Macro set_bit. */
#define set_bit posix_set_bit
#endif
#ifndef clear_bit
/** @brief Macro clear_bit. */
#define clear_bit posix_clear_bit
#endif
#ifndef change_bit
/** @brief Macro change_bit. */
#define change_bit posix_change_bit
#endif
#ifndef test_and_set_bit
/** @brief Macro test_and_set_bit. */
#define test_and_set_bit posix_test_and_set_bit
#endif
#ifndef test_and_clear_bit
/** @brief Macro test_and_clear_bit. */
#define test_and_clear_bit posix_test_and_clear_bit
#endif
#ifndef test_and_change_bit
/** @brief Macro test_and_change_bit. */
#define test_and_change_bit posix_test_and_change_bit
#endif
#ifndef test_bit
/** @brief Macro test_bit. */
#define test_bit posix_test_bit
#endif
#ifndef __set_bit
/** @brief Macro __set_bit. */
#define __set_bit posix___set_bit
#endif
#ifndef __clear_bit
/** @brief Macro __clear_bit. */
#define __clear_bit posix___clear_bit
#endif
#ifndef __change_bit
/** @brief Macro __change_bit. */
#define __change_bit posix___change_bit
#endif
#ifndef __test_and_set_bit
/** @brief Macro __test_and_set_bit. */
#define __test_and_set_bit posix___test_and_set_bit
#endif
#ifndef __test_and_clear_bit
/** @brief Macro __test_and_clear_bit. */
#define __test_and_clear_bit posix___test_and_clear_bit
#endif
#ifndef __test_and_change_bit
/** @brief Macro __test_and_change_bit. */
#define __test_and_change_bit posix___test_and_change_bit
#endif

/**
 * @brief Initializes and validates the linux-sys-bitops module.
 * @param[out] out_status Pointer to an integer that receives the initialized
 * status.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or an error code on failure.
 */
auto_win_msvc_error_t linux_sys_bitops_init(int *out_status);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINUX_SYS_BITOPS_H */
