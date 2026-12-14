#include "three_pass_mesh_state.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

extern MeshEffect09206 *D_01B0C888;
extern P8PppMgr D_01B0C700;

extern P8PObj *func_01B07E80(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void func_01B067D0(s32, void *);
extern void func_01B06D50(s32, void *, void *);

void func_01B03F70(void) {
    MeshEffect09206 *s = D_01B0C888;
    P8PObj *obj = &s->objects[2];
    /* DEBT(REG): Preserve the third transform in s2 across setup calls. */
    register P8Vec *p8d0 __asm__("$18");

    func_01B07E80(&D_01B0C700, obj, 2, 0, 0, 0, 0.2f);
    copy_vec(obj->trans.f, s->v9F0.f);
    obj->rot.v.y = s->heading;
    obj->trans.v.y -= 120.0f;

    copy_vec(s->v980.f, s->v9F0.f);
    s->v980.v.y -= 100.0f;

    p8d0 = s->transforms[2].r;
    func_01B067D0(1, p8d0);
    copy_vec(s->v990.f, s->v970.f);
    copy_vec(s->v9A0.f, s->v980.f);
    func_01B06D50(1, p8d0, s->v990.f);
    copy_vec(s->transforms[2].r[3].f, s->v9A0.f);
}
