#ifndef IOP_TYPES_VOICEINST_H
#define IOP_TYPES_VOICEINST_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct VoiceInst {
    u8 pad00[0x10];
    s32 unk10;
} VoiceInst;

#endif
