#include "vu0.h"

typedef struct {
    float v00[4];
    float v10[4];
    float v20[4];
    float v30[4];
    float v40[4];
    float v50[4];
} Ent1B88;

typedef struct {
    char pad00[0x1F80];
    Ent1B88 ents[18];
    char pad2640[0x20];
    float m2660[16];
    char pad26A0[0x40];
    float v26E0[4];
} Work1B88;

typedef struct {
    char pad00[0x1C];
    void *f1C;
} Ret1B88;

extern u8 D_01B0B130[];
extern Work1B88 *D_01B0B1F8;
extern void func_01B01A40(void);
extern Ret1B88 *func_01B06F38(void *, s32);
extern void func_002DD128(float *);
extern void func_01B07910(float *, float *);
extern void func_002DCE38(float *, float *, float *);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DD998(float *, float *, float);
extern void func_01B07968(float *, float);
extern void func_01B01AE0(void *, float *);

void ovl_09649_01b01b88(void)
{
    float mtx[4][4];
    float v1[4];
    Work1B88 *w = D_01B0B1F8;
    Ent1B88 *e;
    s32 i;
    Ret1B88 *r;
    float *p30;

    func_01B01A40();
    e = w->ents;
    for (i = 0; i < 18; i++, e++) {
        r = func_01B06F38(D_01B0B130, i + 13);
        func_002DD128(&mtx[0][0]);
        func_01B07910(&mtx[0][0], e->v10);
        func_002DCE38(&mtx[0][0], w->m2660, &mtx[0][0]);
        func_002DCE08(v1, &mtx[0][0], e->v00);
        func_002DCE08(mtx[3], w->m2660, e->v00);

        VU0_LQC2(1, 0, mtx[3]);
        VU0_LQC2(2, 0, v1);
        VU0_OP("vsub.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, mtx[3]);

        func_002DD998(mtx[3], mtx[3], 0.045f);

        VU0_LQC2(1, 0, mtx[3]);
        VU0_LQC2(2, 0, w->v26E0);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, mtx[3]);

        p30 = e->v30;
        VU0_LQC2(1, 0, mtx[3]);
        VU0_LQC2(2, 0, p30);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, mtx[3]);

        func_01B07968(&mtx[0][0], 0.045f);
        func_01B01AE0(r->f1C, &mtx[0][0]);
    }
}
