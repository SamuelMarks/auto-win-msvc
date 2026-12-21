/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/procctl.h> */
#ifndef SYS_PROCCTL_H
#define SYS_PROCCTL_H

/**
 * @file procctl.h
 * @brief FreeBSD process control (<sys/procctl.h>) definitions.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/procctl.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#if !defined(_WIN32) && !defined(__WATCOMC__) && !defined(__DOS__) && !defined(__MSDOS__)
#include <sys/wait.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(__CYGWIN__) || defined(__WATCOMC__) ||          \
    defined(__DOS__) || defined(__MSDOS__)
#if !defined(_IDTYPE_T_DEFINED) && !defined(_IDTYPE_T_DECLARED)
#define _IDTYPE_T_DEFINED
#define _IDTYPE_T_DECLARED
/** @brief Identifier type selector for procctl and waitid. */
typedef enum { P_ALL, P_PID, P_PGID } idtype_t;
#ifndef P_ALL
#define P_ALL P_ALL
#endif
#ifndef P_PID
#define P_PID P_PID
#endif
#ifndef P_PGID
#define P_PGID P_PGID
#endif
#endif
#endif

/** @brief Macro PROC_SPROTECT. */
#define PROC_SPROTECT 1
/** @brief Macro PROC_REAP_ACQUIRE. */
#define PROC_REAP_ACQUIRE 2
/** @brief Macro PROC_REAP_RELEASE. */
#define PROC_REAP_RELEASE 3
/** @brief Macro PROC_REAP_STATUS. */
#define PROC_REAP_STATUS 4
/** @brief Macro PROC_REAP_GETPIDS. */
#define PROC_REAP_GETPIDS 5
/** @brief Macro PROC_REAP_KILL. */
#define PROC_REAP_KILL 6
/** @brief Macro PROC_TRACE_CTL. */
#define PROC_TRACE_CTL 7
/** @brief Macro PROC_TRACE_STATUS. */
#define PROC_TRACE_STATUS 8
/** @brief Macro PROC_TRAPCAP_CTL. */
#define PROC_TRAPCAP_CTL 9
/** @brief Macro PROC_TRAPCAP_STATUS. */
#define PROC_TRAPCAP_STATUS 10
/** @brief Macro PROC_PDEATHSIG_CTL. */
#define PROC_PDEATHSIG_CTL 11
/** @brief Macro PROC_PDEATHSIG_STATUS. */
#define PROC_PDEATHSIG_STATUS 12
/** @brief Macro PROC_ASLR_CTL. */
#define PROC_ASLR_CTL 13
/** @brief Macro PROC_ASLR_STATUS. */
#define PROC_ASLR_STATUS 14
/** @brief Macro PROC_PROTMAX_CTL. */
#define PROC_PROTMAX_CTL 15
/** @brief Macro PROC_PROTMAX_STATUS. */
#define PROC_PROTMAX_STATUS 16
/** @brief Macro PROC_STACKGAP_CTL. */
#define PROC_STACKGAP_CTL 17
/** @brief Macro PROC_STACKGAP_STATUS. */
#define PROC_STACKGAP_STATUS 18
/** @brief Macro PROC_NO_NEW_PRIVS_CTL. */
#define PROC_NO_NEW_PRIVS_CTL 19
/** @brief Macro PROC_NO_NEW_PRIVS_STATUS. */
#define PROC_NO_NEW_PRIVS_STATUS 20
/** @brief Macro PROC_WXMAP_CTL. */
#define PROC_WXMAP_CTL 21
/** @brief Macro PROC_WXMAP_STATUS. */
#define PROC_WXMAP_STATUS 22
/** @brief Macro PROC_LOGSIGEXIT_CTL. */
#define PROC_LOGSIGEXIT_CTL 23
/** @brief Macro PROC_LOGSIGEXIT_STATUS. */
#define PROC_LOGSIGEXIT_STATUS 24
/** @brief Macro PROC_LOGSIGEXIT_CTL_NOFORCE. */
#define PROC_LOGSIGEXIT_CTL_NOFORCE 1
/** @brief Macro PROC_LOGSIGEXIT_CTL_FORCE_ENABLE. */
#define PROC_LOGSIGEXIT_CTL_FORCE_ENABLE 2
/** @brief Macro PROC_LOGSIGEXIT_CTL_FORCE_DISABLE. */
#define PROC_LOGSIGEXIT_CTL_FORCE_DISABLE 3

