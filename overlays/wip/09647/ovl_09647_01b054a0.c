/* PAL 0x01B054A0, WIP (~138 diff lines). Effect instance setup. Logic complete; constant 1 is not kept in s5 / flag spill slot, sub418 gets a register instead of being spilled, 20 is CSEd into s4. */
#include "common.h"

typedef struct {
    u8 pad0000[0x400];
    u8 sub400[0x18];  /* 0x400 */
    u8 sub418[0x18];  /* 0x418 */
    u8 sub430[0x110]; /* 0x430 */
    u8 sub540[0x2440]; /* 0x540 */
    u8 sub2980[0x20]; /* 0x2980 */
    float v29A0[4];   /* 0x29A0 */
    u8 sub29B0[0x30]; /* 0x29B0 */
    u8 sub29E0[0x150]; /* 0x29E0 */
    s32 w2B30;        /* 0x2B30 */
    s32 w2B34;        /* 0x2B34 */
    s32 w2B38;        /* 0x2B38 */
    s32 w2B3C;        /* 0x2B3C */
    s32 w2B40;        /* 0x2B40 */
    u8 pad2B44[4];
    s32 w2B48;        /* 0x2B48 */
    float f2B4C;      /* 0x2B4C */
    s32 w2B50;        /* 0x2B50 */
} Obj54A0;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    union {
        void *p;
        struct {
            u16 h0;
            u16 h2;
        } h;
    } u0C;
    void *p10;
    void *p14;
    void *p18;
    void *p1C;
} Msg54A0;

extern u8 D_01B04EB8[];
extern u8 D_01B05310[];
extern u8 D_01B00A60[];
extern u8 D_01B00A78[];
extern u8 D_01B00AB8[];
extern u8 D_01B00830[];
extern u8 D_01B011B0[];
extern u8 D_01B01380[];
extern u8 D_01B00FD0[];
extern void *D_01B00A40;
extern s32 D_01B00668;
extern s32 D_01B011E0;

extern void func_01B15FB8(void *);
extern void func_01B163C0(void *);
extern void func_01B0FC38(void *);
extern void func_01B107A0(void *);
extern void func_01B12030(void *);
extern void func_01B0A618(void *);
extern void func_01B09968(void *);
extern void func_002DD0B0(void *, void *);
extern void *func_002B49A0(s32, s32, s32);
extern s32 func_001ACEA0(void);

void func_01B054A0(Obj54A0 *s1, void *a1)
{
    void *unused[8];
    union {
        Msg54A0 m;
        struct {
            void *pad[4];
            void *w[6];
        } b;
    } u;
    Msg54A0 *p;
    void **q;
    s32 one;
    s32 flag;
    register u8 *sub29e0 __asm__("$20");
    register u8 *p830 __asm__("$22");
    void *r9;
    void *r4;

    p = &u.m;
    one = 1;
    __asm__("" : "+r"(one));
    u.m.p00 = s1->sub400;
    p->p04 = D_01B04EB8;
    u.m.p08 = s1;
    sub29e0 = s1->sub29E0;
    func_01B15FB8(p);
    u.m.p00 = D_01B00A60;
    u.m.p04 = s1->sub400;
    func_01B163C0(p);
    s1->w2B3C = one;

    u.m.p00 = s1->sub418;
    p->p04 = D_01B05310;
    u.m.p08 = s1;
    func_01B15FB8(p);
    flag = one;
    u.m.p00 = D_01B00A60;
    u.m.p04 = s1->sub418;
    func_01B163C0(p);
    s1->w2B40 = 0;

    u.m.p00 = s1->sub2980;
    p->p04 = D_01B00A78;
    func_01B0FC38(p);

    u.m.p00 = s1->sub29B0;
    p->p04 = D_01B00A78;
    s1->v29A0[3] = 1.0f;
    s1->v29A0[0] = 1.0f;
    s1->v29A0[1] = 1.0f;
    s1->v29A0[2] = 1.0f;
    func_01B107A0(p);

    q = u.b.w;
    u.b.w[0] = sub29e0;
    q[3] = D_01B011B0;
    u.b.w[4] = s1->sub29B0;
    u.b.w[5] = s1->sub2980;
    q[1] = D_01B00A78;
    p830 = D_01B00830;
    q[2] = p830;
    func_01B12030(q);

    p->p04 = D_01B00A78;
    u.m.u0C.h.h0 = 64;
    u.m.p10 = sub29e0;
    u.m.u0C.h.h2 = 16;
    p->p18 = D_01B01380;
    u.m.p08 = s1;
    u.m.p1C = D_01B00A40;
    u.m.p00 = s1->sub430;
    u.m.p14 = a1;
    func_01B0A618(p);

    func_002DD0B0(D_01B011B0 + 0x20, D_01B00FD0);

    if (D_01B011E0 != 1) {
        flag = 0;
    }
    r9 = func_002B49A0(D_01B00668, 9, 0);
    r4 = func_002B49A0(D_01B00668, 4, 0);
    p->p08 = p830;
    u.m.p00 = s1->sub540;
    p->p04 = D_01B00AB8;
    u.m.p18 = r4;
    u.m.u0C.p = s1->sub430;
    u.m.p1C = (void *)flag;
    u.m.p14 = r9;
    u.m.p10 = a1;
    func_01B09968(p);

    s1->w2B30 = ((func_001ACEA0() % 20) << 14) / 90;
    s1->w2B34 = ((func_001ACEA0() % 20) << 14) / 90;
    s1->w2B38 = ((func_001ACEA0() % 20) << 14) / 90;
    s1->w2B48 = 0;
    s1->f2B4C = 1.6f;
    s1->w2B50 = 0;
}
