#if !defined(AUTO_WIN_MSVC_MEGA_LIBRARY) || defined(_WIN32) ||                 \
    defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__) ||          \
    defined(__EMSCRIPTEN__)
/**
 * @file posix-ipc.c
 * @brief Strict C89 implementation of System V POSIX IPC on Windows and DOS.
 */

/* clang-format off */
#include "posix-ipc.h"
#include <stddef.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#if defined(_M_AMD64) && !defined(_AMD64_)
#define _AMD64_
#elif defined(_M_IX86) && !defined(_X86_)
#define _X86_
#elif defined(_M_ARM64) && !defined(_ARM64_)
#define _ARM64_
#elif defined(_M_ARM) && !defined(_ARM_)
#define _ARM_
#endif

#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#elif defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__)
#include <io.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#elif defined(__EMSCRIPTEN__)
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#endif /* _WIN32 */
/* clang-format on */

#ifndef NUM_FORMAT_CAST
#if defined(_MSC_VER)
#define NUM_FORMAT_CAST __int64
#else
/** @brief Macro NUM_FORMAT_CAST. */
#define NUM_FORMAT_CAST long
#endif
#endif

#ifndef NUM_FORMAT
#if defined(_MSC_VER)
#define NUM_FORMAT "%I64d"
#else
/** @brief Macro NUM_FORMAT. */
#define NUM_FORMAT "%ld"
#endif
#endif

#ifdef _WIN32

static void *default_ipc_malloc(size_t sz) { return malloc(sz); }
static void *default_ipc_calloc(size_t n, size_t sz) { return calloc(n, sz); }
static int default_ipc_get_file_info(void *hFile, void *out_info) {
  return (int)GetFileInformationByHandle(
      (HANDLE)hFile, (LPBY_HANDLE_FILE_INFORMATION)out_info);
}
static void *default_ipc_map_view(void *hMap, unsigned long access) {
  return MapViewOfFile((HANDLE)hMap, (DWORD)access, 0, 0, 0);
}
static long default_ipc_cmpxchg(volatile long *dest, long exch, long comp) {
  return (long)InterlockedCompareExchange((LONG volatile *)dest, (LONG)exch,
                                          (LONG)comp);
}
static int default_ipc_reset_event(void *hEvent) {
  return (int)ResetEvent((HANDLE)hEvent);
}
static unsigned long default_ipc_wait_event(void *hEvent) {
  return (unsigned long)WaitForSingleObject((HANDLE)hEvent, INFINITE);
}

static void *(*g_ipc_malloc)(size_t) = default_ipc_malloc;
static void *(*g_ipc_calloc)(size_t, size_t) = default_ipc_calloc;
static int (*g_ipc_get_file_info)(void *, void *) = default_ipc_get_file_info;
static void *(*g_ipc_map_view)(void *, unsigned long) = default_ipc_map_view;
static long (*g_ipc_cmpxchg)(volatile long *, long, long) = default_ipc_cmpxchg;
static int (*g_ipc_reset_event)(void *) = default_ipc_reset_event;
static unsigned long (*g_ipc_wait_event)(void *) = default_ipc_wait_event;

/**
 * @brief Overrides allocator hooks used by posix-ipc for OOM testing.
 */
void posix_ipc_set_alloc_hooks(void *(*malloc_fn)(size_t),
                               void *(*calloc_fn)(size_t, size_t)) {
  g_ipc_malloc = (malloc_fn != NULL) ? malloc_fn : default_ipc_malloc;
  g_ipc_calloc = (calloc_fn != NULL) ? calloc_fn : default_ipc_calloc;
}

/**
 * @brief Overrides Win32 synchronization and mapping hooks for branch testing.
 */
void posix_ipc_set_win32_hooks(int (*get_file_info_fn)(void *, void *),
                               void *(*map_view_fn)(void *, unsigned long),
                               long (*cmpxchg_fn)(volatile long *, long, long),
                               int (*reset_event_fn)(void *),
                               unsigned long (*wait_event_fn)(void *)) {
  g_ipc_get_file_info =
      (get_file_info_fn != NULL) ? get_file_info_fn : default_ipc_get_file_info;
  g_ipc_map_view = (map_view_fn != NULL) ? map_view_fn : default_ipc_map_view;
  g_ipc_cmpxchg = (cmpxchg_fn != NULL) ? cmpxchg_fn : default_ipc_cmpxchg;
  g_ipc_reset_event =
      (reset_event_fn != NULL) ? reset_event_fn : default_ipc_reset_event;
  g_ipc_wait_event =
      (wait_event_fn != NULL) ? wait_event_fn : default_ipc_wait_event;
}

