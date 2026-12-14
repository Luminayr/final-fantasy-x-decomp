#include "p9_vm.h"
#include "p8_types.h"

void func_01B06BD8(u32 a, u32 b, u32 c);
void func_01B06BE8(void);
void func_01B082F0(u32 a, u32 b);
void func_01B06228(s32 a, u32 b);

P9Word *func_01B0AB70(P9Vm *vm, P9Word *pc)
{
    func_01B06BD8(pc[1].value, pc[2].half[0], pc[2].half[1]);
    return pc + 3;
}

P9Word *func_01B0ABA8(P9Vm *vm, P9Word *pc)
{
    func_01B06BE8();
    return pc + 1;
}

P9Word *func_01B0ABD0(P9Vm *vm, P9Word *pc)
{
    func_01B082F0(pc[1].value, pc[2].value);
    return pc + 3;
}

P9Word *func_01B0AC00(P9Vm *vm, P9Word *pc)
{
    if (pc->cmd.arg == 1) {
        pc[1].particle->flags |= 1;
    } else {
        pc[1].particle->flags &= ~1;
    }
    return pc + 2;
}

P9Word *func_01B0AC30(P9Vm *vm, P9Word *pc)
{
    func_01B06228(pc->signedHalf[1], pc[1].value);
    return pc + 2;
}
