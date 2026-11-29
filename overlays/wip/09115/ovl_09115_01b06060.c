/* WIP for PAL overlay 09115 at 0x01B06060. */
#include "common.h"
typedef union {
    void *ptr;
    s32 i;
    float f;
    s16 h[2];
    u8 b[4];
} Word;
typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1c[0xc];
    s32 frames, ticks;
} Work;
typedef struct {
    void *self;
    Work *work;
} Task;
#define FIELD(base, type, off) (*(type *)((u8 *)(base) + (off)))
extern u8 D_01B00690[];
extern u8 D_01B006A8[];
extern u8 D_01B006B8[];
extern u8 D_01B007D0[];
extern u8 D_01B00830[];
extern u8 D_01B00860[];
extern u8 D_01B00A88[];
extern u8 D_01B00AA8[];
extern u8 D_01B00AD0[];
extern u8 D_01B00B90[];
extern u8 D_01B02C00[];
extern u8 D_01B02CA0[];
extern u8 D_01B02D40[];
extern u8 D_01B02D90[];
extern u8 D_01B02DF0[];
extern u8 D_01B02E80[];
extern u8 D_01B030C0[];
extern u8 D_01B03280[];
extern u8 D_01B033D0[];
extern u8 D_01B040F0[];
extern u8 D_01B041F0[];
extern u8 D_01B04E40[];
extern u8 D_01B04EB0[];
extern u8 D_01B13B30[];
extern u8 D_01B13B5C[];
extern void func_01B0C2E8(void *);
extern void func_01B0C418(void *);
extern void func_01B127F0(void *);
extern void func_01B0D470(void *);
extern void func_01B0C4F8(void *);
extern void func_01B09270(void *);
extern void func_01B0CFA0(void *);
extern void func_01B09040(void *);
extern void func_01B05FC0(void *, void *, void *);
extern void func_01B09548(void *);
extern void func_01B10078(void *);
extern void func_01B07C08(void *);
extern void func_01B10F28(void *);
extern void func_01B10EF0(void *);
extern void func_01B11798(void *);
extern void func_01B095E8(void *);
extern void func_01B0E7C0(void *);
extern void func_01B096F0(void *);
extern void func_01B07048(void *);
extern void func_01B079B0(void *);
extern void func_0014D3F0(s32, s32, s32);
extern s32 func_001CE050(s32, s32);
extern s32 MsEffectCheckMotion(s32);
extern void *op_oef2_a_get(void *, s32, s32);
extern void func_002DD0B0(void *, void *);
void func_01B06060(Task *task)
{
    Word packet[24];
    Work *work = task->work;
    packet[23].ptr = task;
again:
    switch (work->state) {
    case 0:
        func_0014D3F0(7, 0, (s32)op_oef2_a_get(*(void **)D_01B00690, 5, 0));
        packet[0].ptr = D_01B02C00;
        packet[1].ptr = D_01B00A88;
        packet[2].i = *(s32 *)D_01B006A8;
        packet[3].b[0] = 0;
        func_01B09548(&packet[0]);
        packet[0].ptr = (D_01B02C00 + 0xa0);
        packet[1].ptr = D_01B00A88;
        packet[2].i = (s32) * (u8 *)D_01B006B8;
        packet[3].b[0] = 0;
        func_01B09548(&packet[0]);
        packet[1].ptr = D_01B00AA8;
        packet[0].ptr = D_01B02D90;
        func_01B079B0(&packet[0]);
        packet[1].ptr = D_01B00AA8;
        packet[0].ptr = D_01B00AD0;
        func_01B0C2E8(&packet[0]);
        work->state = 0xAU;
        /* fall through */
    case 10:
        FIELD(D_01B00AD0, float, 0x30) = 0.5f;
        packet[0].ptr = D_01B00AD0;
        packet[2].f = 0.03f;
        FIELD(D_01B00AD0, float, 0x6C) = 0.5f;
        FIELD(D_01B00AD0, float, 0x68) = 0.5f;
        FIELD(D_01B00AD0, float, 0x64) = 0.5f;
        FIELD(D_01B00AD0, float, 0x60) = 0.5f;
        FIELD(D_01B00AD0, float, 0x38) = 0.5f;
        FIELD(D_01B00AD0, float, 0x34) = 0.5f;
        packet[1].i = 0;
        func_01B0C418(&packet[0]);
        packet[1].ptr = D_01B00A88;
        packet[0].ptr = D_01B02DF0;
        func_01B0CFA0(&packet[0]);
        FIELD(D_01B02DF0, float, 0x20) = 500.0f;
        FIELD(D_01B02DF0, float, 0x24) = 5000.0f;
        FIELD(D_01B02DF0, s32, 0x28) = 0;
        FIELD(D_01B02DF0, float, 0x2C) = 1.0f;
        packet[0].ptr = (D_01B02DF0 + 0x30);
        packet[1].ptr = D_01B00A88;
        func_01B0CFA0(&packet[0]);
        FIELD((D_01B02DF0 + 0x30), float, 0x2C) = 0.2f;
        packet[8].ptr = (D_01B02DF0 + 0x30);
        FIELD((D_01B02DF0 + 0x30), float, 0x20) = 1.0f;
        FIELD((D_01B02DF0 + 0x30), float, 0x24) = 1.0f;
        FIELD((D_01B02DF0 + 0x30), float, 0x28) = 1.0f;
        packet[4].ptr = D_01B030C0;
        packet[5].ptr = D_01B00A88;
        packet[6].ptr = D_01B02DF0;
        packet[7].ptr = D_01B00830;
        func_01B10078(&packet[4]);
        FIELD(D_01B030C0, s32, 0x150) = (s32)FIELD(D_01B02C00, s32, 0x58);
        FIELD(D_01B030C0, s32, 0x154) = 0x72;
        packet[0].ptr = D_01B04E40;
        packet[3].ptr = D_01B007D0;
        packet[4].i = *(s32 *)D_01B00690;
        packet[1].ptr = D_01B00A88;
        packet[2].ptr = D_01B030C0;
        packet[5].i = 0;
        func_01B10F28(&packet[0]);
        packet[0].ptr = D_01B04E40;
        packet[1].i = 0;
        func_01B10EF0(&packet[0]);
        packet[2].ptr = D_01B030C0;
        packet[0].ptr = D_01B02D40;
        packet[1].ptr = D_01B00A88;
        func_01B0D470(&packet[0]);
        FIELD(D_01B02D40, s32, 0x30) = 0;
        FIELD(D_01B02D40, s32, 0x34) = 0;
        FIELD(D_01B02D40, s32, 0x38) = 0;
        FIELD(D_01B02D40, float, 0x3C) = 1.0f;
        packet[0].ptr = (D_01B02DF0 + 0x60);
        packet[1].ptr = D_01B00A88;
        func_01B0CFA0(&packet[0]);
        FIELD((D_01B02DF0 + 0x60), float, 0x28) = 1.0f;
        FIELD((D_01B02DF0 + 0x60), float, 0x2C) = 0.9f;
        packet[1].ptr = D_01B00A88;
        packet[2].ptr = D_01B00860;
        packet[3].ptr = D_01B02D40;
        packet[4].ptr = D_01B00830;
        packet[5].ptr = (D_01B02DF0 + 0x60);
        FIELD((D_01B02DF0 + 0x60), float, 0x20) = 1.0f;
        FIELD((D_01B02DF0 + 0x60), float, 0x24) = 1.0f;
        packet[0].ptr = D_01B03280;
        func_01B0E7C0(&packet[0]);
        FIELD(D_01B03280, s8, 0x14C) = 1;
        packet[0].ptr = D_01B040F0;
        packet[1].ptr = D_01B00AA8;
        packet[2].ptr = D_01B03280;
        packet[3].i = *(s32 *)D_01B13B5C;
        packet[4].ptr = D_01B13B30;
        packet[5].i = 6;
        func_01B11798(&packet[0]);
        work->state++;
        work->ticks = 0;
        break;
    case 11:
        if (work->ticks >= 40) {
            func_001CE050(*(s32 *)D_01B006A8, 0x58);
            work->state = 0x14U;
            work->ticks = 0;
            goto again;
        }
        break;
    case 20:
        if (work->ticks >= 20) {
            packet[4].ptr = D_01B02CA0;
            packet[5].ptr = packet;
            func_01B09270(&packet[4]);
            func_01B05FC0(D_01B04EB0, D_01B02D40 + 0x20, packet);
            FIELD(D_01B02D90, float, 0x30) = 96.0f;
            FIELD(D_01B02D90, float, 0x2C) = 64.0f;
            FIELD(D_01B02D90, float, 0x38) = 200.0f;
            packet[4].ptr = D_01B02D90;
            FIELD(D_01B02D90, float, 0x24) = 96.0f;
            FIELD(D_01B02D90, float, 0x20) = 96.0f;
            FIELD(D_01B02D90, float, 0x28) = 200.0f;
            FIELD(D_01B02D90, float, 0x34) = 96.0f;
            FIELD(D_01B02D90, s32, 0x3C) = 0;
            packet[5].f = 0.1f;
            packet[6].i = 1;
            func_01B07C08(&packet[4]);
            packet[4].ptr = D_01B02E80;
            packet[5].ptr = D_01B00A88;
            func_01B0CFA0(&packet[4]);
            func_002DD0B0((D_01B02E80 + 0x20), (D_01B02D40 + 0x20));
            FIELD(D_01B02E80, float, 0x2C) = 1.0f;
            packet[4].ptr = (D_01B02E80 + 0x30);
            packet[5].ptr = D_01B00A88;
            func_01B0CFA0(&packet[4]);
            FIELD((D_01B02E80 + 0x30), float, 0x2C) = 0.1f;
            packet[5].ptr = D_01B00A88;
            packet[6].ptr = D_01B00860;
            packet[7].ptr = D_01B02E80;
            packet[8].ptr = D_01B00830;
            packet[9].ptr = (D_01B02E80 + 0x30);
            FIELD((D_01B02E80 + 0x30), float, 0x20) = 1.0f;
            FIELD((D_01B02E80 + 0x30), float, 0x24) = 1.0f;
            FIELD((D_01B02E80 + 0x30), float, 0x28) = 1.0f;
            packet[4].ptr = D_01B033D0;
            func_01B0E7C0(&packet[4]);
            FIELD(D_01B033D0, s8, 0x14C) = 1;
            packet[4].ptr = D_01B041F0;
            packet[5].ptr = D_01B00AA8;
            packet[6].ptr = D_01B033D0;
            packet[7].i = *(s32 *)D_01B13B5C;
            packet[8].ptr = D_01B13B30;
            packet[9].i = 0;
            func_01B11798(&packet[4]);
            packet[7].f = 1.0f;
            packet[4].ptr = D_01B00AD0;
            packet[6].f = 0.02f;
            FIELD(D_01B00AD0, float, 0x6C) = 1.0f;
            FIELD(D_01B00AD0, float, 0x68) = 1.0f;
            FIELD(D_01B00AD0, float, 0x64) = 1.0f;
            FIELD(D_01B00AD0, float, 0x60) = 1.0f;
            FIELD(D_01B00AD0, float, 0x38) = 1.0f;
            FIELD(D_01B00AD0, float, 0x34) = 1.0f;
            FIELD(D_01B00AD0, float, 0x30) = 1.0f;
            packet[5].i = 0;
            func_01B0C4F8(&packet[4]);
            work->state++;
            goto again;
        }
        break;
    case 0x15:
        if (MsEffectCheckMotion(*(s32 *)D_01B006A8) != 0) {
            func_001CE050(*(s32 *)D_01B006A8, 0x59);
            packet[8].ptr = D_01B02C00;
            packet[9].i = 0x122;
            packet[10].ptr = &packet[4];
            func_01B09040(&packet[8]);
            packet[16].ptr = &packet[4];
            packet[13].ptr = D_01B00AA8;
            packet[12].ptr = D_01B00B90;
            packet[14].i = 0;
            packet[15].h[0] = 0;
            packet[15].h[1] = 0;
            func_01B07048(&packet[12]);
            FIELD(D_01B00B90, void *, 0x50) = op_oef2_a_get(*(void **)D_01B00690, 9, 0);
            FIELD(D_01B00B90, void *, 0x54) = op_oef2_a_get(*(void **)D_01B00690, 9, 0);
            work->state = 0x3CU;
        }
        break;
    case 60:
        if (MsEffectCheckMotion(*(s32 *)D_01B006A8) != 0) {
            func_001CE050(*(s32 *)D_01B006A8, 0x5A);
            work->state++;
        }
        break;
    case 61:
        if (MsEffectCheckMotion(*(s32 *)D_01B006A8) != 0) {
            func_001CE050(*(s32 *)D_01B006A8, 0x5B);
            work->state = 0x2710U;
        }
        break;
    case 0x2710:
        if (MsEffectCheckMotion(*(s32 *)D_01B006A8) != 0) {
            packet[20].ptr = D_01B02C00;
            func_01B096F0(&packet[20]);
            packet[21].ptr = D_01B02C00;
            func_01B095E8(&packet[21]);
            packet[22].ptr = ((Task *)packet[23].ptr)->self;
            func_01B127F0(&packet[22]);
        }
        break;
    }
    work->ticks++;
    work->frames++;
}
