#include "particle_bindings.h"
#include "v6_runtime.h"

extern PartPointers D_01B00650;
extern HeapMgr D_01B0A8D0;

void func_01B01038(OvlR6Obj *o)
{
    HeapMgr *m = &D_01B0A8D0;

    if (m->res == 0) {
        pppInitEnv(m, 0, o->heapBuffer, o->heapSize);
        if (D_007649A0 != 0) {
            func_00293D48((int)m, 0x8003);
        }
    }
}

void func_01B010A0(ScriptWork *work, void *context)
{
    bindPartData(&D_01B00650, work, context);
}
