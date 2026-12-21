/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/mtio.h> */
#ifndef SYS_MTIO_H
#define SYS_MTIO_H

/**
 * @file mtio.h
 * @brief FreeBSD magnetic tape ioctl structures and commands (<sys/mtio.h>).
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/mtio.h>`).
 */

/* clang-format off */
#include <sys/types.h>
#include <sys/ioccom.h>
#if defined(_MSC_VER) && _MSC_VER < 1600
#include <posix-stdint.h>
#else
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type mtop. */
struct mtop {
  /** @brief Field mt_op. */
  short mt_op;
  /** @brief Field mt_count. */
  int32_t mt_count;
};

/** @brief Macro MTWEOF. */
#define MTWEOF 0
/** @brief Macro MTFSF. */
#define MTFSF 1
/** @brief Macro MTBSF. */
#define MTBSF 2
/** @brief Macro MTFSR. */
#define MTFSR 3
/** @brief Macro MTBSR. */
#define MTBSR 4
/** @brief Macro MTREW. */
#define MTREW 5
/** @brief Macro MTOFFL. */
#define MTOFFL 6
/** @brief Macro MTNOP. */
#define MTNOP 7
/** @brief Macro MTCACHE. */
#define MTCACHE 8
/** @brief Macro MTNOCACHE. */
#define MTNOCACHE 9
/** @brief Macro MTSETBSIZ. */
#define MTSETBSIZ 10
/** @brief Macro MTSETDNSTY. */
#define MTSETDNSTY 11
/** @brief Macro MTERASE. */
#define MTERASE 12
/** @brief Macro MTEOD. */
#define MTEOD 13
/** @brief Macro MTCOMP. */
#define MTCOMP 14
/** @brief Macro MTRETENS. */
#define MTRETENS 15
/** @brief Macro MTWSS. */
#define MTWSS 16
/** @brief Macro MTFSS. */
#define MTFSS 17
/** @brief Macro MTBSS. */
#define MTBSS 18
/** @brief Macro MTLOAD. */
#define MTLOAD 19
/** @brief Macro MTWEOFI. */
#define MTWEOFI 20

/** @brief Macro MT_COMP_ENABLE. */
#define MT_COMP_ENABLE 0xffffffffU
/** @brief Macro MT_COMP_DISABLED. */
#define MT_COMP_DISABLED 0xfffffffeU
/** @brief Macro MT_COMP_UNSUPP. */
#define MT_COMP_UNSUPP 0xfffffffdU

/** @brief Macro MTIO_DSREG_NIL. */
#define MTIO_DSREG_NIL 0
/** @brief Macro MTIO_DSREG_REST. */
#define MTIO_DSREG_REST 1
/** @brief Macro MTIO_DSREG_RBSY. */
#define MTIO_DSREG_RBSY 2
/** @brief Macro MTIO_DSREG_WR. */
#define MTIO_DSREG_WR 20
/** @brief Macro MTIO_DSREG_FMK. */
#define MTIO_DSREG_FMK 21
/** @brief Macro MTIO_DSREG_ZER. */
#define MTIO_DSREG_ZER 22
/** @brief Macro MTIO_DSREG_RD. */
#define MTIO_DSREG_RD 30
/** @brief Macro MTIO_DSREG_FWD. */
#define MTIO_DSREG_FWD 40
/** @brief Macro MTIO_DSREG_REV. */
#define MTIO_DSREG_REV 41
/** @brief Macro MTIO_DSREG_POS. */
#define MTIO_DSREG_POS 42
/** @brief Macro MTIO_DSREG_REW. */
#define MTIO_DSREG_REW 43
/** @brief Macro MTIO_DSREG_TEN. */
#define MTIO_DSREG_TEN 44
/** @brief Macro MTIO_DSREG_UNL. */
#define MTIO_DSREG_UNL 45
/** @brief Macro MTIO_DSREG_LD. */
#define MTIO_DSREG_LD 46

