/* clang-format off */
#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#ifndef WINAPI
#if defined(_M_IX86) || defined(__i386__)
#define WINAPI __stdcall
#else
#define WINAPI
#endif
#endif
#include <psapi.h>
#endif
#include "mach/mach.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include "greatest.h"
/* clang-format on */

#if defined(_WIN32)
static int g_mock_QueryPerformanceFrequency_ret = 1;
static int g_mock_QueryPerformanceCounter_ret = 1;
static int g_mock_GetProcessMemoryInfo_ret = 1;
static int g_mock_GetProcessTimes_ret = 1;
static HANDLE g_mock_OpenProcess_ret = (HANDLE)1;

static BOOL mock_QueryPerformanceFrequency(LARGE_INTEGER *lpFrequency) {
  if (g_mock_QueryPerformanceFrequency_ret) {
    lpFrequency->QuadPart = 1000;
    return TRUE;
  }
  return FALSE;
}

static BOOL mock_QueryPerformanceCounter(LARGE_INTEGER *lpPerformanceCount) {
  if (g_mock_QueryPerformanceCounter_ret) {
    lpPerformanceCount->QuadPart = 1500;
    return TRUE;
  }
  return FALSE;
}

static BOOL mock_GetProcessMemoryInfo(HANDLE Process,
                                      PPROCESS_MEMORY_COUNTERS ppsmemCounters,
                                      DWORD cb) {
  (void)Process;
  (void)cb;
  if (g_mock_GetProcessMemoryInfo_ret) {
    ppsmemCounters->WorkingSetSize = 1000;
    ppsmemCounters->PeakWorkingSetSize = 2000;
    ppsmemCounters->PagefileUsage = 1000;
    return TRUE;
  }
  return FALSE;
}

static BOOL mock_GetProcessTimes(HANDLE hProcess, LPFILETIME lpCreationTime,
                                 LPFILETIME lpExitTime, LPFILETIME lpKernelTime,
                                 LPFILETIME lpUserTime) {
  (void)hProcess;
  (void)lpCreationTime;
  (void)lpExitTime;
  if (g_mock_GetProcessTimes_ret) {
    lpKernelTime->dwLowDateTime = 1000;
    lpKernelTime->dwHighDateTime = 0;
    lpUserTime->dwLowDateTime = 1000;
    lpUserTime->dwHighDateTime = 0;
    return TRUE;
  }
  return FALSE;
}

static HANDLE mock_OpenProcess(DWORD dwDesiredAccess, BOOL bInheritHandle,
                               DWORD dwProcessId) {
  (void)dwDesiredAccess;
  (void)bInheritHandle;
  (void)dwProcessId;
  if (g_mock_OpenProcess_ret) {
    return g_mock_OpenProcess_ret;
  }
  return NULL;
}

#define MACOS_MACH_MOCK_QueryPerformanceFrequency mock_QueryPerformanceFrequency
#define MACOS_MACH_MOCK_QueryPerformanceCounter mock_QueryPerformanceCounter
#define MACOS_MACH_MOCK_GetProcessMemoryInfo mock_GetProcessMemoryInfo
#define MACOS_MACH_MOCK_GetProcessTimes mock_GetProcessTimes
#define MACOS_MACH_MOCK_OpenProcess mock_OpenProcess

NO_DISCARD auto_win_msvc_error_t my_macos_mach_init(int *out_status);
uint64_t my_mach_absolute_time(void);
kern_return_t my_mach_timebase_info(mach_timebase_info_t info);
kern_return_t my_task_info(task_t target_task, task_flavor_t flavor,
                           task_info_t task_info_out,
                           mach_msg_type_number_t *task_info_outCnt);
mach_port_t my_mach_task_self(void);
kern_return_t my_task_for_pid(mach_port_t target_tport, int pid,
                              mach_port_t *t);
#define macos_mach_init my_macos_mach_init
#define mach_absolute_time my_mach_absolute_time
#define mach_timebase_info my_mach_timebase_info
#define task_info my_task_info
#define mach_task_self my_mach_task_self
#define task_for_pid my_task_for_pid

#include "../src/macos-mach.c"

#undef macos_mach_init
#undef mach_absolute_time
#undef mach_timebase_info
#undef task_info
#undef mach_task_self
#undef task_for_pid

#define CALL_task_info my_task_info
#define CALL_task_for_pid my_task_for_pid
#define CALL_mach_absolute_time my_mach_absolute_time
#define CALL_mach_timebase_info my_mach_timebase_info
#else
#define CALL_task_info task_info
#define CALL_task_for_pid task_for_pid
#define CALL_mach_absolute_time mach_absolute_time
#define CALL_mach_timebase_info mach_timebase_info
#endif

