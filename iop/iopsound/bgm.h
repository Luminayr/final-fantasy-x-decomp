#ifndef FFX_IOPSOUND_BGM_H
#define FFX_IOPSOUND_BGM_H

#include "iopsound.h"

typedef struct BgmHdr {
    u32 magic;
    s16 id;
    s16 bank_id;
    u32 unk08;
    u32 unk0C;
    s32 size;
} BgmHdr;

void *func_00C348(BgmHdr *hdr);
BgmHdr *func_00C43C(BgmHdr *hdr);
BgmHdr *func_00C564(s32 id);

#endif
