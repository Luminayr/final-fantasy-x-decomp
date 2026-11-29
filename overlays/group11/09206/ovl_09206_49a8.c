#include "common.h"
#include "vu0.h"

static inline void copy_vec_v1(void *dst, void *src) {
    register void *d __asm__("$3") = dst;
    MMI_COPY_LQ_A3(d, src);
    MMI_COPY_SQ_A3(d);
}

#define copy_vec_m(dst, src) do { \
    MMI_COPY_LQ_A3(dst, src); \
    MMI_COPY_SQ_A3(dst); \
} while (0)

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    float fC8;
    u8 padCC[0x04];
    float pos[4];
    float fE0;
    u8 padE4[0x4C];
} Ovl09206Obj;

typedef struct {
    u8 pad00[0x80];
    u8 b80, b81, b82, b83;
    u8 b84, b85, b86, b87;
    s32 w88;
    u8 pad8C[0x0C];
    u8 b98;
    u8 b99;
} Ovl09206Eff;

typedef struct {
    u8 pad00[0xF0];
    u8 bF0, bF1, bF2, bF3;
    u8 padF4[4];
    s32 wF8;
    float fFC;
    s32 w100;
    u8 pad104[0x0C];
    s32 w110;
    u8 pad114[0x0C];
    s32 w120;
    u16 h124;
    u16 pad126;
} Ovl09206Wave;

typedef struct {
    Ovl09206Obj obj[7]; /* 0x000..0x84F */
    u8 buf850[0x40];
    u8 buf890[0x80];
    u8 buf910[0x30];
    float vec940[4];
    float vec950[4];
    float vec960[4];
    float vec970[4];
    float vec980[4];
    u8 pad990[0x20];
    float vec9B0[4];
    float vec9C0[4];
    float vec9D0[4];
    float vec9E0[4];
    float vec9F0[4];
    u8 padA00[0x7850];
    Ovl09206Eff eff8250;
    u8 pad82EC[0x1D4];
    Ovl09206Wave wave84C0;
    u8 pad85E8[0x20];
    float f8608;
    u8 pad860C[0x1C];
    s32 w8628;
} Ovl09206Work;

extern Ovl09206Work *D_01B0C888;
extern u8 D_01B0C700[];

void fn_01b07e80(void *, void *, s32, s32, s32, s32, float);
void fn_01b06d50(s32, void *, void *);
void fn_01b067d0(s32, void *);
void fn_01b06650(s32, s32);
void fn_01b0b530(void *, s32);
void fn_01b0c258(void *, s32);
void func_00118098(s32, s32);

void ovl_09206_49a8(void) {
    Ovl09206Work *s3 = D_01B0C888;
    Ovl09206Obj *s2 = &s3->obj[4];
    float a, b;

    fn_01b07e80(D_01B0C700, s2, 0, 0, 0, 0, 0.0007f);
    copy_vec_v1(s2->pos, s3->vec9E0);
    s2->fC4 = s3->f8608;
    s2->pos[1] -= 15.0f;

    s2 = &s3->obj[5];
    fn_01b07e80(D_01B0C700, s2, 0, 0, 0, 0, 0.000525f);
    copy_vec_v1(s2->pos, s3->vec9E0);
    a = s3->f8608 + 0.785398185f;
    if (a > 3.14159274f) {
        a -= 6.28318548f;
    } else if (a < -3.14159274f) {
        a += 6.28318548f;
    }
    s2->fC4 = a;
    s2->fC8 = 0.785398185f;
    s2->fE0 = 15.0f;
    s2->pos[1] -= 15.0f;

    s2++;
    fn_01b07e80(D_01B0C700, s2, 0, 0, 0, 0, 0.00035f);
    copy_vec_v1(s2->pos, s3->vec9E0);
    b = s3->f8608 + -0.785398185f;
    if (b > 3.14159274f) {
        b -= 6.28318548f;
    } else if (b < -3.14159274f) {
        b += 6.28318548f;
    }
    s2->fC4 = b;
    s2->fC8 = -0.785398185f;
    s2->pos[1] -= 15.0f;
    s2->fE0 = -15.0f;

    if (s3->w8628 == 1) {
        fn_01b06d50(-1, s3->buf890, s3->vec970);
        copy_vec_m(s3->vec980, s3->vec9F0);
    }

    fn_01b067d0(2, s3->buf910);
    copy_vec(s3->vec9B0, s3->vec970);
    copy_vec(s3->vec9C0, s3->vec980);
    fn_01b06d50(2, s3->buf910, s3->vec9B0);
    copy_vec(s3->vec940, s3->vec9C0);
    fn_01b06650(2, 1);

    {
        Ovl09206Eff *v0 = &s3->eff8250;
        v0->b82 = 128;
        v0->b81 = 128;
        v0->b80 = 128;
        v0->b83 = 128;
        v0->b84 = 128;
        v0->b85 = 128;
        v0->b86 = 128;
        v0->b98 = 72;
        v0->b87 = 0;
        v0->w88 = 0;
        v0->b99 = 0;
        fn_01b0b530(v0, 24);
    }

    {
        Ovl09206Wave *v0 = &s3->wave84C0;
        v0->bF0 = 128;
        v0->bF1 = 128;
        v0->bF2 = 128;
        v0->bF3 = 48;
        v0->h124 = 4;
        v0->fFC = 0.05f;
        v0->w120 = 0;
        v0->w110 = 0;
        v0->wF8 = 0;
        v0->w100 = 0;
        fn_01b0c258(v0, 50);
    }

    func_00118098(0, 0);
    func_00118098(1, 0);
}
