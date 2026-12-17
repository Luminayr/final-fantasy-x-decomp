#include "common.h"

#include "ovl_resident.h"
#include "../../types/OvlState.h"

extern OvlState *D_01B0BD58;

extern void func_01B07368(void *);
extern void *func_01B093B0(int);

void func_01B045D0(void)
{
    OvlState *s = D_01B0BD58;

    if (s->task6270 != 0) {
        func_01B07368(s->task6270);
        s->task6270 = 0;
    }
}

void func_01B04610(float *out)
{
    float mtx[16];
    OvlState *s = D_01B0BD58;

    func_002DCF48(mtx, func_01B093B0(0));
    func_002DCE08(out, mtx, s->vec9F0);
}
