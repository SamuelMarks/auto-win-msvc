/* UPSTREAM_REFERENCE: BSD | FreeBSD 14.2-RELEASE | <sys/elf_common.h> */
#ifndef BSD_SYS_ELF_COMMON_H
#define BSD_SYS_ELF_COMMON_H

/**
 * @file elf_common.h
 * @brief Common ELF constants, machine IDs, and section/program types.
 * @par Upstream Standard:
 * BSD: FreeBSD 14.2-RELEASE (`<sys/elf_common.h>`).
 */

/* clang-format off */
#if !defined(_MSC_VER) || _MSC_VER >= 1600
#include <stdint.h>
#endif
/* clang-format on */

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Macro EI_MAG0. */
#define EI_MAG0 0
/** @brief Macro EI_MAG1. */
#define EI_MAG1 1
/** @brief Macro EI_MAG2. */
#define EI_MAG2 2
/** @brief Macro EI_MAG3. */
#define EI_MAG3 3
/** @brief Macro EI_CLASS. */
#define EI_CLASS 4
/** @brief Macro EI_DATA. */
#define EI_DATA 5
/** @brief Macro EI_VERSION. */
#define EI_VERSION 6
/** @brief Macro EI_OSABI. */
#define EI_OSABI 7
/** @brief Macro EI_ABIVERSION. */
#define EI_ABIVERSION 8
/** @brief Macro EI_PAD. */
#define EI_PAD 9
/** @brief Macro EI_NIDENT. */
#define EI_NIDENT 16

/** @brief Macro ELFMAG0. */
#define ELFMAG0 0x7f
/** @brief Macro ELFMAG1. */
#define ELFMAG1 'E'
/** @brief Macro ELFMAG2. */
#define ELFMAG2 'L'
/** @brief Macro ELFMAG3. */
#define ELFMAG3 'F'
/** @brief Macro ELFMAG. */
#define ELFMAG "\177ELF"
/** @brief Macro SELFMAG. */
#define SELFMAG 4

/** @brief Macro ELFCLASSNONE. */
#define ELFCLASSNONE 0
/** @brief Macro ELFCLASS32. */
#define ELFCLASS32 1
/** @brief Macro ELFCLASS64. */
#define ELFCLASS64 2

/** @brief Macro ELFDATANONE. */
#define ELFDATANONE 0
/** @brief Macro ELFDATA2LSB. */
#define ELFDATA2LSB 1
/** @brief Macro ELFDATA2MSB. */
#define ELFDATA2MSB 2

/** @brief Macro ELFOSABI_NONE. */
#define ELFOSABI_NONE 0
/** @brief Macro ELFOSABI_SYSV. */
#define ELFOSABI_SYSV 0
/** @brief Macro ELFOSABI_LINUX. */
#define ELFOSABI_LINUX 3
/** @brief Macro ELFOSABI_FREEBSD. */
#define ELFOSABI_FREEBSD 9
/** @brief Macro ELFOSABI_STANDALONE. */
#define ELFOSABI_STANDALONE 255

/** @brief Macro ET_NONE. */
#define ET_NONE 0
/** @brief Macro ET_REL. */
#define ET_REL 1
/** @brief Macro ET_EXEC. */
#define ET_EXEC 2
/** @brief Macro ET_DYN. */
#define ET_DYN 3
/** @brief Macro ET_CORE. */
#define ET_CORE 4

/** @brief Macro EM_NONE. */
#define EM_NONE 0
/** @brief Macro EM_386. */
#define EM_386 3
/** @brief Macro EM_PPC. */
#define EM_PPC 20
/** @brief Macro EM_PPC64. */
#define EM_PPC64 21
/** @brief Macro EM_ARM. */
#define EM_ARM 40
/** @brief Macro EM_X86_64. */
#define EM_X86_64 62
/** @brief Macro EM_AMD64. */
#define EM_AMD64 EM_X86_64
/** @brief Macro EM_AARCH64. */
#define EM_AARCH64 183
/** @brief Macro EM_RISCV. */
#define EM_RISCV 243

/** @brief Macro EV_NONE. */
#define EV_NONE 0
/** @brief Macro EV_CURRENT. */
#define EV_CURRENT 1

