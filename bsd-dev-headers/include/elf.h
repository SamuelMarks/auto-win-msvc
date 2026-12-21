/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <elf.h> */
#ifndef BSD_ELF_H
#define BSD_ELF_H

/**
 * @file elf.h
 * @brief Standard ELF32 and ELF64 structures (<elf.h>) polyfill.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<elf.h>`).
 */

/* clang-format off */
#include <sys/elf_common.h>
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef _SYS_ELF32_H_
/** @brief Macro _SYS_ELF32_H_. */
#define _SYS_ELF32_H_ 1
#ifndef _SYS_ELF64_H_
/** @brief Macro _SYS_ELF64_H_. */
#define _SYS_ELF64_H_ 1
/** @brief Typedef Elf32_Addr. */
typedef uint32_t Elf32_Addr;
/** @brief Typedef Elf32_Half. */
typedef uint16_t Elf32_Half;
/** @brief Typedef Elf32_Off. */
typedef uint32_t Elf32_Off;
/** @brief Typedef Elf32_Sword. */
typedef int32_t Elf32_Sword;
/** @brief Typedef Elf32_Word. */
typedef uint32_t Elf32_Word;

/** @brief Typedef Elf64_Addr. */
typedef uint64_t Elf64_Addr;
/** @brief Typedef Elf64_Half. */
typedef uint16_t Elf64_Half;
/** @brief Typedef Elf64_Off. */
typedef uint64_t Elf64_Off;
/** @brief Typedef Elf64_Sword. */
typedef int32_t Elf64_Sword;
/** @brief Typedef Elf64_Word. */
typedef uint32_t Elf64_Word;
/** @brief Typedef Elf64_Xword. */
typedef uint64_t Elf64_Xword;
/** @brief Typedef Elf64_Sxword. */
typedef int64_t Elf64_Sxword;

/** @brief Type Elf32_Ehdr. */
typedef struct {
  /** @brief Field e_ident. */
  unsigned char e_ident[EI_NIDENT];
  /** @brief Field e_type. */
  Elf32_Half e_type;
  /** @brief Field e_machine. */
  Elf32_Half e_machine;
  /** @brief Field e_version. */
  Elf32_Word e_version;
  /** @brief Field e_entry. */
  Elf32_Addr e_entry;
  /** @brief Field e_phoff. */
  Elf32_Off e_phoff;
  /** @brief Field e_shoff. */
  Elf32_Off e_shoff;
  /** @brief Field e_flags. */
  Elf32_Word e_flags;
  /** @brief Field e_ehsize. */
  Elf32_Half e_ehsize;
  /** @brief Field e_phentsize. */
  Elf32_Half e_phentsize;
  /** @brief Field e_phnum. */
  Elf32_Half e_phnum;
  /** @brief Field e_shentsize. */
  Elf32_Half e_shentsize;
  /** @brief Field e_shnum. */
  Elf32_Half e_shnum;
  /** @brief Field e_shstrndx. */
  Elf32_Half e_shstrndx;
} Elf32_Ehdr;

/** @brief Type Elf64_Ehdr. */
typedef struct {
  /** @brief Field e_ident. */
  unsigned char e_ident[EI_NIDENT];
  /** @brief Field e_type. */
  Elf64_Half e_type;
  /** @brief Field e_machine. */
  Elf64_Half e_machine;
  /** @brief Field e_version. */
  Elf64_Word e_version;
  /** @brief Field e_entry. */
  Elf64_Addr e_entry;
  /** @brief Field e_phoff. */
  Elf64_Off e_phoff;
  /** @brief Field e_shoff. */
  Elf64_Off e_shoff;
  /** @brief Field e_flags. */
  Elf64_Word e_flags;
  /** @brief Field e_ehsize. */
  Elf64_Half e_ehsize;
  /** @brief Field e_phentsize. */
  Elf64_Half e_phentsize;
  /** @brief Field e_phnum. */
  Elf64_Half e_phnum;
  /** @brief Field e_shentsize. */
  Elf64_Half e_shentsize;
  /** @brief Field e_shnum. */
  Elf64_Half e_shnum;
  /** @brief Field e_shstrndx. */
  Elf64_Half e_shstrndx;
} Elf64_Ehdr;

