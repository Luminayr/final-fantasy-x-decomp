#include "three_pass_mesh_state.h"
#include "vu0.h"

extern P8PppMgr D_01B0BF48;
extern MeshEffect09630 *D_01B0C0B0;

extern P8PObj *func_01B076C8(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void func_01B06018(s32, void *);
extern void func_01B06598(s32, void *, void *);

void func_01B03C08(void) {
    MeshEffect09630 *s0 = D_01B0C0B0;
    P8PObj *s1 = &s0->objects[2];
    float *s3;
    /* DEBT(REG): Retain the second matrix in s2 across transform calls. */
    register P8Vec *s2 __asm__("$18");

    func_01B076C8(&D_01B0BF48, s1, 2, 0, 0, 0, 0.2f);
    MMI_COPY_LQ_A3(s1->trans.f, s0->v990.f);
    MMI_COPY_SQ_A3(s1->trans.f);
    *(s1->rot.f + 1) = s0->heading;
    *(s1->trans.f + 1) -= 120.0f;
    s3 = s0->v920.f;
    MMI_COPY_LQ_A3(s3, s0->v990.f);
    MMI_COPY_SQ_A3(s3);
    s0->v920.v.y -= 100.0f;
    s2 = s0->transforms[1].r;
    func_01B06018(1, s2);
    MMI_COPY_LQ_A3(s0->v930.f, s0->v910.f);
    MMI_COPY_SQ_A3(s0->v930.f);
    MMI_COPY_LQ_A3(s0->v940.f, s3);
    MMI_COPY_SQ_A3(s0->v940.f);
    func_01B06598(1, s2, s0->v930.f);
    MMI_COPY_LQ_A3(s0->transforms[1].r[3].f, s0->v940.f);
    MMI_COPY_SQ_A3(s0->transforms[1].r[3].f);
}
