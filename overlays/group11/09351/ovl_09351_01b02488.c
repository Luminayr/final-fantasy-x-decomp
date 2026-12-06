#include "vu0.h"

typedef struct {
    float v00[4];
    float v10[4];
    float v20[4];
    float v30[4];
    float v40[4];
    float v50[4];
} Ent2488;

typedef struct {
    char pad00[0x1730];
    Ent2488 ents[18];
    char pad1DF0[0x20];
    float m1E10[16];
    char pad1E50[0x40];
    float v1E90[4];
} Work2488;

typedef struct {
    char pad00[0x1C];
    void *f1C;
} Ret2488;

extern u8 D_01B0D6B8[];
extern Work2488 *D_01B0E828;
extern void func_01B02340(void);
extern Ret2488 *func_01B09098(void *, s32);
extern void func_002DD128(float *);
extern void func_01B09A70(float *, float *);
extern void func_002DCE38(float *, float *, float *);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DD998(float *, float *, float);
extern void func_01B09AC8(float *, float);
extern void func_01B023E0(void *, float *);

void ovl_09351_01b02488(void)
{
    float mtx[4][4];
    float v1[4];
    Work2488 *w;
    Ent2488 *e;
    s32 i;
    Ret2488 *r;
    float *p30;

    func_01B02340();
    w = D_01B0E828;
    e = w->ents;
    for (i = 0; i < 18; i++, e++) {
        r = func_01B09098(D_01B0D6B8, i + 26);
        func_002DD128(&mtx[0][0]);
        func_01B09A70(&mtx[0][0], e->v10);
        func_002DCE38(&mtx[0][0], w->m1E10, &mtx[0][0]);
        func_002DCE08(v1, &mtx[0][0], e->v00);
        func_002DCE08(mtx[3], w->m1E10, e->v00);

        VU0_LQC2(1, 0, mtx[3]);
        VU0_LQC2(2, 0, v1);
        VU0_OP("vsub.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, mtx[3]);

        func_002DD998(mtx[3], mtx[3], 0.045f);

        VU0_LQC2(1, 0, mtx[3]);
        VU0_LQC2(2, 0, w->v1E90);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, mtx[3]);

        p30 = e->v30;
        VU0_LQC2(1, 0, mtx[3]);
        VU0_LQC2(2, 0, p30);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, mtx[3]);

        func_01B09AC8(&mtx[0][0], 0.045f);
        func_01B023E0(r->f1C, &mtx[0][0]);
    }
}
