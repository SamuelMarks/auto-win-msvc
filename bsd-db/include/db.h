/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <db.h> */
#ifndef BSD_DB_H
#define BSD_DB_H

/**
 * @file db.h
 * @brief BSD 1.85 database interface (<db.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<db.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <stddef.h>
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro RET_ERROR. */
#define RET_ERROR -1
/** @brief Macro RET_SUCCESS. */
#define RET_SUCCESS 0
/** @brief Macro RET_SPECIAL. */
#define RET_SPECIAL 1

/** @brief Macro R_CURSOR. */
#define R_CURSOR 1
/** @brief Macro __R_UNUSED. */
#define __R_UNUSED 2
/** @brief Macro R_FIRST. */
#define R_FIRST 3
/** @brief Macro R_IAFTER. */
#define R_IAFTER 4
/** @brief Macro R_IBEFORE. */
#define R_IBEFORE 5
/** @brief Macro R_LAST. */
#define R_LAST 6
/** @brief Macro R_NEXT. */
#define R_NEXT 7
/** @brief Macro R_NOOVERWRITE. */
#define R_NOOVERWRITE 8
/** @brief Macro R_PREV. */
#define R_PREV 9
/** @brief Macro R_SETCURSOR. */
#define R_SETCURSOR 10
/** @brief Macro R_RECNOSYNC. */
#define R_RECNOSYNC 11

#ifndef _BSD_DB_RECNO_TYPES_DEFINED
/** @brief Macro _BSD_DB_RECNO_TYPES_DEFINED. */
#define _BSD_DB_RECNO_TYPES_DEFINED
/** @brief Typedef pgno_t. */
typedef uint32_t pgno_t;
/** @brief Typedef indx_t. */
typedef uint16_t indx_t;
/** @brief Typedef recno_t. */
typedef uint32_t recno_t;
#endif

#ifndef MAX_PAGE_NUMBER
/** @brief Macro MAX_PAGE_NUMBER. */
#define MAX_PAGE_NUMBER 0xffffffffUL
#endif
#ifndef MAX_PAGE_OFFSET
/** @brief Macro MAX_PAGE_OFFSET. */
#define MAX_PAGE_OFFSET 65535U
#endif
#ifndef MAX_REC_NUMBER
/** @brief Macro MAX_REC_NUMBER. */
#define MAX_REC_NUMBER 0xffffffffUL
#endif

/** @brief Database type enumeration. */
typedef enum { /** @brief Enumerator DB_BTREE. */ DB_BTREE,
               /** @brief Enumerator DB_HASH. */ DB_HASH,
               /** @brief Enumerator DB_RECNO. */ DB_RECNO } DBTYPE;

/** @brief Key/data datum structure for BSD db. */
typedef struct {
  /** @brief Field data. */
  void *data;
  /** @brief Field size. */
  size_t size;
} DBT;

/** @brief Macro R_DUP. */
#define R_DUP 0x01

/** @brief B-tree configuration info structure. */
typedef struct {
  /** @brief Field flags. */
  unsigned long flags;
  /** @brief Field cachesize. */
  unsigned int cachesize;
  /** @brief Field maxkeypage. */
  int maxkeypage;
  /** @brief Field minkeypage. */
  int minkeypage;
  /** @brief Field psize. */
  unsigned int psize;
  /** @brief Field compare. */
  int (*compare)(const DBT *, const DBT *);
  /** @brief Field prefix. */
  size_t (*prefix)(const DBT *, const DBT *);
  /** @brief Field lorder. */
  int lorder;
} BTREEINFO;

/** @brief Hash table configuration info structure. */
typedef struct {
  /** @brief Field bsize. */
  unsigned int bsize;
  /** @brief Field ffactor. */
  unsigned int ffactor;
  /** @brief Field nelem. */
  unsigned int nelem;
  /** @brief Field cachesize. */
  unsigned int cachesize;
  /** @brief Field hash. */
  uint32_t (*hash)(const void *, size_t);
  /** @brief Field lorder. */
  int lorder;
} HASHINFO;

/** @brief Macro R_FIXEDLEN. */
#define R_FIXEDLEN 0x01
/** @brief Macro R_NOKEY. */
#define R_NOKEY 0x02
/** @brief Macro R_SNAPSHOT. */
#define R_SNAPSHOT 0x04

/** @brief Record-number database configuration info structure. */
typedef struct {
  /** @brief Field flags. */
  unsigned long flags;
  /** @brief Field cachesize. */
  unsigned int cachesize;
  /** @brief Field psize. */
  unsigned int psize;
  /** @brief Field lorder. */
  int lorder;
  /** @brief Field reclen. */
  size_t reclen;
  /** @brief Field bval. */
  unsigned char bval;
  /** @brief Field bfname. */
  char *bfname;
} RECNOINFO;

/** @brief BSD 1.85 database handle with method dispatch pointers. */
typedef struct __db {
  /** @brief Field type. */
  DBTYPE type;
  /** @brief Field close. */
  int (*close)(struct __db *);
  /** @brief Field del. */
  int (*del)(const struct __db *, const DBT *, unsigned int);
  /** @brief Field get. */
  int (*get)(const struct __db *, const DBT *, DBT *, unsigned int);
  /** @brief Field put. */
  int (*put)(const struct __db *, DBT *, const DBT *, unsigned int);
  /** @brief Field seq. */
  int (*seq)(const struct __db *, DBT *, DBT *, unsigned int);
  /** @brief Field sync. */
  int (*sync)(const struct __db *, unsigned int);
  /** @brief Field internal. */
  void *internal;
  /** @brief Field fd. */
  int (*fd)(const struct __db *);
} DB;

/**
 * @brief Open or create a BSD 1.85 database (in-memory or file-backed).
 * @param[in] file Database file path, or NULL for in-memory database.
 * @param[in] flags Open flags.
 * @param[in] mode File permissions mode.
 * @param[in] type DB_BTREE, DB_HASH, or DB_RECNO.
 * @param[in] openinfo Optional BTREEINFO, HASHINFO, or RECNOINFO pointer.
 * @return Pointer to DB handle, or NULL on error.
 */
DB *dbopen(const char *file, int flags, int mode, DBTYPE type,
           const void *openinfo);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_DB_H */