TEST test_macos_mach_init(void) {
  int status = 0;

  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, macos_mach_init(NULL));
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, macos_mach_init(&status));
  ASSERT_EQ(1, status);

#if defined(_WIN32)
  status = 0;
  ASSERT_EQ(AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT, my_macos_mach_init(NULL));
  ASSERT_EQ(AUTO_WIN_MSVC_SUCCESS, my_macos_mach_init(&status));
  ASSERT_EQ(1, status);
#endif

  PASS();
}

TEST test_task_info(void) {
  kern_return_t ret = 0;
  mach_msg_type_number_t outCnt = TASK_BASIC_INFO_COUNT;
  mach_msg_type_number_t machOutCnt = MACH_TASK_BASIC_INFO_COUNT;
  mach_msg_type_number_t smallCnt = 0;
  struct task_basic_info info;
  struct mach_task_basic_info minfo;

  memset(&info, 0, sizeof(info));
  memset(&minfo, 0, sizeof(minfo));

  ASSERT_EQ((sizeof(vm_size_t) == 8U) ? 40U : 32U,
            sizeof(task_basic_info_data_t));
  ASSERT_EQ((sizeof(vm_size_t) == 8U) ? 10U : 8U,
            (size_t)TASK_BASIC_INFO_COUNT);
  ASSERT_EQ(48U, sizeof(mach_task_basic_info_data_t));
  ASSERT_EQ(12U, (size_t)MACH_TASK_BASIC_INFO_COUNT);
  ASSERT(sizeof(vm_statistics64_data_t) >= 160U);

#if defined(_WIN32)
  /* Also call linked task_info once */
  ret = task_info((task_t)-1, TASK_BASIC_INFO, (task_info_t)(void *)&info,
                  &outCnt);
  ASSERT_EQ(KERN_SUCCESS, ret);

  g_mock_GetProcessMemoryInfo_ret = 1;
  g_mock_GetProcessTimes_ret = 1;
  outCnt = TASK_BASIC_INFO_COUNT;
  ret = CALL_task_info((task_t)-1, TASK_BASIC_INFO, (task_info_t)(void *)&info,
                       &outCnt);
  ASSERT_EQ(KERN_SUCCESS, ret);

  machOutCnt = MACH_TASK_BASIC_INFO_COUNT;
  ret = CALL_task_info((task_t)-1, MACH_TASK_BASIC_INFO,
                       (task_info_t)(void *)&minfo, &machOutCnt);
  ASSERT_EQ(KERN_SUCCESS, ret);

  /* Explicit non-(-1) target_task handle branch */
  outCnt = TASK_BASIC_INFO_COUNT;
  ret = CALL_task_info((task_t)2, TASK_BASIC_INFO, (task_info_t)(void *)&info,
                       &outCnt);
  ASSERT_EQ(KERN_SUCCESS, ret);

  /* Memory info failure */
  g_mock_GetProcessMemoryInfo_ret = 0;
  outCnt = TASK_BASIC_INFO_COUNT;
  ret = CALL_task_info((task_t)-1, TASK_BASIC_INFO, (task_info_t)(void *)&info,
                       &outCnt);
  ASSERT_EQ(KERN_SUCCESS, ret);

  /* Process times failure */
  g_mock_GetProcessTimes_ret = 0;
  outCnt = TASK_BASIC_INFO_COUNT;
  ret = CALL_task_info((task_t)-1, TASK_BASIC_INFO, (task_info_t)(void *)&info,
                       &outCnt);
  ASSERT_EQ(KERN_SUCCESS, ret);

  /* Unknown flavor and too-small counts */
  ASSERT_EQ(-1, CALL_task_info((task_t)-1, 999U, (task_info_t)(void *)&info,
                               &outCnt));
  ASSERT_EQ(-1, CALL_task_info((task_t)-1, TASK_BASIC_INFO,
                               (task_info_t)(void *)&info, &smallCnt));
  ASSERT_EQ(-1, CALL_task_info((task_t)-1, MACH_TASK_BASIC_INFO,
                               (task_info_t)(void *)&minfo, &smallCnt));

  /* Validation branches: target_task==0, out==NULL, cnt==NULL */
  ASSERT_EQ(-1, CALL_task_info((task_t)0, TASK_BASIC_INFO,
                               (task_info_t)(void *)&info, &outCnt));
  ASSERT_EQ(-1, CALL_task_info((task_t)-1, TASK_BASIC_INFO, NULL, &outCnt));
  ASSERT_EQ(-1, CALL_task_info((task_t)-1, TASK_BASIC_INFO,
                               (task_info_t)(void *)&info, NULL));
#else
  (void)smallCnt;
  (void)machOutCnt;
  (void)minfo;
#if !defined(__APPLE__)
  ret = CALL_task_info(0, 0U, NULL, NULL);
  ASSERT_EQ(-1, ret);
#endif
  ret = CALL_task_info((task_t)1, 1U, (task_info_t)(void *)&info, &outCnt);
  ASSERT(ret != KERN_SUCCESS);
#endif

  PASS();
}

