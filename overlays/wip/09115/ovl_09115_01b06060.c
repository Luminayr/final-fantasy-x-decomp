/* WIP PAL 0x01B06060 (1880 B): effect script state machine (task->work->state).
 * Logic/control flow/stack layout reproduced; ~431 diff lines remain (untruncated diff):
 * work should be in s8 (gets s6), callee-saved reg assignment and sched1 order of
 * address materialisation differ; arg-array stores mix sp/ptr-relative addressing
 * (original seems to write some elements through a pointer to the array). */
#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1c[0xc];
    s32 frames;
    s32 ticks;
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
    u8 pad00[0x58];
    s32 w58;
    u8 pad5C[0x44];
} ObjA0;

typedef struct {
    u8 pad00[0x20];
    float v20[4];
    s32 w30;
    s32 w34;
    s32 w38;
    float f3C;
    u8 pad40[0x10];
} Obj50;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    s32 w3C;
} Obj60;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} Fade;

typedef struct {
    u8 pad00[0x150];
    s32 w150;
    s32 w154;
} Obj158;

typedef struct {
    u8 pad00[0x14C];
    s8 b14C;
    u8 pad14D[3];
} Obj150;

typedef struct {
    u8 pad00[0x50];
    void *p50;
    void *p54;
} ObjB90;

extern void *D_01B00690;
extern s32 D_01B006A8;
extern u8 D_01B006B8;
extern u8 D_01B007D0[];
extern u8 D_01B00830[];
extern u8 D_01B00860[];
extern u8 D_01B00A88[];
extern u8 D_01B00AA8[];
extern Fade D_01B00AD0;
extern ObjB90 D_01B00B90;
extern ObjA0 D_01B02C00[2];
extern Obj50 D_01B02D40;
extern Obj60 D_01B02D90;
extern Obj30 D_01B02DF0[3];
extern Obj30 D_01B02E80[2];
extern Obj158 D_01B030C0;
extern Obj150 D_01B03280[2];
extern u8 D_01B040F0[];
extern u8 D_01B041F0[];
extern u8 D_01B04E40[];
extern u8 D_01B04EB0[];
extern u8 D_01B13B30[];
extern s32 D_01B13B5C;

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
extern void func_0014D3F0(s32, s32, void *);
extern void func_001CE050(s32, s32);
extern s32 MsEffectCheckMotion(s32);
extern void *op_oef2_a_get(void *, s32, s32);
extern void func_002DD0B0(void *, void *);

typedef union {
    void *p;
    s32 i;
    float f;
    s16 h[2];
    u8 b[4];
} Word;

