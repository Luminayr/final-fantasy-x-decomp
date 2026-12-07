/* PAL 0x01B06060 (1880 B): effect script state machine (task->work->state). */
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
    Word a[20];
    void *t0;
    void *t1;
    void *t2;
    Work *work;
    Obj30 *o0;
    Obj30 *o1;
    Obj30 *o2;
    Word *p;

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
    {
        Obj158 *p30c0 = &D_01B030C0;
        ObjA0 *p2c00 = &D_01B02C00[0];
        Obj50 *p2d40;
        Obj150 *p3280;
        void *p40f0;
        register u8 *p830 __asm__("$22");

        D_01B00AD0.f6C = 0.5f;
        D_01B00AD0.f68 = 0.5f;
        D_01B00AD0.f64 = 0.5f;
        D_01B00AD0.f60 = 0.5f;
        D_01B00AD0.f38 = 0.5f;
        D_01B00AD0.f34 = 0.5f;
        D_01B00AD0.f30 = 0.5f;
        a[0].p = &D_01B00AD0;
        a[2].f = 0.03f;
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
        {
            float f02 = 0.2f;
            Word *q;
            register Word *a0 __asm__("$4");
            __asm__ volatile("" : "+f"(f02));
            q = &a[4];
            __asm__ volatile("" : "+r"(q) : "f"(f02));
            p830 = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(p830));
            a0 = q;
            __asm__ volatile("" : "+r"(a0));
            o1->f2C = f02;
            p830 += 0x830;
            o1->f20 = 1.0f;
            o1->f24 = 1.0f;
            o1->f28 = 1.0f;
            a[8].p = o1;
            a[4].p = p30c0;
            q[1].p = D_01B00A88;
            a[6].p = o0;
            q[3].p = p830;
            func_01B10078(a0);
        }
        {
            void *d690;
            p30c0->w150 = p2c00->w58;
            p30c0->w154 = 0x72;
            d690 = D_01B00690;
            a[0].p = D_01B04E40;
            a[3].p = D_01B007D0;
            a[4].p = d690;
            a[1].p = D_01B00A88;
            a[2].p = p30c0;
            a[5].i = 0;
            func_01B10F28(a);
        }
        a[0].p = D_01B04E40;
        a[1].i = 0;
        func_01B10EF0(a);
        p2d40 = &D_01B02D40;
        p3280 = &D_01B03280[0];
        p40f0 = D_01B040F0;
        a[2].p = p30c0;
        a[0].p = p2d40;
        a[1].p = D_01B00A88;
        func_01B0D470(a);
        p2d40->w30 = 0;
        p2d40->w34 = 0;
        p2d40->w38 = 0;
        p2d40->f3C = 1.0f;
        a[0].p = o2;
        a[1].p = D_01B00A88;
        func_01B0CFA0(a);
        o2->f20 = 1.0f;
        o2->f24 = 1.0f;
        o2->f28 = 1.0f;
        o2->f2C = 0.9f;
        a[1].p = D_01B00A88;
        a[2].p = D_01B00860;
        a[3].p = p2d40;
        a[4].p = p830;
        a[5].p = o2;
        a[0].p = p3280;
        func_01B0E7C0(a);
        p3280->b14C = 1;
        a[0].p = p40f0;
        a[1].p = D_01B00AA8;
        a[2].p = p3280;
        a[3].i = D_01B13B5C;
        a[4].p = D_01B13B30;
        a[5].i = 6;
        func_01B11798(a);
        work->ticks = 0;
        work->state++;
        break;
    }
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
            register Obj50 *d __asm__("$20");
            float f01;
            {
                Word *q;
                void *c1 = &D_01B02C00[1];
                d = &D_01B02D40;
                a[4].p = c1;
                q = &a[4];
                __asm__ volatile("" : "+r"(q) : "r"(c1));
                a[5].p = a;
                func_01B09270(q);
            }
            {
                float *v20 = d->v20;
                f01 = 0.1f;
                __asm__ volatile("" : "+f"(f01) : "r"(v20));
                func_01B05FC0(D_01B04EB0, v20, a);
            }
            {
                s32 one = 1;
                __asm__ volatile("" : "+r"(one));
                p = &a[4];
                D_01B02D90.f2C = 64.0f;
                a[4].p = &D_01B02D90;
                D_01B02D90.f24 = 96.0f;
                D_01B02D90.f20 = 96.0f;
                D_01B02D90.f28 = 200.0f;
                D_01B02D90.f34 = 96.0f;
                D_01B02D90.w3C = 0;
                D_01B02D90.f38 = 200.0f;
                D_01B02D90.f30 = 96.0f;
                p[1].f = f01;
                p[2].i = one;
                func_01B07C08(p);
                {
                    Obj30 *e0 = &D_01B02E80[0];
                    Obj30 *e1 = &D_01B02E80[1];
                    Obj150 *p33d0 = &D_01B03280[1];
                    void *p41f0 = D_01B041F0;
                    a[4].p = e0;
                    p[1].p = D_01B00A88;
                    func_01B0CFA0(p);
                    func_002DD0B0(&e0->f20, d->v20);
                    e0->f2C = 1.0f;
                    a[4].p = e1;
                    p[1].p = D_01B00A88;
                    func_01B0CFA0(p);
                    e1->f2C = f01;
                    p[1].p = D_01B00A88;
                    p[2].p = D_01B00860;
                    a[7].p = e0;
                    p[4].p = D_01B00830;
                    e1->f20 = 1.0f;
                    e1->f24 = 1.0f;
                    e1->f28 = 1.0f;
                    a[9].p = e1;
                    a[4].p = p33d0;
                    func_01B0E7C0(p);
                    p33d0->b14C = one;
                    a[4].p = p41f0;
                    p[1].p = D_01B00AA8;
                    a[6].p = p33d0;
                    a[7].i = D_01B13B5C;
                    p[4].p = D_01B13B30;
                    a[9].i = 0;
                    func_01B11798(p);
                }
            }
            D_01B00AD0.f6C = 1.0f;
            D_01B00AD0.f68 = 1.0f;
            D_01B00AD0.f64 = 1.0f;
            D_01B00AD0.f60 = 1.0f;
            D_01B00AD0.f38 = 1.0f;
            D_01B00AD0.f34 = 1.0f;
            D_01B00AD0.f30 = 1.0f;
            a[4].p = &D_01B00AD0;
            p[2].f = 0.02f;
            p[3].f = 1.0f;
            a[5].i = 0;
            func_01B0C4F8(p);
            work->state++;
            goto again;
        }
        break;
    case 21:
        if (MsEffectCheckMotion(D_01B006A8) != 0) {
            ObjB90 *pB90;
            func_001CE050(D_01B006A8, 0x59);
            pB90 = &D_01B00B90;
            {
                register Word *q __asm__("$2") = &a[8];
                register void *p2c __asm__("$3") = &D_01B02C00[0];
                register s32 c __asm__("$4") = 0x122;
                a[8].p = p2c;
                q[1].i = c;
                q[2].p = &a[4];
                func_01B09040(q);
            }
            {
                Word *q = &a[12];
                q[4].p = &a[4];
                q[1].p = D_01B00AA8;
                a[12].p = pB90;
                a[14].i = 0;
                a[15].h[0] = 0;
                a[15].h[1] = 0;
                func_01B07048(q);
            }
            pB90->p50 = op_oef2_a_get(D_01B00690, 9, 0);
            pB90->p54 = op_oef2_a_get(D_01B00690, 9, 0);
            work->state = 60;
        }
        break;
    case 60:
        if (MsEffectCheckMotion(D_01B006A8) != 0) {
            register u32 st __asm__("$3");
            func_001CE050(D_01B006A8, 0x5A);
            st = work->state;
            work->state = st + 1;
        }
        break;
    case 61:
        if (MsEffectCheckMotion(D_01B006A8) != 0) {
            register u32 st __asm__("$3");
            func_001CE050(D_01B006A8, 0x5B);
            st = 10000;
            work->state = st;
        }
        break;
    case 10000:
        if (MsEffectCheckMotion(D_01B006A8) != 0) {
            t0 = &D_01B02C00[0];
            func_01B096F0(&t0);
            t1 = &D_01B02C00[0];
            func_01B095E8(&t1);
            t2 = task->self;
            func_01B127F0(&t2);
        }
        break;
    }
    work->ticks++;
    work->frames++;
}
