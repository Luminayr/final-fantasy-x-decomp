/* WIP for PAL overlay 09556 at 0x01B05200. */
#include "common.h"

typedef struct {
    u8 pad00[0xA0];
    float mA0[16]; /* 0xA0 */
    u8 padE0[0x00];
} Arg5200_A1;

typedef struct {
    u8 pad00[0xD4];
    float fD4; /* 0xD4 */
} Arg5200_A1_D4;

typedef struct {
    u8 pad00[0x24];
    float f24; /* 0x24 */
} Arg5200_A2;

typedef struct {
    u8 pad00[0x18];
    s32 state; /* 0x018 */
    s32 w1C;   /* 0x01C */
    s32 timer; /* 0x020 */
    s32 w24;   /* 0x024 */
    float f28; /* 0x028 */
    u32 pad2C;
    u8 sub30[0x160];  /* 0x030 */
    u8 sub190[0x160]; /* 0x190 */
    u8 sub2F0[0x20];  /* 0x2F0 */
    float v310[4];    /* 0x310 */
    u8 sub320[0x20];  /* 0x320 */
    float v340[4];    /* 0x340 */
    u8 sub350[0x20];  /* 0x350 */
    float v370[4];    /* 0x370 */
} Obj5200;

extern u8 D_01B04FB0[];
extern u8 D_01B008D0[];
extern u8 D_01B008E8[];

extern void func_01B108C0(void *m);
extern void func_01B10CC8(void *m);
extern void func_01B0B7B0(void *m);
extern void func_002DCE08(float *dst, float *mtx, float *vec);
extern void func_002DD0B0(float *dst, float *src);
extern void func_01B06338(void *m);

void ovl_09556_01b05200(Obj5200 *s0, u8 *a1, Arg5200_A2 *s7, s32 s6, s32 t0)
{
    float tmp[4];  /* sp+0x00 */
    void *msg[10]; /* sp+0x10 */
                   /* sp+0x20 */
    void **p0;
    register float f20 __asm__("$f20");

    p0 = msg;
    p0[1] = D_01B04FB0;
    msg[0] = s0;
    msg[2] = s0;

    func_01B108C0(p0);

    f20 = 1.0f;
    msg[0] = D_01B008D0;
    msg[1] = s0;
    func_01B10CC8(p0);

    msg[0] = s0->sub350;
    p0[1] = D_01B008E8;
    func_01B0B7B0(p0);

    tmp[3] = f20;
    tmp[0] = (float)(1 - (s6 << 1)) * 1500.0f;
    tmp[1] = 0.0f;
    tmp[2] = -1500.0f;
    func_002DCE08(s0->v370, (float *)(a1 + 0xA0), tmp);

    s0->v310[1] -= 0.2f;
    msg[0] = s0->sub2F0;
    p0[1] = D_01B008E8;
    func_01B0B7B0(p0);

    func_002DD0B0(s0->v310, s0->v370);
    s0->v310[1] -= (float)t0 * 10.0f;

    msg[0] = s0->sub320;
    p0[1] = D_01B008E8;
    func_01B0B7B0(p0);

    {
        register float f0 __asm__("$f0") = (float)s6;
        register float f1 __asm__("$f1");
        register float f2 __asm__("$f2");
        register float f3 __asm__("$f3");
        register void *v0 __asm__("$2");
        register void **v1 __asm__("$3");
        register void **a0p __asm__("$4");
        __asm__ volatile("" : "+f"(f20), "+f"(f0));
        s0->v340[3] = f20;
        f1 = 0.4f;
        __asm__ volatile("" : "+f"(f1) : "m"(s0->v340[3]));
        v0 = s0->sub30;
        __asm__ volatile("" : "+r"(v0));
        f2 = -0.5f;
        __asm__ volatile("" : "+f"(f2));
        v1 = msg + 4;
        __asm__ volatile("" : "+r"(v1));
        f0 = f0 + f0;
        __asm__ volatile("" : "+f"(f0));
        f3 = 0.82f;
        __asm__ volatile("" : "+f"(f3));
        s0->v340[1] = f1;
        a0p = v1;
        __asm__ volatile("" : "+r"(a0p) : "m"(s0->v340[1]));
        s0->v340[2] = f2;
        f20 = f20 - f0;
        __asm__ volatile("" : "+f"(f20) : "m"(s0->v340[2]));
        msg[6] = s0->sub2F0;
        __asm__ volatile("" : : "m"(msg[6]));
        msg[4] = v0;
        __asm__ volatile("" : : "m"(msg[4]));
        v1[1] = D_01B008E8;
        __asm__ volatile("" : : "m"(v1[1]));
        f20 = f20 * f3;
        __asm__ volatile("" : "+f"(f20));
        msg[7] = s0->sub320;
        msg[8] = s7;
        msg[9] = 0;
        __asm__ volatile("" : "+f"(f20) : "m"(msg[9]));
        s0->v340[0] = f20;
        func_01B06338(a0p);
    }

    p0[1] = D_01B008E8;
    msg[0] = s0->sub190;
    msg[2] = s0->sub350;
    msg[3] = s0->sub320;
    msg[4] = s7;
    p0[5] = (void *)1;
    func_01B06338(p0);

    s0->state = 0;
    s0->w1C = t0;
    s0->w24 = (1 - s6) * 10;
    s0->timer = (1 - s6) * 11 + 10;
    s0->f28 = s7->f24 - *(float *)(a1 + 0xD4);
}
