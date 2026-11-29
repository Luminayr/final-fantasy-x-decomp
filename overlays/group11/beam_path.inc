/* Shared cubic beam path setup. Each effect supplies its model table and ID. */
#include "common.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

typedef struct {
    u8 pad00[0xD0];
    float vD0[4];
    u8 padE0[0x50];
    float v130[4];
    float v140[4];
    float v150[4];
    float v160[4];
    float v170[4];
    float f180;
    float f184;
    s32 s188;
} BeamPath;

extern u8 BEAM_MODEL_TABLE[];

extern void BEAM_DIRECTION(float *, float *, float *);
extern void func_002DD128(float (*)[4]);
extern void func_002DD270(float (*)[4], float (*)[4], float);
extern void func_002DD318(float (*)[4], float (*)[4], float);
extern void func_002DCE08(float *, float (*)[4], float *);
extern void BEAM_SETUP(void *, void *, s32, s32, s32, s32, float);

void BEAM_PATH_INIT(BeamPath *s0, float *s1, float *s2, float f20)
{
    float m00[4][4];
    float v40[4];
    float v50[4];
    float dx, dz;
    register float dy __asm__("$f3");
    float *v0;
    float *v1;

    BEAM_DIRECTION(v50, s1, s2);
    func_002DD128(m00);
    func_002DD270(m00, m00, v50[0]);
    func_002DD318(m00, m00, v50[1]);
    v40[0] = f20;
    v40[1] = 0.0f;
    v40[2] = 0.0f;
    v40[3] = 1.0f;
    func_002DCE08(v40, m00, v40);

    {
        register float x0 __asm__("$f0") = s1[0];
        register float x1 __asm__("$f1") = s2[0] - x0;
        register float y1 __asm__("$f3") = s2[1];
        register float y0 __asm__("$f2");
        float z1;
        register float z0 __asm__("$f5");
        __asm__("" : "+f"(x1), "+f"(y1));
        y0 = s1[1];
        __asm__("" : "+f"(y0) : "f"(x1));
        z1 = s2[2];
        __asm__("" : "+f"(z1) : "f"(y0));
        z0 = s1[2];
        __asm__("" : "+f"(z0) : "f"(z1));
        dx = x1 / 3.0f;
        dy = (y1 - y0) / 3.0f;
        dz = (z1 - z0) / 3.0f;
    }

    COPY_VEC(s0->v130, s1);

    v1 = s0->v140;
    v0 = s0->v160;
    __asm__("" : "+r"(v0) : "f"(dx));
    v1[0] = s1[0] + dx + v40[0];
    v1[1] = s1[1] + dy + v40[1];
    v1[2] = s1[2] + dz + v40[2];
    v1[3] = 1.0f;

    v1 = s0->v150;
    v1[0] = s1[0] + dx * 2.0f - v40[0];
    v1[1] = s1[1] + dy * 2.0f - v40[1];
    v1[2] = s1[2] + dz * 2.0f - v40[2];
    v1[3] = 1.0f;

    COPY_VEC(v0, s2);

    s0->s188 = 0x1E;
    s0->f184 = 1.0f / 30.0f;
    s0->f180 = 0.0f;

    COPY_VEC(s0->v170, s1);

    BEAM_SETUP(BEAM_MODEL_TABLE, s0, BEAM_MODEL_ID, 0, 0, 0, 0.05f);
    COPY_VEC(s0->vD0, s1);
}