/** @brief Type mtget. */
struct mtget {
  /** @brief Field mt_type. */
  short mt_type;
  /** @brief Field mt_dsreg. */
  short mt_dsreg;
  /** @brief Field mt_erreg. */
  short mt_erreg;
  /** @brief Field mt_resid. */
  short mt_resid;
  /** @brief Field mt_blksiz. */
  int32_t mt_blksiz;
  /** @brief Field mt_density. */
  int32_t mt_density;
  /** @brief Field mt_comp. */
  uint32_t mt_comp;
  /** @brief Field mt_blksiz0. */
  int32_t mt_blksiz0;
  /** @brief Field mt_blksiz1. */
  int32_t mt_blksiz1;
  /** @brief Field mt_blksiz2. */
  int32_t mt_blksiz2;
  /** @brief Field mt_blksiz3. */
  int32_t mt_blksiz3;
  /** @brief Field mt_density0. */
  int32_t mt_density0;
  /** @brief Field mt_density1. */
  int32_t mt_density1;
  /** @brief Field mt_density2. */
  int32_t mt_density2;
  /** @brief Field mt_density3. */
  int32_t mt_density3;
  /** @brief Field mt_comp0. */
  uint32_t mt_comp0;
  /** @brief Field mt_comp1. */
  uint32_t mt_comp1;
  /** @brief Field mt_comp2. */
  uint32_t mt_comp2;
  /** @brief Field mt_comp3. */
  uint32_t mt_comp3;
  /** @brief Field mt_fileno. */
  int32_t mt_fileno;
  /** @brief Field mt_blkno. */
  int32_t mt_blkno;
};

/** @brief Type scsi_tape_errors. */
struct scsi_tape_errors {
  /** @brief Field io_sense. */
  uint8_t io_sense[32];
  /** @brief Field io_resid. */
  int32_t io_resid;
  /** @brief Field io_cdb. */
  uint8_t io_cdb[16];
  /** @brief Field ctl_sense. */
  uint8_t ctl_sense[32];
  /** @brief Field ctl_resid. */
  int32_t ctl_resid;
  /** @brief Field ctl_cdb. */
  uint8_t ctl_cdb[16];
  struct {
    uint32_t retries; /**< Field retries. */     /**< Field retries. */
    uint32_t corrected; /**< Field corrected. */ /**< Field corrected. */
    uint32_t processed; /**< Field processed. */ /**< Field processed. */
    uint32_t failures; /**< Field failures. */   /**< Field failures. */
    uint64_t nbytes; /**< Field nbytes. */       /**< Field nbytes. */
  } wterr, /**< Field wterr. */ rderr;           /**< Field rderr. */
};

/** @brief Type mterrstat. */
union mterrstat {
  /** @brief Field scsi_errstat. */
  struct scsi_tape_errors scsi_errstat;
  /** @brief Field _reserved_padding. */
  char _reserved_padding[256];
};

/** @brief Type mtrblim. */
struct mtrblim {
  /** @brief Field granularity. */
  uint32_t granularity;
  /** @brief Field min_block_length. */
  uint32_t min_block_length;
  /** @brief Field max_block_length. */
  uint32_t max_block_length;
};

/** @brief Enumeration mt_locate_dest_type. */
typedef enum {
  /** @brief Enumerator MT_LOCATE_DEST_OBJECT. */ MT_LOCATE_DEST_OBJECT = 0x00,
  /** @brief Enumerator MT_LOCATE_DEST_FILE. */ MT_LOCATE_DEST_FILE = 0x01,
  /** @brief Enumerator MT_LOCATE_DEST_SET. */ MT_LOCATE_DEST_SET = 0x02,
  /** @brief Enumerator MT_LOCATE_DEST_EOD. */ MT_LOCATE_DEST_EOD = 0x03
} mt_locate_dest_type;

/** @brief Enumeration mt_locate_bam. */
typedef enum {
  /** @brief Enumerator MT_LOCATE_BAM_IMPLICIT. */ MT_LOCATE_BAM_IMPLICIT =
      0x00,
  /** @brief Enumerator MT_LOCATE_BAM_EXPLICIT. */ MT_LOCATE_BAM_EXPLICIT = 0x01
} mt_locate_bam;

/** @brief Enumeration mt_locate_flags. */
typedef enum {
  /** @brief Enumerator MT_LOCATE_FLAG_IMMED. */ MT_LOCATE_FLAG_IMMED = 0x01,
  /** @brief Enumerator MT_LOCATE_FLAG_CHANGE_PART. */
  MT_LOCATE_FLAG_CHANGE_PART = 0x02
} mt_locate_flags;

/** @brief Type mtlocate. */
struct mtlocate {
  /** @brief Field flags. */
  mt_locate_flags flags;
  /** @brief Field dest_type. */
  mt_locate_dest_type dest_type;
  /** @brief Field block_address_mode. */
  mt_locate_bam block_address_mode;
  /** @brief Field partition. */
  int64_t partition;
  /** @brief Field logical_id. */
  uint64_t logical_id;
  /** @brief Field reserved. */
  uint8_t reserved[64];
};

