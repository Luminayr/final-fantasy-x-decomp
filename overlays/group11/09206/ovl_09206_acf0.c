#include "p9_vm.h"
#include "p9_camera.h"

void func_01B09BA0(u32 id);
P9Camera *func_01B09BE8(int id);
void func_01B09D00(P9Camera *slot, int sel, float *src, int count, int n);

P9Word *func_01B0ACF0(P9Vm *vm, P9Word *pc)
{
    func_01B09BA0(pc->cmd.arg);
    return pc + 1;
}

P9Word *func_01B0AD20(P9Vm *vm, P9Word *pc)
{
    P9Camera *s = func_01B09BE8(pc->cmd.arg);
    s->screenDepth = *pc[1].values;
    return pc + 2;
}

P9Word *func_01B0AD58(P9Vm *vm, P9Word *pc)
{
    P9Camera *s = func_01B09BE8(pc->cmd.arg);
    float *v = pc[1].values;
    float x = v[0];
    float y = v[1];
    float z = v[2];
    s->ref1.x = x;
    s->ref1.y = y;
    s->ref1.z = z;
    return pc + 2;
}

P9Word *func_01B0ADA8(P9Vm *vm, P9Word *pc)
{
    P9Camera *s = func_01B09BE8(pc->cmd.arg);
    float *v = pc[1].values;
    float x = v[0];
    float y = v[1];
    float z = v[2];
    s->ref0.x = x;
    s->ref0.y = y;
    s->ref0.z = z;
    return pc + 2;
}

P9Word *func_01B0ADF8(P9Vm *vm, P9Word *pc)
{
    P9Camera *s = func_01B09BE8(pc->cmd.arg);
    s->roll = *pc[1].values;
    return pc + 2;
}

P9Word *func_01B0AE30(P9Vm *vm, P9Word *pc)
{
    P9Camera *s = func_01B09BE8(pc->cmd.arg);
    func_01B09D00(s, pc[1].value, pc[2].values, pc[3].value, pc[4].value);
    return pc + 5;
}
