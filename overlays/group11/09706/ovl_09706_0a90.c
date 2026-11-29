#include "common.h"

typedef struct TtCfg {
    u8 pad00[0x10];
    int *w10;
    float *w14;
    s16 *w18;
    char *w1c;
} TtCfg;

typedef struct TtHeap {
    u8 pad00[0x20];
    float *w20;
    s16 *w24;
    char *w28;
} TtHeap;

extern u8 D_01B00040[];
extern u8 D_01B003E0[];
extern void *D_01B00404;
extern void *D_01B00408;
extern void *D_01B0040C;
extern void *D_01B00410;
extern void *D_01B00414;
extern void *D_01B00418;
extern void *D_01B0041C;
extern int D_01B00420;
extern TtCfg *D_01B0042C;
extern TtHeap D_01B00430;
extern u8 D_01B00538[];
extern u8 D_01B01820[];
extern u8 D_01BBE5E0[];

extern void func_002B4980(void *);
extern TtCfg *func_002B49A0(void *, int, int);
extern void func_002678E0(void *, void *);
extern void func_00267A68(TtHeap *, TtCfg *, void *, int);
extern void func_01B013C0(void *, void *, int);

static __inline__ void load_cfg(TtCfg **dst, void *res)
{
    *dst = func_002B49A0(res, 8, 0);
}

static __inline__ void init_resources(int id, void **block0, int *id_slot)
{
    D_01B0041C = D_01B01820;
    *block0 = D_01BBE5E0;
    D_01B00408 = D_01BBE5E0 + 0x80000;
    D_01B0040C = D_01BBE5E0 + 0x100000;
    D_01B00410 = D_01BBE5E0 + 0x140000;
    D_01B00414 = D_01BBE5E0 + 0x180000;
    D_01B00418 = D_01BBE5E0 + 0x1C0000;
    *id_slot = id;
}

int func_01B00A90(int a0) {
    init_resources(a0, &D_01B00404, &D_01B00420);
    func_002B4980(D_01B01820);
    load_cfg(&D_01B0042C, D_01B0041C);
    func_002678E0(D_01B0042C, D_01B00040);
    func_00267A68(&D_01B00430, D_01B0042C, D_01B00404, 0x80000);
    D_01B00430.w20 = D_01B0042C->w14;
    D_01B00430.w24 = D_01B0042C->w18;
    D_01B00430.w28 = D_01B0042C->w1c;
    func_01B013C0(D_01B00538, D_01B003E0, 1);
    return 1;
}
