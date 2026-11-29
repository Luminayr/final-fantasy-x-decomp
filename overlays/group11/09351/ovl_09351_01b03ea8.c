#include "common.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    float vD0[4];
    u8 padE0[0x24];
    void *p104;
    u8 pad108[0x28];
} Item3EA8; /* size 0x130 */

typedef struct {
    u8 pad00[0x80];
    u8 b80;
    u8 b81;
    u8 b82;
    u8 b83;
    u8 b84;
    u8 b85;
    u8 b86;
    u8 b87;
    s32 s88;
    u8 pad8C[0xC];
    u8 b98;
    u8 b99;
    u8 pad9A[6];
} Sub2320;

typedef struct {
    u8 pad00[0x4];
    float f04;
    float f08;
    s32 s0C;
    float f10;
    float f14;
    s32 s18;
    u8 pad1C[0x10];
    u16 h2C;
    u8 pad2E[2];
} Sub2444;

typedef struct {
    u8 pad00[0xC8];
    s32 sC8;
    u8 padCC[0x14];
} Entry3EA8; /* size 0xE0 */

typedef struct {
    u8 pad00[0x1000];
    Entry3EA8 entries[0x14]; /* 0x1000..0x2180 */
    u8 pad2180[0x1A0];
    Sub2320 sub2320;         /* 0x2320..0x23C0 */
    u8 pad23C0[0x38];
    s32 a23F8[4];            /* 0x23F8..0x2408 */
    u8 pad2408[0x3C];
    Sub2444 sub2444;         /* 0x2444..0x2474 */
    u8 pad2474[0x4C4];
    float f2938;             /* 0x2938 */
} Global3EA8;

typedef struct {
    s32 s00;
    s32 count;
} Cfg11F0;

extern Cfg11F0 D_01B011F0;
extern u8 D_01B03A78[];
extern u8 D_01B03E70[];
extern u8 D_01B0D6B8[];
extern Item3EA8 D_01B0E540[];
extern Global3EA8 *D_01B0E828;

extern void func_01B0C4E0(void *, s32);
extern void func_01B0C650(void *, s32);
extern void func_01B0C758(void *, s32);
extern void func_01B08F88(void *, void *);
extern void func_01B08B18(void *, void *, s32, s32, s32, s32, float);

void func_01B03EA8(u8 *a0)
{
    Global3EA8 *s3 = D_01B0E828;
    Sub2320 *v0 = &s3->sub2320;
    Sub2444 *s0 = &s3->sub2444;
    s32 *a23f8;
    Item3EA8 *s1;
    Item3EA8 *s5;
    s32 i;
    Entry3EA8 *e;

    v0->b80 = 0xFF;
    v0->b81 = 0xFF;
    v0->b82 = 0xFF;
    v0->b83 = 0x80;
    v0->b84 = 0xFF;
    v0->b85 = 0x20;
    v0->b86 = 0x20;
    v0->b87 = 0;
    v0->s88 = 0;
    v0->b98 = 0x48;
    v0->b99 = 0;
    func_01B0C4E0(v0, 0x14);

    a23f8 = s3->a23F8;
    {
        register s32 r5 __asm__("$5") = 3;
        register s32 r3 __asm__("$3") = 0x64;
        __asm__("" : "+r"(r5) : "r"(a23f8));
        __asm__("" : "+r"(r3) : "r"(r5));
        *(volatile s32 *)&a23f8[3] = r5;
        *(volatile s32 *)&s3->a23F8[0] = 0;
        {
            register void *arg0 __asm__("$4") = a23f8;
            register s32 arg1 __asm__("$5") = 0x64;
            __asm__("" : "+r"(arg0));
            *(volatile s32 *)&a23f8[1] = r3;
            __asm__("" : "+r"(a23f8) : "r"(arg1));
            a23f8[2] = 0;
            func_01B0C650(arg0, arg1);
        }
    }

    func_01B0C758(s0, 0x30);
    s0->f04 = 4.0f;
    s0->f08 = 2.0f;
    s0->s0C = 0;
    s0->f10 = 4.0f;
    s0->f14 = 2.0f;
    s0->s18 = 0;
    s0->h2C |= 3;

    {
        void *s2 = D_01B0D6B8;
        register Item3EA8 *s1 __asm__("$17") = D_01B0E540;
        func_01B08F88(s2, s1);

        s5 = s1 - 7;
        func_01B08B18(s2, s5, 5, 0, 0, 0, 0.120000005f);
        {
            register float *v1 __asm__("$3") = s5->vD0;
            COPY_VEC(v1, a0 + 0x360);
        }
        s5->fC4 = s3->f2938;
        s5->p104 = D_01B03A78;

        s5 = s1 - 9;
        func_01B08B18(s2, s5, 3, 0, 0, 0, 0.10800001f);
        COPY_VEC(s5->vD0, a0 + 0x360);
        s5->fC4 = s3->f2938;
        s5->p104 = D_01B03E70;
    }

    e = s3->entries;
    for (i = 0; i < D_01B011F0.count; i++, e++) {
        e->sC8 = 1;
    }
}
