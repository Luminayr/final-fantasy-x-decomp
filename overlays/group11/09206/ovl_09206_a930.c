#include "p9_vm.h"

void func_01B06F48(int a, u32 b, u32 c);

P9Word *func_01B0A930(P9Vm *vm, P9Word *pc)
{
    vm->state = P9_WAIT_FRAMES;
    vm->wait = pc->cmd.arg;
    return pc + 1;
}

P9Word *func_01B0A948(P9Vm *vm, P9Word *pc)
{
    return pc[1].address;
}

P9Word *func_01B0A950(P9Vm *vm, P9Word *pc)
{
    return vm->reg[pc->cmd.arg].address;
}

P9Word *func_01B0A968(P9Vm *vm, P9Word *pc)
{
    P9Word *next = pc + 1;
    vm->loop_cnt[vm->loop_sp] = pc->cmd.arg;
    vm->loop_pc[vm->loop_sp] = next;
    vm->loop_sp++;
    return next;
}

P9Word *func_01B0A9A8(P9Vm *vm, P9Word *pc)
{
    u8 idx = vm->loop_sp - 1;
    if (vm->loop_cnt[idx] != 0xFFFF) {
        vm->loop_cnt[idx]--;
    }
    if (vm->loop_cnt[idx] != 0) {
        return vm->loop_pc[idx];
    }
    vm->loop_sp--;
    return pc + 1;
}

P9Word *func_01B0AA10(P9Vm *vm, P9Word *pc)
{
    vm->call_pc[vm->call_sp] = pc + 2;
    vm->call_sp++;
    return pc[1].address;
}

P9Word *func_01B0AA38(P9Vm *vm, P9Word *pc)
{
    vm->call_sp--;
    return vm->call_pc[vm->call_sp];
}

P9Word *func_01B0AA58(P9Vm *vm, P9Word *pc)
{
    pc[1].callback();
    return pc + 2;
}

P9Word *func_01B0AA88(P9Vm *vm, P9Word *pc)
{
    vm->state = P9_WAIT_CALLBACK;
    vm->onWait = pc[1].vmCallback;
    return pc + 2;
}

P9Word *func_01B0AAA0(P9Vm *vm, P9Word *pc)
{
    vm->onTick = pc[1].vmCallback;
    return pc + 2;
}

P9Word *func_01B0AAB0(P9Vm *vm, P9Word *pc)
{
    vm->reg[pc->cmd.arg].value = pc[1].value;
    return pc + 2;
}

P9Word *func_01B0AAD0(P9Vm *vm, P9Word *pc)
{
    P9Word *next = pc + 1;
    vm->reg[pc->cmd.arg].address = next;
    return next;
}

P9Word *func_01B0AAF0(P9Vm *vm, P9Word *pc)
{
    vm->state = P9_STOPPED;
    return pc;
}

P9Word *func_01B0AB00(P9Vm *vm, P9Word *pc)
{
    func_01B06F48(pc->signedHalf[1], pc[1].value, pc[2].value);
    return pc + 3;
}
