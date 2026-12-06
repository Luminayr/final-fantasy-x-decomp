#include "common.h"

typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef union {
    u128 q;
    u64 d[2];
    u32 w[4];
} Qword;

extern u64 D_006F2CE0[];
extern void func_002DA610(s32 a0, s32 a1);
extern void *func_002DB6D8(s32 a0);
extern void func_002DBA28(void *ch, void *pkt);

void ovl_09311_01b02308(void)
{
    void *ch;
    Qword *spad;

    ch = func_002DB6D8(2);

    spad = (Qword *)0x70000000;
    spad->q = 0;
    spad->w[0] = 0x70000003;

    spad = (Qword *)0x70000010;
    spad->q = 0;
    spad->d[0] = 0x2000000000008001UL;
    spad->d[1] = 0xEE;

    spad = (Qword *)0x70000020;
    spad->d[0] = D_006F2CE0[12];
    spad->d[1] = 71;

    spad = (Qword *)0x70000030;
    spad->d[0] = D_006F2CE0[6];
    spad->d[1] = 78;

    func_002DBA28(ch, (void *)0xF0000000);
    func_002DA610(0, 0);
}