/** @brief Macro SHN_UNDEF. */
#define SHN_UNDEF 0
/** @brief Macro SHN_ABS. */
#define SHN_ABS 0xfff1
/** @brief Macro SHN_COMMON. */
#define SHN_COMMON 0xfff2
/** @brief Macro SHN_XINDEX. */
#define SHN_XINDEX 0xffff

/** @brief Macro SHT_NULL. */
#define SHT_NULL 0
/** @brief Macro SHT_PROGBITS. */
#define SHT_PROGBITS 1
/** @brief Macro SHT_SYMTAB. */
#define SHT_SYMTAB 2
/** @brief Macro SHT_STRTAB. */
#define SHT_STRTAB 3
/** @brief Macro SHT_RELA. */
#define SHT_RELA 4
/** @brief Macro SHT_HASH. */
#define SHT_HASH 5
/** @brief Macro SHT_DYNAMIC. */
#define SHT_DYNAMIC 6
/** @brief Macro SHT_NOTE. */
#define SHT_NOTE 7
/** @brief Macro SHT_NOBITS. */
#define SHT_NOBITS 8
/** @brief Macro SHT_REL. */
#define SHT_REL 9
/** @brief Macro SHT_DYNSYM. */
#define SHT_DYNSYM 11
/** @brief Macro SHT_GNU_VERDEF. */
#define SHT_GNU_VERDEF 0x6ffffffdU
/** @brief Macro SHT_GNU_VERNEED. */
#define SHT_GNU_VERNEED 0x6ffffffeU
/** @brief Macro SHT_GNU_VERSYM. */
#define SHT_GNU_VERSYM 0x6fffffffU

/** @brief Macro SHF_WRITE. */
#define SHF_WRITE 0x1
/** @brief Macro SHF_ALLOC. */
#define SHF_ALLOC 0x2
/** @brief Macro SHF_EXECINSTR. */
#define SHF_EXECINSTR 0x4
/** @brief Macro SHF_MERGE. */
#define SHF_MERGE 0x10
/** @brief Macro SHF_STRINGS. */
#define SHF_STRINGS 0x20
/** @brief Macro SHF_INFO_LINK. */
#define SHF_INFO_LINK 0x40
/** @brief Macro SHF_GROUP. */
#define SHF_GROUP 0x200
/** @brief Macro SHF_TLS. */
#define SHF_TLS 0x400
/** @brief Macro SHF_COMPRESSED. */
#define SHF_COMPRESSED 0x800

/** @brief Macro PT_NULL. */
#define PT_NULL 0
/** @brief Macro PT_LOAD. */
#define PT_LOAD 1
/** @brief Macro PT_DYNAMIC. */
#define PT_DYNAMIC 2
/** @brief Macro PT_INTERP. */
#define PT_INTERP 3
/** @brief Macro PT_NOTE. */
#define PT_NOTE 4
/** @brief Macro PT_SHLIB. */
#define PT_SHLIB 5
/** @brief Macro PT_PHDR. */
#define PT_PHDR 6
/** @brief Macro PT_TLS. */
#define PT_TLS 7
/** @brief Macro PT_GNU_EH_FRAME. */
#define PT_GNU_EH_FRAME 0x6474e550U
/** @brief Macro PT_GNU_STACK. */
#define PT_GNU_STACK 0x6474e551U
/** @brief Macro PT_GNU_RELRO. */
#define PT_GNU_RELRO 0x6474e552U

/** @brief Macro PF_X. */
#define PF_X 0x1
/** @brief Macro PF_W. */
#define PF_W 0x2
/** @brief Macro PF_R. */
#define PF_R 0x4

/** @brief Macro STB_LOCAL. */
#define STB_LOCAL 0
/** @brief Macro STB_GLOBAL. */
#define STB_GLOBAL 1
/** @brief Macro STB_WEAK. */
#define STB_WEAK 2

