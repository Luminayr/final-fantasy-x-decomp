#include "p9_vm.h"

void func_01B066E0(s32 a, float x, float y, float z, u32 b);
void func_01B06740(s32 a, float x, u32 b);

P9Word *func_01B0AF40(P9Vm *vm, P9Word *pc)
{
    func_01B066E0(
        pc->signedHalf[1],
        (float)(pc[1].fixed) * (1.0f / 4096.0f),
        (float)(pc[2].fixed) * (1.0f / 4096.0f),
        (float)(pc[3].fixed) * (1.0f / 4096.0f),
        pc[4].value);
    return pc + 5;
}

P9Word *func_01B0AFA0(P9Vm *vm, P9Word *pc)
{
    func_01B06740(
        pc->signedHalf[1],
        (float)(pc[1].fixed) * (1.0f / 4096.0f),
        pc[2].value);
    return pc + 3;
}
