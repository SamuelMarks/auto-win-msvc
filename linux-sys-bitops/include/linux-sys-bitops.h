/* UPSTREAM_REFERENCE: Linux | Linux 6.12 UAPI / glibc 2.40 |
 * <linux-sys-bitops.h> */
/**
 * @file linux-sys-bitops.h
 * @brief Portability declarations for Linux bit manipulation operations.
 * @par Upstream Standard:
 * Linux: Linux 6.12 UAPI / glibc 2.40 (`<linux-sys-bitops.h>`).
 */
#ifndef LINUX_SYS_BITOPS_H
#define LINUX_SYS_BITOPS_H

/* clang-format off */
#include "auto-win-msvc-error.h"
#include <errno.h>
#include <stddef.h>
#if defined(_MSC_VER)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <intrin.h>
#endif
/* clang-format on */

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
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ABI_INCOMPATIBLE(LLP64_WIDTH): Bitmap word pointers use 32-bit unsigned long
 * on Win64 LLP64 vs 64-bit unsigned long on LP64 Linux. */
/* ABI_INCOMPATIBLE(SYMBOL_LINKAGE): Linux bitops helpers are provided as
 * static __inline functions and macros rather than external kernel symbols. */
#if defined(_MSC_VER)

/** @brief Portable inline specifier for bitops helpers. */
#define LINUX_SYS_BITOPS_INLINE static __inline

/**
 * @brief Finds the first (least significant) bit set in an integer (1-based).
 * @param[in] x Input integer value.
 * @return 1-based bit position, or 0 if x is zero.
 */
LINUX_SYS_BITOPS_INLINE int posix_ffs(int x) {
  unsigned long index = 0;
  if (!x) {
    return 0;
  }
  if (_BitScanForward(&index, (unsigned long)x)) {
    return (int)index + 1;
  }
  return 0;
}

/**
 * @brief Finds the last (most significant) bit set in an integer (1-based).
 * @param[in] x Input integer value.
 * @return 1-based bit position, or 0 if x is zero.
 */
LINUX_SYS_BITOPS_INLINE int posix_fls(int x) {
  unsigned long index = 0;
  if (!x) {
    return 0;
  }
  if (_BitScanReverse(&index, (unsigned long)x)) {
    return (int)index + 1;
  }
  return 0;
}

/**
 * @brief Finds the last (most significant) bit set in a 64-bit integer
 * (1-based).
 * @param[in] x Input 64-bit unsigned value.
 * @return 1-based bit position, or 0 if x is zero.
 */
LINUX_SYS_BITOPS_INLINE int posix_fls64(unsigned __int64 x) {
  unsigned long index = 0;
  if (!x) {
    return 0;
  }
#if defined(_WIN64)
  if (_BitScanReverse64(&index, x)) {
    return (int)index + 1;
  }
#else
  if ((unsigned long)(x >> 32)) {
    if (_BitScanReverse(&index, (unsigned long)(x >> 32))) {
      return (int)index + 33;
    }
  } else {
    if (_BitScanReverse(&index, (unsigned long)x)) {
      return (int)index + 1;
    }
  }
#endif
  return 0;
}

/**
 * @brief Finds the zero-based index of the first set bit in word.
 * @param[in] word Input word to scan.
 * @return 0-based index of first set bit, or 0 if word is 0.
 */
LINUX_SYS_BITOPS_INLINE unsigned long posix___ffs(unsigned long word) {
  unsigned long index = 0;
  if (word == 0UL) {
    return 0UL;
  }
  if (_BitScanForward(&index, word)) {
    return index;
  }
  return 0UL;
}

/**
 * @brief Finds the zero-based index of the first zero bit in word.
 * @param[in] word Input word to scan.
 * @return 0-based index of first zero bit, or 0 if all bits are set.
 */
LINUX_SYS_BITOPS_INLINE unsigned long posix_ffz(unsigned long word) {
  return posix___ffs(~word);
}

/**
 * @brief Internal error-returning helper to atomically set bit nr at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if addr is NULL or nr < 0.
 */
