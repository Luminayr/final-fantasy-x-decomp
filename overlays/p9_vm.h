#ifndef FFX_P9_VM_H
#define FFX_P9_VM_H

#include "common.h"

/* Each opcode starts with a four-byte header. Further words depend on the opcode. */
typedef union P9Word P9Word;
union P9Word {
    struct {
        u16 opcode;
        u16 arg;
    } cmd;
    u16 half[2];
    s16 signedHalf[2];
    u32 value;
    s32 fixed;
    float *values;
    P9Word *address;
    void (*callback)(void);
    struct P8PObj *particle;
};

typedef struct {
    u32 unk00;
    P9Word *loop_pc[4];
    P9Word *call_pc[4];
    u32 w24, w28;
    P9Word reg[8];
    u16 loop_cnt[4];
    u16 wait;
    u8 state;
    u8 loop_sp;
    u8 call_sp;
} P9Vm;

#endif
