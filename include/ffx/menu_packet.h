#ifndef FFX_MENU_PACKET_H
#define FFX_MENU_PACKET_H

#include "common.h"

typedef struct TkDmaTag {
    u16 qwc;
    u8 mark;
    u8 control;
    u32 address;
    u32 vifNop;
    u32 vifDirect;
} TkDmaTag;

/* The first quadword is the DMA CNT tag. VIF DIRECT consumes the remaining quadwords. */
static inline void tkFinishPacket(TkDmaTag *tag, u8 *end)
{
    u32 count = ((u32)(end - (u8 *)tag) + 15) / 16 - 1;

    u32 direct = 0x50000000;
    tag->control = 0x10;
    tag->mark = 0;
    tag->qwc = count;
    tag->address = 0;
    tag->vifNop = 0;
    tag->vifDirect = direct | count;
}

#endif
