#ifndef IOP_TYPES_VOICE_H
#define IOP_TYPES_VOICE_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct Voice {
    Track *trk;         /* 0x00 */
    u8 pad04[0x64];
    u32 flags68;        /* 0x68 */
    u8 pad6C[0x08];
} Voice; /* size 0x74 = 116 */

#endif