/**
 * @brief Converts a pathname and a project identifier to a System V IPC key.
 * @return The generated IPC key, or (key_t)-1 on failure.
 */
key_t ftok(const char *path, int id) {
  HANDLE hFile;
  BY_HANDLE_FILE_INFORMATION fileInfo;
  key_t key = (key_t)-1;

  if (!path) {
    return (key_t)-1;
  }

  hFile = CreateFileA(path, GENERIC_READ,
                      FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                      NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
  if (hFile == INVALID_HANDLE_VALUE) {
    return (key_t)-1;
  }

  if (g_ipc_get_file_info(hFile, &fileInfo)) {
    key = (key_t)(((unsigned int)(id & 0xFF)) << 24);
    key |= (key_t)(fileInfo.nFileIndexLow & 0xFFFF);
    key |= (key_t)((fileInfo.nFileIndexHigh & 0xFF) << 16);
  }

  CloseHandle(hFile);
  return key;
}

#define LU_FORMAT "%lu"

/* --------------------------------------------------------------------------
 * Shared Memory
 * -------------------------------------------------------------------------- */
#define MAX_SHM 256
static struct {
  HANDLE hMap;
  key_t key;
  size_t size;
} g_shm[MAX_SHM];

static volatile long g_shm_lock = 0;

/** @brief Acquires spinlock protecting shared memory table. */
static void lock_shm(void) {
  while (g_ipc_cmpxchg(&g_shm_lock, 1, 0) != 0) {
    Sleep(0);
  }
}

/** @brief Releases spinlock protecting shared memory table. */
static void unlock_shm(void) {
  InterlockedExchange((LONG volatile *)&g_shm_lock, 0);
}

/**
 * @brief Gets a System V shared memory segment identifier.
 * @return A valid shared memory segment identifier on success, -1 on failure.
 */
int shmget(key_t key, size_t size, int shmflg) {
  char name[256];
  HANDLE hMap;
  int i, empty_idx = -1;

  lock_shm();
  if (key != IPC_PRIVATE) {
    for (i = 0; i < MAX_SHM; i++) {
      if (g_shm[i].hMap != NULL && g_shm[i].key == key) {
        if ((shmflg & IPC_CREAT) && (shmflg & IPC_EXCL)) {
          unlock_shm();
          return -1;
        }
        unlock_shm();
        return i;
      }
    }
  }

  for (i = 0; i < MAX_SHM; i++) {
    if (g_shm[i].hMap == NULL) {
      empty_idx = i;
      break;
    }
  }

  if (empty_idx == -1) {
    unlock_shm();
    return -1;
  }

  if (key == IPC_PRIVATE) {
    static int priv_count = 0;
#if defined(_MSC_VER)
    sprintf_s(
        name, sizeof(name), "Local\\SYSV_SHM_PRIV_" LU_FORMAT "_" NUM_FORMAT,
        (unsigned long)GetCurrentProcessId(), (NUM_FORMAT_CAST)priv_count++);
#else
    sprintf(name, "Local\\SYSV_SHM_PRIV_" LU_FORMAT "_" NUM_FORMAT,
            (unsigned long)GetCurrentProcessId(),
            (NUM_FORMAT_CAST)priv_count++);
#endif
  } else {
#if defined(_MSC_VER)
    sprintf_s(name, sizeof(name), "Local\\SYSV_SHM_" NUM_FORMAT,
              (NUM_FORMAT_CAST)key);
#else
    sprintf(name, "Local\\SYSV_SHM_" NUM_FORMAT, (NUM_FORMAT_CAST)key);
#endif
  }

  if (shmflg & IPC_CREAT) {
    hMap = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0,
                              (DWORD)size, name);
  } else {
    hMap = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, name);
  }

  if (!hMap) {
    unlock_shm();
    return -1;
  }

  g_shm[empty_idx].hMap = hMap;
  g_shm[empty_idx].key = key;
  g_shm[empty_idx].size = size;
  unlock_shm();

  return empty_idx;
}

