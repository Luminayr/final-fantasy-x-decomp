#include "common.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    register void *d __asm__("$3") = dst;
    MMI_COPY_LQ_A3(d, src);
    MMI_COPY_SQ_A3(d);
}

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    float pos[4];
    float fE0;
    u8 padE4[0x2C];
    void *p110;
    u8 pad114[0x1C];
} Ovl09612Obj;

typedef struct {
    s32 w00;
    float f04;
    float f08;
    s32 w0C;
    float f10;
    float f14;
    s32 w18;
    u8 pad1C[8];
    s32 w24;
    u8 pad28[4];
    u16 h2C;
    u16 pad2E;
} Ovl09612Sub;

typedef struct {
    Ovl09612Obj obj[16];
    u8 pad1300[0x220];
    float vec1520[4];
    s32 arr1530[7];
    s32 arr154C[7];
    Ovl09612Sub sub1568;
    u8 pad1598[0x38];
    u8 buf15D0[0x1F0];
    u8 buf17C0[0x40];
    float f1800;
    s32 w1804;
} Ovl09612Work;

extern Ovl09612Work *D_01B0A568;
extern u8 D_01B0A3C0[];
extern u8 D_01C00070[];
extern u8 D_01B01008[];

void fn_01b05cb0(void *, void *, s32, s32, s32, s32, float);
void fn_01b05438(void *, void *, void *);
void fn_01b09748(void *, s32, float, float, s32);
void fn_01b09360(void *, s32);
void fn_01b09468(void *, s32);

void ovl_09612_2040(void) {
    Ovl09612Work *s1 = D_01B0A568;
    Ovl09612Obj *s4 = &s1->obj[2];
    s32 *v1;
    Ovl09612Sub *s0;

    s1->w1804 = 0;
    fn_01b05cb0(D_01B0A3C0, s4, 2, 50, 0, 0, 0.003f);
    copy_vec(s4->pos, s1->vec1520);
    s4->fC4 = s1->f1800;
    s4->pos[1] -= 0.2f;

    s4 = &s1->obj[1];
    fn_01b05cb0(D_01B0A3C0, s4, 1, 0, 0, 0, 0.035f);
    copy_vec(s4->pos, s1->vec1520);
    fn_01b05438(s1->buf17C0, D_01C00070, D_01B01008);
    s4->p110 = s1->buf17C0;
    s4->fC4 = s1->f1800;
    s4->pos[1] -= 0.5f;
    s4->fE0 = -0.7f;
    fn_01b09748(s1->buf15D0, 30, 1.0f, 0.5f, 0);

    v1 = s1->arr1530;
    v1[0] = 0;
    v1[1] = 80;
    v1[3] = 35;
    v1[2] = 0;
    fn_01b09360(v1, 28);

    v1 = s1->arr154C;
    v1[0] = 0;
    v1[1] = 80;
    v1[3] = 102;
    v1[2] = 40;
    fn_01b09360(v1, 76);

    s0 = &s1->sub1568;
    fn_01b09468(s0, 76);
    s0->f08 = s0->f04 = 1.0f;
    s0->w24 = 102;
    s0->h2C |= 3;
    s0->f10 = 4.0f;
    s0->w18 = 0;
    s0->f14 = 4.0f;
    s0->w0C = 0;
}
