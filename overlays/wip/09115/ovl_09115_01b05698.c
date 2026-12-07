/* WIP PAL 0x01B05698 (2344 B): effect script state machine (states 0/10/11/50/10000).
 * Exact 0x928 bytes (586/586 insns, down from 0x8e0 / -18 insns), exact 0x110 frame,
 * ALL 4 spill slots exact (sp+0x3c task, sp+0x40 case10 oE7, sp+0x44 case10 idx*336,
 * sp+0x48 case50 loop cnt with exact bgezl loop), ALL s0..s7/s8 exact:
 *   prologue+switch: 34/34 (0 diff)
 *   case 0:          162/162 (-60/+60 sched2/caller-saved)
 *   case 10:         195/195 (-108/+108 sched2/caller-saved)
 *   case 11:         25/25 (0 diff)
 *   case 50:         145/145 (-40/+40 sched2/caller-saved)
 *   case 10000+epi:  25/25 (0 diff)
 * Total: 208 diff lines (ovperm best=15285, down from 16740 / 324 diff lines). */
#include "common.h"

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
        Obj30 *p2f40 = &D_01B02F40[0][0];
        ObjDB *p3220 = &D_01B03220[0];
        register void *pA88 __asm__("$18") = D_01B00A88;
        Obj40 *p4c40 = &D_01B04C40[0][0];
        Obj150 *p3520 = &D_01B03520[0][0];
        void *p860;
        register void *pAA8 __asm__("$16");
        register void *p3b30 __asm__("$19");
        __asm__("" : "+r"(pA88));

        a[0].p = p2f40;
        a[1].p = pA88;
        func_01B0CFA0(a);
        p2f40->f20 = 1.0f;
        p2f40->f24 = 1.0f;
        p2f40->f28 = 1.0f;
        p2f40->f2C = 0.12f;
        a[0].p = p3220;
        a[1].p = pA88;
        func_01B0DB08(a);
        {
            register void *v1 __asm__("$3") = D_01B02C00;
            register void *v0 __asm__("$2") = p3220->v20;
            __asm__("" : "+r"(v1), "+r"(v0));
            a[1].p = v0;
            a[0].p = v1;
            func_01B094D8(a);
        }
        {
            register s32 c1000 __asm__("$2") = 0x1000;
            register void *p4bf0 __asm__("$5") = &D_01B04BF0;
            a[0].p = p4c40;
            __asm__("" : "+r"(c1000), "+r"(p4bf0));
            p3220->w28 = c1000;
            a[1].p = pA88;
            a[2].p = p4bf0;
            func_01B07FB0(a);
        }
        p4c40->f38 = 0.065f;
        p4c40->f3C = 0.8f;
        p860 = D_01B00860;
        {
            Word *q = &a[4];
            a[4].p = p3520;
            q[1].p = pA88;
            q[2].p = p860;
            a[7].p = p4c40;
            a[8].p = p3220;
            a[9].p = p2f40;
            func_01B0E7C0(q);
        }
        pAA8 = D_01B00AA8;
        p3b30 = D_01B13B30;
        __asm__("" : "+r"(pAA8), "+r"(p3b30));
        {
            register s32 v3b5c __asm__("$2") = D_01B13B5C;
            register s32 one __asm__("$3") = 1;
            __asm__("" : "+r"(v3b5c), "+r"(one));
            a[3].i = v3b5c;
            p3520->b14C = 0;
            a[0].p = &D_01B042F0[0][0];
            a[1].p = pAA8;
            a[2].p = p3520;
            a[4].p = p3b30;
            a[5].i = one;
            func_01B11798(a);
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
            register Obj30 *p3000 __asm__("$5") = &D_01B03000_1;
            register void *p3250 __asm__("$6") = &D_01B03250_0;
            __asm__("" : "+f"(fm1));
            __asm__("" : "+r"(p3000));
            p3000->f2C = 0.12f;
            __asm__("" : "+r"(p3250));
            p3000->f20 = fm1;
            p3000->f24 = 1.0f;
            p3000->f28 = 1.0f;
            a[0].p = p3250;
            a[1].p = pA88;
            func_01B0DB08(a);
        }
        a[1].p = p3220[1].v20;
        a[0].p = D_01B02C00_1;
        func_01B094D8(a);
        {
            register void *p4bf0 __asm__("$3") = &D_01B04BF0_1;
            register ObjDB *p3250 __asm__("$4") = &D_01B03250_1;
            register s32 cm1000 __asm__("$2") = -0x1000;
            __asm__("" : "+r"(p4bf0), "+r"(p3250), "+r"(cm1000));
            a[2].p = p4bf0;
            p3250->w28 = cm1000;
            {
                register void *p4d40 __asm__("$5") = &D_01B04D40_0;
                __asm__("" : "+r"(p4d40));
                a[0].p = p4d40;
            }
            a[1].p = pA88;
            func_01B07FB0(a);
        }
        {
            register float fm065 __asm__("$f0") = -0.065f;
            register Obj40 *p4d40 __asm__("$6") = &D_01B04D40_1;
            register void *p3250 __asm__("$2") = &D_01B03250_2;
            register void *p3000 __asm__("$3") = &D_01B03000_2;
            register void *p3a60 __asm__("$5") = &D_01B03A60_0;
            __asm__("" : "+f"(fm065));
            __asm__("" : "+r"(p4d40));
            p4d40->f3C = 0.8f;
            __asm__("" : "+r"(p3250));
            p4d40->f38 = fm065;
            __asm__("" : "+r"(p3000), "+r"(p3a60));
            a[1].p = pA88;
            a[2].p = p860;
            a[3].p = p4d40;
            a[4].p = p3250;
            a[5].p = p3000;
            a[0].p = p3a60;
            func_01B0E7C0(a);
        }
        {
            register s32 v3b5c __asm__("$2") = D_01B13B5C_1;
            register void *p46f0 __asm__("$3") = &D_01B046F0;
            register Obj150 *p3a60 __asm__("$5") = &D_01B03A60_1;
            register s32 one __asm__("$6") = 1;
            __asm__("" : "+r"(v3b5c), "+r"(p46f0), "+r"(p3a60));
            __asm__ volatile("" : "+r"(one));
            a[0].p = p46f0;
            a[1].p = pAA8;
            a[2].p = p3a60;
            a[3].i = v3b5c;
            a[4].p = p3b30;
            a[5].i = one;
            p3a60->b14C = 0;
            func_01B11798(a);
        }
        work->f2C = 1.0f;
        work->state = 10;
        work->idx = 0;
    }
        /* fall through */
    case 10:
    {
        Obj40 *p4c40_if = &D_01B04C40_if;
        __asm__("" : "+r"(p4c40_if));
        if (p4c40_if->f34 - work->f28 >= work->f2C * 0.05f) {
            register void *pA88 __asm__("$20") = D_01B00A88;
            register void *pAA8 __asm__("$18");
            register void *p3b30 __asm__("$21");
            register s32 c48 __asm__("$19") = 48;

            work->f2C = work->f2C * 0.9f;
            {
                Obj40 *p4c40_0 = &D_01B04C40[0][0];
                register Obj40 *o40 __asm__("$18");
                register Obj30 *o30 __asm__("$16");
                register Obj150 *oE7 __asm__("$22");
                register Obj100 *o100 __asm__("$17");
                register ObjDB *p3220 __asm__("$21") = &D_01B03220[0];
                __asm__("" : "+r"(p4c40_0), "+r"(c48));
                work->f28 = p4c40_0->f34;
                o40 = (p4c40_0 + 1) + work->idx;
                o30 = (Obj30 *)((u8 *)&D_01B02F40[0][1] + work->idx * c48);
                oE7 = &D_01B03520[0][work->idx + 1];
                o100 = &D_01B042F0[0][work->idx + 1];
                __asm__("" : "+r"(o30), "+r"(o100), "+r"(o40));
                __asm__("" : "+r"(pA88), "+r"(p3220), "+r"(oE7));
                a[0].p = o30;
                a[1].p = pA88;
                func_01B0CFA0(a);
                o30->f20 = 1.0f;
                o30->f24 = 1.0f;
                o30->f28 = 1.0f;
                a[0].p = o40;
                a[1].p = pA88;
                {
                    register void *p4bf0 __asm__("$5") = &D_01B04BF0;
                    __asm__("" : "+r"(p4bf0));
                    a[2].p = p4bf0;
                }
                o30->f2C = work->f2C * 0.12f;
                func_01B07FB0(a);
                {
                    register Obj40 *p4c40 __asm__("$6") = &D_01B04C40_10a;
                    register void *p860 __asm__("$2") = D_01B00860;
                    __asm__("" : "+r"(p4c40), "+r"(p860));
                    o40->f38 = p4c40->f38;
                    a[3].p = o40;
                    a[5].p = o30;
                    o40->f3C = p4c40->f3C;
                    a[0].p = oE7;
                    a[4].p = p3220;
                    a[1].p = pA88;
                    a[2].p = p860;
                    func_01B0E7C0(a);
                }
                oE7->b14C = 0;
                pAA8 = D_01B00AA8;
                p3b30 = D_01B13B30;
                __asm__("" : "+r"(pAA8), "+r"(p3b30));
                a[0].p = o100;
                a[1].p = pAA8;
                a[2].p = oE7;
                a[3].i = D_01B13B5C;
                a[4].p = p3b30;
                a[5].i = D_01B00698[work->idx];
                func_01B11798(a);
            }
            {
                s32 idx = work->idx;
                register s32 c336 __asm__("$6") = 336;
                register Obj40 *o40 __asm__("$17");
                register Obj30 *o30 __asm__("$19");
                Obj150 *oE7;
                register Obj100 *o100 __asm__("$16");
                __asm__ volatile("" : "+r"(c336));
                {
                    s32 idx336 = idx * c336;
                    {
                        Obj30 *b = D_01B02F70_b;
                        __asm__("" : "+r"(b));
                        o30 = (Obj30 *)((u8 *)(b + 4) + idx * c48);
                    }
                    {
                        Obj40 *b = D_01B04C40_b;
                        __asm__("" : "+r"(b));
                        o40 = (b + 5) + idx;
                    }
                    {
                        Obj100 *b = D_01B043F0_b;
                        __asm__("" : "+r"(b));
                        o100 = (b + 4) + idx;
                    }
                    __asm__ volatile("" : "+r"(o30), "+r"(o40), "+r"(o100) : : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$22", "$23", "$24", "$25");
                    {
                        Obj150 *b = D_01B03670_b;
                        __asm__("" : "+r"(b));
                        oE7 = (Obj150 *)((u8 *)(b + 4) + idx336);
                    }
                }
                a[0].p = o30;
                a[1].p = pA88;
                __asm__ volatile("" : : : "$22", "$23");
                func_01B0CFA0(a);
                o30->f28 = 1.0f;
                o30->f20 = -1.0f;
                o30->f24 = 1.0f;
                {
                    register void *p4bf0 __asm__("$3") = &D_01B04BF0;
                    __asm__("" : "+r"(p4bf0));
                    a[2].p = p4bf0;
                }
                a[0].p = o40;
                a[1].p = pA88;
                o30->f2C = work->f2C * 0.12f;
                func_01B07FB0(a);
                {
                    register Obj40 *p4d40a __asm__("$4") = &D_01B04D40_0;
                    register void *p860 __asm__("$5") = D_01B00860;
                    register Obj40 *p4d40b __asm__("$6") = &D_01B04D40_2;
                    register void *p3250 __asm__("$2") = &D_01B03250_0;
                    __asm__("" : "+r"(p4d40a), "+r"(p860));
                    o40->f38 = p4d40a->f38;
                    a[1].p = pA88;
                    __asm__("" : "+r"(p4d40b), "+r"(p3250));
                    a[2].p = p860;
                    o40->f3C = p4d40b->f3C;
                    a[3].p = o40;
                    a[4].p = p3250;
                    a[5].p = o30;
                    a[0].p = oE7;
                    func_01B0E7C0(a);
                }
                oE7->b14C = 0;
                __asm__ volatile("" : : : "$2", "$3", "$4");
                a[0].p = o100;
                a[1].p = pAA8;
                a[2].p = oE7;
                a[3].i = D_01B13B5C;
                a[4].p = p3b30;
                a[5].i = D_01B00698_1[work->idx];
                func_01B11798(a);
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
            Obj100 *p42f0;
            s32 i;
            func_001C5E90(D_01B006A8, -5, 0);
            e0 = &D_01B02EE0[0];
            p2ca0 = D_01B02CA0;
            p4bf0 = &D_01B04BF0;
            p3fa0 = &D_01B03FA0;
            __asm__("" : "+r"(e0), "+r"(p4bf0), "+r"(p3fa0));
            p = &a[4];
            __asm__("" : "+r"(p));
            a[4].p = e0;
            p[1].p = D_01B00A88_0;
            func_01B0CFA0(p);
            {
                register float *e0_f20 __asm__("$20") = &e0->f20;
                __asm__("" : "+r"(e0_f20));
                a[4].p = p2ca0;
                a[5].p = e0_f20;
                func_01B09270(p);
                e1 = e0 + 1;
                __asm__("" : "+r"(e1));
                {
                    Obj100 *p4af0 = &D_01B04AF0;
                    p42f0 = p4af0 - 8;
                    __asm__("" : "+r"(p42f0) : "r"(p4bf0) : "$22");
                }
                func_002DCEC8(a, p4bf0->v30);
                func_002DD068(a, a, 5.0f);
                func_002DD020(e0_f20, e0_f20, a);
            }
            e0->f2C = 1.0f;
            {
                register void *a1 __asm__("$5") = D_01B00A88_1;
                __asm__("" : "+r"(a1));
                a[4].p = e1;
                p[1].p = a1;
                func_01B0CFA0(p);
            }
            e1->f28 = 1.0f;
            e1->f2C = 0.1f;
            {
                register void *a2 __asm__("$6") = D_01B00A88_2;
                a[4].p = p3fa0;
                p[2].p = D_01B00860;
                a[7].p = e0;
                p[4].p = D_01B00830;
                a[9].p = e1;
                e1->f24 = 1.0f;
                e1->f20 = 1.0f;
                __asm__("" : "+r"(a2));
                p[1].p = a2;
                func_01B0E7C0(p);
            }
            {
                register s32 v3b5c __asm__("$7") = D_01B13B5C;
                register void *paa8 __asm__("$3") = D_01B00AA8;
                register void *p3b30 __asm__("$5") = D_01B13B30;
                register s32 two __asm__("$6") = 2;
                register void *p4af0 __asm__("$2") = &D_01B04AF0_b;
                __asm__("" : "+r"(v3b5c), "+r"(paa8));
                __asm__("" : "+r"(p3b30));
                p3fa0->b14C = 1;
                p[1].p = paa8;
                __asm__("" : "+r"(two));
                a[7].i = v3b5c;
                p[4].p = p3b30;
                __asm__("" : "+r"(p4af0));
                p[5].i = two;
                a[4].p = p4af0;
                a[6].p = p3fa0;
                func_01B11798(p);
            }
            {
                register void *d690 __asm__("$5") = D_01B00690;
                register void *pa88 __asm__("$4") = D_01B00A88_3;
                register void *p7d0 __asm__("$2") = D_01B007D0;
                register s32 one __asm__("$3") = 1;
                __asm__("" : "+r"(d690), "+r"(pa88));
                p[1].p = pa88;
                a[6].p = p3fa0;
                __asm__("" : "+r"(p7d0));
                p[3].p = p7d0;
                __asm__("" : "+r"(one));
                a[8].p = d690;
                a[4].p = D_01B04E78;
                p[5].i = one;
                func_01B10F28(p);
            }
            a[4].p = D_01B04E78;
            a[5].i = 0;
            func_01B10EF0(p);
            func_0014D3F0(7, 1, op_oef2_a_get(D_01B00690, 5, 0));
            for (i = 0; i < 8; i++) {
                t0 = &p42f0[i];
                func_01B118F0(&t0);
                t1 = &p42f0[i];
                func_01B117E8(&t1);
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
