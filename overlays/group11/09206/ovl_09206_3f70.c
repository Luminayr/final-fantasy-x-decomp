#include "three_pass_mesh_state.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq $7, 0(%1)" : : "r"(dst), "r"(src) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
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
    copy_vec(obj->trans.f, s->restorePosition.f);
    obj->rot.v.y = s->heading;
    obj->trans.v.y -= 120.0f;

    copy_vec(s->poses[1].position.f, s->restorePosition.f);
    s->poses[1].position.v.y -= 100.0f;

    p8d0 = s->transforms[2].r;
    func_01B067D0(1, p8d0);
    copy_vec(s->poses[2].rotation.f, s->poses[1].rotation.f);
    copy_vec(s->poses[2].position.f, s->poses[1].position.f);
    func_01B06D50(1, p8d0, s->poses[2].rotation.f);
    copy_vec(s->transforms[2].r[3].f, s->poses[2].position.f);
}
