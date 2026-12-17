#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "oef_overlay.h"

extern HeapMgr D_01B0CA20;
extern PppPdt **D_01B1D4D0;

void func_002B2A80(void *p, int a, int b, int c);

void func_01B043B8(Slot80 *o, int id,
    float x, float y, float z, float rx, float ry, float rz,
    float sx, float sy, float sz)
{
    D_006A3924 = &D_01B0CA20;
    _pppStartPart(o, 0x1000, D_01B1D4D0[id], 1);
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

void func_01B044C8(Slot80 *o)
{
    if (o->slotIndex != 0) {
        pppSetMatrix(o);
        func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
        func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
        D_006A3924 = &D_01B0CA20;
        if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
            o->slotIndex = 0;
        }
    }
}

#define SHARED_FN func_01B04560
#include "shared/func_01B047B8_09559.inc.c"
#undef SHARED_FN

#define SHARED_FN func_01B04650
#include "shared/func_01B048A8_09559.inc.c"
#undef SHARED_FN
