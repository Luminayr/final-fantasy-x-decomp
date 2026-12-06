#include "common.h"
#include "vu0.h"

typedef float Vec4[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad00[0x21C];
    float f21C;
    float f220;
    u8 pad224[8];
    s32 w22C;
    u8 pad230[0x20];
} Ovl09315Sub; /* size 0x250 */

typedef struct {
    Vec4 v00;
    Vec4 v10;
    Vec4 v20;
    Vec4 v30;
    u8 pad40[0x130];
    Ovl09315Sub sub170;
    s32 w3C0;
    s32 w3C4;
    u8 pad3C8[8];
} Ovl09315Elem; /* size 0x3D0 */

typedef struct {
    Ovl09315Elem elems[8];
    u8 pad1E80[0x40];
    Vec4 v1EC0;
    u8 pad1ED0[0x30];
    u8 b1F00[0x40];
    float f1F40;
    s32 w1F44;
    s32 w1F48;
    s32 w1F4C;
} Ovl09315Work;

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[8];
    Vec4 vD0;
    u8 padE0[0x30];
    void *p110;
} Ovl09315S0;

typedef struct {
    u8 pad00[0x14];
    s32 w14;
} Ovl09315Task;

extern Ovl09315Work *D_01B06318;
extern u8 D_01B0BCC0[];
extern u8 D_01B01090[];
extern u8 D_01B06320[];
extern Ovl09315S0 D_01B06490;
extern u8 D_01B04BD0[];
extern u8 D_01B004C8[];

void *op_oef2_a_get(void *, s32, s32);
void func_01B01298(void *, void *);
void func_01B01250(void *);
void func_01B01D10(s32, Vec4, s32);
float func_002B3DB0(float);
float func_002B3DF8(float);
void func_002DD128(float *);
void func_002DD318(float *, float *, float);
void func_002DCE08(Vec4, float *, Vec4);
float func_01B02160(s32);
void func_01B05360(Vec4, Vec4, Vec4);
void func_002DD1C8(float *, float *, float);
void func_002DD968(Vec4, Vec4, Vec4, float);
Ovl09315Task *func_01B042D0(void *);
void func_01B04498(Ovl09315Task *);
s32 func_002EFD78(void);
void func_01B04630(void *, void *, s32, s32, s32, void *, float);
void func_01B03DB8(void *, void *, void *);
void func_01B060B0(Vec4, s32, s32, float, float);
void func_01B04350(void *);

void ovl_09315_01b00c28(void *arg0) {
    float mat[16];
    Vec4 sp40;
    Vec4 sp50;
    Ovl09315Work *w = D_01B06318;
    Ovl09315Elem *e;
    void *tex;
    float ang;
    float lim;

    w->w1F44--;
    if (w->w1F44 > 0) {
        return;
    }

    w->w1F48--;
    tex = op_oef2_a_get(D_01B0BCC0, 9, 1);
    e = &w->elems[w->w1F48];
    {
        Ovl09315Sub *sub = &e->sub170;
        register float f15 __asm__("$f1");
        register s32 v16 __asm__("$2");
        register float f07 __asm__("$f0");
        func_01B01298(sub, tex);
        f15 = 1.5f;
        __asm__("" : "+f"(f15));
        v16 = 16;
        __asm__("" : "+r"(v16) : "f"(f15));
        f07 = 0.7f;
        __asm__("" : "+f"(f07) : "r"(v16));
        sub->w22C = v16;
        sub->f21C = f07;
        __asm__("" : "+f"(f15) : "m"(sub->f21C));
        sub->f220 = f15;
    }
    func_01B01250(e);

    func_01B01D10(0, e->v30, 1);
    e->v30[1] += func_002B3DB0(5.0f);

    sp50[0] = 0.0f;
    sp50[1] = 0.0f;
    sp50[2] = func_002B3DF8(2.0f) + 1.0f;
    sp50[3] = 1.0f;
    func_002DD128(mat);

    ang = w->f1F40 + func_002B3DB0(1.41371667f);
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    func_002DD318(mat, mat, ang);
    func_002DCE08(sp50, mat, sp50);

    e->v30[0] += sp50[0];
    e->v30[2] += sp50[2];

    lim = func_01B02160(0) + 5.0f;
    func_01B05360(sp40, e->v00, e->v30);

    func_002DD128(mat);
    func_002DD1C8(mat, mat, func_002B3DB0(1.5707964f));
    func_002DD318(mat, mat, sp40[1]);

    sp50[0] = 0.0f;
    sp50[1] = func_002B3DB0(40.0f);
    sp50[2] = 0.0f;
    sp50[3] = 1.0f;
    func_002DCE08(sp50, mat, sp50);

    func_002DD968(e->v10, e->v00, e->v30, 0.33f);
    VU0_LQC2(1, 0, e->v10);
    VU0_LQC2(2, 0, sp50);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, e->v10);
    e->v10[3] = 1.0f;
    if (e->v10[1] > lim) {
        e->v10[1] = lim;
    }

    func_002DD968(e->v20, e->v00, e->v30, 0.66f);
    sp50[0] = -sp50[0];
    sp50[1] = -sp50[1];
    sp50[2] = -sp50[2];
    VU0_LQC2(1, 0, e->v20);
    VU0_LQC2(2, 0, sp50);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, e->v20);
    e->v20[3] = 1.0f;
    if (e->v20[1] > lim) {
        e->v20[1] = lim;
    }

    e->w3C0 = 30;
    e->w3C4 = 0;
    {
        Ovl09315Task *t = func_01B042D0(D_01B01090);
        t->w14 = w->w1F48;
        func_01B04498(t);
    }

    w->w1F44 = (func_002EFD78() % 6) + 1;
    if (w->w1F48 <= 0) {
        Ovl09315S0 *s0 = &D_01B06490;
        register u8 *b1f00 __asm__("$17");
        register float *v __asm__("$18");
        func_01B04630(D_01B06320, s0, 1, 0x23, 0, D_01B04BD0, 0.18f);
        b1f00 = w->b1F00;
        v = w->v1EC0;
        {
            register s32 z __asm__("$4") = 0;
            __asm__ volatile("" : "+r"(z) : "r"(v));
            func_01B01D10(z, s0->vD0, 0);
        }
        s0->vD0[1] -= 3.0f;
        s0->fC4 = w->f1F40;
        func_01B03DB8(b1f00, D_01B0BCC0, D_01B004C8);
        {
            register float f05 __asm__("$f12") = 0.5f;
            register float f10 __asm__("$f13");
            __asm__ volatile("" : "+f"(f05));
            f10 = 1.0f;
            __asm__ volatile("" : "+f"(f10) : "f"(f05));
            __asm__ volatile("" : "+r"(b1f00) : "f"(f10));
            s0->p110 = b1f00;
            __asm__ volatile("" : "+r"(v) : "m"(s0->p110));
            func_01B060B0(v, 16, 60, f05, f10);
        }
        w->w1F4C = 1;
        w->v1EC0[0] = 0.7f;
        v[2] = 0.7f;
        func_01B04350(arg0);
    }
}
