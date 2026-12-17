#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

#include "../../types/SubObj.h"

#include "../../types/Ovl09494Work.h"

extern u8 D_01B0A228[];
extern Ovl09494Work *D_01B0A310;
extern int D_01B0A328;

extern void func_001072C0(int, int, int);
extern void func_00110310(int, float);

extern int func_01B03630(int);
extern void func_01B03918(int, void *);
extern void func_01B03CE8(int, int, void *);
extern void func_01B04A58(int, void *);
extern void func_01B04EB8(void *, void *);
extern void func_01B04FD8(int, void *, void *);
extern int func_01B06108(void *, void *, int, int, int, int, float);
extern void func_01B06578(void *, void *);
extern float func_01B08320(void);

void func_01B028B8(SubObj *o);
void func_01B02A88(SubObj *o);

void func_01B02790(void)
{
    func_01B04A58(1, 0);
}

void func_01B027A0(void)
{
    Ovl09494Work *w = D_01B0A310;
    float a;
    float b;
    int h;

    func_01B03918(2, &w->v1C10);
    a = w->f1F10 + 2.3561945f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    h = func_01B03630(2);
    b = 4.712389f - a;
    if (b > 3.1415927f) {
        b -= 6.2831855f;
    } else if (b < -3.1415927f) {
        b += 6.2831855f;
    }
    func_00110310(h, b);
}

void func_01B028B8(SubObj *o)
{
    float m0[16];
    float m1[16];
    Vec4 off;
    float s;

    func_01B04EB8(m0, m1);
    func_002DCF48(o->m80, m1);
    off.x = 0.0f;
    off.y = 0.0f;
    off.z = 5.0f;
    off.w = 1.0f;
    func_002DCE08(&o->vD0, o->m80, &off);
    o->vD0.w = 1.0f;
    s = func_01B08320() * 0.00100000005f;
    o->f6C = s;
    o->f68 = s;
    o->f64 = s;
    o->f60 = s;
    if (o->w118 >= 0x1C) {
        int a;
        if (o->w120 > 0) {
            o->w120--;
        }
        a = (o->w120 << 12) / 6;
        o->h76 = a;
        o->h74 = a;
        o->h72 = a;
        o->h70 = a;
    }
}

void func_01B029B0(void)
{
    Ovl09494Work *w = D_01B0A310;
    SubObj *s;
    int h;

    copy_vec(&w->v1BA0, &w->v1C10);
    h = func_01B03630(1);
    if (w->w1F1C != -1) {
        func_001072C0(h, 0, 0);
    }
    s = &w->s850;
    func_001072C0(h, func_01B03630(-1), 0x12);
    func_01B06108(D_01B0A228, s, 7, 0, 0, 0, 0.00100000005f);
    s->p104 = (void *)func_01B028B8;
    s->b126 = 2;
    s->w120 = 6;
}

int func_01B02A78(void)
{
    return D_01B0A328 == 0;
}

void func_01B02A88(SubObj *o)
{
    func_01B03CE8(1, 6, &o->vD0);
    o->p104 = 0;
}

void func_01B02AC0(void)
{
    Ovl09494Work *w = D_01B0A310;
    SubObj *s = &w->s5F0;

    func_01B06108(D_01B0A228, s, 5, 12, 0, 0, 0.00700000022f);
    s->fC0 = 0.785398185f;
    s->p104 = (void *)func_01B02A88;
    s->fC4 = w->f1F10;
}

void func_01B02B40(void)
{
    func_001072C0(func_01B03630(1), 0, 0);
}

void func_01B02B68(void)
{
    func_01B06578(D_01B0A228, &D_01B0A310->s850);
}
