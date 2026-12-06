#include "vu0.h"

typedef struct {
    float v00[4];
    float v10[4];
    float v20[4];
    float v30[4];
    float v40[4];
    float v50[4];
} Ent1F70;

typedef struct {
    char pad00[0x2EC0];
    Ent1F70 ents[18];
    char pad3580[0x20];
    float m35A0[16];
    char pad35E0[0x40];
    float v3620[4];
} Work1F70;

typedef struct {
    char pad00[0x1C];
    void *f1C;
} Ret1F70;

extern u8 D_01B0BB70[];
extern Work1F70 *D_01B0BC98;
extern void func_01B01E40(void);
extern Ret1F70 *func_01B07870(void *, s32);
extern void func_002DD128(float *);
extern void func_01B08248(float *, float *);
extern void func_002DCE38(float *, float *, float *);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DD998(float *, float *, float);
extern void func_01B082A0(float *, float);
extern void func_01B01EE0(void *, float *);

void ovl_09607_01b01f70(void)
{
    float mtx[4][4];
    float v1[4];
    Work1F70 *w;
    Ent1F70 *e;
    s32 i;
    Ret1F70 *r;
    float *p30;

    func_01B01E40();
    w = D_01B0BC98;
    e = w->ents;
    for (i = 0; i < 18; i++, e++) {
        r = func_01B07870(D_01B0BB70, i + 17);
        func_002DD128(&mtx[0][0]);
        func_01B08248(&mtx[0][0], e->v10);
        func_002DCE38(&mtx[0][0], w->m35A0, &mtx[0][0]);
        func_002DCE08(v1, &mtx[0][0], e->v00);
        func_002DCE08(mtx[3], w->m35A0, e->v00);

        VU0_LQC2(1, 0, mtx[3]);
        VU0_LQC2(2, 0, v1);
        VU0_OP("vsub.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, mtx[3]);

        func_002DD998(mtx[3], mtx[3], 0.045f);

        VU0_LQC2(1, 0, mtx[3]);
        VU0_LQC2(2, 0, w->v3620);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, mtx[3]);

        p30 = e->v30;
        VU0_LQC2(1, 0, mtx[3]);
        VU0_LQC2(2, 0, p30);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, mtx[3]);

        func_01B082A0(&mtx[0][0], 0.045f);
        func_01B01EE0(r->f1C, &mtx[0][0]);
    }
}
