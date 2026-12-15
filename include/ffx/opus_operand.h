#ifndef FFX_OPUS_OPERAND_H
#define FFX_OPUS_OPERAND_H

#include "ffx/types.h"

/* The opcode determines whether to sign-extend a byte or halfword before
 * addressing the slot. A vector operand points to its first component. */
/* DEBT(CAST): the bytecode addresses aligned floats by byte displacement. */
#define OPUS_FLOAT_AT(sub, byteOffset) ((float *)((u8 *)(sub) + (byteOffset)))

/* A branch stores a signed 16-bit displacement in bytes from its opcode. */
static inline u16 *opusJumpAt(u16 *pc, int operand)
{
    /* DEBT(CAST): the instruction stream is word-aligned but offsets count bytes. */
    return (u16 *)((u8 *)pc + (s16)pc[operand]);
}

#endif
