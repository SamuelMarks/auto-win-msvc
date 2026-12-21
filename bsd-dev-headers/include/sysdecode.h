/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sysdecode.h> */
#ifndef BSD_SYSDECODE_H
#define BSD_SYSDECODE_H

/**
 * @file sysdecode.h
 * @brief FreeBSD system-call argument decoding library (<sysdecode.h>)
 * polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sysdecode.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <stdio.h>
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Enumeration sysdecode_abi. */
enum sysdecode_abi {
  /** @brief Enumerator SYSDECODE_ABI_UNKNOWN. */ SYSDECODE_ABI_UNKNOWN = 0,
  /** @brief Enumerator SYSDECODE_ABI_FREEBSD. */ SYSDECODE_ABI_FREEBSD = 1,
  /** @brief Enumerator SYSDECODE_ABI_FREEBSD32. */ SYSDECODE_ABI_FREEBSD32 = 2,
  /** @brief Enumerator SYSDECODE_ABI_LINUX. */ SYSDECODE_ABI_LINUX = 3,
  /** @brief Enumerator SYSDECODE_ABI_LINUX32. */ SYSDECODE_ABI_LINUX32 = 4
};

/**
 * @brief Translate an ABI-specific errno value to FreeBSD native errno.
 * @param abi Parameter abi.
 * @param error Parameter error.
 * @return Resulting status or value.
 */
int sysdecode_abi_to_freebsd_errno(enum sysdecode_abi abi, int error);
/**
 * @brief Translate a FreeBSD native errno value to ABI-specific errno.
 * @param abi Parameter abi.
 * @param error Parameter error.
 * @return Resulting status or value.
 */
int sysdecode_freebsd_to_abi_errno(enum sysdecode_abi abi, int error);
/**
 * @brief Return the symbolic name of a system call number for an ABI.
 * @param abi Parameter abi.
 * @param code Parameter code.
 * @return Resulting status or value.
 */
const char *sysdecode_syscallnames(enum sysdecode_abi abi, unsigned int code);
/**
 * @brief Return the symbolic name of an ioctl command code.
 * @param val Parameter val.
 * @return Resulting status or value.
 */
const char *sysdecode_ioctlname(unsigned long val);
/**
 * @brief Return the symbolic name of a signal number.
 * @param sig Parameter sig.
 * @return Resulting status or value.
 */
const char *sysdecode_signal(int sig);
/**
 * @brief Return the symbolic name of a signal number (alias).
 * @param sig Parameter sig.
 * @return Resulting status or value.
 */
const char *sysdecode_signame(int sig);
/**
 * @brief Return the symbolic name of an fcntl command.
 * @param cmd Parameter cmd.
 * @return Resulting status or value.
 */
const char *sysdecode_fcntl_cmd(int cmd);
/**
 * @brief Return the symbolic name of a getsockopt/setsockopt level.
 * @param level Parameter level.
 * @return Resulting status or value.
 */
const char *sysdecode_sockopt_level(int level);
/**
 * @brief Return the symbolic name of a socket option within a level.
 * @param level Parameter level.
 * @param optname Parameter optname.
 * @return Resulting status or value.
 */
const char *sysdecode_sockopt_name(int level, int optname);
/**
 * @brief Decode open(2) flags symbolically to fp.
 * @param fp Parameter fp.
 * @param flags Parameter flags.
 * @param rem Parameter rem.
 * @return Resulting status or value.
 */
int sysdecode_open_flags(FILE *fp, int flags, int *rem);
/**
 * @brief Decode mmap(2) protection bits symbolically to fp.
 * @param fp Parameter fp.
 * @param prot Parameter prot.
 * @param rem Parameter rem.
 * @return Resulting status or value.
 */
int sysdecode_mmap_prot(FILE *fp, int prot, int *rem);
/**
 * @brief Decode mmap(2) flags symbolically to fp.
 * @param fp Parameter fp.
 * @param flags Parameter flags.
 * @param rem Parameter rem.
 * @return Resulting status or value.
 */
int sysdecode_mmap_flags(FILE *fp, int flags, int *rem);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_SYSDECODE_H */