LINUX_SYS_BITOPS_INLINE NO_DISCARD auto_win_msvc_error_t
posix_set_bit_err(int nr, volatile unsigned long *addr) {
  volatile long *p;
  long mask;
  long old;
  long prev;
  if (addr == NULL || nr < 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  p = (volatile long *)addr + (nr / 32);
  mask = (long)(1UL << (nr % 32));
  do {
    prev = *p;
    old = InterlockedCompareExchange(p, prev | mask, prev);
  } while (old != prev);
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Internal error-returning helper to atomically clear bit nr at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if addr is NULL or nr < 0.
 */
LINUX_SYS_BITOPS_INLINE NO_DISCARD auto_win_msvc_error_t
posix_clear_bit_err(int nr, volatile unsigned long *addr) {
  volatile long *p;
  long mask;
  long old;
  long prev;
  if (addr == NULL || nr < 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  p = (volatile long *)addr + (nr / 32);
  mask = ~(long)(1UL << (nr % 32));
  do {
    prev = *p;
    old = InterlockedCompareExchange(p, prev & mask, prev);
  } while (old != prev);
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Internal error-returning helper to atomically toggle bit nr at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if addr is NULL or nr < 0.
 */
LINUX_SYS_BITOPS_INLINE NO_DISCARD auto_win_msvc_error_t
posix_change_bit_err(int nr, volatile unsigned long *addr) {
  volatile long *p;
  long mask;
  long old;
  long prev;
  if (addr == NULL || nr < 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  p = (volatile long *)addr + (nr / 32);
  mask = (long)(1UL << (nr % 32));
  do {
    prev = *p;
    old = InterlockedCompareExchange(p, prev ^ mask, prev);
  } while (old != prev);
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Atomically sets bit nr and returns its previous value.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return Non-zero if the bit was previously set, 0 otherwise.
 */
LINUX_SYS_BITOPS_INLINE int
posix_test_and_set_bit(int nr, volatile unsigned long *addr) {
  volatile long *p = (volatile long *)addr + (nr / 32);
  long mask = (long)(1UL << (nr % 32));
  long old;
  long prev;
  do {
    prev = *p;
    old = InterlockedCompareExchange(p, prev | mask, prev);
  } while (old != prev);
  return (old & mask) != 0;
}

/**
 * @brief Atomically clears bit nr and returns its previous value.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return Non-zero if the bit was previously set, 0 otherwise.
 */
LINUX_SYS_BITOPS_INLINE int
posix_test_and_clear_bit(int nr, volatile unsigned long *addr) {
  volatile long *p = (volatile long *)addr + (nr / 32);
  long bit_mask = (long)(1UL << (nr % 32));
  long mask = ~bit_mask;
  long old;
  long prev;
  do {
    prev = *p;
    old = InterlockedCompareExchange(p, prev & mask, prev);
  } while (old != prev);
  return (old & bit_mask) != 0;
}

/**
 * @brief Atomically toggles bit nr and returns its previous value.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return Non-zero if the bit was previously set, 0 otherwise.
 */
LINUX_SYS_BITOPS_INLINE int
posix_test_and_change_bit(int nr, volatile unsigned long *addr) {
  volatile long *p = (volatile long *)addr + (nr / 32);
  long mask = (long)(1UL << (nr % 32));
  long old;
  long prev;
  do {
    prev = *p;
    old = InterlockedCompareExchange(p, prev ^ mask, prev);
  } while (old != prev);
  return (old & mask) != 0;
}

/**
 * @brief Internal error-returning helper to non-atomically set bit nr at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if addr is NULL or nr < 0.
 */
LINUX_SYS_BITOPS_INLINE NO_DISCARD auto_win_msvc_error_t
posix___set_bit_err(int nr, volatile unsigned long *addr) {
  unsigned char prev;
  if (addr == NULL || nr < 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  prev = _bittestandset((long *)addr, nr);
  (void)prev;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Internal error-returning helper to non-atomically clear bit nr at
 * addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if addr is NULL or nr < 0.
 */
LINUX_SYS_BITOPS_INLINE NO_DISCARD auto_win_msvc_error_t
posix___clear_bit_err(int nr, volatile unsigned long *addr) {
  unsigned char prev;
  if (addr == NULL || nr < 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  prev = _bittestandreset((long *)addr, nr);
  (void)prev;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Internal error-returning helper to non-atomically toggle bit nr at
 * addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if addr is NULL or nr < 0.
 */
LINUX_SYS_BITOPS_INLINE NO_DISCARD auto_win_msvc_error_t
posix___change_bit_err(int nr, volatile unsigned long *addr) {
  unsigned char prev;
  if (addr == NULL || nr < 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  prev = _bittestandcomplement((long *)addr, nr);
  (void)prev;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Non-atomically sets bit nr and returns its previous value.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return Non-zero if the bit was previously set, 0 otherwise.
 */
LINUX_SYS_BITOPS_INLINE int
posix___test_and_set_bit(int nr, volatile unsigned long *addr) {
  return _bittestandset((long *)addr, nr) != 0;
}

/**
 * @brief Non-atomically clears bit nr and returns its previous value.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return Non-zero if the bit was previously set, 0 otherwise.
 */
LINUX_SYS_BITOPS_INLINE int
posix___test_and_clear_bit(int nr, volatile unsigned long *addr) {
  return _bittestandreset((long *)addr, nr) != 0;
}

/**
 * @brief Non-atomically toggles bit nr and returns its previous value.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return Non-zero if the bit was previously set, 0 otherwise.
 */
LINUX_SYS_BITOPS_INLINE int
posix___test_and_change_bit(int nr, volatile unsigned long *addr) {
  return _bittestandcomplement((long *)addr, nr) != 0;
}

/**
 * @brief Tests whether bit nr is set in the bitmap at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in] addr Target bitmap pointer.
 * @return Non-zero if the bit is set, 0 otherwise.
 */
LINUX_SYS_BITOPS_INLINE int posix_test_bit(int nr,
                                           const volatile unsigned long *addr) {
  return _bittest((const long *)addr, nr) != 0;
}

#else /* !_MSC_VER */

#if defined(__GNUC__) || defined(__clang__)
/** @brief Portable inline specifier for bitops helpers. */
#define LINUX_SYS_BITOPS_INLINE static __inline__
#elif defined(__WATCOMC__)
/** @brief Portable inline specifier for bitops helpers. */
#define LINUX_SYS_BITOPS_INLINE static __inline
#else
/** @brief Macro LINUX_SYS_BITOPS_INLINE. */
#define LINUX_SYS_BITOPS_INLINE static
#endif

/**
 * @brief Finds the first (least significant) bit set in an integer (1-based).
 * @param[in] x Input integer value.
 * @return 1-based bit position, or 0 if x is zero.
 */
LINUX_SYS_BITOPS_INLINE int posix_ffs(int x) {
#if defined(__GNUC__) || defined(__clang__)
  return __builtin_ffs(x);
#else
  int i;
  if (!x) {
    return 0;
  }
  for (i = 0; i < (int)(sizeof(unsigned int) * 8); i++) {
    if ((unsigned int)x & (1U << i)) {
      return i + 1;
    }
  }
  return 0;
#endif
}

/**
 * @brief Finds the last (most significant) bit set in an integer (1-based).
 * @param[in] x Input integer value.
 * @return 1-based bit position, or 0 if x is zero.
 */
LINUX_SYS_BITOPS_INLINE int posix_fls(int x) {
#if defined(__GNUC__) || defined(__clang__)
  if (!x) {
    return 0;
  }
  return 32 - __builtin_clz((unsigned int)x);
#else
  int i;
  if (!x) {
    return 0;
  }
  for (i = (int)(sizeof(unsigned int) * 8) - 1; i >= 0; i--) {
    if ((unsigned int)x & (1U << i)) {
      return i + 1;
    }
  }
  return 0;
#endif
}

#if defined(__GNUC__) || defined(__clang__)
/** @brief Extension specifier suppressing C89 long long pedantic warnings. */
#define LINUX_SYS_BITOPS_EXTENSION __extension__
#else
/** @brief Macro LINUX_SYS_BITOPS_EXTENSION. */
#define LINUX_SYS_BITOPS_EXTENSION
#endif

/**
 * @brief Finds the last (most significant) bit set in a 64-bit integer
 * (1-based).
 * @param[in] x Input 64-bit unsigned value.
 * @return 1-based bit position, or 0 if x is zero.
 */
LINUX_SYS_BITOPS_EXTENSION LINUX_SYS_BITOPS_INLINE int
posix_fls64(unsigned long long x) {
#if defined(__GNUC__) || defined(__clang__)
  if (!x) {
    return 0;
  }
  return 64 - __builtin_clzll(x);
#else
  int i;
  if (!x) {
    return 0;
  }
  for (i = 63; i >= 0; i--) {
    if (x & (1ULL << i)) {
      return i + 1;
    }
  }
  return 0;
#endif
}

/**
 * @brief Finds the zero-based index of the first set bit in word.
 * @param[in] word Input word to scan.
 * @return 0-based index of first set bit, or 0 if word is 0.
 */
LINUX_SYS_BITOPS_INLINE unsigned long posix___ffs(unsigned long word) {
  if (word == 0UL) {
    return 0UL;
  }
#if defined(__GNUC__) || defined(__clang__)
  return (unsigned long)__builtin_ctzl(word);
#else
  {
    int i;
    for (i = 0; i < (int)(sizeof(unsigned long) * 8); i++) {
      if (word & (1UL << i)) {
        return (unsigned long)i;
      }
    }
  }
  return 0UL;
#endif
}

/**
 * @brief Finds the zero-based index of the first zero bit in word.
 * @param[in] word Input word to scan.
 * @return 0-based index of first zero bit, or 0 if all bits are set.
 */
LINUX_SYS_BITOPS_INLINE unsigned long posix_ffz(unsigned long word) {
  return posix___ffs(~word);
}

/**
 * @brief Internal error-returning helper to atomically set bit nr at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if addr is NULL or nr < 0.
 */
LINUX_SYS_BITOPS_INLINE NO_DISCARD auto_win_msvc_error_t
posix_set_bit_err(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx;
  unsigned long mask;
  volatile unsigned long *p;
  if (addr == NULL || nr < 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  bit_idx = (unsigned long)nr;
  mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
#if defined(__GNUC__) || defined(__clang__)
  {
    unsigned long old = __sync_fetch_and_or(p, mask);
    (void)old;
  }
#else
  *p |= mask;
#endif
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Internal error-returning helper to atomically clear bit nr at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if addr is NULL or nr < 0.
 */
LINUX_SYS_BITOPS_INLINE NO_DISCARD auto_win_msvc_error_t
posix_clear_bit_err(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx;
  unsigned long mask;
  volatile unsigned long *p;
  if (addr == NULL || nr < 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  bit_idx = (unsigned long)nr;
  mask = ~(1UL << (bit_idx % (sizeof(unsigned long) * 8U)));
  p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
#if defined(__GNUC__) || defined(__clang__)
  {
    unsigned long old = __sync_fetch_and_and(p, mask);
    (void)old;
  }
#else
  *p &= mask;
#endif
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Internal error-returning helper to atomically toggle bit nr at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if addr is NULL or nr < 0.
 */
LINUX_SYS_BITOPS_INLINE NO_DISCARD auto_win_msvc_error_t
posix_change_bit_err(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx;
  unsigned long mask;
  volatile unsigned long *p;
  if (addr == NULL || nr < 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  bit_idx = (unsigned long)nr;
  mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
#if defined(__GNUC__) || defined(__clang__)
  {
    unsigned long old = __sync_fetch_and_xor(p, mask);
    (void)old;
  }
#else
  *p ^= mask;
#endif
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Atomically sets bit nr and returns its previous value.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return Non-zero if the bit was previously set, 0 otherwise.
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
 * @brief Atomically clears bit nr and returns its previous value.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return Non-zero if the bit was previously set, 0 otherwise.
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
 * @brief Atomically toggles bit nr and returns its previous value.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return Non-zero if the bit was previously set, 0 otherwise.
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
 * @brief Internal error-returning helper to non-atomically set bit nr at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if addr is NULL or nr < 0.
 */
LINUX_SYS_BITOPS_INLINE NO_DISCARD auto_win_msvc_error_t
posix___set_bit_err(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx;
  unsigned long mask;
  volatile unsigned long *p;
  if (addr == NULL || nr < 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  bit_idx = (unsigned long)nr;
  mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
  *p |= mask;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Internal error-returning helper to non-atomically clear bit nr at
 * addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if addr is NULL or nr < 0.
 */
LINUX_SYS_BITOPS_INLINE NO_DISCARD auto_win_msvc_error_t
posix___clear_bit_err(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx;
  unsigned long mask;
  volatile unsigned long *p;
  if (addr == NULL || nr < 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  bit_idx = (unsigned long)nr;
  mask = ~(1UL << (bit_idx % (sizeof(unsigned long) * 8U)));
  p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
  *p &= mask;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Internal error-returning helper to non-atomically toggle bit nr at
 * addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT if addr is NULL or nr < 0.
 */
LINUX_SYS_BITOPS_INLINE NO_DISCARD auto_win_msvc_error_t
posix___change_bit_err(int nr, volatile unsigned long *addr) {
  unsigned long bit_idx;
  unsigned long mask;
  volatile unsigned long *p;
  if (addr == NULL || nr < 0) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  bit_idx = (unsigned long)nr;
  mask = 1UL << (bit_idx % (sizeof(unsigned long) * 8U));
  p = addr + (bit_idx / (sizeof(unsigned long) * 8U));
  *p ^= mask;
  return AUTO_WIN_MSVC_SUCCESS;
}

/**
 * @brief Non-atomically sets bit nr and returns its previous value.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return Non-zero if the bit was previously set, 0 otherwise.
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
 * @brief Non-atomically clears bit nr and returns its previous value.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return Non-zero if the bit was previously set, 0 otherwise.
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
 * @brief Non-atomically toggles bit nr and returns its previous value.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 * @return Non-zero if the bit was previously set, 0 otherwise.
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
 * @brief Tests whether bit nr is set in the bitmap at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in] addr Target bitmap pointer.
 * @return Non-zero if the bit is set, 0 otherwise.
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

/**
 * @brief Atomically sets bit nr in the bitmap at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 */
LINUX_SYS_BITOPS_INLINE void posix_set_bit(int nr,
                                           volatile unsigned long *addr) {
  auto_win_msvc_error_t rc;
  rc = posix_set_bit_err(nr, addr);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
  }
}

/**
 * @brief Atomically clears bit nr in the bitmap at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 */
LINUX_SYS_BITOPS_INLINE void posix_clear_bit(int nr,
                                             volatile unsigned long *addr) {
  auto_win_msvc_error_t rc;
  rc = posix_clear_bit_err(nr, addr);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
  }
}

/**
 * @brief Atomically toggles bit nr in the bitmap at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 */
LINUX_SYS_BITOPS_INLINE void posix_change_bit(int nr,
                                              volatile unsigned long *addr) {
  auto_win_msvc_error_t rc;
  rc = posix_change_bit_err(nr, addr);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
  }
}

/**
 * @brief Non-atomically sets bit nr in the bitmap at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 */
LINUX_SYS_BITOPS_INLINE void posix___set_bit(int nr,
                                             volatile unsigned long *addr) {
  auto_win_msvc_error_t rc;
  rc = posix___set_bit_err(nr, addr);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
  }
}

/**
 * @brief Non-atomically clears bit nr in the bitmap at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 */
LINUX_SYS_BITOPS_INLINE void posix___clear_bit(int nr,
                                               volatile unsigned long *addr) {
  auto_win_msvc_error_t rc;
  rc = posix___clear_bit_err(nr, addr);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
  }
}

/**
 * @brief Non-atomically toggles bit nr in the bitmap at addr.
 * @param[in] nr Zero-based bit index.
 * @param[in,out] addr Target bitmap pointer.
 */
LINUX_SYS_BITOPS_INLINE void posix___change_bit(int nr,
                                                volatile unsigned long *addr) {
  auto_win_msvc_error_t rc;
  rc = posix___change_bit_err(nr, addr);
  if (rc != AUTO_WIN_MSVC_SUCCESS) {
    errno = auto_win_msvc_error_to_errno(rc);
  }
}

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
NO_DISCARD auto_win_msvc_error_t linux_sys_bitops_init(int *out_status);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LINUX_SYS_BITOPS_H */
