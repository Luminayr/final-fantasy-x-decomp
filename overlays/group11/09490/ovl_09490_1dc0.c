#include "trail_flight.h"
#include "vu0.h"

extern TrailScene *D_01B0B398;
extern P8PppMgr D_01B0B2D0;
extern s32 D_01B00938[];
extern s32 D_01B00948[];

extern void func_01B03E00(float *);
extern s32 func_01B04838(s32);
extern P8PObj *func_01B07360(P8PppMgr *, P8PObj *, s32, s32, s32, P8PObjFn, float);
extern int func_01B07828(P8PppMgr *, P8PObj *);
extern void func_01B07978(P8PObj *);

void func_01B01DC0(void) {
    TrailScene *work = D_01B0B398;
    TrailGroup *sub = &work->group;
    P8PObj *elem;
    s32 idx;

    if (sub->mode != 0) {
        func_01B07828(&D_01B0B2D0, sub->source);
    }
    idx = D_01B00938[sub->mode];
    elem = &work->objects[idx];
    func_01B07360(&D_01B0B2D0, elem, idx, 0, 0, 0, 0.2f);
    func_01B03E00(elem->trans.f);
    *(elem->rot.f + 1) = work->yaw;
    elem->offset.v.y = 3.0f;
    elem->offset.v.z = -3.0f;
}

void func_01B01E90(TrailFlight *obj, float *vec, s32 idx) {
    P8PObj *elem = &obj->impact;

    func_01B07360(&D_01B0B2D0, elem, D_01B00948[idx], 0, 0, func_01B07978, 0.2f);
    MMI_COPY_LQ_A3(elem->trans.f, obj->end);
    MMI_COPY_SQ_A3(elem->trans.f);
    /* EE GCC allocates the object and impact pointers differently for named lanes. */
    *elem->rot.f = vec[0];
    *(elem->rot.f + 1) = vec[1];
    elem->param.chr = func_01B04838(obj->target);
}
