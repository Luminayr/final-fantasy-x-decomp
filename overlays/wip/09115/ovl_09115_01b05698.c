/* WIP PAL 0x01B05698 (2344 B): effect script state machine (states 0/10/11/50/10000).
 * Pure C89, 324 diff lines (ovperm score 16740, down from 33690 / ~917 diff lines):
 * exact 0x110 frame, exact prologue/epilogue, work in s8 naturally, [2][4] 2D arrays
 * (D_01B02F40/D_01B03520/D_01B042F0/D_01B04C40) + separate D_01B03FA0/D_01B04AF0,
 * natural spill of case 50 loop counter. Remaining: built 0x8e0 vs 0x928 (-18 insns)
 * due to CSE keeping [0][0]/base pointers across 2nd halves of case 0/10 and D_01B00A88
 * in s6 in case 50 (original spills oE7/idx*0x150 to sp+0x40/0x44 and loop cnt to sp+0x48). */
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
extern s32 D_01B006A8;
extern u8 D_01B007D0[];
extern u8 D_01B00830[];
extern u8 D_01B00860[];
extern u8 D_01B00A88[];
extern u8 D_01B00AA8[];
extern u8 D_01B02C00[];
extern u8 D_01B02CA0[];
extern Obj30 D_01B02EE0[2];
extern Obj30 D_01B02F40[2][4];
extern ObjDB D_01B03220[2];
extern Obj150 D_01B03520[2][4];
extern Obj150 D_01B03FA0;
extern Obj100 D_01B042F0[2][4];
extern Obj100 D_01B04AF0;
extern ObjBF0 D_01B04BF0;
extern Obj40 D_01B04C40[2][4];
extern u8 D_01B04E78[];
extern u8 D_01B13B30[];
extern s32 D_01B13B5C;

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
        void *pA88 = D_01B00A88;
        Obj40 *p4c40 = &D_01B04C40[0][0];
        Obj150 *p3520 = &D_01B03520[0][0];
        void *p860;
        void *pAA8;
        void *p3b30;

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
        a[1].p = p3220->v20;
        a[0].p = D_01B02C00;
        func_01B094D8(a);
        a[0].p = p4c40;
        p3220->w28 = 0x1000;
        a[1].p = pA88;
        a[2].p = &D_01B04BF0;
        func_01B07FB0(a);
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
        p3520->b14C = 0;
        pAA8 = D_01B00AA8;
        p3b30 = D_01B13B30;
        a[0].p = &D_01B042F0[0][0];
        a[1].p = pAA8;
        a[2].p = p3520;
        a[3].i = D_01B13B5C;
        a[4].p = p3b30;
        a[5].i = 1;
        func_01B11798(a);
        a[0].p = &D_01B02F40[1][0];
        a[1].p = pA88;
        func_01B0CFA0(a);
        D_01B02F40[1][0].f2C = 0.12f;
        D_01B02F40[1][0].f20 = -1.0f;
        D_01B02F40[1][0].f24 = 1.0f;
        D_01B02F40[1][0].f28 = 1.0f;
        a[0].p = &D_01B03220[1];
        a[1].p = pA88;
        func_01B0DB08(a);
        a[1].p = p3220[1].v20;
        a[0].p = D_01B02C00;
        func_01B094D8(a);
        a[2].p = &D_01B04BF0;
        D_01B03220[1].w28 = -0x1000;
        a[0].p = &D_01B04C40[1][0];
        a[1].p = pA88;
        func_01B07FB0(a);
        D_01B04C40[1][0].f3C = 0.8f;
        D_01B04C40[1][0].f38 = -0.065f;
        a[1].p = pA88;
        a[2].p = p860;
        a[3].p = &D_01B04C40[1][0];
        a[4].p = &D_01B03220[1];
        a[5].p = &D_01B02F40[1][0];
        a[0].p = &D_01B03520[1][0];
        func_01B0E7C0(a);
        a[0].p = &D_01B042F0[1][0];
        a[1].p = pAA8;
        a[2].p = &D_01B03520[1][0];
        a[3].i = D_01B13B5C;
        a[4].p = p3b30;
        a[5].i = 1;
        D_01B03520[1][0].b14C = 0;
        func_01B11798(a);
        work->f2C = 1.0f;
        work->state = 10;
        work->idx = 0;
    }
        /* fall through */
    case 10:
        if (work->f2C * 0.05f <= D_01B04C40[0][0].f34 - work->f28) {
            void *pA88 = D_01B00A88;
            void *pAA8;
            void *p3b30;

            work->f2C = work->f2C * 0.9f;
            {
                Obj40 *o40 = &D_01B04C40[0][work->idx + 1];
                Obj30 *o30 = &D_01B02F40[0][work->idx + 1];
                Obj150 *oE7 = &D_01B03520[0][work->idx + 1];
                Obj100 *o100 = &D_01B042F0[0][work->idx + 1];
                ObjDB *p3220 = &D_01B03220[0];
                work->f28 = D_01B04C40[0][0].f34;
                a[0].p = o30;
                a[1].p = pA88;
                func_01B0CFA0(a);
                o30->f20 = 1.0f;
                o30->f24 = 1.0f;
                o30->f28 = 1.0f;
                o30->f2C = work->f2C * 0.12f;
                a[0].p = o40;
                a[1].p = pA88;
                a[2].p = &D_01B04BF0;
                func_01B07FB0(a);
                o40->f38 = D_01B04C40[0][0].f38;
                o40->f3C = D_01B04C40[0][0].f3C;
                a[0].p = oE7;
                a[1].p = pA88;
                a[2].p = D_01B00860;
                a[3].p = o40;
                a[4].p = p3220;
                a[5].p = o30;
                func_01B0E7C0(a);
                oE7->b14C = 0;
                pAA8 = D_01B00AA8;
                p3b30 = D_01B13B30;
                a[0].p = o100;
                a[1].p = pAA8;
                a[2].p = oE7;
                a[3].i = D_01B13B5C;
                a[4].p = p3b30;
                a[5].i = D_01B00698[work->idx];
                func_01B11798(a);
            }
            {
                Obj40 *o40 = &D_01B04C40[1][work->idx + 1];
                Obj30 *o30 = &D_01B02F40[1][work->idx + 1];
                Obj150 *oE7 = &D_01B03520[1][work->idx + 1];
                Obj100 *o100 = &D_01B042F0[1][work->idx + 1];
                a[0].p = o30;
                a[1].p = pA88;
                func_01B0CFA0(a);
                o30->f28 = 1.0f;
                o30->f20 = -1.0f;
                o30->f24 = 1.0f;
                o30->f2C = work->f2C * 0.12f;
                a[0].p = o40;
                a[1].p = pA88;
                a[2].p = &D_01B04BF0;
                func_01B07FB0(a);
                o40->f38 = D_01B04C40[1][0].f38;
                o40->f3C = D_01B04C40[1][0].f3C;
                a[0].p = oE7;
                a[1].p = pA88;
                a[2].p = D_01B00860;
                a[3].p = o40;
                a[4].p = &D_01B03220[1];
                a[5].p = o30;
                func_01B0E7C0(a);
                oE7->b14C = 0;
                a[0].p = o100;
                a[1].p = pAA8;
                a[2].p = oE7;
                a[3].i = D_01B13B5C;
                a[4].p = p3b30;
                a[5].i = D_01B00698[work->idx];
                func_01B11798(a);
            }
            if (++work->idx >= 3) {
                work->state++;
            }
        }
        break;
    case 11:
        if (D_01B04C40[0][0].f38 <= 0.005f) {
            s32 i;
            for (i = 0; i < 4; i++) {
                D_01B04C40[1][i].f3C = 1.17f;
                D_01B04C40[0][i].f3C = 1.17f;
            }
            work->state = 50;
            goto again;
        }
        break;
    case 50:
        if (1.0f <= D_01B04C40[0][0].f34) {
            Word *p;
            Obj30 *e0;
            Obj30 *e1;
            void *p2ca0;
            ObjBF0 *p4bf0;
            Obj150 *p3fa0;
            Obj100 *p42f0;
            s32 i;
            func_001C5E90(D_01B006A8, -5, 0);
            e0 = &D_01B02EE0[0];
            p2ca0 = D_01B02CA0;
            p4bf0 = &D_01B04BF0;
            p3fa0 = &D_01B03FA0;
            p = &a[4];
            a[4].p = e0;
            p[1].p = D_01B00A88;
            func_01B0CFA0(p);
            e1 = &D_01B02EE0[1];
            a[4].p = p2ca0;
            a[5].p = &e0->f20;
            func_01B09270(p);
            {
                Obj100 *p4af0 = &D_01B04AF0;
                p42f0 = p4af0 - 8;
            }
            func_002DCEC8(a, p4bf0->v30);
            func_002DD068(a, a, 5.0f);
            func_002DD020(&e0->f20, &e0->f20, a);
            e0->f2C = 1.0f;
            a[4].p = e1;
            p[1].p = D_01B00A88;
            func_01B0CFA0(p);
            e1->f28 = 1.0f;
            e1->f2C = 0.1f;
            a[4].p = p3fa0;
            p[2].p = D_01B00860;
            a[7].p = e0;
            p[4].p = D_01B00830;
            a[9].p = e1;
            e1->f20 = 1.0f;
            e1->f24 = 1.0f;
            p[1].p = D_01B00A88;
            func_01B0E7C0(p);
            p3fa0->b14C = 1;
            a[7].i = D_01B13B5C;
            p[1].p = D_01B00AA8;
            p[4].p = D_01B13B30;
            p[5].i = 2;
            a[4].p = &D_01B04AF0;
            a[6].p = p3fa0;
            func_01B11798(p);
            p[1].p = D_01B00A88;
            a[6].p = p3fa0;
            p[3].p = D_01B007D0;
            a[8].p = D_01B00690;
            p[5].i = 1;
            a[4].p = D_01B04E78;
            func_01B10F28(p);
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
