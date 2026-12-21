/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/ptrace.h> */
#ifndef SYS_PTRACE_H
#define SYS_PTRACE_H

/**
 * @file ptrace.h
 * @brief FreeBSD process trace (<sys/ptrace.h>) definitions.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/ptrace.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <signal.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro PT_TRACE_ME. */
#define PT_TRACE_ME 0
/** @brief Macro PT_READ_I. */
#define PT_READ_I 1
/** @brief Macro PT_READ_D. */
#define PT_READ_D 2
/** @brief Macro PT_WRITE_I. */
#define PT_WRITE_I 4
/** @brief Macro PT_WRITE_D. */
#define PT_WRITE_D 5
/** @brief Macro PT_CONTINUE. */
#define PT_CONTINUE 7
/** @brief Macro PT_KILL. */
#define PT_KILL 8
/** @brief Macro PT_STEP. */
#define PT_STEP 9
/** @brief Macro PT_ATTACH. */
#define PT_ATTACH 10
/** @brief Macro PT_DETACH. */
#define PT_DETACH 11
/** @brief Macro PT_IO. */
#define PT_IO 12
/** @brief Macro PT_LWPINFO. */
#define PT_LWPINFO 13
/** @brief Macro PT_GETNUMLWPS. */
#define PT_GETNUMLWPS 14
/** @brief Macro PT_GETLWPLIST. */
#define PT_GETLWPLIST 15
/** @brief Macro PT_CLEARSTEP. */
#define PT_CLEARSTEP 16
/** @brief Macro PT_SETSTEP. */
#define PT_SETSTEP 17
/** @brief Macro PT_SUSPEND. */
#define PT_SUSPEND 18
/** @brief Macro PT_RESUME. */
#define PT_RESUME 19
/** @brief Macro PT_TO_SCE. */
#define PT_TO_SCE 20
/** @brief Macro PT_TO_SCX. */
#define PT_TO_SCX 21
/** @brief Macro PT_SYSCALL. */
#define PT_SYSCALL 22
/** @brief Macro PT_FOLLOW_FORK. */
#define PT_FOLLOW_FORK 23
/** @brief Macro PT_LWP_EVENTS. */
#define PT_LWP_EVENTS 24
/** @brief Macro PT_GET_EVENT_MASK. */
#define PT_GET_EVENT_MASK 25
/** @brief Macro PT_SET_EVENT_MASK. */
#define PT_SET_EVENT_MASK 26
/** @brief Macro PT_GET_SC_ARGS. */
#define PT_GET_SC_ARGS 27
/** @brief Macro PT_GET_SC_RET. */
#define PT_GET_SC_RET 28
/** @brief Macro PT_COREDUMP. */
#define PT_COREDUMP 29
/** @brief Macro PT_GETREGS. */
#define PT_GETREGS 33
/** @brief Macro PT_SETREGS. */
#define PT_SETREGS 34
/** @brief Macro PT_GETFPREGS. */
#define PT_GETFPREGS 35
/** @brief Macro PT_SETFPREGS. */
#define PT_SETFPREGS 36
/** @brief Macro PT_GETDBREGS. */
#define PT_GETDBREGS 37
/** @brief Macro PT_SETDBREGS. */
#define PT_SETDBREGS 38

/** @brief Lightweight process trace information structure. */
struct ptrace_lwpinfo {
  /** @brief Field pl_lwpid. */
  lwpid_t pl_lwpid;
  /** @brief Field pl_event. */
  int pl_event;
  /** @brief Field pl_flags. */
  int pl_flags;
  /** @brief Field pl_sigmask. */
  sigset_t pl_sigmask;
  /** @brief Field pl_siglist. */
  sigset_t pl_siglist;
  /** @brief Field pl_tdname. */
  char pl_tdname[20];
  /** @brief Field pl_child_pid. */
  pid_t pl_child_pid;
  /** @brief Field pl_syscall_code. */
  unsigned int pl_syscall_code;
  /** @brief Field pl_syscall_narg. */
  unsigned int pl_syscall_narg;
  /** @brief Field pl_siginfo. */
  siginfo_t pl_siginfo;
};
/** @brief Macro PL_EVENT_NONE. */
#define PL_EVENT_NONE 0
/** @brief Macro PL_EVENT_SIGNAL. */
#define PL_EVENT_SIGNAL 1
/** @brief Macro PL_FLAG_SI. */
#define PL_FLAG_SI 0x20

/**
 * @brief Process trace control request.
 * @param request Parameter request.
 * @param pid Parameter pid.
 * @param addr Parameter addr.
 * @param data Parameter data.
 * @return Resulting status or value.
 */
int ptrace(int request, pid_t pid, caddr_t addr, int data);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_PTRACE_H */