/** @brief Macro PPROT_SET. */
#define PPROT_SET 1
/** @brief Macro PPROT_CLEAR. */
#define PPROT_CLEAR 2
/** @brief Macro PPROT_DESCEND. */
#define PPROT_DESCEND 0x10
/** @brief Macro PPROT_INHERIT. */
#define PPROT_INHERIT 0x20

/** @brief Macro PROC_TRACE_CTL_ENABLE. */
#define PROC_TRACE_CTL_ENABLE 1
/** @brief Macro PROC_TRACE_CTL_DISABLE. */
#define PROC_TRACE_CTL_DISABLE 2
/** @brief Macro PROC_TRACE_CTL_DISABLE_EXEC. */
#define PROC_TRACE_CTL_DISABLE_EXEC 3

/** @brief Macro PROC_TRAPCAP_CTL_ENABLE. */
#define PROC_TRAPCAP_CTL_ENABLE 1
/** @brief Macro PROC_TRAPCAP_CTL_DISABLE. */
#define PROC_TRAPCAP_CTL_DISABLE 2

/** @brief Macro PROC_ASLR_FORCE_ENABLE. */
#define PROC_ASLR_FORCE_ENABLE 1
/** @brief Macro PROC_ASLR_FORCE_DISABLE. */
#define PROC_ASLR_FORCE_DISABLE 2
/** @brief Macro PROC_ASLR_NOFORCE. */
#define PROC_ASLR_NOFORCE 3
/** @brief Macro PROC_ASLR_ACTIVE. */
#define PROC_ASLR_ACTIVE 0x80000000

/** @brief Macro PROC_PROTMAX_FORCE_ENABLE. */
#define PROC_PROTMAX_FORCE_ENABLE 1
/** @brief Macro PROC_PROTMAX_FORCE_DISABLE. */
#define PROC_PROTMAX_FORCE_DISABLE 2
/** @brief Macro PROC_PROTMAX_NOFORCE. */
#define PROC_PROTMAX_NOFORCE 3
/** @brief Macro PROC_PROTMAX_ACTIVE. */
#define PROC_PROTMAX_ACTIVE 0x80000000

/** @brief Macro PROC_STACKGAP_ENABLE. */
#define PROC_STACKGAP_ENABLE 0x0001
/** @brief Macro PROC_STACKGAP_DISABLE. */
#define PROC_STACKGAP_DISABLE 0x0002
/** @brief Macro PROC_STACKGAP_ENABLE_EXEC. */
#define PROC_STACKGAP_ENABLE_EXEC 0x0004
/** @brief Macro PROC_STACKGAP_DISABLE_EXEC. */
#define PROC_STACKGAP_DISABLE_EXEC 0x0008

/** @brief Macro PROC_NO_NEW_PRIVS_ENABLE. */
#define PROC_NO_NEW_PRIVS_ENABLE 1
/** @brief Macro PROC_NO_NEW_PRIVS_DISABLE. */
#define PROC_NO_NEW_PRIVS_DISABLE 2

/** @brief Macro PROC_WX_MAPPINGS_PERMIT. */
#define PROC_WX_MAPPINGS_PERMIT 0x0001
/** @brief Macro PROC_WX_MAPPINGS_DISALLOW_EXEC. */
#define PROC_WX_MAPPINGS_DISALLOW_EXEC 0x0002
/** @brief Macro PROC_WXORX_ENFORCE. */
#define PROC_WXORX_ENFORCE 0x80000000

/**
 * @brief Control process attributes (no-op returning 0).
 * @param idtype Parameter idtype.
 * @param id Parameter id.
 * @param com Parameter com.
 * @param data Parameter data.
 * @return Resulting status or value.
 */
int procctl(idtype_t idtype, id_t id, int com, void *data);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_PROCCTL_H */
