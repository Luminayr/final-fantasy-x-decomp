#include "scene.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

extern u8 D_01B0DBE0[];

extern void func_01B04018(s32 a0, float *a1);
extern void func_01B06CD8(float *a0, float *a1, s32 a2);
extern void func_01B04308(SceneMotion *a0, float *a1, s32 a2);
extern void func_01B0A0B8(void *a0, void *a1);
extern void func_01B09968(P8Task *);
extern void func_002DD128(float (*m)[4]);
extern void func_01B067B8(SeededTrail *a0, float (*m)[4], float *v);

void func_01B04400(P8Task *a0)
{
    float m00[4][4];
    float v40[4];
    SceneMotion *ent = a0->arg.work;
    TrailGroup *sub = &D_01B0DCA8->subA;
    SeededTrail *trail = &ent->trail;

    if (ent->remaining > 0) {
        ent->remaining--;
    }

    if (ent->remaining >= 0) {
        /* DEBT(REG): Preserve the rotation pointer across the interpolation loop. */
        register float *v280 __asm__("$21") = ent->rotation;
        float t = (float)ent->remaining / (float)ent->duration;
        float omt = 1.0f - t;
        s32 i;
        for (i = 0; i < 3; i++) {
            v40[i] = ent->end[i] * omt + ent->start[i] * t;
        }
        v40[3] = 1.0f;
        func_01B04018(sub->mode, v40);
        func_01B06CD8(v280, v40, 0x80);
        COPY_VEC(ent->object.trans.f, v40);
        if (ent->remaining == 0) {
            /* DEBT(REG): Keep the mode load in v1 before task removal. */
            register s32 mode __asm__("$3");
            func_01B04308(ent, v280, sub->mode);
            func_01B0A0B8(D_01B0DBE0, ent);
            mode = sub->mode;
            if (mode == 0) {
                ent->remaining--;
            } else {
                sub->completed++;
                func_01B09968(a0);
                return;
            }
        }
    } else {
        if (trail->steps <= 0) {
            sub->completed++;
            func_01B09968(a0);
            return;
        }
        trail->steps--;
        COPY_VEC(v40, ent->end);
    }

    if (sub->mode == 0) {
        func_002DD128(m00);
        m00[2][2] = 0.2f;
        m00[1][1] = 0.2f;
        m00[0][0] = 0.2f;
        func_01B067B8(trail, m00, v40);
    }
}
