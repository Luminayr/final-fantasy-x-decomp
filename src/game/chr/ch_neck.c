#include "common.h"
#include "ffx/w0.h"

void func_002DD270(void *, void *, float);
void func_002DD318(void *, void *, float);
void func_002DD1C8(void *, void *, float);
void Sg_MatrixToQuaternion(float (*matrix)[4], float *quaternion);
void Ch_IdShadeCalc(Chr *chr);
void Ch_MotEvent(Chr *chr);

typedef struct {
    s8 b00;
    s8 b01;
    s8 b02;
    u8 pad03[5];
    float f08;
    u8 pad0C[4];
    float f10;
    float f14;
    float f18;
    float f1C;
    float m20[4][4];
    float m60[4][4];
    float qA0[4];
    float fB0;
} ChrNeck;

void Ch_NeckSetEnable(void *a, int v)
{
    ChrNeck *n = (ChrNeck *)((u8 *)a + 0x410);

    n->b00 = v;
    if (v != 0) {
        n->f08 = 1.0f;
        if (n->b02 != n->b01) {
            Sg_MatrixToQuaternion(n->m60, n->qA0);
            n->fB0 = 1.0f;
        }
    } else {
        n->f08 = 0.0f;
    }
    n->b02 = n->b01;
}

void Ch_NeckSetTarget(Chr *chr, s32 v)
{
    chr->u4D0.w4D0 = v;
    chr->b411 = 2;
    Ch_NeckSetEnable(chr, 1);
}

void func_0010A1F8(Chr *chr, Cmd16 *src)
{
    chr->b411 = 3;
    chr->u4D0.cmd = *src;
    Ch_NeckSetEnable(chr, 1);
}

void func_0010A220(Chr *chr)
{
    chr->b411 = 1;
    Ch_NeckSetEnable(chr, 1);
}

void func_0010A230(Chr *chr, float a, float b)
{
    chr->b411 = 4;
    chr->u4D0.f.f4D0 = a;
    chr->u4D0.f.f4D4 = b;
    Ch_NeckSetEnable(chr, 1);
}

void func_0010A250(Chr *chr, float v)
{
    if (v == 0.0f) {
        v = 6.0f;
    }
    chr->f424 = v;
}

void func_0010A270(Chr *chr, float x, float y)
{
    chr->f428 = x;
    chr->f42C = y;
}

void Ch_NeckInit(Chr *chr)
{
    ChrNeck *neck = (ChrNeck *)((u8 *)chr + 0x410);
    float rotation[4][4];
    int index;
    func_0010A270(chr, 20.0f, 160.0f);
    index = Ch_OptposGetElement(chr, 9, 0);
    if (index != 0) {
        ChrSlot *slot = &chr->slots[index];
        func_002DD128(rotation);
        func_002DD270(rotation, rotation, slot->rotation[0]);
        func_002DD318(rotation, rotation, slot->rotation[1]);
        func_002DD1C8(rotation, rotation, slot->rotation[2]);
        func_002DCE38(neck->m20, (u8 *)slot->data + 0x90, rotation);
        func_002DD0C0(neck->m60, neck->m20);
        Sg_MatrixToQuaternion(neck->m60, neck->qA0);
        neck->f10 = 3.141592f / 2.0f;
        __asm__ volatile (".balign 8" ::: "memory");
    }
}

INCLUDE_ASM("build/ee_asm/game/chr/ch_neck", Ch_Neck);

Chr *Ch_TextureAnimGetHandle(s32 v)
{
    Chr *p;

    for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
        if (p->active && p->w70C == v) {
            return p;
        }
    }
    return 0;
}

void Ch_Mouth(Chr *chr);
void Ch_Neck(Chr *chr);
void Ch_CalcElement(Chr *chr);
void Ch_OptposCalc(Chr *chr);
void chr_texanim_main(s32 a);

void Ch_CalcMiddle_Batch(void)
{
    u32 t0 = *(volatile u32 *)0x10000000;
    s32 pass;
    Chr *p;

    for (pass = 0; pass < 2; pass++) {
        for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
            if (p->active) {
                if (p->p1A8 != 0) {
                    if (pass == 0) {
                        continue;
                    }
                } else {
                    if (pass != 0) {
                        continue;
                    }
                }
                if ((s32)((u64)p->flags >> 32) & 1) {
                    func_002984F8(p);
                    p->flags &= ~(1LL << 32);
                }
                if (p->b18C == 0 || p->b18D != 0) {
                    if (Sg_GetPause() == 0) {
                        Ch_Mouth(p);
                        Ch_Neck(p);
                        if (p->flags & 0x3000000) {
                            Ch_CalcElement(p);
                            Ch_OptposCalc(p);
                        }
                        Ch_IdShadeCalc(p);
                        if (FLAGS_BIT(p, 24)) {
                            Ch_MotEvent(p);
                            p->flags &= ~0x1000;
                        } else {
                            p->flags |= 0x1000;
                        }
                        if (p->w708 != 0 && Sg_GuiGetTextureAnim() != 0) {
                            chr_texanim_main(p->w70C);
                        }
                        {
                            s32 is_player = ((Chr *)Sg_GetPlayer() == p);
                            FLAGS_SET(p, 9, is_player);
                        }
                    }
                }
            }
        }
    }
    func_00107D60();
    D_0057E9B0[2] = *(volatile u32 *)0x10000000 - t0;
}
