#include "common.h"

typedef float Vec4[4] __attribute__((aligned(16)));
typedef Vec4 Mat4[4] __attribute__((aligned(16)));

typedef struct {
    int w00;
    void *p04;
    u8 b08;
    u8 b09;
    u8 pad0A[6];
    int w10;
    int w14;
    u8 b18;
    u8 b19;
    u8 b1A;
    u8 b1B;
    u8 b1C;
    u8 b1D;
    u8 b1E;
    u8 b1F;
    u8 pad20[4];
    void *p24;
    void *p28;
    u8 pad2C[0x20];
    u8 b4C;
    u8 b4D;
    u8 pad4E[0x22];
} OvlDraw70;

extern float D_01B00760;
extern void *D_01B00784;
extern void *D_01B007B8;
extern void *D_01B007C4;
extern u8 D_01B00A50[];
extern int D_01B03418;
extern int D_01B0341C;
extern int D_01B03420;
extern int D_01B03424;

extern void *func_002B49A0(void *, int, int);
extern void func_002DD128(void *);
extern void *func_002EF0D0(void *, int, int);
extern void func_01B04E38(void *, float);
extern void func_002DCE38(void *, void *, void *);
int func_002B7CE8(void *mdc, void *req, void *m2, void *m3, void *m4, void *a5, float scale, void *m6);

static __inline__ void set_draw(OvlDraw70 *d, void **tex, int *frame, int intensity, int blend)
{
    d->p04 = *tex;
    d->b4C = intensity;
    d->b08 = blend;
    d->w14 = *frame;
}

void func_01B034F8(float f0) {
    Mat4 m0;
    Mat4 m1;
    Mat4 m2;
    OvlDraw70 d;
    Mat4 m3;
    void *res;

    res = func_002B49A0(D_01B007C4, 2, 5);
    func_002DD128(m1);
    func_002DD128(m2);
    m1[0][0] = 0.0010000001f;
    m1[1][1] = 0.0010000001f;
    m1[2][2] = 0.0010000001f;
    func_002EF0D0(&d, 0, sizeof(d));
    d.w00 = 28;
    d.b18 = 200;
    d.b19 = 30;
    d.b1A = 50;
    d.b1B = (u8)(f0 * 128.0f);
    set_draw(&d, &D_01B007B8, &D_01B0341C, -128, 68);
    d.b1F = 0;
    d.b1E = 0;
    d.b1D = 0;
    d.b1C = 0;
    d.b4D = 0;
    d.b09 = 0;
    d.w10 = D_01B03418;
    *(volatile int *)&D_01B03418 = D_01B03418 + D_01B03420 + D_01B03424;

    d.p28 = m2;
    d.p24 = m2;
    func_01B04E38(m3, D_01B00760 * 0.0010000001f);
    func_002DCE38(m0, D_01B00A50, m3);
    func_002B7CE8(D_01B00784, &d, m0, 0, 0, res, 0.0f, m1);
}
