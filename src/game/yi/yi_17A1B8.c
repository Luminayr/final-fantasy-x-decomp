/* tu_127 0x17a1b8-0x17a9c0: low; unk_17A1B8 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/q3.h"
#include "ffx/r1.h"
#include "ffx/r4.h"
#include "ffx/v2.h"

int func_002F4680(const char *fmt, void *ap);
char *func_002F0458(char *s, int c);
char *func_002F0DD0(char *s, int c);

extern char D_0056C3F8[];
extern char D_0056C408[];
extern char D_0056C410[];
extern char D_0056C418[];

void func_0017A1B8(void)
{
    u32 *p = (u32 *)0x1100C000;
    u32 i;

    func_002DA610(0, 0);
    func_002DA578(0);
    for (i = 0; i < 0x400; i++) {
        func_002EF240(D_0056C3F8, i, i);
        func_002EF240(D_0056C408, *p++);
        func_002EF240(D_0056C408, *p++);
        func_002EF240(D_0056C408, *p++);
        func_002EF240(D_0056C410, *p++);
        if ((i & 0xF) == 0) {
            func_002DA578(0);
        }
    }
}

void func_0017A2A8(void)
{
    u32 *p = (u32 *)0x11008000;
    u32 i;

    func_002DA610(0, 0);
    func_002DA578(0);
    for (i = 0; i < 0x800; i++) {
        func_002EF240(D_0056C3F8, i, i);
        func_002EF240(D_0056C408, *p++);
        func_002EF240(D_0056C418, *p++);
        if ((i & 0xF) == 0) {
            func_002DA578(0);
        }
    }
}

int func_0017A368(int a) {
    int r = -1;
    int i;

    for (i = 0; i < 16; i++) {
        if ((a >> i) & 1) {
            r = i;
        }
    }
    return r;
}

void func_0017A398(void)
{
    u32 pkt[0x40];
    u32 *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8, *p9, *p10;

    pkt[0] = 0x800A;
    pkt[1] = 0x10000000;
    pkt[2] = 0xE;
    pkt[3] = 0;

    p1 = &pkt[4];
    p1[0] = 0x20000;
    p1[1] = 0;
    p1[2] = 0x47;
    p1[3] = 0;

    p2 = &pkt[8];
    p2[0] = 0x64221A00;
    p2[3] = 0;
    p2[2] = 6;
    p2[1] = 0x60100006;

    p3 = &pkt[12];
    p3[0] = 0x80000A;
    p3[3] = 0;
    p3[2] = 8;
    p3[1] = 0x800;

    p4 = &pkt[16];
    p4[0] = 0x80;
    p4[3] = 0;
    p4[2] = 0x3B;
    p4[1] = 0x80;

    p5 = &pkt[20];
    p5[0] = 0x116;
    p5[1] = 0;
    p5[2] = 0;
    p5[3] = 0;

    p6 = &pkt[24];
    p6[0] = 0x80808080;
    p6[1] = 1;
    p6[2] = 1;
    p6[3] = 0;

    p7 = &pkt[28];
    p7[0] = 0;
    p7[1] = 0;
    p7[2] = 3;
    p7[3] = 0;

    p8 = &pkt[32];
    p8[0] = 0x73007000;
    p8[1] = 0;
    p8[2] = 0xD;
    p8[3] = 0;

    p9 = &pkt[36];
    p9[0] = 0x1A002000;
    p9[1] = 0;
    p9[2] = 3;
    p9[3] = 0;

    p10 = &pkt[40];
    p10[0] = 0x79807800;
    p10[1] = 0;
    p10[2] = 5;
    p10[3] = 0;

    func_00184EA0(pkt, 11);
}

int func_0017A508(const char *fmt, ...)
{
    char *ap;

    R4_VA_START(ap, fmt);
    return func_002F4680(fmt, ap);
}

/* Padding before the embedded font bitmap. */
__asm__(".text\n.space 0xC0");

INCLUDE_ASM("build/ee_asm/game/yi/yi_17A1B8", func_0017A600);

void func_0017A800(char *path, char *dir, char *base, char *ext)
{
    char *sep;
    char *dot;
    char saved;

    sep = func_002F0DD0(path, '/');
    if (sep == 0) {
        sep = func_002F0458(path, ':');
    }
    if (sep == 0) {
        sep = path;
        if (dir != 0) {
            *dir = 0;
        }
    } else {
        sep++;
        if (dir != 0) {
            saved = *sep;
            *sep = 0;
            func_002F072C(dir, path);
            *sep = saved;
        }
    }
    dot = func_002F0DD0(sep, '.');
    if (dot == 0) {
        if (base != 0) {
            func_002F072C(base, sep);
        }
        if (ext != 0) {
            *ext = 0;
        }
    } else {
        *dot = 0;
        if (base != 0) {
            func_002F072C(base, sep);
        }
        *dot = '.';
        if (ext != 0) {
            func_002F072C(ext, dot);
        }
    }
}

void func_0017A930(char *s)
{
    while (*s != 0) {
        *s = func_002F2110(*s);
        s++;
    }
}

void func_0017A978(char *s)
{
    while (*s != 0) {
        *s = func_002F2130(*s);
        s++;
    }
}
