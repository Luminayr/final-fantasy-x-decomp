#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "oef_overlay.h"

extern HeapMgr D_HEAP;
extern HeapCfg D_CFG;
extern void func_002DD0C0(void *, void *);

void func_01B00A90(Slot80 *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    D_006A3924 = &D_HEAP;
    _pppStartPart(o, 0x1000, D_CFG.parts[id], 1);
    o->pose.angles[0] = (int)rx;
    o->pose.angles[1] = (int)ry;
    o->pose.position.x = x;
    o->pose.angles[2] = (int)rz;
    o->pose.position.y = y;
    o->pose.position.z = z;
    o->pose.scale[0] = sx;
    o->pose.scale[1] = sy;
    o->pose.scale[2] = sz;
    o->pose.position.w = 1.0f;
    o->slotIndex = 1;
    o->pose.angles[3] = 1;
    o->pose.scale[3] = 1.0f;
}

void func_01B00BA0(Slot80 *o)
{
    if (o->slotIndex != 0) {
        pppSetMatrix(o);
        func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
        func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
        D_006A3924 = &D_HEAP;
        if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
            o->slotIndex = 0;
        }
    }
}

void func_01B00C38(Slot80 *o)
{
    pppSetMatrix(o);
    func_002DD0C0(D_006A39B0, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_HEAP;
    if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
        o->slotIndex = 0;
    }
}

void func_01B00CB8(void *res)
{
    op_oef2_set2(res);
    func_002D02E8(res, 0, 1000, 0x100);
}
