#include "common.h"

typedef struct {
    u8 pad00[0x14];
    int w14;
    void **w18;
    char *w1C;
} TtCfg;

typedef struct {
    u8 pad00[0x20];
    int w20;
    void **w24;
    char *w28;
} TtHeap;

extern u8 D_01B6E300[];
extern u8 D_01B01CD0[];
extern u8 D_01B00040[];
extern u8 D_01B00658[];
extern u8 D_01B00770[];

extern u8 *D_01B00694;
extern u8 *D_01B00698;
extern int D_01B0069C;
extern u8 *D_01B006A0;
extern void *D_01B006A4;
extern TtCfg *D_01B006AC;
extern TtHeap D_01B006B0;
extern int D_01B00764;
extern void *D_01B00760;

extern void func_002B4980(char *);
extern int func_002D02E8(void *, u16, u16, int);
extern int func_002944B0(void *, u16, u16, int);
extern void *func_002B49A0(void *, int, int);
extern void func_002678E0(void *, void *);
extern void func_00267A68(void *, void *, void *, int);
extern void *func_001B4E58(int);
extern u8 *func_001E53D0(int, int *);
extern void func_01B013D0(void *, void *, int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = func_002B49A0(res, 6, idx);
}

static __inline__ void init_resources(u8 *volatile *work, int id, u8 **end, u8 *arena, int *id_slot)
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
    D_01B006B0.w20 = D_01B006AC->w14;
    D_01B006B0.w24 = D_01B006AC->w18;
    D_01B006B0.w28 = D_01B006AC->w1C;
    func_01B013D0(D_01B00770, D_01B00658, 2);
    targets = func_001E53D0(D_01B0069C, &target_count);
    D_01B00764 = *targets;
    D_01B00760 = func_001B4E58(D_01B00764);
    return 1;
}
