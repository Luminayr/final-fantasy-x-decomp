#include "common.h"
#include "vu0.h"

#define copy_vec_m(dst, src) do { \
    MMI_COPY_LQ_A3(dst, src); \
    MMI_COPY_SQ_A3(dst); \
} while (0)

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

static inline void copy_vec_s3(void *dst, void *src) {
    register void *d __asm__("$19") = dst;
    MMI_COPY_LQ_A3(d, src);
    MMI_COPY_SQ_A3(d);
}

static inline void copy_vec_v1(void *dst, void *src) {
    register void *d __asm__("$3") = dst;
    MMI_COPY_LQ_A3(d, src);
    MMI_COPY_SQ_A3(d);
}

typedef struct {
    u8 pad00[0x14B0];
    u8 buf14B0[0x30];
    float vec14E0[4];
    u8 buf14F0[0x30];
    float vec1520[4];
    float vec1530[4];
    float vec1540[4];
    float vec1550[4];
    float vec1560[4];
    float vec1570[4];
    float vec1580[4];
    u8 pad1590[0x2B0];
    float f1840;
    u8 pad1844[8];
    s32 w184C;
} Ovl09348Work;

extern Ovl09348Work *D_01B0AB88;
extern s32 D_01B0AB7C;
extern s32 D_01B0AB5C;

void fn_01b03990(s32, float *, s32);
float fn_01b03868(s32);
void fn_01b04c00(s32, void *);
void fn_01b05180(s32, void *, void *);
void fn_01b046f8(s32, s32);
void fn_01b04658(s32, s32);
void fn_01b070e8(void *, void *, void *);

void ovl_09348_20a0(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    Ovl09348Work *s1 = D_01B0AB88;
    register float *s2 __asm__("$18");

    fn_01b03990(0, v0, 0);
    copy_vec(s1->vec1570, v0);
    v1[0] = 0.0f;
    v1[1] = fn_01b03868(0);
    {
        void *p = s1->vec1530;
        v1[2] = 0.0f;
        s2 = v1;
        copy_vec(p, s2);
    }
    copy_vec_s3(s1->vec1540, v0);
    fn_01b04c00(0, s1->buf14B0);
    fn_01b05180(0, s1->buf14B0, s2);
    copy_vec(s1->vec14E0, s1->vec1540);
    copy_vec_v1(s1->vec1550, s2);
    copy_vec(s1->vec1560, v0);
    s1->vec1560[1] += 47.0f;
    {
        register u8 *b14f0 __asm__("$16") = s1->buf14F0;
        fn_01b04c00(-1, b14f0);
        fn_01b05180(-1, b14f0, s2);
    }
    copy_vec(s1->vec1520, s1->vec1560);
    fn_01b046f8(-1, 1);
    fn_01b04658(-1, 0);
    s1->f1840 = v1[1];
    copy_vec(s1->vec1580, s1->vec1540);
    v2[0] = 0.0f;
    v2[1] = 0.0f;
    v2[2] = -5.0f;
    fn_01b070e8(s2, s1->vec1580, v2);
    s1->w184C = 0;
    D_01B0AB5C = 1;
    D_01B0AB7C = 1;
}