void func_01B06060(Task *task)
{
    Word a[24];
    register Work *work __asm__("$30");
    Obj30 *o0;
    Obj30 *o1;
    Obj30 *o2;
    Word *p;

    a[23].p = task;
    work = task->work;

again:
    switch (work->state) {
    case 0:
        func_0014D3F0(7, 0, op_oef2_a_get(D_01B00690, 5, 0));
        a[0].p = &D_01B02C00[0];
        a[1].p = D_01B00A88;
        a[2].i = D_01B006A8;
        a[3].b[0] = 0;
        func_01B09548(a);
        a[0].p = &D_01B02C00[1];
        a[1].p = D_01B00A88;
        a[2].i = D_01B006B8;
        a[3].b[0] = 0;
        func_01B09548(a);
        a[1].p = D_01B00AA8;
        a[0].p = &D_01B02D90;
        func_01B079B0(a);
        a[1].p = D_01B00AA8;
        a[0].p = &D_01B00AD0;
        func_01B0C2E8(a);
        work->state = 10;
        /* fall through */
    case 10:
        D_01B00AD0.f30 = 0.5f;
        a[0].p = &D_01B00AD0;
        a[2].f = 0.03f;
        D_01B00AD0.f6C = 0.5f;
        D_01B00AD0.f68 = 0.5f;
        D_01B00AD0.f64 = 0.5f;
        D_01B00AD0.f60 = 0.5f;
        D_01B00AD0.f38 = 0.5f;
        D_01B00AD0.f34 = 0.5f;
        a[1].i = 0;
        func_01B0C418(a);
        o0 = &D_01B02DF0[0];
        o1 = &D_01B02DF0[1];
        o2 = &D_01B02DF0[2];
        a[1].p = D_01B00A88;
        a[0].p = o0;
        func_01B0CFA0(a);
        o0->f20 = 500.0f;
        o0->f24 = 5000.0f;
        o0->f28 = 0.0f;
        o0->f2C = 1.0f;
        a[0].p = o1;
        a[1].p = D_01B00A88;
        func_01B0CFA0(a);
        o1->f2C = 0.2f;
        a[8].p = o1;
        o1->f20 = 1.0f;
        o1->f24 = 1.0f;
        o1->f28 = 1.0f;
        {
            Word *q = &a[4];
            a[4].p = &D_01B030C0;
            q[1].p = D_01B00A88;
            a[6].p = o0;
            q[3].p = D_01B00830;
            func_01B10078(q);
        }
        D_01B030C0.w150 = D_01B02C00[0].w58;
        D_01B030C0.w154 = 0x72;
        a[0].p = D_01B04E40;
        a[3].p = D_01B007D0;
        a[4].p = D_01B00690;
        a[1].p = D_01B00A88;
        a[2].p = &D_01B030C0;
        a[5].i = 0;
        func_01B10F28(a);
        a[0].p = D_01B04E40;
        a[1].i = 0;
        func_01B10EF0(a);
        a[2].p = &D_01B030C0;
        a[0].p = &D_01B02D40;
        a[1].p = D_01B00A88;
        func_01B0D470(a);
        D_01B02D40.w30 = 0;
        D_01B02D40.w34 = 0;
        D_01B02D40.w38 = 0;
        D_01B02D40.f3C = 1.0f;
        a[0].p = o2;
        a[1].p = D_01B00A88;
        func_01B0CFA0(a);
        o2->f28 = 1.0f;
        o2->f2C = 0.9f;
        a[1].p = D_01B00A88;
        a[2].p = D_01B00860;
        a[3].p = &D_01B02D40;
        a[4].p = D_01B00830;
        a[5].p = o2;
        o2->f20 = 1.0f;
        o2->f24 = 1.0f;
        a[0].p = &D_01B03280[0];
        func_01B0E7C0(a);
        D_01B03280[0].b14C = 1;
        a[0].p = D_01B040F0;
        a[1].p = D_01B00AA8;
        a[2].p = &D_01B03280[0];
        a[3].i = D_01B13B5C;
        a[4].p = D_01B13B30;
        a[5].i = 6;
        func_01B11798(a);
        work->ticks = 0;
        work->state++;
        break;
    case 11:
        if (work->ticks >= 40) {
            func_001CE050(D_01B006A8, 0x58);
            work->state = 20;
            work->ticks = 0;
            goto again;
        }
        break;
    case 20:
        if (work->ticks >= 20) {
            Obj50 *d = &D_01B02D40;
            a[4].p = &D_01B02C00[1];
            a[5].p = a;
            func_01B09270(&a[4]);
            func_01B05FC0(D_01B04EB0, d->v20, a);
            p = &a[4];
            D_01B02D90.f30 = 96.0f;
            D_01B02D90.f2C = 64.0f;
            D_01B02D90.f38 = 200.0f;
            p[0].p = &D_01B02D90;
            D_01B02D90.f24 = 96.0f;
            D_01B02D90.f20 = 96.0f;
            D_01B02D90.f28 = 200.0f;
            D_01B02D90.f34 = 96.0f;
            D_01B02D90.w3C = 0;
            p[1].f = 0.1f;
            p[2].i = 1;
            func_01B07C08(p);
            p[0].p = &D_01B02E80[0];
            p[1].p = D_01B00A88;
            func_01B0CFA0(p);
            func_002DD0B0(&D_01B02E80[0].f20, d->v20);
            D_01B02E80[0].f2C = 1.0f;
            p[0].p = &D_01B02E80[1];
            p[1].p = D_01B00A88;
            func_01B0CFA0(p);
            D_01B02E80[1].f2C = 0.1f;
            p[1].p = D_01B00A88;
            p[2].p = D_01B00860;
            p[3].p = &D_01B02E80[0];
            p[4].p = D_01B00830;
            p[5].p = &D_01B02E80[1];
            D_01B02E80[1].f20 = 1.0f;
            D_01B02E80[1].f24 = 1.0f;
            D_01B02E80[1].f28 = 1.0f;
            p[0].p = &D_01B03280[1];
            func_01B0E7C0(p);
            D_01B03280[1].b14C = 1;
            p[0].p = D_01B041F0;
            p[1].p = D_01B00AA8;
            p[2].p = &D_01B03280[1];
            p[3].i = D_01B13B5C;
            p[4].p = D_01B13B30;
            p[5].i = 0;
            func_01B11798(p);
            p[3].f = 1.0f;
            p[0].p = &D_01B00AD0;
            p[2].f = 0.02f;
            D_01B00AD0.f6C = 1.0f;
            D_01B00AD0.f68 = 1.0f;
            D_01B00AD0.f64 = 1.0f;
            D_01B00AD0.f60 = 1.0f;
            D_01B00AD0.f38 = 1.0f;
            D_01B00AD0.f34 = 1.0f;
            D_01B00AD0.f30 = 1.0f;
            p[1].i = 0;
            func_01B0C4F8(p);
            work->state++;
            goto again;
        }
        break;
    case 21:
        if (MsEffectCheckMotion(D_01B006A8) != 0) {
            func_001CE050(D_01B006A8, 0x59);
            {
                Word *q = &a[8];
                q[0].p = &D_01B02C00[0];
                q[1].i = 0x122;
                q[2].p = &a[4];
                func_01B09040(q);
            }
            {
                Word *q = &a[12];
                q[4].p = &a[4];
                q[1].p = D_01B00AA8;
                a[12].p = &D_01B00B90;
                a[14].i = 0;
                a[15].h[0] = 0;
                a[15].h[1] = 0;
                func_01B07048(q);
            }
            D_01B00B90.p50 = op_oef2_a_get(D_01B00690, 9, 0);
            D_01B00B90.p54 = op_oef2_a_get(D_01B00690, 9, 0);
            work->state = 60;
        }
        break;
    case 60:
        if (MsEffectCheckMotion(D_01B006A8) != 0) {
            func_001CE050(D_01B006A8, 0x5A);
            work->state++;
        }
        break;
    case 61:
        if (MsEffectCheckMotion(D_01B006A8) != 0) {
            func_001CE050(D_01B006A8, 0x5B);
            work->state = 10000;
        }
        break;
    case 10000:
        if (MsEffectCheckMotion(D_01B006A8) != 0) {
            a[20].p = &D_01B02C00[0];
            func_01B096F0(&a[20]);
            a[21].p = &D_01B02C00[0];
            func_01B095E8(&a[21]);
            a[22].p = ((Task *)a[23].p)->self;
            func_01B127F0(&a[22]);
        }
        break;
    }
    work->ticks++;
    work->frames++;
}
