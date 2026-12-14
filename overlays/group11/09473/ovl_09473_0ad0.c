#include "particle_runtime.h"

extern u8 D_01B6E300[];
extern u8 D_01B01CD0[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B00658[];
extern u8 D_01B00770[];

extern u8 *D_01B00694;
extern u8 *D_01B00698;
extern int D_01B0069C;
extern u8 *D_01B006A0;
extern void *D_01B006A4;
extern HeapCfg *D_01B006AC;
extern HeapMgr D_01B006B0;
extern int D_01B00764;
extern void *D_01B00760;

extern void func_002B4980(char *);
extern int func_002D02E8(void *, u16, u16, int);
extern int func_002944B0(void *, u16, u16, int);
extern void *func_002B49A0(void *, int, int);
extern void *func_001B4E58(int);
extern u8 *func_001E53D0(int, int *);
extern void func_01B013D0(void *, void *, int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = func_002B49A0(res, 6, idx);
}

static __inline__ void init_resources(u8 **work, int id, u8 **end, u8 *arena, int *id_slot)
{
    *end = arena + 0x80000;
    D_01B006A0 = D_01B01CD0;
    *work = arena;
    *id_slot = id;
}

int func_01B00AD0(int a0)
{
    int target_count;
    u8 *targets;

    init_resources(&D_01B00694, a0, &D_01B00698, D_01B6E300, &D_01B0069C);
    func_002B4980((char *)D_01B006A0);
    func_002D02E8(D_01B006A0, 0, 1000, 0x2000);
    func_002944B0(D_01B006A0, 0, 1000, 0x2000);
    load_se(&D_01B006A4, D_01B006A0, 0);
    D_01B006AC = func_002B49A0(D_01B006A0, 8, 0);
    func_002678E0(D_01B006AC, D_01B00040);
    func_00267A68(&D_01B006B0, D_01B006AC, D_01B00694, 0x80000);
    BindParticleResources(&D_01B006B0, D_01B006AC);
    func_01B013D0(D_01B00770, D_01B00658, 2);
    targets = func_001E53D0(D_01B0069C, &target_count);
    D_01B00764 = *targets;
    D_01B00760 = func_001B4E58(D_01B00764);
    return 1;
}
