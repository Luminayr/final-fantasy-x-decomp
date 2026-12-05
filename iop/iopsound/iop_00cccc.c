#include "iopsound.h"

extern u32 D_018714;
extern s16 D_018D70[];

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[0x50 - 0x18];
    s32 f50;
    u8 pad54[0x5C - 0x54];
    s32 f5C;
} StreamCh;

void func_00CCCC(StreamCh *s, s32 voice, s32 mode) {
    s32 vol, tmp;
    u16 volL, volR;

    volR = 0;
    vol = 128;
    if (s->f14 != 0) {
        vol = s->f14;
    }
    vol *= s->f50 >> 12;
    vol >>= 7;

    if (D_018714 & 4) {
        volR = (vol * D_018D70[128]) >> 8;
        volL = volR;
    } else if (mode == 1) {
        volL = vol;
    } else if (mode == 2) {
        volL = 0;
        volR = vol;
    } else {
        tmp = (s->f5C >> 12) & 0xFF;
        volL = (u32)(vol * D_018D70[tmp]) >> 8;
        volR = (u32)(vol * D_018D70[tmp ^ 0xFF]) >> 8;
    }

    tmp = voice;
    voice <<= 1;
    if (tmp < 0) {
        voice |= 1;
    }

    imp_libsd_5((u16)voice, volL);
    imp_libsd_5((u16)(voice | 0x0100), volR);
}
