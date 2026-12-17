#ifndef IOP_TYPES_ELF32_SHDR_H
#define IOP_TYPES_ELF32_SHDR_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u32 sh_name;
    u32 sh_type;
    u32 sh_flags;
    u32 sh_addr;
    u32 sh_offset;
    u32 sh_size;
    u32 sh_link;
    u32 sh_info;
    u32 sh_addralign;
    u32 sh_entsize;
} Elf32_Shdr;

#endif