/** @brief Type Elf32_Shdr. */
typedef struct {
  /** @brief Field sh_name. */
  Elf32_Word sh_name;
  /** @brief Field sh_type. */
  Elf32_Word sh_type;
  /** @brief Field sh_flags. */
  Elf32_Word sh_flags;
  /** @brief Field sh_addr. */
  Elf32_Addr sh_addr;
  /** @brief Field sh_offset. */
  Elf32_Off sh_offset;
  /** @brief Field sh_size. */
  Elf32_Word sh_size;
  /** @brief Field sh_link. */
  Elf32_Word sh_link;
  /** @brief Field sh_info. */
  Elf32_Word sh_info;
  /** @brief Field sh_addralign. */
  Elf32_Word sh_addralign;
  /** @brief Field sh_entsize. */
  Elf32_Word sh_entsize;
} Elf32_Shdr;

/** @brief Type Elf64_Shdr. */
typedef struct {
  /** @brief Field sh_name. */
  Elf64_Word sh_name;
  /** @brief Field sh_type. */
  Elf64_Word sh_type;
  /** @brief Field sh_flags. */
  Elf64_Xword sh_flags;
  /** @brief Field sh_addr. */
  Elf64_Addr sh_addr;
  /** @brief Field sh_offset. */
  Elf64_Off sh_offset;
  /** @brief Field sh_size. */
  Elf64_Xword sh_size;
  /** @brief Field sh_link. */
  Elf64_Word sh_link;
  /** @brief Field sh_info. */
  Elf64_Word sh_info;
  /** @brief Field sh_addralign. */
  Elf64_Xword sh_addralign;
  /** @brief Field sh_entsize. */
  Elf64_Xword sh_entsize;
} Elf64_Shdr;

/** @brief Type Elf32_Phdr. */
typedef struct {
  /** @brief Field p_type. */
  Elf32_Word p_type;
  /** @brief Field p_offset. */
  Elf32_Off p_offset;
  /** @brief Field p_vaddr. */
  Elf32_Addr p_vaddr;
  /** @brief Field p_paddr. */
  Elf32_Addr p_paddr;
  /** @brief Field p_filesz. */
  Elf32_Word p_filesz;
  /** @brief Field p_memsz. */
  Elf32_Word p_memsz;
  /** @brief Field p_flags. */
  Elf32_Word p_flags;
  /** @brief Field p_align. */
  Elf32_Word p_align;
} Elf32_Phdr;

/** @brief Type Elf64_Phdr. */
typedef struct {
  /** @brief Field p_type. */
  Elf64_Word p_type;
  /** @brief Field p_flags. */
  Elf64_Word p_flags;
  /** @brief Field p_offset. */
  Elf64_Off p_offset;
  /** @brief Field p_vaddr. */
  Elf64_Addr p_vaddr;
  /** @brief Field p_paddr. */
  Elf64_Addr p_paddr;
  /** @brief Field p_filesz. */
  Elf64_Xword p_filesz;
  /** @brief Field p_memsz. */
  Elf64_Xword p_memsz;
  /** @brief Field p_align. */
  Elf64_Xword p_align;
} Elf64_Phdr;

/** @brief Type Elf32_Sym. */
typedef struct {
  /** @brief Field st_name. */
  Elf32_Word st_name;
  /** @brief Field st_value. */
  Elf32_Addr st_value;
  /** @brief Field st_size. */
  Elf32_Word st_size;
  /** @brief Field st_info. */
  unsigned char st_info;
  /** @brief Field st_other. */
  unsigned char st_other;
  /** @brief Field st_shndx. */
  Elf32_Half st_shndx;
} Elf32_Sym;

/** @brief Type Elf64_Sym. */
typedef struct {
  /** @brief Field st_name. */
  Elf64_Word st_name;
  /** @brief Field st_info. */
  unsigned char st_info;
  /** @brief Field st_other. */
  unsigned char st_other;
  /** @brief Field st_shndx. */
  Elf64_Half st_shndx;
  /** @brief Field st_value. */
  Elf64_Addr st_value;
  /** @brief Field st_size. */
  Elf64_Xword st_size;
} Elf64_Sym;

