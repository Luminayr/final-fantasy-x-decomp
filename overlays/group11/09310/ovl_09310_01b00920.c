#include "common.h"

typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef union {
    u128 q;
    u64 d[2];
    u32 w[4];
} Qword;

extern void func_002DA610(s32 a0, s32 a1);
extern void *func_002DB6D8(s32 a0);
extern void func_002DBA28(void *ch, void *pkt);

void ovl_09310_01b00920(void)
{
    void *ch;
    Qword *spad;

    func_002DA610(0, 0);
    ch = func_002DB6D8(2);

    spad = (Qword *)0x70000000;
    spad->q = 0;
    spad->w[0] = 0x70000005;

    spad = (Qword *)0x70000010;
    spad->q = 0;
    spad->d[0] = 0x1000000000008004UL;
    spad->d[1] = 14;

    spad = (Qword *)0x70000020;
    spad->d[0] = 0x0005000DUL;
    spad->d[1] = 71;

    spad = (Qword *)0x70000030;
    spad->d[0] = 33;
    spad->d[1] = 20;

    spad = (Qword *)0x70000040;
    spad->d[0] = 0x31000108UL;
    spad->d[1] = 78;

    spad = (Qword *)0x70000050;
    spad->d[0] = 0;
    spad->d[1] = 8;

    func_002DBA28(ch, (void *)0xF0000000);
    func_002DA610(0, 0);
}
