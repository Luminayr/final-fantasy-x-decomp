#ifndef FFX_P9_VM_H
#define FFX_P9_VM_H

#include "common.h"

/* Each opcode starts with a four-byte header. Further words depend on the opcode. */
typedef union P9Word P9Word;
typedef struct P9Vm P9Vm;
typedef void (*P9VmCallback)(P9Vm *);
typedef P9Word *(*P9Opcode)(P9Vm *, P9Word *);

enum {
    P9_STOPPED = 0,
    P9_RUNNING = 1,
    P9_WAIT_FRAMES = 2,
    P9_WAIT_CALLBACK = 3
};

union P9Word {
    struct {
        u16 opcode;
        u16 arg;
    } cmd;
    u16 half[2];
    s16 signedHalf[2];
    u32 value;
    s32 fixed;
    s32 number;
    float *values;
    P9Word *address;
    void (*callback)(void);
    int (*predicate)(void);
    P9VmCallback vmCallback;
    struct P8PObj *particle;
};

struct P9Vm {
    P9Word *pc;
    P9Word *loop_pc[4];
    P9Word *call_pc[4];
    P9VmCallback onWait;  /* 0x24, state 3 only */
    P9VmCallback onTick;  /* 0x28, after either wait, even on the resume tick */
    P9Word reg[8];
    u16 loop_cnt[4];
    u16 wait;
    u8 state;
    u8 loop_sp;
    u8 call_sp;
};

#endif