/** @brief Typedef Elf32_Nhdr. */
typedef Elf_Note Elf32_Nhdr;
/** @brief Typedef Elf64_Nhdr. */
typedef Elf_Note Elf64_Nhdr;

/** @brief Type Elf32_Dyn. */
typedef struct {
  /** @brief Field d_tag. */
  Elf32_Sword d_tag;
  union {
    /** @brief Field d_val. */
    Elf32_Word d_val;
    /** @brief Field d_ptr. */
    Elf32_Addr d_ptr;
  } d_un; /**< Field d_un. */
} Elf32_Dyn;

/** @brief Type Elf64_Dyn. */
typedef struct {
  /** @brief Field d_tag. */
  Elf64_Sxword d_tag;
  union {
    /** @brief Field d_val. */
    Elf64_Xword d_val;
    /** @brief Field d_ptr. */
    Elf64_Addr d_ptr;
  } d_un; /**< Field d_un. */
} Elf64_Dyn;

/** @brief Type Elf32_Rel. */
typedef struct {
  /** @brief Field r_offset. */
  Elf32_Addr r_offset;
  /** @brief Field r_info. */
  Elf32_Word r_info;
} Elf32_Rel;

/** @brief Type Elf32_Rela. */
typedef struct {
  /** @brief Field r_offset. */
  Elf32_Addr r_offset;
  /** @brief Field r_info. */
  Elf32_Word r_info;
  /** @brief Field r_addend. */
  Elf32_Sword r_addend;
} Elf32_Rela;

/** @brief Type Elf64_Rel. */
typedef struct {
  /** @brief Field r_offset. */
  Elf64_Addr r_offset;
  /** @brief Field r_info. */
  Elf64_Xword r_info;
} Elf64_Rel;

/** @brief Type Elf64_Rela. */
typedef struct {
  /** @brief Field r_offset. */
  Elf64_Addr r_offset;
  /** @brief Field r_info. */
  Elf64_Xword r_info;
  /** @brief Field r_addend. */
  Elf64_Sxword r_addend;
} Elf64_Rela;

/** @brief Type Elf32_Chdr. */
typedef struct {
  /** @brief Field ch_type. */
  Elf32_Word ch_type;
  /** @brief Field ch_size. */
  Elf32_Word ch_size;
  /** @brief Field ch_addralign. */
  Elf32_Word ch_addralign;
} Elf32_Chdr;

/** @brief Type Elf64_Chdr. */
typedef struct {
  /** @brief Field ch_type. */
  Elf64_Word ch_type;
  /** @brief Field ch_reserved. */
  Elf64_Word ch_reserved;
  /** @brief Field ch_size. */
  Elf64_Xword ch_size;
  /** @brief Field ch_addralign. */
  Elf64_Xword ch_addralign;
} Elf64_Chdr;

/** @brief Type Elf32_Cap. */
typedef struct {
  /** @brief Field c_tag. */
  Elf32_Word c_tag;
  union {
    /** @brief Field c_val. */
    Elf32_Word c_val;
    /** @brief Field c_ptr. */
    Elf32_Addr c_ptr;
  } c_un; /**< Field c_un. */
} Elf32_Cap;

/** @brief Type Elf64_Cap. */
typedef struct {
  /** @brief Field c_tag. */
  Elf64_Xword c_tag;
  union {
    /** @brief Field c_val. */
    Elf64_Xword c_val;
    /** @brief Field c_ptr. */
    Elf64_Addr c_ptr;
  } c_un; /**< Field c_un. */
} Elf64_Cap;

/** @brief Type Elf32_Move. */
typedef struct {
  /** @brief Field m_value. */
  Elf64_Xword m_value;
  /** @brief Field m_info. */
  Elf32_Word m_info;
  /** @brief Field m_poffset. */
  Elf32_Word m_poffset;
  /** @brief Field m_repeat. */
  Elf32_Half m_repeat;
  /** @brief Field m_stride. */
  Elf32_Half m_stride;
} Elf32_Move;

/** @brief Type Elf64_Move. */
typedef struct {
  /** @brief Field m_value. */
  Elf64_Xword m_value;
  /** @brief Field m_info. */
  Elf64_Xword m_info;
  /** @brief Field m_poffset. */
  Elf64_Xword m_poffset;
  /** @brief Field m_repeat. */
  Elf64_Half m_repeat;
  /** @brief Field m_stride. */
  Elf64_Half m_stride;
} Elf64_Move;