/**
 * @brief Attaches a System V shared memory segment to the calling process.
 * @return A pointer to the attached segment on success, or (void*)-1 on
 * failure.
 */
void *shmat(int shmid, const void *shmaddr, int shmflg) {
  HANDLE hMap;
  void *addr;
  unsigned long access = FILE_MAP_ALL_ACCESS;
  (void)shmaddr;

  if (shmid < 0 || shmid >= MAX_SHM) {
    return (void *)(size_t)-1;
  }

  lock_shm();
  hMap = g_shm[shmid].hMap;
  unlock_shm();

  if (!hMap) {
    return (void *)(size_t)-1;
  }

  if (shmflg & SHM_RDONLY) {
    access = FILE_MAP_READ;
  }

  addr = g_ipc_map_view(hMap, access);
  if (!addr) {
    return (void *)(size_t)-1;
  }

  return addr;
}

/**
 * @brief Detaches a System V shared memory segment from the calling process.
 * @return 0 on success, -1 on failure.
 */
int shmdt(const void *shmaddr) {
  if (UnmapViewOfFile(shmaddr)) {
    return 0;
  }
  return -1;
}

/**
 * @brief Performs control operations on a System V shared memory segment.
 * @return 0 on success, -1 on failure.
 */
int shmctl(int shmid, int cmd, struct shmid_ds *buf) {
  if (shmid < 0 || shmid >= MAX_SHM) {
    return -1;
  }

  if (cmd == IPC_RMID) {
    lock_shm();
    if (g_shm[shmid].hMap) {
      CloseHandle(g_shm[shmid].hMap);
      g_shm[shmid].hMap = NULL;
      g_shm[shmid].key = 0;
      g_shm[shmid].size = 0;
    }
    unlock_shm();
    return 0;
  } else if (cmd == IPC_STAT) {
    if (buf) {
      memset(buf, 0, sizeof(struct shmid_ds));
      lock_shm();
      buf->shm_segsz = g_shm[shmid].size;
      unlock_shm();
      return 0;
    }
  }
  return -1;
}

/* --------------------------------------------------------------------------
 * Semaphores
 * -------------------------------------------------------------------------- */
#define MAX_SEM 256
struct sysv_sem {
  HANDLE hMutex;
  HANDLE hEvent;
  key_t key;
  int nsems;
  short *semvals;
};
static struct sysv_sem g_sems[MAX_SEM];
static volatile long g_sem_lock = 0;

/** @brief Acquires spinlock protecting semaphore table. */
static void lock_sem(void) {
  while (g_ipc_cmpxchg(&g_sem_lock, 1, 0) != 0) {
    Sleep(0);
  }
}

/** @brief Releases spinlock protecting semaphore table. */
static void unlock_sem(void) {
  InterlockedExchange((LONG volatile *)&g_sem_lock, 0);
}

/**
 * @brief Gets a System V semaphore set identifier.
 * @return A valid semaphore set identifier on success, -1 on failure.
 */
int semget(key_t key, int nsems, int semflg) {
  int i, empty_idx = -1;
  short *semvals;

  lock_sem();
  if (key != IPC_PRIVATE) {
    for (i = 0; i < MAX_SEM; i++) {
      if (g_sems[i].hMutex != NULL && g_sems[i].key == key) {
        if ((semflg & IPC_CREAT) && (semflg & IPC_EXCL)) {
          unlock_sem();
          return -1;
        }
        unlock_sem();
        return i;
      }
    }
  }

  for (i = 0; i < MAX_SEM; i++) {
    if (g_sems[i].hMutex == NULL) {
      empty_idx = i;
      break;
    }
  }

  if (empty_idx == -1 || !(semflg & IPC_CREAT) || nsems <= 0) {
    unlock_sem();
    return -1;
  }

  semvals = (short *)g_ipc_calloc((size_t)nsems, sizeof(short));
  if (!semvals) {
    unlock_sem();
    return -1;
  }

  g_sems[empty_idx].hMutex = CreateMutexA(NULL, FALSE, NULL);
  g_sems[empty_idx].hEvent = CreateEventA(NULL, TRUE, FALSE, NULL);
  g_sems[empty_idx].key = key;
  g_sems[empty_idx].nsems = nsems;
  g_sems[empty_idx].semvals = semvals;

  unlock_sem();
  return empty_idx;
}

