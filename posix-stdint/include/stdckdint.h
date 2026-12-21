/* UPSTREAM_REFERENCE: ISO-C | ISO/IEC 9899:1999 (C99) / IEEE Std 1003.1-2017 |
 * <stdckdint.h> */
#ifndef POSIX_STDCKDINT_H
#define POSIX_STDCKDINT_H

/**
 * @file stdckdint.h
 * @brief C23 checked integer arithmetic (<stdckdint.h>) polyfill for C89, MSVC,
 * and OpenWatcom.
 * @par Upstream Standard:
 * ISO-C: ISO/IEC 9899:1999 (C99) / IEEE Std 1003.1-2017 (`<stdckdint.h>`).
 */

/* clang-format off */
#include "posix-stdint.h"
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/* ABI_INCOMPATIBLE(SYMBOL_LINKAGE): ckd_add, ckd_sub, and ckd_mul are
 * type-generic preprocessor macros backed by static __inline C89 helpers rather
 * than external C symbols. */
#if defined(__GNUC__) || defined(__clang__)
#if defined(__has_builtin)
#if __has_builtin(__builtin_add_overflow)
#define ckd_add(res, a, b) __builtin_add_overflow((a), (b), (res))
#define ckd_sub(res, a, b) __builtin_sub_overflow((a), (b), (res))
#define ckd_mul(res, a, b) __builtin_mul_overflow((a), (b), (res))
#endif
#endif
#endif

#ifndef ckd_add
#if defined(_MSC_VER) || defined(__WATCOMC__)
#define POSIX_CKD_INL static __inline
typedef unsigned __int64 posix_ckd_u64_t;
typedef __int64 posix_ckd_i64_t;
#elif defined(__GNUC__) || defined(__clang__)
#define POSIX_CKD_INL static __inline__
typedef uintmax_t posix_ckd_u64_t;
typedef intmax_t posix_ckd_i64_t;
#else
/** @brief Macro POSIX_CKD_INL. */
#define POSIX_CKD_INL static
/** @brief Typedef posix_ckd_u64_t. */
typedef unsigned long posix_ckd_u64_t;
/** @brief Typedef posix_ckd_i64_t. */
typedef long posix_ckd_i64_t;
#endif

/**
 * @brief Helper returning 1 to avoid constant-conditional warnings.
 * @return Resulting status or value.
 */
POSIX_CKD_INL int posix_ckd_one(void) { return 1; }

/**
 * @brief Stores a magnitude/sign pair into an integer destination and reports
 * range overflow.
 *
 * @param r Destination integer pointer.
 * @param sz Destination width in bytes (`sizeof(*r)`).
 * @param sg Non-zero if destination type is signed, 0 if unsigned.
 * @param m Unsigned magnitude of the exact mathematical result.
 * @param ng Non-zero if the exact mathematical result is negative.
 * @return 1 if the result overflowed the destination type, 0 otherwise.
 */
POSIX_CKD_INL int posix_ckd_store(void *r, unsigned sz, int sg,
                                  posix_ckd_u64_t m, int ng) {
  posix_ckd_u64_t b = ng ? (0 - m) : m;
  posix_ckd_u64_t um = (sz >= sizeof(posix_ckd_u64_t))
                           ? (~(posix_ckd_u64_t)0)
                           : ((((posix_ckd_u64_t)1) << (sz * 8)) - 1);
  if (sz == 1)
    *(unsigned char *)r = (unsigned char)b;
  else if (sz == 2)
    *(unsigned short *)r = (unsigned short)b;
  else if (sz == 4)
    *(unsigned int *)r = (unsigned int)b;
  else
    *(posix_ckd_u64_t *)r = b;
  return !sg ? (ng || m > um) : (m > (um >> 1) + (ng ? 1U : 0U));
}

/**
 * @brief Checked addition helper supporting aliased destination pointers.
 *
 * @param r Destination integer pointer.
 * @param sz Destination width in bytes.
 * @param sg Non-zero if destination type is signed.
 * @param a Unsigned magnitude of first operand.
 * @param an Non-zero if first operand is negative.
 * @param b Unsigned magnitude of second operand.
 * @param bn Non-zero if second operand is negative.
 * @return 1 on overflow, 0 otherwise.
 */
