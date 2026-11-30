#include "iopsound.h"

typedef struct Voice {
    u8 pad000[0x20];
    u8 *unk020;         /* 0x020 */
    u8 pad024[0x13C - 0x24];
} Voice;

typedef struct Seq {
    Voice *voices;      /* 0x000 */
    u8 pad004[4];
    u8 *unk008;         /* 0x008 */
    u8 pad00c[0x380 - 0xC];
    s32 unk380;         /* 0x380 */
    u8 pad384[0x38D - 0x384];
    u8 unk38d;          /* 0x38d */
} Seq;

typedef struct Track {
    u8 *ptr;            /* 0x000 */
} Track;

extern s32 D_01871C;
extern s32 D_018BC0[];
extern u8 D_018C40[];

void func_0038B8(Seq *seq, void *q, Track *trk) {
    s32 n;
    Voice *v;

    n = *trk->ptr;
    n &= 0x1F;
    trk->ptr++;
    seq->unk380 = n;
    seq->unk008 = (n = D_018BC0[n]) + D_018C40; /* DEBT(FAKE): reusing n matches the original register use */
    if (D_01871C) {
        v = seq->voices;
        do {
            v->unk020 = seq->unk008;
        } while (++v < seq->voices + seq->unk38d);
    }
}
