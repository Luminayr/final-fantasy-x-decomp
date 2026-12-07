/* PAL 0x01B05698 (2344 B): effect script state machine (states 0/10/11/50/10000). */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1c[0xc];
    float f28;
    float f2C;
    s32 w30;
    s32 w34;
    s32 idx;
} Work;

typedef struct {
    void *self;
    Work *work;
} Task;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
} Obj30;

typedef struct {
    u8 pad00[0x20];
    float v20[2];
    s32 w28;
    u8 pad2C[4];
} ObjDB;

typedef struct {
    u8 pad00[0x34];
    float f34;
    float f38;
    float f3C;
} Obj40;

typedef struct {
    u8 pad00[0x14C];
    s8 b14C;
    u8 pad14D[3];
} Obj150;

typedef struct {
    u8 pad00[0x100];
} Obj100;

typedef struct {
    u8 pad00[0x30];
    float v30[4];
} ObjBF0;

typedef union {
    void *p;
    s32 i;
    float f;
} Word;

extern void *D_01B00690;
extern void *D_01B00690_1;
extern s32 D_01B00698[];
extern s32 D_01B00698_1[];
extern s32 D_01B006A8;
extern u8 D_01B007D0[];
extern u8 D_01B00830[];
extern u8 D_01B00860[];
extern u8 D_01B00A88[];
extern u8 D_01B00A88_0[];
extern u8 D_01B00A88_1[];
extern u8 D_01B00A88_2[];
extern u8 D_01B00A88_3[];
extern u8 D_01B00AA8[];
extern u8 D_01B02C00[];
extern u8 D_01B02C00_1[];
extern u8 D_01B02CA0[];
extern Obj30 D_01B02EE0[2];
extern Obj30 D_01B02F40[2][4];
extern Obj30 D_01B02F70_b[];
extern Obj30 D_01B03000_0;
extern Obj30 D_01B03000_1;
extern Obj30 D_01B03000_2;
extern ObjDB D_01B03220[2];
extern ObjDB D_01B03250_0;
extern ObjDB D_01B03250_1;
extern ObjDB D_01B03250_2;
extern Obj150 D_01B03520[2][4];
extern Obj150 D_01B03670_b[];
extern Obj150 D_01B03A60_0;
extern Obj150 D_01B03A60_1;
extern Obj150 D_01B03FA0;
extern Obj100 D_01B042F0[2][4];
extern Obj100 D_01B043F0_b[];
extern Obj100 D_01B046F0;
extern Obj100 D_01B04AF0;
extern Obj100 D_01B04AF0_b;
extern ObjBF0 D_01B04BF0;
extern ObjBF0 D_01B04BF0_1;
extern Obj40 D_01B04C40[2][4];
extern Obj40 D_01B04C40_if;
extern Obj40 D_01B04C40_10a;
extern Obj40 D_01B04C40_b[];
extern Obj40 D_01B04D40_0;
extern Obj40 D_01B04D40_1;
extern Obj40 D_01B04D40_2;
extern u8 D_01B04E78[];
extern u8 D_01B13B30[];
extern s32 D_01B13B5C;
extern s32 D_01B13B5C_1;

