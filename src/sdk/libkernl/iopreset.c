/* tu_374 0x2fffd0-0x300500: medium; libkernl/iopreset (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/w11.h"
#include "ffx/u5.h"
#include "ffx/v7.h"

typedef struct {
    u64 psize : 8;
    u64 dsize : 24;
    u32 dest;
    u32 cid;
    u32 opt;
    s32 size;
    s32 mode;
    char arg[0x50];
} IopResetCmd;

typedef struct {
    void *src;
    void *dst;
    int size;
    int attr;
} SifDmaRec;

extern IopResetCmd D_795380;
int func_002F87A0(void *dma, int n);

int func_002FFFD0(const char *arg, int mode)
{
    SifDmaRec dma;
    int i;
    u32 dst;

    func_002F86B0();
    dst = ((u32 (*)(u32))func_002F87F0)(0x80000000U);
    D_795380.mode = mode;
    for (i = 0; arg[i] != '\0'; i++) {
        D_795380.arg[i] = arg[i];
    }
    D_795380.size = i;
    D_795380.dest = 0;
    D_795380.cid = 0x80000003;
    D_795380.dsize = 0;
    D_795380.psize = 0x68;
    dma.src = &D_795380;
    dma.dst = (void *)dst;
    dma.size = 0x68;
    dma.attr = 0x44;
    func_002FABD8(&D_795380, 0x68);
    func_002F87E0(4, 0x40000);
    if (func_002F87A0(&dma, 1) != 0) {
        func_002F87E0(4, 0x10000);
        func_002F87E0(4, 0x20000);
        func_002F87E0(0x80000002, 0);
        func_002F87E0(0x80000000, 0);
        return 1;
    }
    return 0;
}

int func_00300110(void)
{
    if (func_002F87F0(4) & 0x10000) {
        return 1;
    }
    return 0;
}

int func_00300138(void)
{
    if (func_002F87F0(4) & 0x40000) {
        func_002F8850();
        return 1;
    }
    return 0;
}

INCLUDE_ASM("build/ee_asm/sdk/libkernl/iopreset", func_00300170);

INCLUDE_ASM("build/ee_asm/sdk/libkernl/iopreset", func_00300280);

int func_003002C8_(void) __asm__("func_003002C8"); /* the header declares it void; callers that need the result cast */
int func_003002C8_(void)
{
    int st;
    COP0_MFC0_STATUS(st);
    st &= 0x10000;
    EI();
    return st != 0;
}

void func_003002E0(void)
{
    SemaParam a;
    SemaParam b;

    a.maxCount = 1;
    a.initCount = 1;
    b.maxCount = 1;
    b.initCount = 1;
    D_00568E94 = func_002F83E0(&a);
    D_00568E98 = func_002F83E0(&b);
}

void func_00300328(void)
{
    func_003002E0();
    func_002F9090();
    func_002F9240();
}

long long func_00300350(double a)
{
    if (func_002EC198(a, 0) < 0) {
        return -func_003003B0(func_002EBC08(0, a));
    }
    return func_003003B0(a);
}

unsigned long func_003003B0(double value)
{
    unsigned long high;

    if (value < 0) {
        return 0;
    }
    high = (unsigned long)(unsigned int)(value * (1.0 / 4294967296.0)) << 32;
    value -= (double)high;
    if (value < 0) {
        high -= (unsigned int)-value;
    } else {
        high += (unsigned int)value;
    }
    return high;
}
