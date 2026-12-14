#include "p9_vm.h"

#define CAMERA_RANDOM fn_002b3db0
#define CAMERA_SHAKE ovl_09478_01b0e5c0
#include "p9_camera_shake.inc.c"

P9Word *ovl_09478_01b0e6a0(P9Vm *a0, P9Word *a1) {
    a0->state = P9_WAIT_FRAMES;
    a0->wait = a1->cmd.arg;
    return a1 + 1;
}

P9Word *ovl_09478_01b0e6b8(P9Vm *a0, P9Word *a1) {
    return a1[1].address;
}

P9Word *ovl_09478_01b0e6c0(P9Vm *a0, P9Word *a1) {
    return a0->reg[a1->cmd.arg].address;
}

P9Word *ovl_09478_01b0e6d8(P9Vm *a0, P9Word *a1) {
    P9Word *ret = a1 + 1;
    a0->loop_cnt[a0->loop_sp] = a1->cmd.arg;
    a0->loop_pc[a0->loop_sp] = ret;
    a0->loop_sp++;
    return ret;
}

P9Word *ovl_09478_01b0e718(P9Vm *a0, P9Word *a1) {
    u8 idx = a0->loop_sp - 1;
    if (a0->loop_cnt[idx] != 0xFFFF) {
        a0->loop_cnt[idx]--;
    }
    if (a0->loop_cnt[idx] != 0) {
        return a0->loop_pc[idx];
    }
    a0->loop_sp--;
    return a1 + 1;
}

P9Word *ovl_09478_01b0e780(P9Vm *a0, P9Word *a1) {
    a0->call_pc[a0->call_sp] = a1 + 2;
    a0->call_sp++;
    return a1[1].address;
}

P9Word *ovl_09478_01b0e7a8(P9Vm *a0) {
    a0->call_sp--;
    return a0->call_pc[a0->call_sp];
}