/**
 * @brief Performs operations on selected System V semaphores.
 * @return 0 on success, -1 on failure.
 */
int semop(int semid, struct sembuf *sops, size_t nsops) {
  struct sysv_sem *sem;
  size_t i;
  int can_apply;

  if (semid < 0 || semid >= MAX_SEM || !sops) {
    return -1;
  }

  sem = &g_sems[semid];
  if (!sem->hMutex) {
    return -1;
  }

retry:
  WaitForSingleObject(sem->hMutex, INFINITE);

  can_apply = 1;
  for (i = 0; i < nsops; i++) {
    short val = sem->semvals[sops[i].sem_num];
    short op = sops[i].sem_op;

    if (op < 0) {
      if (val < -op) {
        can_apply = 0;
        break;
      }
    } else if (op == 0) {
      if (val != 0) {
        can_apply = 0;
        break;
      }
    }
  }

  if (can_apply) {
    for (i = 0; i < nsops; i++) {
      sem->semvals[sops[i].sem_num] =
          (short)(sem->semvals[sops[i].sem_num] + sops[i].sem_op);
    }
    SetEvent(sem->hEvent);
    ReleaseMutex(sem->hMutex);
    return 0;
  } else {
    short has_nowait = 0;
    for (i = 0; i < nsops; i++) {
      if (sops[i].sem_flg & IPC_NOWAIT) {
        has_nowait = 1;
        break;
      }
    }

    if (has_nowait) {
      ReleaseMutex(sem->hMutex);
      return -1;
    }

    g_ipc_reset_event(sem->hEvent);
    ReleaseMutex(sem->hMutex);

    g_ipc_wait_event(sem->hEvent);
    goto retry;
  }
}

/**
 * @brief Performs control operations on a System V semaphore set.
 * @return A non-negative value on success, -1 on failure.
 */
int semctl(int semid, int semnum, int cmd, ...) {
  struct sysv_sem *sem;
  va_list ap;
  int res = -1;
  union {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
  } arg;

  if (semid < 0 || semid >= MAX_SEM) {
    return -1;
  }

  sem = &g_sems[semid];
  if (!sem->hMutex) {
    return -1;
  }

  va_start(ap, cmd);

  switch (cmd) {
  case SETVAL:
    arg.val = va_arg(ap, int);
    WaitForSingleObject(sem->hMutex, INFINITE);
    if (semnum >= 0 && semnum < sem->nsems) {
      sem->semvals[semnum] = (short)arg.val;
      SetEvent(sem->hEvent);
      res = 0;
    }
    ReleaseMutex(sem->hMutex);
    break;

  case GETVAL:
    WaitForSingleObject(sem->hMutex, INFINITE);
    if (semnum >= 0 && semnum < sem->nsems) {
      res = sem->semvals[semnum];
    }
    ReleaseMutex(sem->hMutex);
    break;

  case SETALL:
    arg.array = va_arg(ap, unsigned short *);
    WaitForSingleObject(sem->hMutex, INFINITE);
    {
      int i;
      for (i = 0; i < sem->nsems; i++) {
        sem->semvals[i] = (short)arg.array[i];
      }
    }
    SetEvent(sem->hEvent);
    res = 0;
    ReleaseMutex(sem->hMutex);
    break;

  case GETALL:
    arg.array = va_arg(ap, unsigned short *);
    WaitForSingleObject(sem->hMutex, INFINITE);
    {
      int i;
      for (i = 0; i < sem->nsems; i++) {
        arg.array[i] = (unsigned short)sem->semvals[i];
      }
    }
    res = 0;
    ReleaseMutex(sem->hMutex);
    break;

  case IPC_RMID:
    lock_sem();
    CloseHandle(sem->hMutex);
    CloseHandle(sem->hEvent);
    free(sem->semvals);
    sem->hMutex = NULL;
    sem->hEvent = NULL;
    sem->semvals = NULL;
    sem->nsems = 0;
    sem->key = 0;
    unlock_sem();
    res = 0;
    break;

  default:
    res = -1;
    break;
  }

  va_end(ap);
  return res;
}

/* --------------------------------------------------------------------------
 * Message Queues
 * -------------------------------------------------------------------------- */
