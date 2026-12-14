#include "ffx/particle_step.h"
#include "common.h"

typedef struct {
    u8 pad00[0x76];
    u16 h76;
} ObjB170;

extern s32 D_01B0A8D0;
extern float D_01B003E8;
extern float D_01B003EC;
extern u8 D_01B004F8[];
extern void *D_006A3924;
extern float D_006A3930[4][4];
extern float D_006A3970[4][4];
extern float D_006A39B0[4][4];
extern float D_006A3A70[4][4];
extern float D_006A3AB0[4][4];

extern void func_001AACA0(float (*)[4]);
extern void func_001A9EE0(float (*)[4]);
extern void func_002DCF48(float (*)[4], float (*)[4]);
extern void func_002DD0C0(float (*)[4], float (*)[4]);
extern void func_002DD128(float (*)[4]);
extern void func_002DCE38(float (*)[4], float (*)[4], float (*)[4]);
extern void func_002DCE08(float *, float (*)[4], float *);
extern s32 func_00267FA0(ObjB170 *, s32);
extern void func_00267530(ObjB170 *);

static inline void set_ctx(void *p)
{
    D_006A3924 = p;
}

s32 ovl_09064_01b0b170(ObjB170 *a0)
{
    float m00[4][4];
    float m40[4][4];
    float m80[4][4];
    float vC0[4];

    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    func_002DCF48(m40, D_006A3970);
    func_002DD0C0(m00, m40);
    func_002DD128(m80);

    m80[2][2] = 0.13197001f;
    m80[1][1] = 0.13197001f;
    m80[0][0] = 0.13197001f;
    func_002DCE38(m00, m00, m80);

    if (D_01B0A8D0 >= 76) {
        D_01B003E8 -= D_01B003EC;
        D_01B003EC += 1.0f;
        a0->h76 = (u16)((float)a0->h76 * 0.800000012f);
    }

    vC0[0] = 0.0f;
    vC0[1] = 0.0f;
    vC0[2] = D_01B003E8;
    vC0[3] = 0.0f;
    func_002DCE08(vC0, m40, vC0);

    m00[3][0] += vC0[0];
    m00[3][1] += vC0[1];
    m00[3][2] += vC0[2];
    func_002DD0C0(D_006A3930, m00);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);

    set_ctx(D_01B004F8);
    if (func_00267FA0(a0, PARTICLE_STEP_CALLBACKS) != 0) {
        set_ctx(D_01B004F8);
        func_00267530(a0);
        return 0;
    }
    return 1;
}