TEST test_task_for_pid(void) {
  kern_return_t ret = 0;
  mach_port_t t = 0;

#if defined(_WIN32)
  ret = task_for_pid((mach_port_t)0, -1, &t);
  ASSERT_EQ(-1, ret);

  g_mock_OpenProcess_ret = (HANDLE)1;
  ret = CALL_task_for_pid((mach_port_t)-1, (int)GetCurrentProcessId(), &t);
  ASSERT_EQ(KERN_SUCCESS, ret);
  ASSERT(t != 0);

  /* OpenProcess NULL failure */
  g_mock_OpenProcess_ret = NULL;
  ASSERT_EQ(-1,
            CALL_task_for_pid((mach_port_t)-1, (int)GetCurrentProcessId(), &t));

  /* Validation branches: t == NULL and target_tport == 0 */
  ASSERT_EQ(-1, CALL_task_for_pid((mach_port_t)-1, 1, NULL));
  ASSERT_EQ(-1, CALL_task_for_pid((mach_port_t)0, 1, &t));
#else
#if !defined(__APPLE__)
  ret = CALL_task_for_pid(0, -1, NULL);
  ASSERT_EQ(-1, ret);
#endif
  ret = CALL_task_for_pid((mach_port_t)1, 1, &t);
  ASSERT(ret != KERN_SUCCESS);
#endif

  PASS();
}

TEST test_mach_task_self(void) {
  task_t t = mach_task_self();
#if defined(_WIN32)
  ASSERT_EQ((task_t)-1, t);
  ASSERT_EQ((task_t)-1, my_mach_task_self());
#elif defined(__APPLE__)
  ASSERT(t != 0);
#else
  ASSERT_EQ((task_t)0, t);
#endif
  PASS();
}

TEST test_mach_absolute_time(void) {
  uint64_t t = mach_absolute_time();
  mach_timebase_info_data_t tb;
#if defined(_WIN32)
  ASSERT_EQ(-1, mach_timebase_info(NULL));
  ASSERT_EQ(KERN_SUCCESS, mach_timebase_info(&tb));
  ASSERT_EQ(1U, tb.numer);
  ASSERT_EQ(1U, tb.denom);
  ASSERT_EQ(-1, CALL_mach_timebase_info(NULL));
  ASSERT_EQ(KERN_SUCCESS, CALL_mach_timebase_info(&tb));
  ASSERT(t > 0);
  g_mock_QueryPerformanceFrequency_ret = 1;
  g_mock_QueryPerformanceCounter_ret = 1;
  t = CALL_mach_absolute_time();
  ASSERT(t > 0);

  g_mock_QueryPerformanceFrequency_ret = 0;
  ASSERT_EQ((uint64_t)0, CALL_mach_absolute_time());

  g_mock_QueryPerformanceFrequency_ret = 1;
  g_mock_QueryPerformanceCounter_ret = 0;
  ASSERT_EQ((uint64_t)0, CALL_mach_absolute_time());
#elif defined(__APPLE__)
  ASSERT_EQ(KERN_SUCCESS, CALL_mach_timebase_info(&tb));
  ASSERT(tb.numer > 0);
  ASSERT(tb.denom > 0);
  ASSERT(t > 0);
  t = CALL_mach_absolute_time();
  ASSERT(t > 0);
#else
  ASSERT_EQ(-1, CALL_mach_timebase_info(NULL));
  ASSERT_EQ(KERN_SUCCESS, CALL_mach_timebase_info(&tb));
  ASSERT_EQ(1U, tb.numer);
  ASSERT_EQ(1U, tb.denom);
  ASSERT_EQ((uint64_t)0, t);
  t = CALL_mach_absolute_time();
  ASSERT_EQ((uint64_t)0, t);
#endif
  PASS();
}

SUITE(suite_macos_mach_core) {
  RUN_TEST(test_macos_mach_init);
  RUN_TEST(test_task_info);
  RUN_TEST(test_task_for_pid);
  RUN_TEST(test_mach_task_self);
  RUN_TEST(test_mach_absolute_time);
}