#define MAX_MSG 256
struct msg_node {
  long msgtyp;
  void *data;
  size_t size;
  struct msg_node *next;
};

struct sysv_msg {
  HANDLE hMutex;
  HANDLE hEvent;
  key_t key;
  struct msg_node *head;
  struct msg_node *tail;
  size_t qbytes;
  size_t cbytes;
};

static struct sysv_msg g_msgs[MAX_MSG];
static volatile long g_msg_lock = 0;

/** @brief Acquires spinlock protecting message queue table. */
static void lock_msg(void) {
  while (g_ipc_cmpxchg(&g_msg_lock, 1, 0) != 0) {
    Sleep(0);
  }
}

/** @brief Releases spinlock protecting message queue table. */
static void unlock_msg(void) {
  InterlockedExchange((LONG volatile *)&g_msg_lock, 0);
}

/**
 * @brief Gets a System V message queue identifier.
 * @return A valid message queue identifier on success, -1 on failure.
 */
int msgget(key_t key, int msgflg) {
  int i, empty_idx = -1;

  lock_msg();
  if (key != IPC_PRIVATE) {
    for (i = 0; i < MAX_MSG; i++) {
      if (g_msgs[i].hMutex != NULL && g_msgs[i].key == key) {
        if ((msgflg & IPC_CREAT) && (msgflg & IPC_EXCL)) {
          unlock_msg();
          return -1;
        }
        unlock_msg();
        return i;
      }
    }
  }

  for (i = 0; i < MAX_MSG; i++) {
    if (g_msgs[i].hMutex == NULL) {
      empty_idx = i;
      break;
    }
  }

  if (empty_idx == -1 || !(msgflg & IPC_CREAT)) {
    unlock_msg();
    return -1;
  }

  g_msgs[empty_idx].hMutex = CreateMutexA(NULL, FALSE, NULL);
  g_msgs[empty_idx].hEvent = CreateEventA(NULL, TRUE, FALSE, NULL);
  g_msgs[empty_idx].key = key;
  g_msgs[empty_idx].head = NULL;
  g_msgs[empty_idx].tail = NULL;
  g_msgs[empty_idx].qbytes = 16384;
  g_msgs[empty_idx].cbytes = 0;

  unlock_msg();
  return empty_idx;
}

/**
 * @brief Sends a message to a System V message queue.
 * @return 0 on success, -1 on failure.
 */
int msgsnd(int msqid, const void *msgp, size_t msgsz, int msgflg) {
  struct sysv_msg *mq;
  struct msg_node *node;
  long mtype;

  if (msqid < 0 || msqid >= MAX_MSG || !msgp) {
    return -1;
  }

  mq = &g_msgs[msqid];
  if (!mq->hMutex) {
    return -1;
  }

  mtype = *(const long *)msgp;
  if (mtype <= 0) {
    return -1;
  }

  node = (struct msg_node *)g_ipc_malloc(sizeof(struct msg_node));
  if (!node) {
    return -1;
  }

  node->msgtyp = mtype;
  node->size = msgsz;
  if (msgsz > 0) {
    node->data = g_ipc_malloc(msgsz);
    if (!node->data) {
      free(node);
      return -1;
    }
#if defined(_MSC_VER)
    memcpy_s(node->data, msgsz, (const char *)msgp + sizeof(long), msgsz);
#else
    memcpy(node->data, (const char *)msgp + sizeof(long), msgsz);
#endif
  } else {
    node->data = NULL;
  }
  node->next = NULL;

retry:
  WaitForSingleObject(mq->hMutex, INFINITE);

  if (mq->cbytes + msgsz > mq->qbytes) {
    if (msgflg & IPC_NOWAIT) {
      ReleaseMutex(mq->hMutex);
      free(node->data);
      free(node);
      return -1;
    }

    g_ipc_reset_event(mq->hEvent);
    ReleaseMutex(mq->hMutex);
    g_ipc_wait_event(mq->hEvent);
    goto retry;
  }

  if (mq->tail) {
    mq->tail->next = node;
  } else {
    mq->head = node;
  }
  mq->tail = node;
  mq->cbytes += msgsz;

  SetEvent(mq->hEvent);
  ReleaseMutex(mq->hMutex);

  return 0;
}

/**
 * @brief Receives a message from a System V message queue.
 * @return The number of bytes copied into the message buffer, or -1 on failure.
 */