extern void func_01B0CFA0(void *);
extern void func_01B0DB08(void *);
extern void func_01B094D8(void *);
extern void func_01B07FB0(void *);
extern void func_01B0E7C0(void *);
extern void func_01B11798(void *);
extern void func_01B09270(void *);
extern void func_01B10F28(void *);
extern void func_01B10EF0(void *);
extern void func_01B118F0(void *);
extern void func_01B117E8(void *);
extern void func_01B127F0(void *);
extern void func_0014D3F0(s32, s32, void *);
extern void func_001C5E90(s32, s32, s32);
extern void *op_oef2_a_get(void *, s32, s32);
extern void func_002DCEC8(void *, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DD020(void *, void *, void *);

void func_01B05698(Task *task)
{
    Word a[12];
    void *t0;
    void *t1;
    void *t2;
    Work *work;

    work = task->work;

again:
    switch (work->state) {
    case 0:
    {
        register Obj30 *p2f40 __asm__("$16");
        register ObjDB *p3220 __asm__("$17");
        register void *pA88 __asm__("$18");
        register Obj40 *p4c40 __asm__("$19");
        register Obj150 *p3520 __asm__("$20");
        register void *p860 __asm__("$21");
        register void *pAA8 __asm__("$16");
        register void *p3b30 __asm__("$19");
        register float f20 __asm__("$f20");
        register float f21 __asm__("$f21");
        register float f22 __asm__("$f22");

        p2f40 = (Obj30 *)0x01B00000;
        __asm__("" : "+r"(p2f40));
        pA88 = (void *)0x01B00000;
        __asm__("" : "+r"(pA88));
        __asm__ volatile("");
        pA88 = (u8 *)pA88 + 0x0A88;
        __asm__("" : "+r"(pA88));
        __asm__ volatile("");
        p2f40 = (Obj30 *)((u8 *)p2f40 + 0x2F40);
        __asm__("" : "+r"(p2f40));
        __asm__ volatile("");
        {
            register u8 *v0 __asm__("$2") = (u8 *)0x01B00000;
            __asm__("" : "+r"(v0));
            __asm__ volatile("");
            p3520 = (Obj150 *)0x01B00000;
            __asm__("" : "+r"(p3520));
            __asm__ volatile("");
            p3220 = (ObjDB *)0x01B00000;
            __asm__("" : "+r"(p3220));
            __asm__ volatile("");
            f20 = 1.0f;
            __asm__("" : "+f"(f20));
            __asm__ volatile("");
            p3220 = (ObjDB *)((u8 *)p3220 + 0x3220);
            __asm__("" : "+r"(p3220));
            __asm__ volatile("");
            p4c40 = (Obj40 *)(v0 + 0x4C40);
            __asm__("" : "+r"(p4c40));
            __asm__ volatile("");
            p3520 = (Obj150 *)((u8 *)p3520 + 0x3520);
            __asm__("" : "+r"(p3520));
            __asm__ volatile("");
        }
        f21 = 0.12f;
        __asm__("" : "+f"(f21));
        __asm__ volatile("");
        a[0].p = p2f40;
        __asm__ volatile("");
        {
            register Word *a0 __asm__("$4") = a;
            __asm__("" : "+r"(a0));
            __asm__ volatile("");
            a[1].p = pA88;
            func_01B0CFA0(a0);
            __asm__ volatile("");
        }
        f22 = 0.8f;
        __asm__("" : "+f"(f22));
        __asm__ volatile("");
        p2f40->f20 = f20;
        p2f40->f24 = f20;
        p2f40->f28 = f20;
        p2f40->f2C = f21;
        a[0].p = p3220;
        a[1].p = pA88;
        func_01B0DB08(a);
        {
            register void *v1 __asm__("$3") = D_01B02C00;
            register void *v0 __asm__("$2") = p3220->v20;
            __asm__("" : "+r"(v1), "+r"(v0));
            a[1].p = v0;
            __asm__ volatile("");
            a[0].p = v1;
            __asm__ volatile("");
            func_01B094D8(a);
        }
        __asm__ volatile("");
        {
            register s32 c1000 __asm__("$2");
            register void *p4bf0 __asm__("$5");
            a[0].p = p4c40;
            __asm__ volatile("");
            c1000 = 0x1000;
            __asm__("" : "+r"(c1000));
            __asm__ volatile("");
            p4bf0 = &D_01B04BF0;
            p3220->w28 = c1000;
            __asm__("" : "+r"(p4bf0));
            __asm__ volatile("");
            {
                register Word *a0 __asm__("$4") = a;
                __asm__("" : "+r"(a0));
                a[1].p = pA88;
                __asm__ volatile("");
                a[2].p = p4bf0;
                func_01B07FB0(a0);
            }
        }
        {
            register float f065 __asm__("$f0") = 0.065f;
            register Word *q __asm__("$2");
            __asm__("" : "+f"(f065));
            __asm__ volatile("");
            p860 = (void *)0x01B00000;
            __asm__("" : "+r"(p860));
            __asm__ volatile("");
            a[4].p = p3520;
            __asm__ volatile("");
            q = &a[4];
            __asm__("" : "+r"(q));
            __asm__ volatile("");
            p860 = (u8 *)p860 + 0x0860;
            __asm__("" : "+r"(p860));
            __asm__ volatile("");
            p4c40->f38 = f065;
            __asm__ volatile("");
            p4c40->f3C = f22;
            __asm__ volatile("");
            {
                register Word *a0 __asm__("$4") = q;
                __asm__("" : "+r"(a0));
                __asm__ volatile("");
                q[1].p = pA88;
                __asm__ volatile("");
                q[2].p = p860;
                __asm__ volatile("");
                a[7].p = p4c40;
                __asm__ volatile("");
                a[8].p = p3220;
                __asm__ volatile("");
                a[9].p = p2f40;
                func_01B0E7C0(a0);
            }
        }
        {
            register u8 *a2 __asm__("$6") = (u8 *)0x01B10000;
            register s32 v3b5c __asm__("$2");
            register s32 one __asm__("$3");
            register void *p42f0 __asm__("$2");
            __asm__("" : "+r"(a2));
            __asm__ volatile("");
            pAA8 = (void *)0x01B00000;
            __asm__("" : "+r"(pAA8));
            __asm__ volatile("");
            v3b5c = *(s32 *)(a2 + 0x3B5C);
            __asm__("" : "+r"(v3b5c));
            __asm__ volatile("");
            p3b30 = (void *)0x01B10000;
            __asm__("" : "+r"(p3b30));
            __asm__ volatile("");
            pAA8 = (u8 *)pAA8 + 0x0AA8;
            __asm__("" : "+r"(pAA8));
            __asm__ volatile("");
            p3b30 = (u8 *)p3b30 + 0x3B30;
            __asm__("" : "+r"(p3b30));
            __asm__ volatile("");
            a[3].i = v3b5c;
            __asm__ volatile("");
            one = 1;
            __asm__("" : "+r"(one));
            __asm__ volatile("");
            p42f0 = &D_01B042F0[0][0];
            p3520->b14C = 0;
            __asm__("" : "+r"(p42f0));
            __asm__ volatile("");
            {
                register Word *a0 __asm__("$4") = a;
                __asm__("" : "+r"(a0));
                __asm__ volatile("");
                a[0].p = p42f0;
                __asm__ volatile("");
                a[1].p = pAA8;
                __asm__ volatile("");
                a[2].p = p3520;
                __asm__ volatile("");
                a[4].p = p3b30;
                __asm__ volatile("");
                a[5].i = one;
                func_01B11798(a0);
            }
        }
        {
            register void *p3000 __asm__("$4") = &D_01B03000_0;
            a[1].p = pA88;
            __asm__("" : "+r"(p3000));
            a[0].p = p3000;
            func_01B0CFA0(a);
        }
        {
            register float fm1 __asm__("$f0") = -1.0f;
            register Obj30 *p3000 __asm__("$5");
            register void *p3250 __asm__("$6");
            __asm__("" : "+f"(fm1));
            __asm__ volatile("");
            p3000 = &D_01B03000_1;
            __asm__("" : "+r"(p3000));
            __asm__ volatile("");
            p3250 = &D_01B03250_0;
            p3000->f2C = f21;
            __asm__("" : "+r"(p3250));
            __asm__ volatile("");
            p3000->f20 = fm1;
            __asm__ volatile("");
            {
                register Word *a0 __asm__("$4") = a;
                __asm__("" : "+r"(a0));
                __asm__ volatile("");
                p3000->f24 = f20;
                __asm__ volatile("");
                p3000->f28 = f20;
                __asm__ volatile("");
                a[0].p = p3250;
                __asm__ volatile("");
                a[1].p = pA88;
                func_01B0DB08(a0);
            }
        }
        a[1].p = p3220[1].v20;
        a[0].p = D_01B02C00_1;
        func_01B094D8(a);
        {
            register void *p4bf0 __asm__("$3") = &D_01B04BF0_1;
            register ObjDB *p3250 __asm__("$4") = (ObjDB *)0x01B00000;
            register s32 cm1000 __asm__("$2");
            register void *p4d40 __asm__("$5");
            __asm__("" : "+r"(p4bf0), "+r"(p3250));
            __asm__ volatile("");
            cm1000 = -0x1000;
            __asm__("" : "+r"(cm1000));
            __asm__ volatile("");
            a[2].p = p4bf0;
            __asm__ volatile("");
            p3250 = (ObjDB *)((u8 *)p3250 + 0x3250);
            __asm__("" : "+r"(p3250));
            __asm__ volatile("");
            p4d40 = &D_01B04D40_0;
            p3250->w28 = cm1000;
            __asm__("" : "+r"(p4d40));
            __asm__ volatile("");
            {
                register Word *a0 __asm__("$4") = a;
                __asm__("" : "+r"(a0));
                __asm__ volatile("");
                a[0].p = p4d40;
                __asm__ volatile("");
                a[1].p = pA88;
                func_01B07FB0(a0);
            }
        }
        {
            register float fm065 __asm__("$f0") = -0.065f;
            register Obj40 *p4d40 __asm__("$6");
            register void *p3250 __asm__("$2");
            register void *p3000 __asm__("$3");
            register void *p3a60 __asm__("$5");
            __asm__("" : "+f"(fm065));
            __asm__ volatile("");
            p4d40 = &D_01B04D40_1;
            __asm__("" : "+r"(p4d40));
            __asm__ volatile("");
            p3250 = (void *)0x01B00000;
            __asm__("" : "+r"(p3250));
            __asm__ volatile("");
            p3000 = (void *)0x01B00000;
            __asm__("" : "+r"(p3000));
            __asm__ volatile("");
            p3a60 = (void *)0x01B00000;
            __asm__("" : "+r"(p3a60));
            __asm__ volatile("");
            p4d40->f3C = f22;
            __asm__ volatile("");
            p3250 = (u8 *)p3250 + 0x3250;
            __asm__("" : "+r"(p3250));
            __asm__ volatile("");
            p4d40->f38 = fm065;
            __asm__ volatile("");
            p3000 = (u8 *)p3000 + 0x3000;
            __asm__("" : "+r"(p3000));
            __asm__ volatile("");
            p3a60 = (u8 *)p3a60 + 0x3A60;
            __asm__("" : "+r"(p3a60));
            __asm__ volatile("");
            {
                register Word *a0 __asm__("$4") = a;
                __asm__("" : "+r"(a0));
                __asm__ volatile("");
                a[1].p = pA88;
                __asm__ volatile("");
                a[2].p = p860;
                __asm__ volatile("");
                a[3].p = p4d40;
                __asm__ volatile("");
                a[4].p = p3250;
                __asm__ volatile("");
                a[5].p = p3000;
                __asm__ volatile("");
                a[0].p = p3a60;
                func_01B0E7C0(a0);
            }
        }
        {
            register u8 *a2 __asm__("$6") = (u8 *)0x01B10000;
            register void *p46f0 __asm__("$3");
            register s32 v3b5c __asm__("$2");
            register Obj150 *p3a60 __asm__("$5");
            register s32 one __asm__("$6");
            __asm__("" : "+r"(a2));
            __asm__ volatile("");
            p46f0 = (void *)0x01B00000;
            __asm__("" : "+r"(p46f0));
            __asm__ volatile("");
            v3b5c = *(s32 *)(a2 + 0x3B5C);
            __asm__("" : "+r"(v3b5c));
            __asm__ volatile("");
            p3a60 = &D_01B03A60_1;
            __asm__("" : "+r"(p3a60));
            __asm__ volatile("");
            p46f0 = (u8 *)p46f0 + 0x46F0;
            __asm__("" : "+r"(p46f0));
            __asm__ volatile("");
            one = 1;
            __asm__("" : "+r"(one));
            __asm__ volatile("");
            a[0].p = p46f0;
            __asm__ volatile("");
            a[1].p = pAA8;
            __asm__ volatile("");
            {
                register Word *a0 __asm__("$4") = a;
                __asm__("" : "+r"(a0));
                __asm__ volatile("");
                a[2].p = p3a60;
                __asm__ volatile("");
                a[3].i = v3b5c;
                __asm__ volatile("");
                a[4].p = p3b30;
                __asm__ volatile("");
                a[5].i = one;
                __asm__ volatile("");
                p3a60->b14C = 0;
                func_01B11798(a0);
            }
        }
        work->f2C = f20;
        work->state = 10;
        work->idx = 0;
    }
        /* fall through */
    case 10:
    {
        register Obj40 *p4c40_if __asm__("$2") = (Obj40 *)0x01B00000;
        register float f2 __asm__("$f2");
        register float f3 __asm__("$f3");
        register float f1 __asm__("$f1");
        register float f0 __asm__("$f0");
        __asm__("" : "+r"(p4c40_if));
        __asm__ volatile("");
        f2 = work->f28;
        __asm__("" : "+f"(f2));
        __asm__ volatile("");
        p4c40_if = (Obj40 *)((u8 *)p4c40_if + 0x4C40);
        __asm__("" : "+r"(p4c40_if));
        __asm__ volatile("");
        f3 = work->f2C;
        __asm__("" : "+f"(f3));
        __asm__ volatile("");
        f1 = p4c40_if->f34;
        __asm__("" : "+f"(f1));
        __asm__ volatile("");
        f0 = 0.05f;
        __asm__("" : "+f"(f0));
        __asm__ volatile("");
        f1 = f1 - f2;
        __asm__("" : "+f"(f1));
        __asm__ volatile("");
        f0 = f3 * f0;
        __asm__("" : "+f"(f0));
        if (f0 <= f1) {
            register void *pA88 __asm__("$20");
            register void *pAA8 __asm__("$18");
            register void *p3b30 __asm__("$21");
            register s32 c48 __asm__("$19");
            register float f20 __asm__("$f20");
            register float f21 __asm__("$f21");

            {
                register Obj40 *p4c40_0 __asm__("$5");
                register s32 idx __asm__("$17");
                register s32 c336 __asm__("$3");
                register s32 idx48 __asm__("$16");
                register s32 idx336 __asm__("$4");
                register s32 idx64 __asm__("$18");
                register Obj40 *o40 __asm__("$18");
                register Obj30 *o30 __asm__("$16");
                register Obj150 *oE7 __asm__("$22");
                register Obj100 *o100 __asm__("$17");
                register ObjDB *p3220 __asm__("$21");
                register float f0b __asm__("$f0");
                register u8 *v0 __asm__("$2");
                register u8 *a2 __asm__("$6");
                register u8 *v1 __asm__("$3");

                p4c40_0 = (Obj40 *)0x01B00000;
                __asm__("" : "+r"(p4c40_0));
                __asm__ volatile("");
                f0b = 0.9f;
                __asm__("" : "+f"(f0b));
                __asm__ volatile("");
                idx = work->idx;
                __asm__("" : "+r"(idx));
                __asm__ volatile("");
                p4c40_0 = (Obj40 *)((u8 *)p4c40_0 + 0x4C40);
                __asm__("" : "+r"(p4c40_0));
                __asm__ volatile("");
                f0b = f3 * f0b;
                __asm__("" : "+f"(f0b));
                __asm__ volatile("");
                c48 = 48;
                __asm__("" : "+r"(c48));
                __asm__ volatile("");
                c336 = 336;
                __asm__("" : "+r"(c336));
                __asm__ volatile("");
                idx48 = idx * c48;
                __asm__("" : "+r"(idx48));
                idx336 = idx * c336;
                __asm__("" : "+r"(idx336) : "r"(idx48));
                __asm__ volatile("");
                idx64 = idx << 6;
                __asm__("" : "+r"(idx64));
                __asm__ volatile("");
                work->f2C = f0b;
                __asm__ volatile("");
                v0 = (u8 *)(p4c40_0 + 1);
                __asm__("" : "+r"(v0));
                __asm__ volatile("");
                o40 = (Obj40 *)(idx64 + (u32)v0);
                __asm__("" : "+r"(o40));
                __asm__ volatile("");
                a2 = (u8 *)0x01B00000;
                __asm__("" : "+r"(a2));
                __asm__ volatile("");
                f0b = p4c40_0->f34;
                __asm__("" : "+f"(f0b));
                __asm__ volatile("");
                v0 = (u8 *)0x01B00000;
                __asm__("" : "+r"(v0));
                __asm__ volatile("");
                a2 = a2 + 0x2F70;
                __asm__("" : "+r"(a2));
                __asm__ volatile("");
                v0 = v0 + 0x3670;
                __asm__("" : "+r"(v0));
                __asm__ volatile("");
                pA88 = (void *)0x01B00000;
                __asm__("" : "+r"(pA88));
                __asm__ volatile("");
                v1 = (u8 *)0x01B00000;
                __asm__("" : "+r"(v1));
                __asm__ volatile("");
                o30 = (Obj30 *)(idx48 + (u32)a2);
                __asm__("" : "+r"(o30));
                __asm__ volatile("");
                pA88 = (u8 *)pA88 + 0x0A88;
                __asm__("" : "+r"(pA88));
                __asm__ volatile("");
                oE7 = (Obj150 *)(idx336 + (u32)v0);
                __asm__("" : "+r"(oE7));
                __asm__ volatile("");
                work->f28 = f0b;
                __asm__ volatile("");
                idx = idx << 8;
                __asm__("" : "+r"(idx));
                __asm__ volatile("");
                v1 = v1 + 0x43F0;
                __asm__("" : "+r"(v1));
                __asm__ volatile("");
                p3220 = (ObjDB *)0x01B00000;
                __asm__("" : "+r"(p3220));
                __asm__ volatile("");
                f20 = 1.0f;
                __asm__("" : "+f"(f20));
                __asm__ volatile("");
                p3220 = (ObjDB *)((u8 *)p3220 + 0x3220);
                __asm__("" : "+r"(p3220));
                __asm__ volatile("");
                o100 = (Obj100 *)(idx + (u32)v1);
                __asm__("" : "+r"(o100));
                __asm__ volatile("");
                a[0].p = o30;
                __asm__ volatile("");
                {
                    register Word *a0 __asm__("$4") = a;
                    __asm__("" : "+r"(a0));
                    __asm__ volatile("");
                    a[1].p = pA88;
                    func_01B0CFA0(a0);
                    __asm__ volatile("");
                }
                f21 = 0.12f;
                __asm__("" : "+f"(f21));
                __asm__ volatile("");
                o30->f20 = f20;
                __asm__ volatile("");
                {
                    register void *p4bf0 __asm__("$5") = (void *)0x01B00000;
                    __asm__("" : "+r"(p4bf0));
                    __asm__ volatile("");
                    o30->f24 = f20;
                    __asm__ volatile("");
                    p4bf0 = (u8 *)p4bf0 + 0x4BF0;
                    __asm__("" : "+r"(p4bf0));
                    __asm__ volatile("");
                    o30->f28 = f20;
                    __asm__ volatile("");
                    {
                        register Word *a0 __asm__("$4") = a;
                        __asm__("" : "+r"(a0));
                        __asm__ volatile("");
                        a[0].p = o40;
                        __asm__ volatile("");
                        f0b = work->f2C;
                        __asm__("" : "+f"(f0b));
                        __asm__ volatile("");
                        a[1].p = pA88;
                        __asm__ volatile("");
                        f0b = f0b * f21;
                        __asm__("" : "+f"(f0b));
                        __asm__ volatile("");
                        a[2].p = p4bf0;
                        __asm__ volatile("");
                        o30->f2C = f0b;
                        func_01B07FB0(a0);
                        __asm__ volatile("");
                    }
                }
                {
                    register Obj40 *p4c40 __asm__("$6") = (Obj40 *)0x01B00000;
                    register void *p860 __asm__("$2") = (void *)0x01B00000;
                    __asm__("" : "+r"(p4c40));
                    __asm__ volatile("");
                    __asm__("" : "+r"(p860));
                    __asm__ volatile("");
                    p4c40 = (Obj40 *)((u8 *)p4c40 + 0x4C40);
                    __asm__("" : "+r"(p4c40));
                    __asm__ volatile("");
                    p860 = (u8 *)p860 + 0x0860;
                    __asm__("" : "+r"(p860));
                    __asm__ volatile("");
                    f0b = p4c40->f38;
                    __asm__("" : "+f"(f0b));
                    __asm__ volatile("");
                    {
                        register Word *a0 __asm__("$4") = a;
                        __asm__("" : "+r"(a0));
                        __asm__ volatile("");
                        a[3].p = o40;
                        __asm__ volatile("");
                        o40->f38 = f0b;
                        __asm__ volatile("");
                        a[5].p = o30;
                        __asm__ volatile("");
                        f0b = p4c40->f3C;
                        __asm__("" : "+f"(f0b));
                        __asm__ volatile("");
                        a[0].p = oE7;
                        __asm__ volatile("");
                        o40->f3C = f0b;
                        __asm__ volatile("");
                        a[4].p = p3220;
                        __asm__ volatile("");
                        a[1].p = pA88;
                        __asm__ volatile("");
                        a[2].p = p860;
                        func_01B0E7C0(a0);
                        __asm__ volatile("");
                    }
                }
                {
                    register u8 *a0_tab __asm__("$4");
                    register u8 *v1_hi __asm__("$3");
                    register s32 v0_i __asm__("$2");
                    register s32 a1_v __asm__("$5");
                    register s32 v1_v __asm__("$3");
                    oE7->b14C = 0;
                    __asm__ volatile("");
                    a0_tab = (u8 *)0x01B00000;
                    __asm__("" : "+r"(a0_tab));
                    __asm__ volatile("");
                    v1_hi = (u8 *)0x01B10000;
                    __asm__("" : "+r"(v1_hi));
                    __asm__ volatile("");
                    a0_tab = a0_tab + 0x0698;
                    __asm__("" : "+r"(a0_tab));
                    __asm__ volatile("");
                    v0_i = work->idx;
                    __asm__("" : "+r"(v0_i));
                    __asm__ volatile("");
                    pAA8 = (void *)0x01B00000;
                    __asm__("" : "+r"(pAA8));
                    __asm__ volatile("");
                    a[0].p = o100;
                    __asm__ volatile("");
                    p3b30 = (void *)0x01B10000;
                    __asm__("" : "+r"(p3b30));
                    __asm__ volatile("");
                    v0_i = v0_i << 2;
                    __asm__("" : "+r"(v0_i));
                    __asm__ volatile("");
                    a1_v = *(s32 *)(v1_hi + 0x3B5C);
                    __asm__("" : "+r"(a1_v));
                    __asm__ volatile("");
                    v0_i = v0_i + (u32)a0_tab;
                    __asm__("" : "+r"(v0_i));
                    __asm__ volatile("");
                    pAA8 = (u8 *)pAA8 + 0x0AA8;
                    __asm__("" : "+r"(pAA8));
                    __asm__ volatile("");
                    v1_v = *(s32 *)v0_i;
                    __asm__("" : "+r"(v1_v));
                    __asm__ volatile("");
                    p3b30 = (u8 *)p3b30 + 0x3B30;
                    __asm__("" : "+r"(p3b30));
                    __asm__ volatile("");
                    {
                        register Word *a0 __asm__("$4") = a;
                        __asm__("" : "+r"(a0));
                        __asm__ volatile("");
                        a[2].p = oE7;
                        __asm__ volatile("");
                        a[3].i = a1_v;
                        __asm__ volatile("");
                        a[5].i = v1_v;
                        __asm__ volatile("");
                        a[1].p = pAA8;
                        __asm__ volatile("");
                        a[4].p = p3b30;
                        func_01B11798(a0);
                        __asm__ volatile("");
                    }
                }
            }
            {
                register s32 idx __asm__("$16");
                register Obj40 *o40 __asm__("$17");
                register Obj30 *o30 __asm__("$19");
                Obj150 *oE7;
                register Obj100 *o100 __asm__("$16");
                {
                    s32 idx336;
                    register u8 *a2 __asm__("$6");
                    register u8 *v1 __asm__("$3");
                    register u8 *a1 __asm__("$5");
                    register u8 *v0 __asm__("$2");
                    register u8 *a0 __asm__("$4");
                    register s32 c336 __asm__("$6");
                    register s32 t336 __asm__("$6");
                    register s32 t64 __asm__("$17");
                    register s32 t48 __asm__("$19");

                    a2 = (u8 *)0x01B00000;
                    __asm__("" : "+r"(a2));
                    __asm__ volatile("");
                    idx = work->idx;
                    __asm__("" : "+r"(idx));
                    __asm__ volatile("");
                    a2 = a2 + 0x2F70;
                    __asm__("" : "+r"(a2));
                    __asm__ volatile("");
                    v1 = (u8 *)0x01B00000;
                    __asm__("" : "+r"(v1));
                    __asm__ volatile("");
                    a1 = a2 + 0xC0;
                    __asm__("" : "+r"(a1));
                    __asm__ volatile("");
                    v1 = v1 + 0x4C40;
                    __asm__("" : "+r"(v1));
                    __asm__ volatile("");
                    c336 = 336;
                    __asm__("" : "+r"(c336));
                    __asm__ volatile("");
                    v0 = v1 + 0x140;
                    __asm__("" : "+r"(v0));
                    __asm__ volatile("");
                    MMI_OP3("mult1", t336, idx, c336);
                    __asm__ volatile("");
                    t64 = idx << 6;
                    __asm__("" : "+r"(t64));
                    __asm__ volatile("");
                    a0 = (u8 *)0x01B00000;
                    __asm__("" : "+r"(a0));
                    __asm__ volatile("");
                    o40 = (Obj40 *)(t64 + (u32)v0);
                    __asm__("" : "+r"(o40));
                    __asm__ volatile("");
                    t48 = idx * c48;
                    __asm__("" : "+r"(t48));
                    __asm__ volatile("");
                    a0 = a0 + 0x43F0;
                    __asm__("" : "+r"(a0));
                    __asm__ volatile("");
                    v1 = a0 + 0x400;
                    __asm__("" : "+r"(v1));
                    __asm__ volatile("");
                    idx = idx << 8;
                    __asm__("" : "+r"(idx));
                    __asm__ volatile("");
                    __asm__("" : "+r"(t336));
                    idx336 = t336;
                    __asm__ volatile("" : "+r"(o40), "+r"(t48), "+r"(idx), "+r"(v1), "+r"(a1) : : "$2", "$4", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$22", "$23", "$24", "$25");
                    o100 = (Obj100 *)(idx + (u32)v1);
                    __asm__("" : "+r"(o100));
                    __asm__ volatile("");
                    a2 = (u8 *)0x01B00000;
                    __asm__("" : "+r"(a2));
                    __asm__ volatile("");
                    a[1].p = pA88;
                    __asm__ volatile("");
                    a2 = a2 + 0x3670;
                    __asm__("" : "+r"(a2));
                    __asm__ volatile("");
                    v0 = (u8 *)idx336;
                    __asm__("" : "+r"(v0));
                    __asm__ volatile("");
                    a0 = a2 + 0x540;
                    __asm__("" : "+r"(a0));
                    __asm__ volatile("");
                    o30 = (Obj30 *)(t48 + (u32)a1);
                    __asm__("" : "+r"(o30));
                    __asm__ volatile("");
                    a0 = v0 + (u32)a0;
                    __asm__("" : "+r"(a0));
                    __asm__ volatile("");
                    a[0].p = o30;
                    __asm__ volatile("");
                    oE7 = (Obj150 *)a0;
                    __asm__ volatile("" : : : "$22", "$23");
                    func_01B0CFA0(a);
                    __asm__ volatile("");
                }
                {
                    register float f0b __asm__("$f0") = -1.0f;
                    register void *p4bf0 __asm__("$3");
                    __asm__("" : "+f"(f0b));
                    __asm__ volatile("");
                    p4bf0 = (void *)0x01B00000;
                    __asm__("" : "+r"(p4bf0));
                    __asm__ volatile("");
                    o30->f28 = f20;
                    __asm__ volatile("");
                    p4bf0 = (u8 *)p4bf0 + 0x4BF0;
                    __asm__("" : "+r"(p4bf0));
                    __asm__ volatile("");
                    o30->f20 = f0b;
                    __asm__ volatile("");
                    {
                        register Word *a0 __asm__("$4") = a;
                        __asm__("" : "+r"(a0));
                        __asm__ volatile("");
                        o30->f24 = f20;
                        __asm__ volatile("");
                        a[2].p = p4bf0;
                        __asm__ volatile("");
                        f0b = work->f2C;
                        __asm__("" : "+f"(f0b));
                        __asm__ volatile("");
                        a[0].p = o40;
                        __asm__ volatile("");
                        f0b = f0b * f21;
                        __asm__("" : "+f"(f0b));
                        __asm__ volatile("");
                        a[1].p = pA88;
                        __asm__ volatile("");
                        o30->f2C = f0b;
                        func_01B07FB0(a0);
                        __asm__ volatile("");
                    }
                }
                {
                    register Obj40 *p4d40a __asm__("$4") = (Obj40 *)0x01B00000;
                    register void *p860 __asm__("$5");
                    register Obj40 *p4d40b __asm__("$6");
                    register void *p3250 __asm__("$2");
                    register float f0b __asm__("$f0");
                    __asm__("" : "+r"(p4d40a));
                    __asm__ volatile("");
                    p860 = (void *)0x01B00000;
                    __asm__("" : "+r"(p860));
                    __asm__ volatile("");
                    p4d40a = (Obj40 *)((u8 *)p4d40a + 0x4D40);
                    __asm__("" : "+r"(p4d40a));
                    __asm__ volatile("");
                    p860 = (u8 *)p860 + 0x0860;
                    __asm__("" : "+r"(p860));
                    __asm__ volatile("");
                    f0b = p4d40a->f38;
                    __asm__("" : "+f"(f0b));
                    __asm__ volatile("");
                    p4d40b = (Obj40 *)0x01B00000;
                    __asm__("" : "+r"(p4d40b));
                    __asm__ volatile("");
                    a[1].p = pA88;
                    __asm__ volatile("");
                    p4d40b = (Obj40 *)((u8 *)p4d40b + 0x4D40);
                    __asm__("" : "+r"(p4d40b));
                    __asm__ volatile("");
                    o40->f38 = f0b;
                    __asm__ volatile("");
                    p3250 = (void *)0x01B00000;
                    __asm__("" : "+r"(p3250));
                    __asm__ volatile("");
                    a[2].p = p860;
                    __asm__ volatile("");
                    p3250 = (u8 *)p3250 + 0x3250;
                    __asm__("" : "+r"(p3250));
                    __asm__ volatile("");
                    {
                        register Word *a0 __asm__("$4") = a;
                        register Obj150 *v1_e7 __asm__("$3");
                        __asm__("" : "+r"(a0));
                        __asm__ volatile("");
                        f0b = p4d40b->f3C;
                        __asm__("" : "+f"(f0b));
                        __asm__ volatile("");
                        a[3].p = o40;
                        __asm__ volatile("");
                        o40->f3C = f0b;
                        __asm__ volatile("");
                        a[4].p = p3250;
                        __asm__ volatile("");
                        v1_e7 = oE7;
                        __asm__("" : "+r"(v1_e7));
                        __asm__ volatile("");
                        a[5].p = o30;
                        __asm__ volatile("");
                        a[0].p = v1_e7;
                        func_01B0E7C0(a0);
                        __asm__ volatile("");
                    }
                }
                {
                    register Obj150 *a0_e7 __asm__("$4");
                    register u8 *a2_hi __asm__("$6");
                    register u8 *v1_tab __asm__("$3");
                    register s32 a1_v __asm__("$5");
                    register s32 v0_i __asm__("$2");
                    register Obj150 *a2_e7 __asm__("$6");
                    register s32 v1_v __asm__("$3");
                    a0_e7 = oE7;
                    __asm__("" : "+r"(a0_e7));
                    __asm__ volatile("");
                    a2_hi = (u8 *)0x01B10000;
                    __asm__("" : "+r"(a2_hi));
                    __asm__ volatile("");
                    v1_tab = (u8 *)0x01B00000;
                    __asm__("" : "+r"(v1_tab));
                    __asm__ volatile("");
                    a0_e7->b14C = 0;
                    __asm__ volatile("");
                    v1_tab = v1_tab + 0x0698;
                    __asm__("" : "+r"(v1_tab));
                    __asm__ volatile("");
                    {
                        register Word *a0 __asm__("$4") = a;
                        __asm__("" : "+r"(a0));
                        __asm__ volatile("");
                        a1_v = *(s32 *)(a2_hi + 0x3B5C);
                        __asm__("" : "+r"(a1_v));
                        __asm__ volatile("");
                        v0_i = work->idx;
                        __asm__("" : "+r"(v0_i));
                        __asm__ volatile("");
                        a2_e7 = oE7;
                        __asm__("" : "+r"(a2_e7));
                        __asm__ volatile("");
                        a[0].p = o100;
                        __asm__ volatile("");
                        v0_i = v0_i << 2;
                        __asm__("" : "+r"(v0_i));
                        __asm__ volatile("");
                        a[1].p = pAA8;
                        __asm__ volatile("");
                        v0_i = v0_i + (u32)v1_tab;
                        __asm__("" : "+r"(v0_i));
                        __asm__ volatile("");
                        a[2].p = a2_e7;
                        __asm__ volatile("");
                        v1_v = *(s32 *)v0_i;
                        __asm__("" : "+r"(v1_v));
                        __asm__ volatile("");
                        a[3].i = a1_v;
                        __asm__ volatile("");
                        a[4].p = p3b30;
                        __asm__ volatile("");
                        a[5].i = v1_v;
                        func_01B11798(a0);
                        __asm__ volatile("");
                    }
                }
            }
            if (++work->idx >= 3) {
                work->state++;
            }
        }
    }
        break;
    case 11:
    {
        register u32 hi __asm__("$3") = 0x01B00000;
        register Obj40 *p0 __asm__("$2");
        __asm__("" : "+r"(hi));
        p0 = (Obj40 *)(hi + 0x4C40);
        __asm__("" : "+r"(p0));
        if (p0->f38 <= 0.005f) {
            s32 i;
            register Obj40 *p1 __asm__("$4") = p0 + 4;
            __asm__("" : "+r"(p1));
            for (i = 0; i < 4; i++, p0++, p1++) {
                p1->f3C = 1.17f;
                p0->f3C = 1.17f;
            }
            work->state = 50;
            goto again;
        }
    }
        break;
    case 50:
        if (1.0f <= D_01B04C40[0][0].f34) {
            register Word *p __asm__("$16");
            register Obj30 *e0 __asm__("$18");
            register Obj30 *e1 __asm__("$17");
            void *p2ca0;
            register ObjBF0 *p4bf0 __asm__("$19");
            register Obj150 *p3fa0 __asm__("$21");
            register Obj100 *p42f0 __asm__("$23");
            s32 i;
            {
                register s32 arg1 __asm__("$5") = -5;
                register s32 arg0 __asm__("$4") = D_01B006A8;
                __asm__("" : "+r"(arg1), "+r"(arg0));
                __asm__ volatile("");
                {
                    register s32 arg2 __asm__("$6") = 0;
                    register s32 seven __asm__("$2") = 7;
                    __asm__("" : "+r"(arg2));
                    __asm__ volatile("");
                    __asm__("" : "+r"(seven));
                    i = seven;
                    func_001C5E90(arg0, arg1, arg2);
                    __asm__ volatile("");
                }
            }
            {
                register u8 *pa88 __asm__("$3");
                e0 = (Obj30 *)0x01B00000;
                __asm__("" : "+r"(e0));
                pa88 = (u8 *)0x01B00000;
                __asm__("" : "+r"(pa88));
                __asm__ volatile("");
                e0 = (Obj30 *)((u8 *)e0 + 0x2EE0);
                __asm__("" : "+r"(e0));
                p = &a[4];
                __asm__("" : "+r"(p));
                a[4].p = e0;
                __asm__ volatile("");
                pa88 = pa88 + 0x0A88;
                __asm__("" : "+r"(pa88));
                __asm__ volatile("");
                p4bf0 = (ObjBF0 *)0x01B00000;
                __asm__("" : "+r"(p4bf0));
                __asm__ volatile("");
                p2ca0 = D_01B02CA0;
                p3fa0 = &D_01B03FA0;
                __asm__("" : "+r"(p2ca0), "+r"(p3fa0));
                __asm__ volatile("");
                p4bf0 = (ObjBF0 *)((u8 *)p4bf0 + 0x4BF0);
                __asm__("" : "+r"(p4bf0));
                __asm__ volatile("");
                p[1].p = pa88;
                func_01B0CFA0(p);
                __asm__ volatile("");
            }
            {
                register float *e0_f20 __asm__("$20") = &e0->f20;
                __asm__("" : "+r"(e0_f20));
                a[4].p = p2ca0;
                a[5].p = e0_f20;
                e1 = e0 + 1;
                __asm__("" : "+r"(e1));
                func_01B09270(p);
                {
                    register Obj100 *p4af0 __asm__("$4") = &D_01B04AF0;
                    __asm__("" : "+r"(p4af0) : "r"(p4bf0), "r"(work) : "$22");
                    p42f0 = p4af0 - 8;
                }
                func_002DCEC8(a, p4bf0->v30);
                func_002DD068(a, a, 5.0f);
                func_002DD020(e0_f20, e0_f20, a);
            }
            *(float volatile *)&e0->f2C = 1.0f;
            {
                register void *a1 __asm__("$5") = D_01B00A88_1;
                __asm__("" : "+r"(a1) : "m"(e0->f2C));
                *(void *volatile *)&a[4].p = e1;
                p[1].p = a1;
                func_01B0CFA0(p);
            }
            {
                register float f01 __asm__("$f0") = 0.1f;
                register void *v0 __asm__("$2");
                register void *v1 __asm__("$3");
                register void *a2 __asm__("$6");
                __asm__("" : "+f"(f01));
                __asm__ volatile("");
                v0 = D_01B00860;
                a[4].p = p3fa0;
                __asm__("" : "+r"(v0));
                e1->f28 = 1.0f;
                __asm__ volatile("");
                v1 = D_01B00830;
                e1->f2C = f01;
                __asm__("" : "+r"(v1));
                p[2].p = v0;
                __asm__ volatile("");
                a2 = D_01B00A88_2;
                a[7].p = e0;
                __asm__("" : "+r"(a2));
                p[4].p = v1;
                __asm__ volatile("");
                {
                    register Word *a0 __asm__("$4") = p;
                    __asm__("" : "+r"(a0));
                    __asm__ volatile("");
                    a[9].p = e1;
                    __asm__ volatile("");
                    e1->f20 = 1.0f;
                    __asm__ volatile("");
                    e1->f24 = 1.0f;
                    p[1].p = a2;
                    func_01B0E7C0(a0);
                }
            }
            {
                register s32 v3b5c __asm__("$7") = D_01B13B5C;
                register void *paa8 __asm__("$3") = D_01B00AA8;
                register s8 one __asm__("$2") = 1;
                register void *p3b30 __asm__("$5");
                register s32 two __asm__("$6");
                register void *p4af0 __asm__("$2");
                __asm__("" : "+r"(v3b5c), "+r"(paa8), "+r"(one));
                __asm__ volatile("");
                p3b30 = D_01B13B30;
                p3fa0->b14C = one;
                __asm__("" : "+r"(p3b30));
                p[1].p = paa8;
                __asm__ volatile("");
                two = 2;
                __asm__("" : "+r"(two));
                __asm__ volatile("");
                a[7].i = v3b5c;
                __asm__ volatile("");
                p4af0 = &D_01B04AF0_b;
                p[4].p = p3b30;
                __asm__("" : "+r"(p4af0));
                p[5].i = two;
                __asm__ volatile("");
                {
                    register Word *a0 __asm__("$4") = p;
                    __asm__("" : "+r"(a0));
                    a[4].p = p4af0;
                    __asm__ volatile("" : : "m"(a[4].p));
                    a[6].p = p3fa0;
                    func_01B11798(a0);
                }
            }
            {
                register void *d690 __asm__("$5");
                register void *pa88 __asm__("$4");
                register void *p7d0 __asm__("$2");
                register s32 one __asm__("$3");
                __asm__("" : : : "$2");
                d690 = D_01B00690;
                pa88 = D_01B00A88_3;
                __asm__("" : "+r"(d690), "+r"(pa88));
                p[1].p = pa88;
                __asm__ volatile("");
                p7d0 = D_01B007D0;
                a[6].p = p3fa0;
                __asm__("" : "+r"(p7d0));
                p[3].p = p7d0;
                __asm__ volatile("");
                one = 1;
                __asm__("" : "+r"(one));
                a[8].p = d690;
                __asm__ volatile("");
                {
                    register void *p4e78 __asm__("$17") = D_01B04E78;
                    __asm__("" : "+r"(p4e78));
                    __asm__ volatile("");
                    p[5].i = one;
                    a[4].p = p4e78;
                    func_01B10F28(p);
                    a[4].p = p4e78;
                    a[5].i = 0;
                    func_01B10EF0(p);
                }
            }
            {
                void *arg0;
                register s32 arg2 __asm__("$6");
                __asm__ volatile("" : : : "$2", "$3");
                arg0 = D_01B00690_1;
                arg2 = 0;
                __asm__("" : "+r"(arg2));
                func_0014D3F0(7, 1, op_oef2_a_get(arg0, 5, arg2));
            }
            {
                register s32 cond __asm__("$2");
            loop50:
                t0 = p42f0;
                func_01B118F0(&t0);
                __asm__("" : : "r"(work), "r"(work), "r"(work), "r"(work), "r"(work), "r"(work), "r"(work), "r"(work));
                {
                    register s32 tmp __asm__("$6") = i;
                    __asm__("" : "+r"(tmp));
                    t1 = p42f0;
                    tmp--;
                    p42f0++;
                    i = tmp;
                    func_01B117E8(&t1);
                }
                cond = i;
                __asm__("" : "+r"(cond));
                if (cond >= 0) {
                    goto loop50;
                }
            }
            work->state = 10000;
            goto again;
        }
        break;
    case 10000:
        t2 = task->self;
        func_01B127F0(&t2);
        break;
    }
    work->w30++;
    work->w34++;
}