POSIX_CKD_INL int posix_ckd_add_fn(void *r, unsigned sz, int sg,
                                   posix_ckd_u64_t a, int an, posix_ckd_u64_t b,
                                   int bn) {
  if (an == bn) {
    posix_ckd_u64_t s = a + b;
    return (s < a) ? (posix_ckd_store(r, sz, sg, s, 0), 1)
                   : posix_ckd_store(r, sz, sg, s, s ? an : 0);
  }
  return (a >= b) ? posix_ckd_store(r, sz, sg, a - b, (a > b) ? an : 0)
                  : posix_ckd_store(r, sz, sg, b - a, bn);
}

/**
 * @brief Checked multiplication helper supporting aliased destination pointers.
 *
 * @param r Destination integer pointer.
 * @param sz Destination width in bytes.
 * @param sg Non-zero if destination type is signed.
 * @param a Unsigned magnitude of first operand.
 * @param an Non-zero if first operand is negative.
 * @param b Unsigned magnitude of second operand.
 * @param bn Non-zero if second operand is negative.
 * @return 1 on overflow, 0 otherwise.
 */
POSIX_CKD_INL int posix_ckd_mul_fn(void *r, unsigned sz, int sg,
                                   posix_ckd_u64_t a, int an, posix_ckd_u64_t b,
                                   int bn) {
  posix_ckd_u64_t p;
  int ng = (an != bn);
  if (!a || !b)
    return posix_ckd_store(r, sz, sg, 0, 0);
  p = a * b;
  return ((p / a) != b) ? (posix_ckd_store(r, sz, sg, p, ng), 1)
                        : posix_ckd_store(r, sz, sg, p, ng);
}

/** @brief Evaluates to 1 when promoted type of `x` is unsigned, 0 if signed. */
#define POSIX_CKD_IS_U(x) (((posix_ckd_one() ? 0 : (x)) - 1) > 0)
/** @brief Evaluates to 1 when integer value `x` is strictly negative. */
#define POSIX_CKD_IS_NEG(x) (!((x) > 0) && ((x) != 0))
/** @brief Computes the unsigned magnitude `|x|` without signed-overflow UB. */
#define POSIX_CKD_MAG(x)                                                       \
  (POSIX_CKD_IS_NEG(x) ? (0 - (posix_ckd_u64_t)(posix_ckd_i64_t)(x))           \
                       : (posix_ckd_u64_t)(x))

/** @brief Checked addition storing (a + b) into *res and returning 1 on
 * overflow. */
#define ckd_add(res, a, b)                                                     \
  ((unsigned char)posix_ckd_add_fn((res), (unsigned)sizeof(*(res)),            \
                                   !POSIX_CKD_IS_U(*(res)), POSIX_CKD_MAG(a),  \
                                   POSIX_CKD_IS_NEG(a), POSIX_CKD_MAG(b),      \
                                   POSIX_CKD_IS_NEG(b)))
#endif

#ifndef ckd_sub
/** @brief Checked subtraction storing (a - b) into *res and returning 1 on
 * overflow. */
#define ckd_sub(res, a, b)                                                     \
  ((unsigned char)posix_ckd_add_fn(                                            \
      (res), (unsigned)sizeof(*(res)), !POSIX_CKD_IS_U(*(res)),                \
      POSIX_CKD_MAG(a), POSIX_CKD_IS_NEG(a), POSIX_CKD_MAG(b),                 \
      (POSIX_CKD_MAG(b) ? !POSIX_CKD_IS_NEG(b) : 0)))
#endif

#ifndef ckd_mul
/** @brief Checked multiplication storing (a * b) into *res and returning 1 on
 * overflow. */
#define ckd_mul(res, a, b)                                                     \
  ((unsigned char)posix_ckd_mul_fn((res), (unsigned)sizeof(*(res)),            \
                                   !POSIX_CKD_IS_U(*(res)), POSIX_CKD_MAG(a),  \
                                   POSIX_CKD_IS_NEG(a), POSIX_CKD_MAG(b),      \
                                   POSIX_CKD_IS_NEG(b)))
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* POSIX_STDCKDINT_H */