ssize_t msgrcv(int msqid, void *msgp, size_t msgsz, long msgtyp, int msgflg) {
  struct sysv_msg *mq;
  struct msg_node *prev, *curr, *found_prev, *found;
  size_t copy_size;

  if (msqid < 0 || msqid >= MAX_MSG || !msgp) {
    return -1;
  }

  mq = &g_msgs[msqid];
  if (!mq->hMutex) {
    return -1;
  }

retry:
  WaitForSingleObject(mq->hMutex, INFINITE);

  prev = NULL;
  curr = mq->head;
  found = NULL;
  found_prev = NULL;

  while (curr) {
    if (msgtyp == 0 || (msgtyp > 0 && curr->msgtyp == msgtyp) ||
        (msgtyp < 0 && curr->msgtyp <= -msgtyp)) {
      if (msgtyp < 0 && found != NULL && curr->msgtyp >= found->msgtyp) {
        prev = curr;
        curr = curr->next;
        continue;
      }

      found = curr;
      found_prev = prev;

      if (msgtyp >= 0) {
        break;
      }
    }
    prev = curr;
    curr = curr->next;
  }

  if (!found) {
    if (msgflg & IPC_NOWAIT) {
      ReleaseMutex(mq->hMutex);
      return -1;
    }

    g_ipc_reset_event(mq->hEvent);
    ReleaseMutex(mq->hMutex);
    g_ipc_wait_event(mq->hEvent);
    goto retry;
  }

  if (found->size > msgsz && !(msgflg & MSG_NOERROR)) {
    ReleaseMutex(mq->hMutex);
    return -1;
  }

  copy_size = found->size > msgsz ? msgsz : found->size;

  *(long *)msgp = found->msgtyp;
  if (copy_size > 0) {
#if defined(_MSC_VER)
    memcpy_s((char *)msgp + sizeof(long), msgsz, found->data, copy_size);
#else
    memcpy((char *)msgp + sizeof(long), found->data, copy_size);
#endif
  }

  if (found_prev) {
    found_prev->next = found->next;
  } else {
    mq->head = found->next;
  }
  if (mq->tail == found) {
    mq->tail = found_prev;
  }

  mq->cbytes -= found->size;

  SetEvent(mq->hEvent);
  ReleaseMutex(mq->hMutex);

  free(found->data);
  free(found);

  return (ssize_t)copy_size;
}

/**
 * @brief Performs control operations on a message queue.
 * @return 0 on success, -1 on failure.
 */
int msgctl(int msqid, int cmd, struct msqid_ds *buf) {
  struct sysv_msg *mq;

  if (msqid < 0 || msqid >= MAX_MSG) {
    return -1;
  }

  mq = &g_msgs[msqid];
  if (!mq->hMutex) {
    return -1;
  }

  if (cmd == IPC_RMID) {
    struct msg_node *curr, *next;

    lock_msg();
    WaitForSingleObject(mq->hMutex, INFINITE);

    curr = mq->head;
    while (curr) {
      next = curr->next;
      free(curr->data);
      free(curr);
      curr = next;
    }

    CloseHandle(mq->hMutex);
    CloseHandle(mq->hEvent);
    mq->hMutex = NULL;
    mq->hEvent = NULL;
    mq->head = NULL;
    mq->tail = NULL;
    mq->key = 0;

    unlock_msg();
    return 0;
  } else if (cmd == IPC_STAT) {
    if (buf) {
      WaitForSingleObject(mq->hMutex, INFINITE);
      memset(buf, 0, sizeof(struct msqid_ds));
      buf->msg_qbytes = (unsigned long)mq->qbytes;
      buf->msg_cbytes = (unsigned long)mq->cbytes;
      ReleaseMutex(mq->hMutex);
      return 0;
    }
  } else if (cmd == IPC_SET) {
    if (buf) {
      WaitForSingleObject(mq->hMutex, INFINITE);
      mq->qbytes = (size_t)buf->msg_qbytes;
      ReleaseMutex(mq->hMutex);
      return 0;
    }
  }
  return -1;
}
#elif defined(__WATCOMC__) || defined(__MSDOS__) || defined(__DOS__) ||        \
    defined(__EMSCRIPTEN__)

