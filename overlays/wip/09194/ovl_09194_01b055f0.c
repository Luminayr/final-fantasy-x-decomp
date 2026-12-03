#include "common.h"

typedef struct {
    u8 pad00[0x400];
    u8 x400[0x18];   /* 0x400 */
    u8 x418[0x18];   /* 0x418 */
    u8 x430[0x110];  /* 0x430 */
    u8 x540[0x2440]; /* 0x540 */
    u8 x2980[0x20];  /* 0x2980 */
    float f29A0[4];  /* 0x29A0 */
    u8 x29B0[0x30];  /* 0x29B0 */
    u8 x29E0[0x2A0]; /* 0x29E0 */
    s32 drot[3];     /* 0x2C80 */
    s32 w2C8C;       /* 0x2C8C */
    s32 w2C90;       /* 0x2C90 */
    s32 w2C94;       /* 0x2C94 */
    s32 w2C98;       /* 0x2C98 */
    float f2C9C;     /* 0x2C9C */
    s32 w2CA0;       /* 0x2CA0 */
} Obj55F0;

typedef struct {
    void *p0;
    void *p4;
    void *p8;
} MsgA;

typedef struct {
    void *p0;
    void *p4;
    void *p8;
    void *pC;
    void *p10;
    void *p14;
} Msg12740;

typedef struct {
    void *p0;
    void *p4;
    void *p8;
    u16 hC;
    u16 hE;
    void *p10;
    void *p14;
    void *p18;
    void *p1C;
} MsgAD28;

typedef struct {
    void *p0;
    void *p4;
    void *p8;
    void *pC;
    void *p10;
    void *p14;
    void *p18;
    s32 w1C;
} MsgA078;

typedef union {
    MsgA a;
    struct {
        u8 pad[0x10];
        Msg12740 m;
    } m30;
    MsgAD28 ad28;
    MsgA078 a078;
} MsgU55F0;

typedef struct {
    u8 pad00[0x20];
    MsgU55F0 u;
} Frame55F0;

extern void *D_01B00668;
extern u8 D_01B00830[];
extern void *D_01B00A40;
extern u8 D_01B00A60[];
extern u8 D_01B00A78[];
extern u8 D_01B00AB8[];
extern u8 D_01B00FD0[];
extern u8 D_01B011B0[];
extern s32 D_01B011E0;
extern u8 D_01B01380[];

extern s32 func_001ACEA0(void);
extern void *func_002B49A0(void *, s32, s32);
extern void func_002DD0B0(void *, void *);

extern void func_01B05008(void *);
extern void func_01B05460(void *);
extern void func_01B0A078(void *);
extern void func_01B0AD28(void *);
extern void func_01B10348(void *);
extern void func_01B10EB0(void *);
extern void func_01B12740(void *);
extern void func_01B166C8(void *);
extern void func_01B16AD0(void *);

void func_01B055F0(Obj55F0 *s1, void *a1)
{
    Frame55F0 f;
    MsgU55F0 *p = &f.u;
    register s32 flag1 __asm__("$21") = 1;
    s32 flag;
    register void *p29e0 __asm__("$20") = s1->x29E0;
    register void *p830 __asm__("$22");
    void *p9;
    void *p4;

    f.u.a.p0 = s1->x400;
    p->a.p4 = (void *)func_01B05008;
    f.u.a.p8 = s1;
    func_01B166C8(p);
    f.u.a.p0 = D_01B00A60;
    f.u.a.p4 = s1->x400;
    func_01B16AD0(p);

    s1->w2C8C = flag1;

    f.u.a.p0 = s1->x418;
    p->a.p4 = (void *)func_01B05460;
    f.u.a.p8 = s1;
    func_01B166C8(p);
    f.u.a.p0 = D_01B00A60;
    f.u.a.p4 = s1->x418;
    flag = flag1;
    func_01B16AD0(p);

    s1->w2C90 = 0;

    f.u.a.p0 = s1->x2980;
    p->a.p4 = D_01B00A78;
    func_01B10348(p);

    s1->f29A0[3] = 1.0f;
    s1->f29A0[0] = 1.0f;
    s1->f29A0[1] = 1.0f;
    s1->f29A0[2] = 1.0f;

    f.u.a.p0 = s1->x29B0;
    p->a.p4 = D_01B00A78;
    func_01B10EB0(p);

    {
        Msg12740 *m = &f.u.m30.m;
        p830 = D_01B00830;
        f.u.m30.m.p0 = p29e0;
        m->p4 = D_01B00A78;
        m->p8 = p830;
        m->pC = D_01B011B0;
        f.u.m30.m.p10 = s1->x29B0;
        f.u.m30.m.p14 = s1->x2980;
        func_01B12740(m);
    }

    f.u.ad28.p0 = s1->x430;
    p->ad28.p4 = D_01B00A78;
    f.u.ad28.p8 = s1;
    f.u.ad28.hC = 0x40;
    f.u.ad28.hE = 0x10;
    f.u.ad28.p10 = p29e0;
    f.u.ad28.p14 = a1;
    p->ad28.p18 = D_01B01380;
    f.u.ad28.p1C = D_01B00A40;
    func_01B0AD28(p);

    func_002DD0B0(D_01B011B0 + 0x20, D_01B00FD0);

    if (D_01B011E0 != 1) {
        flag = 0;
    }

    p9 = func_002B49A0(D_01B00668, 9, 0);
    p4 = func_002B49A0(D_01B00668, 4, 0);

    f.u.a078.p0 = s1->x540;
    p->a078.p4 = D_01B00AB8;
    p->a078.p8 = p830;
    f.u.a078.pC = s1->x430;
    f.u.a078.p10 = a1;
    f.u.a078.p14 = p9;
    f.u.a078.p18 = p4;
    f.u.a078.w1C = flag;
    func_01B0A078(p);

    s1->drot[0] = ((func_001ACEA0() % 20) << 14) / 90;
    s1->drot[1] = ((func_001ACEA0() % 20) << 14) / 90;
    s1->drot[2] = ((func_001ACEA0() % 20) << 14) / 90;
    s1->w2CA0 = 0;
    s1->f2C9C = 1.6f;
    s1->w2C98 = 0;
}