/** @brief Type Elf32_Syminfo. */
typedef struct {
  /** @brief Field si_boundto. */
  Elf32_Half si_boundto;
  /** @brief Field si_flags. */
  Elf32_Half si_flags;
} Elf32_Syminfo;

/** @brief Type Elf64_Syminfo. */
typedef struct {
  /** @brief Field si_boundto. */
  Elf64_Half si_boundto;
  /** @brief Field si_flags. */
  Elf64_Half si_flags;
} Elf64_Syminfo;

#ifndef IS_ELF
/**
 * @brief Macro IS_ELF.
 * @param ehdr Macro parameter ehdr.
 */
#define IS_ELF(ehdr)                                                           \
  ((ehdr).e_ident[0] == 0x7f && (ehdr).e_ident[1] == 'E' &&                    \
   (ehdr).e_ident[2] == 'L' && (ehdr).e_ident[3] == 'F')
#endif

#endif /* !_SYS_ELF64_H_ */
#endif /* !_SYS_ELF32_H_ */

#ifndef ELF_ST_BIND
/**
 * @brief Macro ELF_ST_BIND.
 * @param val Macro parameter val.
 */
#define ELF_ST_BIND(val) (((unsigned char)(val)) >> 4)
/**
 * @brief Macro ELF_ST_TYPE.
 * @param val Macro parameter val.
 */
#define ELF_ST_TYPE(val) ((val) & 0xf)
/**
 * @brief Macro ELF_ST_INFO.
 * @param bind Macro parameter bind.
 * @param type Macro parameter type.
 */
#define ELF_ST_INFO(bind, type) (((bind) << 4) + ((type) & 0xf))
#endif

#if !defined(FBSD_ELF_GENERIC_TYPEDEFS_DEFINED)
/** @brief Macro FBSD_ELF_GENERIC_TYPEDEFS_DEFINED. */
#define FBSD_ELF_GENERIC_TYPEDEFS_DEFINED 1
#if defined(__ELF_WORD_SIZE) && (__ELF_WORD_SIZE == 32)
typedef Elf32_Addr Elf_Addr;
typedef Elf32_Half Elf_Half;
typedef Elf32_Off Elf_Off;
typedef Elf32_Sword Elf_Sword;
typedef Elf32_Word Elf_Word;
typedef Elf32_Ehdr Elf_Ehdr;
typedef Elf32_Shdr Elf_Shdr;
typedef Elf32_Phdr Elf_Phdr;
typedef Elf32_Dyn Elf_Dyn;
typedef Elf32_Rel Elf_Rel;
typedef Elf32_Rela Elf_Rela;
typedef Elf32_Sym Elf_Sym;
#else
/** @brief Typedef Elf_Addr. */
typedef Elf64_Addr Elf_Addr;
/** @brief Typedef Elf_Half. */
typedef Elf64_Half Elf_Half;
/** @brief Typedef Elf_Off. */
typedef Elf64_Off Elf_Off;
/** @brief Typedef Elf_Sword. */
typedef Elf64_Sword Elf_Sword;
/** @brief Typedef Elf_Sxword. */
typedef Elf64_Sxword Elf_Sxword;
/** @brief Typedef Elf_Word. */
typedef Elf64_Word Elf_Word;
/** @brief Typedef Elf_Xword. */
typedef Elf64_Xword Elf_Xword;
/** @brief Typedef Elf_Ehdr. */
typedef Elf64_Ehdr Elf_Ehdr;
/** @brief Typedef Elf_Shdr. */
typedef Elf64_Shdr Elf_Shdr;
/** @brief Typedef Elf_Phdr. */
typedef Elf64_Phdr Elf_Phdr;
/** @brief Typedef Elf_Dyn. */
typedef Elf64_Dyn Elf_Dyn;
/** @brief Typedef Elf_Rel. */
typedef Elf64_Rel Elf_Rel;
/** @brief Typedef Elf_Rela. */
typedef Elf64_Rela Elf_Rela;
/** @brief Typedef Elf_Sym. */
typedef Elf64_Sym Elf_Sym;
#endif
#endif

