#include "common.h"

typedef struct {
    void *p0;
    float f4;
    float f8;
    float fC;
    s32 i10;
} MsgE820;

typedef struct {
    u8 pad00[0x18];
    u32 state;       /* 0x18 (24) */
    u8 pad1C[0x14];
    s32 i30;         /* 0x30 (48) */
    s32 timer;       /* 0x34 (52) */
    s32 i38;         /* 0x38 (56) */
    s32 i3C;         /* 0x3C (60) */
    s32 i40;         /* 0x40 (64) */
    void *p44;       /* 0x44 (68) */
    u8 pad48[0x08];
    u8 b50[0x7B];    /* 0x50 (80) */
    u8 bCB;          /* 0xCB (203) */
    u8 padCC[0x1C];
    s32 iE8;         /* 0xE8 (232) */
    s32 iEC;         /* 0xEC (236) */
} ObjBDA8;

typedef struct {
    void *p00;
    ObjBDA8 *p04;
} ArgBDA8;

extern void func_01B0E820(MsgE820 *msg);
extern void func_01B0CE90(void *msg);
extern void func_01B17580(void *msg);

void ovl_09622_01b0bda8(ArgBDA8 *a0)
{
    MsgE820 m0;      /* sp+0x00 */
    void *msg[2];    /* sp+0x20, sp+0x24 */
    ObjBDA8 *s0 = a0->p04;

retry:
    switch (s0->state) {
        case 0:
            s0->i30 = -40000;
            s0->i38 = 80000;
            s0->i3C = 0;
            s0->i40 = 0;
            m0.p0 = s0->p44;
            m0.f4 = 3.0f;
            m0.f8 = 3.0f;
            m0.fC = 3.0f;
            m0.i10 = 60;
            func_01B0E820(&m0);
            s0->state++;
            /* fallthrough */
        case 1:
            s0->bCB += 4;
            if (s0->bCB == 64) {
                s0->timer = 40;
                s0->state++;
            }
            break;
        case 2:
            if (s0->timer <= 0) {
                m0.p0 = s0->p44;
                m0.f4 = 1.0f;
                m0.f8 = 1.0f;
                m0.fC = 1.0f;
                m0.i10 = 40;
                func_01B0E820(&m0);
                s0->state++;
            }
            break;
        case 3:
            s0->bCB -= 4;
            if (s0->bCB == 0) {
                s0->state = 10;
                goto retry;
            }
            break;
        case 10:
            msg[0] = s0->b50;
            func_01B0CE90(&msg[0]);
            s0->timer = 2;
            s0->state++;
            /* fallthrough */
        case 11:
            if (s0->timer <= 0) {
                msg[1] = a0->p00;
                func_01B17580(&msg[1]);
                s0->state = 20000;
            }
            break;
    }

    s0->iE8 += s0->i30;
    s0->iEC += s0->i38;
    s0->i30 += s0->i3C;
    s0->i38 += s0->i40;
    s0->timer--;
}
