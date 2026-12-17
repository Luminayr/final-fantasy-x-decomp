#ifndef IOP_TYPES_ELF32_PHDR_H
#define IOP_TYPES_ELF32_PHDR_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u32 p_type;
    u32 p_offset;
    u32 p_vaddr;
    u32 p_paddr;
    u32 p_filesz;
    u32 p_memsz;
    u32 p_flags;
    u32 p_align;
} Elf32_Phdr;

#endif