/** @brief Enumeration mt_ext_get_status. */
typedef enum {
  /** @brief Enumerator MT_EXT_GET_NONE. */ MT_EXT_GET_NONE,
  /** @brief Enumerator MT_EXT_GET_OK. */ MT_EXT_GET_OK,
  /** @brief Enumerator MT_EXT_GET_NEED_MORE_SPACE. */
  MT_EXT_GET_NEED_MORE_SPACE,
  /** @brief Enumerator MT_EXT_GET_ERROR. */ MT_EXT_GET_ERROR
} mt_ext_get_status;

/** @brief Type mtextget. */
struct mtextget {
  /** @brief Field alloc_len. */
  uint32_t alloc_len;
  /** @brief Field status_xml. */
  char *status_xml;
  /** @brief Field fill_len. */
  uint32_t fill_len;
  /** @brief Field status. */
  mt_ext_get_status status;
  /** @brief Field error_str. */
  char error_str[128];
  /** @brief Field reserved. */
  uint8_t reserved[64];
};

/** @brief Macro MT_EXT_GET_ROOT_NAME. */
#define MT_EXT_GET_ROOT_NAME "mtextget"
/** @brief Macro MT_DENSITY_ROOT_NAME. */
#define MT_DENSITY_ROOT_NAME "mtdensity"
/** @brief Macro MT_MEDIA_DENSITY_NAME. */
#define MT_MEDIA_DENSITY_NAME "media_density"
/** @brief Macro MT_DENSITY_REPORT_NAME. */
#define MT_DENSITY_REPORT_NAME "density_report"
/** @brief Macro MT_MEDIUM_TYPE_REPORT_NAME. */
#define MT_MEDIUM_TYPE_REPORT_NAME "medium_type_report"
/** @brief Macro MT_MEDIA_REPORT_NAME. */
#define MT_MEDIA_REPORT_NAME "media_report"
/** @brief Macro MT_DENSITY_ENTRY_NAME. */
#define MT_DENSITY_ENTRY_NAME "density_entry"

/** @brief Macro MT_DENS_WRITE_OK. */
#define MT_DENS_WRITE_OK 0x80
/** @brief Macro MT_DENS_DUP. */
#define MT_DENS_DUP 0x40
/** @brief Macro MT_DENS_DEFLT. */
#define MT_DENS_DEFLT 0x20

/** @brief Macro MT_PARAM_FIXED_STR_LEN. */
#define MT_PARAM_FIXED_STR_LEN 32
/** @brief Type mt_param_value. */
union mt_param_value {
  /** @brief Field value_signed. */
  int64_t value_signed;
  /** @brief Field value_unsigned. */
  uint64_t value_unsigned;
  /** @brief Field value_var_str. */
  char *value_var_str;
  /** @brief Field value_fixed_str. */
  char value_fixed_str[MT_PARAM_FIXED_STR_LEN];
  /** @brief Field reserved. */
  uint8_t reserved[64];
};

/** @brief Enumeration mt_param_set_type. */
typedef enum {
  /** @brief Enumerator MT_PARAM_SET_NONE. */ MT_PARAM_SET_NONE,
  /** @brief Enumerator MT_PARAM_SET_SIGNED. */ MT_PARAM_SET_SIGNED,
  /** @brief Enumerator MT_PARAM_SET_UNSIGNED. */ MT_PARAM_SET_UNSIGNED,
  /** @brief Enumerator MT_PARAM_SET_VAR_STR. */ MT_PARAM_SET_VAR_STR,
  /** @brief Enumerator MT_PARAM_SET_FIXED_STR. */ MT_PARAM_SET_FIXED_STR
} mt_param_set_type;

/** @brief Enumeration mt_param_set_status. */
typedef enum {
  /** @brief Enumerator MT_PARAM_STATUS_NONE. */ MT_PARAM_STATUS_NONE,
  /** @brief Enumerator MT_PARAM_STATUS_OK. */ MT_PARAM_STATUS_OK,
  /** @brief Enumerator MT_PARAM_STATUS_ERROR. */ MT_PARAM_STATUS_ERROR
} mt_param_set_status;

/** @brief Macro MT_PARAM_VALUE_NAME_LEN. */
#define MT_PARAM_VALUE_NAME_LEN 64
/** @brief Type mtparamset. */
struct mtparamset {
  /** @brief Field value_name. */
  char value_name[MT_PARAM_VALUE_NAME_LEN];
  /** @brief Field value_type. */
  mt_param_set_type value_type;
  /** @brief Field value_len. */
  int value_len;
  /** @brief Field value. */
  union mt_param_value value;
  /** @brief Field status. */
  mt_param_set_status status;
  /** @brief Field error_str. */
  char error_str[128];
};

