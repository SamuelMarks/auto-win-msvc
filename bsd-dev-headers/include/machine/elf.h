/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <machine/elf.h> */
#ifndef MACHINE_ELF_H
#define MACHINE_ELF_H

/**
 * @file elf.h
 * @brief FreeBSD <machine/elf.h> compatibility definitions.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<machine/elf.h>`).
 */

#ifndef __ELF_WORD_SIZE
#if defined(_WIN64) || defined(__LP64__) || defined(__x86_64__) ||             \
    defined(__aarch64__) || defined(__ppc64__) || defined(_M_X64) ||           \
    defined(_M_ARM64)
/** @brief Macro __ELF_WORD_SIZE. */
#define __ELF_WORD_SIZE 64
#else
/** @brief Macro __ELF_WORD_SIZE. */
#define __ELF_WORD_SIZE 32
#endif
#endif

/* clang-format off */
#include <elf.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef EM_ARCH
#if defined(__aarch64__) || defined(_M_ARM64)
/** @brief Macro EM_ARCH. */
#define EM_ARCH EM_AARCH64
#elif defined(__arm__) || defined(_M_ARM)
/** @brief Macro EM_ARCH. */
#define EM_ARCH EM_ARM
#elif defined(__i386__) || defined(_M_IX86) || defined(__I86__)
/** @brief Macro EM_ARCH. */
#define EM_ARCH EM_386
#elif defined(__riscv)
/** @brief Macro EM_ARCH. */
#define EM_ARCH EM_RISCV
#else
/** @brief Macro EM_ARCH. */
#define EM_ARCH EM_X86_64
#endif
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MACHINE_ELF_H */
