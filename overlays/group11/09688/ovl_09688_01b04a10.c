#include "scene.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

extern u8 D_01B0DBE0[];

extern void func_01B06CD8(float *a0, float *a1, s32 a2);
extern void func_01B04918(SceneMotion *a0, float *a1, s32 a2);
extern void func_01B0A0B8(void *a0, void *a1);
extern void func_01B09968(P8Task *);

void func_01B04A10(P8Task *a0)
{
    float v00[4];
    SceneMotion *ent = a0->arg.work;
    DirectGroup *subB = &D_01B0DCA8->subB;
    float t;
    float omt;
    s32 i;
    /* DEBT(REG): Preserve the rotation pointer across the interpolation loop. */
    register float *v280 __asm__("$18");

    if (ent->remaining > 0) {
        ent->remaining--;
    }
    t = (float)ent->remaining / (float)ent->duration;
    omt = 1.0f - t;
    v280 = ent->rotation;
    for (i = 0; i < 3; i++) {
        v00[i] = ent->end[i] * omt + ent->start[i] * t;
    }
    v00[3] = 1.0f;
    func_01B06CD8(v280, v00, 0x80);
    COPY_VEC(ent->object.trans.f, v00);
    if (ent->remaining <= 0) {
        /* DEBT(REG): Keep the cnt load in v1 before task removal. */
        register s32 cnt __asm__("$3");
        func_01B04918(ent, v280, subB->mode);
        func_01B0A0B8(D_01B0DBE0, ent);
        cnt = subB->completed;
        subB->completed = cnt + 1;
        func_01B09968(a0);
    }
}