/** @brief Macro MT_PARAM_ROOT_NAME. */
#define MT_PARAM_ROOT_NAME "mtparamget"
/** @brief Macro MT_PROTECTION_NAME. */
#define MT_PROTECTION_NAME "protection"

/** @brief Type mtsetlist. */
struct mtsetlist {
  /** @brief Field num_params. */
  int num_params;
  /** @brief Field param_len. */
  int param_len;
  /** @brief Field params. */
  struct mtparamset *params;
};

/** @brief Macro MT_ISTS. */
#define MT_ISTS 0x01
/** @brief Macro MT_ISHT. */
#define MT_ISHT 0x02
/** @brief Macro MT_ISTM. */
#define MT_ISTM 0x03
/** @brief Macro MT_ISMT. */
#define MT_ISMT 0x04
/** @brief Macro MT_ISUT. */
#define MT_ISUT 0x05
/** @brief Macro MT_ISCPC. */
#define MT_ISCPC 0x06
/** @brief Macro MT_ISAR. */
#define MT_ISAR 0x07
/** @brief Macro MT_ISTMSCP. */
#define MT_ISTMSCP 0x08
/** @brief Macro MT_ISCY. */
#define MT_ISCY 0x09
/** @brief Macro MT_ISCT. */
#define MT_ISCT 0x0a
/** @brief Macro MT_ISFHP. */
#define MT_ISFHP 0x0b
/** @brief Macro MT_ISEXABYTE. */
#define MT_ISEXABYTE 0x0c
/** @brief Macro MT_ISEXA8200. */
#define MT_ISEXA8200 0x0c
/** @brief Macro MT_ISEXA8500. */
#define MT_ISEXA8500 0x0d
/** @brief Macro MT_ISVIPER1. */
#define MT_ISVIPER1 0x0e
/** @brief Macro MT_ISPYTHON. */
#define MT_ISPYTHON 0x0f
/** @brief Macro MT_ISHPDAT. */
#define MT_ISHPDAT 0x10
/** @brief Macro MT_ISMFOUR. */
#define MT_ISMFOUR 0x11
/** @brief Macro MT_ISTK50. */
#define MT_ISTK50 0x12
/** @brief Macro MT_ISMT02. */
#define MT_ISMT02 0x13

/** @brief Macro MTIOCTOP. */
#define MTIOCTOP _IOW('m', 1, struct mtop)
/** @brief Macro MTIOCGET. */
#define MTIOCGET _IOR('m', 2, struct mtget)
/** @brief Macro MTIOCIEOT. */
#define MTIOCIEOT _IO('m', 3)
/** @brief Macro MTIOCEEOT. */
#define MTIOCEEOT _IO('m', 4)
/** @brief Macro MTIOCRDSPOS. */
#define MTIOCRDSPOS _IOR('m', 5, uint32_t)
/** @brief Macro MTIOCRDHPOS. */
#define MTIOCRDHPOS _IOR('m', 6, uint32_t)
/** @brief Macro MTIOCSLOCATE. */
#define MTIOCSLOCATE _IOW('m', 5, uint32_t)
/** @brief Macro MTIOCHLOCATE. */
#define MTIOCHLOCATE _IOW('m', 6, uint32_t)
/** @brief Macro MTIOCERRSTAT. */
#define MTIOCERRSTAT _IOR('m', 7, union mterrstat)
/** @brief Macro MTIOCSETEOTMODEL. */
#define MTIOCSETEOTMODEL _IOW('m', 8, uint32_t)
/** @brief Macro MTIOCGETEOTMODEL. */
#define MTIOCGETEOTMODEL _IOR('m', 8, uint32_t)
/** @brief Macro MTIOCRBLIM. */
#define MTIOCRBLIM _IOR('m', 9, struct mtrblim)
/** @brief Macro MTIOCEXTLOCATE. */
#define MTIOCEXTLOCATE _IOW('m', 10, struct mtlocate)
/** @brief Macro MTIOCEXTGET. */
#define MTIOCEXTGET _IOWR('m', 11, struct mtextget)
/** @brief Macro MTIOCPARAMGET. */
#define MTIOCPARAMGET _IOWR('m', 12, struct mtextget)
/** @brief Macro MTIOCPARAMSET. */
#define MTIOCPARAMSET _IOWR('m', 13, struct mtparamset)
/** @brief Macro MTIOCSETLIST. */
#define MTIOCSETLIST _IOWR('m', 14, struct mtsetlist)

#ifndef DEFTAPE
/** @brief Macro DEFTAPE. */
#define DEFTAPE "/dev/nsa0"
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SYS_MTIO_H */