/** @brief Type Elf32_Auxinfo. */
typedef struct {
  /** @brief Field a_type. */
  int a_type;
  union {
    /** @brief Field a_val. */
    long a_val;
  } a_un; /**< Field a_un. */
} Elf32_Auxinfo;

/** @brief Type Elf64_Auxinfo. */
typedef struct {
  /** @brief Field a_type. */
  long a_type;
  union {
    /** @brief Field a_val. */
    long a_val;
    /** @brief Field a_ptr. */
    void *a_ptr;
    /** @brief Field a_fcn. */
    void (*a_fcn)(void);
  } a_un; /**< Field a_un. */
} Elf64_Auxinfo;

#if defined(__ELF_WORD_SIZE) && (__ELF_WORD_SIZE == 32)
typedef Elf32_Auxinfo Elf_Auxinfo;
#else
/** @brief Typedef Elf_Auxinfo. */
typedef Elf64_Auxinfo Elf_Auxinfo;
#endif

#ifndef AT_NULL
/** @brief Macro AT_NULL. */
#define AT_NULL 0
/** @brief Macro AT_IGNORE. */
#define AT_IGNORE 1
/** @brief Macro AT_EXECFD. */
#define AT_EXECFD 2
/** @brief Macro AT_PHDR. */
#define AT_PHDR 3
/** @brief Macro AT_PHENT. */
#define AT_PHENT 4
/** @brief Macro AT_PHNUM. */
#define AT_PHNUM 5
/** @brief Macro AT_PAGESZ. */
#define AT_PAGESZ 6
/** @brief Macro AT_BASE. */
#define AT_BASE 7
/** @brief Macro AT_FLAGS. */
#define AT_FLAGS 8
/** @brief Macro AT_ENTRY. */
#define AT_ENTRY 9
/** @brief Macro AT_NOTELF. */
#define AT_NOTELF 10
/** @brief Macro AT_UID. */
#define AT_UID 11
/** @brief Macro AT_EUID. */
#define AT_EUID 12
/** @brief Macro AT_GID. */
#define AT_GID 13
/** @brief Macro AT_EGID. */
#define AT_EGID 14
/** @brief Macro AT_EXECPATH. */
#define AT_EXECPATH 15
/** @brief Macro AT_CANARY. */
#define AT_CANARY 16
/** @brief Macro AT_CANARYLEN. */
#define AT_CANARYLEN 17
/** @brief Macro AT_OSRELDATE. */
#define AT_OSRELDATE 18
/** @brief Macro AT_NCPUS. */
#define AT_NCPUS 19
/** @brief Macro AT_PAGESIZES. */
#define AT_PAGESIZES 20
/** @brief Macro AT_PAGESIZESLEN. */
#define AT_PAGESIZESLEN 21
/** @brief Macro AT_TIMEKEEP. */
#define AT_TIMEKEEP 22
/** @brief Macro AT_STACKPROT. */
#define AT_STACKPROT 23
/** @brief Macro AT_EHDRFLAGS. */
#define AT_EHDRFLAGS 24
/** @brief Macro AT_HWCAP. */
#define AT_HWCAP 25
/** @brief Macro AT_HWCAP2. */
#define AT_HWCAP2 26
/** @brief Macro AT_BSDFLAGS. */
#define AT_BSDFLAGS 27
/** @brief Macro AT_ARGC. */
#define AT_ARGC 28
/** @brief Macro AT_ARGV. */
#define AT_ARGV 29
/** @brief Macro AT_ENVC. */
#define AT_ENVC 30
/** @brief Macro AT_ENVV. */
#define AT_ENVV 31
/** @brief Macro AT_PS_STRINGS. */
#define AT_PS_STRINGS 32
/** @brief Macro AT_FXRNG. */
#define AT_FXRNG 33
/** @brief Macro AT_KPRELOAD. */
#define AT_KPRELOAD 34
/** @brief Macro AT_USRSTACKBASE. */
#define AT_USRSTACKBASE 35
/** @brief Macro AT_USRSTACKLIM. */
#define AT_USRSTACKLIM 36
/** @brief Macro AT_COUNT. */
#define AT_COUNT 37
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_ELF_H */
