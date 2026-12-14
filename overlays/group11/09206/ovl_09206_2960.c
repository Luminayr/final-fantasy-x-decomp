#include "common.h"

typedef unsigned long u64;

typedef union {
    u_long128 q;
    u64 d[2];
    u32 w[4];
} Qword;

extern void func_002DA610(s32, s32);
extern void *func_002DB6D8(s32);
extern void func_002DBA28(void *address, int memory);

void ovl_09206_2960(void) {
    void *ch;
    Qword *p;

    func_002DA610(0, 0);
    ch = func_002DB6D8(2);

    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000005;
    p++;

    p->q = 0;
    p->d[0] = 0x1000000000008004ULL;
    p->d[1] = 0xEULL;
    p++;

    p->d[0] = 0x0005000DULL;
    p->d[1] = 0x47ULL;
    p++;

    p->d[0] = 0x21ULL;
    p->d[1] = 0x14ULL;
    p++;

    p->d[0] = 0x31000108ULL;
    p->d[1] = 0x4EULL;
    p++;

    p->d[0] = 0x5ULL;
    p->d[1] = 0x8ULL;

    func_002DBA28(ch, 0xF0000000);
    func_002DA610(0, 0);
}