key_t ftok(const char *path, int id) {
  unsigned long h = 5381UL;
  const char *p;
  if (!path || access(path, 0) != 0) {
    return (key_t)-1;
  }
  for (p = path; *p; ++p) {
    h = ((h << 5) + h) + (unsigned char)(*p);
  }
  return (key_t)((((unsigned long)(id & 0xFF)) << 16) | (h & 0xFFFFUL));
}

#define DOS_MAX_IPC 16

static struct {
  int used;
  key_t key;
  size_t size;
  void *ptr;
} g_dos_shm[DOS_MAX_IPC];

int shmget(key_t key, size_t size, int shmflg) {
  int i;
  if (key != IPC_PRIVATE) {
    for (i = 0; i < DOS_MAX_IPC; ++i) {
      if (g_dos_shm[i].used && g_dos_shm[i].key == key) {
        if ((shmflg & IPC_CREAT) && (shmflg & IPC_EXCL)) {
          return -1;
        }
        return i;
      }
    }
  }
  if (!(shmflg & IPC_CREAT) || size == 0) {
    return -1;
  }
  for (i = 0; i < DOS_MAX_IPC; ++i) {
    if (!g_dos_shm[i].used) {
      g_dos_shm[i].ptr = calloc(1, size);
      if (!g_dos_shm[i].ptr) {
        return -1;
      }
      g_dos_shm[i].used = 1;
      g_dos_shm[i].key = key;
      g_dos_shm[i].size = size;
      return i;
    }
  }
  return -1;
}

void *shmat(int shmid, const void *shmaddr, int shmflg) {
  (void)shmaddr;
  (void)shmflg;
  if (shmid < 0 || shmid >= DOS_MAX_IPC || !g_dos_shm[shmid].used) {
    return (void *)-1;
  }
  return g_dos_shm[shmid].ptr;
}

int shmdt(const void *shmaddr) {
  int i;
  if (!shmaddr) {
    return -1;
  }
  for (i = 0; i < DOS_MAX_IPC; ++i) {
    if (g_dos_shm[i].used && g_dos_shm[i].ptr == shmaddr) {
      return 0;
    }
  }
  return -1;
}

int shmctl(int shmid, int cmd, struct shmid_ds *buf) {
  if (shmid < 0 || shmid >= DOS_MAX_IPC || !g_dos_shm[shmid].used) {
    return -1;
  }
  if (cmd == IPC_RMID) {
    free(g_dos_shm[shmid].ptr);
    g_dos_shm[shmid].ptr = NULL;
    g_dos_shm[shmid].used = 0;
    return 0;
  }
  if (cmd == IPC_STAT && buf) {
    memset(buf, 0, sizeof(*buf));
    buf->shm_segsz = g_dos_shm[shmid].size;
    return 0;
  }
  return -1;
}

static struct {
  int used;
  key_t key;
  short val;
} g_dos_sem[DOS_MAX_IPC];

int semget(key_t key, int nsems, int semflg) {
  int i;
  (void)nsems;
  if (key != IPC_PRIVATE) {
    for (i = 0; i < DOS_MAX_IPC; ++i) {
      if (g_dos_sem[i].used && g_dos_sem[i].key == key) {
        return i;
      }
    }
  }
  if (!(semflg & IPC_CREAT)) {
    return -1;
  }
  for (i = 0; i < DOS_MAX_IPC; ++i) {
    if (!g_dos_sem[i].used) {
      g_dos_sem[i].used = 1;
      g_dos_sem[i].key = key;
      g_dos_sem[i].val = 0;
      return i;
    }
  }
  return -1;
}

int semop(int semid, struct sembuf *sops, size_t nsops) {
  size_t i;
  if (semid < 0 || semid >= DOS_MAX_IPC || !g_dos_sem[semid].used || !sops) {
    return -1;
  }
  for (i = 0; i < nsops; ++i) {
    g_dos_sem[semid].val = (short)(g_dos_sem[semid].val + sops[i].sem_op);
  }
  return 0;
}

