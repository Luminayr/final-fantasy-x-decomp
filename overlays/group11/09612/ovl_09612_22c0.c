#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    float pos[4];
    u8 padE0[0x50];
} Ovl09612Obj;

typedef struct {
    Ovl09612Obj obj[16];
    u8 pad1300[0x220];
    float vec1520[4];
    u8 pad1530[0x2D0];
    float f1800;
    u8 pad1804[4];
    float f1808;
} Ovl09612Work;

extern Ovl09612Work *D_01B0A568;
extern u8 D_01B0A408[];
extern u8 D_01B0A448[];

void fn_01b05cb0(void *, void *, s32, s32, s32, s32, float);

static inline void copy_vec(void *dst, void *src) {
    register void *d __asm__("$3") = dst;
    MMI_COPY_LQ_A3(d, src);
    MMI_COPY_SQ_A3(d);
}

void ovl_09612_22c0(void) {
    Ovl09612Work *s0 = D_01B0A568;
    Ovl09612Obj *s2 = &s0->obj[3];
    float f22 = s0->f1800;

    fn_01b05cb0(D_01B0A408, s2, 0, 0, 0, 0, 0.04f);
    copy_vec(s2->pos, s0->vec1520);
    s2->fC4 = f22;
    s2->pos[1] += 65.0f;

    s2 = &s0->obj[5];
    fn_01b05cb0(D_01B0A448, s2, 0, 0, 0, 0, 0.04f);
    copy_vec(s2->pos, s0->vec1520);
    s2->fC4 = f22;
    s2->pos[1] += 65.0f;
    s0->f1808 = 0.0f;
}