/** @brief Macro STT_NOTYPE. */
#define STT_NOTYPE 0
/** @brief Macro STT_OBJECT. */
#define STT_OBJECT 1
/** @brief Macro STT_FUNC. */
#define STT_FUNC 2
/** @brief Macro STT_SECTION. */
#define STT_SECTION 3
/** @brief Macro STT_FILE. */
#define STT_FILE 4
/** @brief Macro STT_COMMON. */
#define STT_COMMON 5
/** @brief Macro STT_TLS. */
#define STT_TLS 6
/** @brief Macro STT_GNU_IFUNC. */
#define STT_GNU_IFUNC 10

/** @brief Macro STV_DEFAULT. */
#define STV_DEFAULT 0
/** @brief Macro STV_INTERNAL. */
#define STV_INTERNAL 1
/** @brief Macro STV_HIDDEN. */
#define STV_HIDDEN 2
/** @brief Macro STV_PROTECTED. */
#define STV_PROTECTED 3

/**
 * @brief Macro ELF32_ST_BIND.
 * @param val Macro parameter val.
 */
#define ELF32_ST_BIND(val) (((unsigned char)(val)) >> 4)
/**
 * @brief Macro ELF32_ST_TYPE.
 * @param val Macro parameter val.
 */
#define ELF32_ST_TYPE(val) ((val) & 0xf)
/**
 * @brief Macro ELF32_ST_INFO.
 * @param bind Macro parameter bind.
 * @param type Macro parameter type.
 */
#define ELF32_ST_INFO(bind, type) (((bind) << 4) + ((type) & 0xf))
/**
 * @brief Macro ELF64_ST_BIND.
 * @param val Macro parameter val.
 */
#define ELF64_ST_BIND(val) ELF32_ST_BIND(val)
/**
 * @brief Macro ELF64_ST_TYPE.
 * @param val Macro parameter val.
 */
#define ELF64_ST_TYPE(val) ELF32_ST_TYPE(val)
/**
 * @brief Macro ELF64_ST_INFO.
 * @param bind Macro parameter bind.
 * @param type Macro parameter type.
 */
#define ELF64_ST_INFO(bind, type) ELF32_ST_INFO(bind, type)
/**
 * @brief Macro ELF32_ST_VISIBILITY.
 * @param o Macro parameter o.
 */
#define ELF32_ST_VISIBILITY(o) ((o) & 0x03)
/**
 * @brief Macro ELF64_ST_VISIBILITY.
 * @param o Macro parameter o.
 */
#define ELF64_ST_VISIBILITY(o) ELF32_ST_VISIBILITY(o)

/** @brief Macro NT_FREEBSD_ABI_TAG. */
#define NT_FREEBSD_ABI_TAG 1
/** @brief Macro NT_FREEBSD_NOINIT_TAG. */
#define NT_FREEBSD_NOINIT_TAG 2
/** @brief Macro NT_FREEBSD_ARCH_TAG. */
#define NT_FREEBSD_ARCH_TAG 3
/** @brief Macro NT_FREEBSD_FEATURE_CTL. */
#define NT_FREEBSD_FEATURE_CTL 4

/** @brief Macro NT_FREEBSD_FCTL_ASLR_DISABLE. */
#define NT_FREEBSD_FCTL_ASLR_DISABLE 0x00000001U
/** @brief Macro NT_FREEBSD_FCTL_PROTMAX_DISABLE. */
#define NT_FREEBSD_FCTL_PROTMAX_DISABLE 0x00000002U
/** @brief Macro NT_FREEBSD_FCTL_STKGAP_DISABLE. */
#define NT_FREEBSD_FCTL_STKGAP_DISABLE 0x00000004U
/** @brief Macro NT_FREEBSD_FCTL_WXNEEDED. */
#define NT_FREEBSD_FCTL_WXNEEDED 0x00000008U
/** @brief Macro NT_FREEBSD_FCTL_LA48. */
#define NT_FREEBSD_FCTL_LA48 0x00000010U
/** @brief Macro NT_FREEBSD_FCTL_LA57. */
#define NT_FREEBSD_FCTL_LA57 0x00000040U

/** @brief Type Elf_Note. */
typedef struct {
  /** @brief Field n_namesz. */
  uint32_t n_namesz;
  /** @brief Field n_descsz. */
  uint32_t n_descsz;
  /** @brief Field n_type. */
  uint32_t n_type;
} Elf_Note;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BSD_SYS_ELF_COMMON_H */