int semctl(int semid, int semnum, int cmd, ...) {
  va_list ap;
  (void)semnum;
  if (semid < 0 || semid >= DOS_MAX_IPC || !g_dos_sem[semid].used) {
    return -1;
  }
  if (cmd == SETVAL) {
    va_start(ap, cmd);
    g_dos_sem[semid].val = (short)va_arg(ap, int);
    va_end(ap);
    return 0;
  }
  if (cmd == GETVAL) {
    return (int)g_dos_sem[semid].val;
  }
  if (cmd == IPC_RMID) {
    g_dos_sem[semid].used = 0;
    return 0;
  }
  return 0;
}

static struct {
  int used;
  key_t key;
  long mtype;
  char data[256];
  size_t size;
  int has_msg;
} g_dos_msg[DOS_MAX_IPC];

int msgget(key_t key, int msgflg) {
  int i;
  if (key != IPC_PRIVATE) {
    for (i = 0; i < DOS_MAX_IPC; ++i) {
      if (g_dos_msg[i].used && g_dos_msg[i].key == key) {
        return i;
      }
    }
  }
  if (!(msgflg & IPC_CREAT)) {
    return -1;
  }
  for (i = 0; i < DOS_MAX_IPC; ++i) {
    if (!g_dos_msg[i].used) {
      g_dos_msg[i].used = 1;
      g_dos_msg[i].key = key;
      g_dos_msg[i].has_msg = 0;
      return i;
    }
  }
  return -1;
}

int msgsnd(int msqid, const void *msgp, size_t msgsz, int msgflg) {
  (void)msgflg;
  if (msqid < 0 || msqid >= DOS_MAX_IPC || !g_dos_msg[msqid].used || !msgp) {
    return -1;
  }
  g_dos_msg[msqid].mtype = *(const long *)msgp;
  if (msgsz > sizeof(g_dos_msg[msqid].data)) {
    msgsz = sizeof(g_dos_msg[msqid].data);
  }
  if (msgsz > 0) {
    memcpy(g_dos_msg[msqid].data, (const char *)msgp + sizeof(long), msgsz);
  }
  g_dos_msg[msqid].size = msgsz;
  g_dos_msg[msqid].has_msg = 1;
  return 0;
}

ssize_t msgrcv(int msqid, void *msgp, size_t msgsz, long msgtyp, int msgflg) {
  size_t copy_sz;
  (void)msgtyp;
  (void)msgflg;
  if (msqid < 0 || msqid >= DOS_MAX_IPC || !g_dos_msg[msqid].used || !msgp ||
      !g_dos_msg[msqid].has_msg) {
    return -1;
  }
  *(long *)msgp = g_dos_msg[msqid].mtype;
  copy_sz = g_dos_msg[msqid].size < msgsz ? g_dos_msg[msqid].size : msgsz;
  if (copy_sz > 0) {
    memcpy((char *)msgp + sizeof(long), g_dos_msg[msqid].data, copy_sz);
  }
  g_dos_msg[msqid].has_msg = 0;
  return (ssize_t)copy_sz;
}

int msgctl(int msqid, int cmd, struct msqid_ds *buf) {
  if (msqid < 0 || msqid >= DOS_MAX_IPC || !g_dos_msg[msqid].used) {
    return -1;
  }
  if (cmd == IPC_RMID) {
    g_dos_msg[msqid].used = 0;
    return 0;
  }
  if (cmd == IPC_STAT && buf) {
    memset(buf, 0, sizeof(*buf));
    return 0;
  }
  if (cmd == IPC_SET) {
    return 0;
  }
  return -1;
}
#endif /* _WIN32 */

/**
 * @brief Retrieves information on posix-ipc module availability.
 * @return AUTO_WIN_MSVC_SUCCESS on success, or
 * AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT on NULL pointer.
 */
NO_DISCARD auto_win_msvc_error_t posix_ipc_get_info(int *out_available) {
  if (out_available == NULL) {
    return AUTO_WIN_MSVC_ERROR_INVALID_ARGUMENT;
  }
  *out_available = 1;
  return AUTO_WIN_MSVC_SUCCESS;
}

/** @brief Typedef dummy_translation_unit. */
typedef int dummy_translation_unit;

/* Prevent empty translation unit */
typedef int make_iso_compilers_happy_tu;

/** @brief Typedef make_iso_compilers_happy_tu_posix_ipc. */
typedef int make_iso_compilers_happy_tu_posix_ipc;

#endif
/** @brief Typedef make_iso_compilers_happy_mega_batch3_4. */
typedef int make_iso_compilers_happy_mega_batch3_4;
