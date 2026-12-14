#include "common.h"

typedef struct {
    u8 pad00[0x14];
    int w14;
    void **w18;
    char *w1C;
} OvlObj800;

typedef struct {
    u8 pad00[0x20];
    int w20;
    void **w24;
    char *w28;
} TtHeap;

extern u8 D_01BC9520[];
extern u8 D_01B06160[];
extern u8 D_01B00040[];
extern u8 D_01B009D0[];
extern u8 D_01B00A50[];
extern u8 D_01B00A60[];
extern u8 D_01B00AB8[];
extern u8 D_01B006B0[];

extern u8 *D_01B007E0;
extern u8 *D_01B007E4;
extern u8 *D_01B007E8;
extern u8 *D_01B007EC;
extern int D_01B007F0;
extern u8 *D_01B007F4;
extern void *D_01B007F8;
extern void *D_01B007FC;
extern OvlObj800 *D_01B00800;
extern TtHeap D_01B00808;
extern int D_01B009C4;
extern int D_01B00A40;
extern void *D_01B00A44;
extern int D_01B00A48;
extern void *D_01B00A4C;
extern float D_01B00A70;
extern float D_01B00A74;

extern void func_002B4980(void *);
extern int func_002D02E8(void *, unsigned short, unsigned short, int);
extern void func_002944B0(void *, int, int, int);
extern void *func_002B49A0(void *, int, int);
extern void func_002678E0(void *, void *);
extern void func_00267A68(void *, void *, void *, int);
extern void func_001134A8(int);
extern void func_00105018(int, int);
extern int func_001CE048(int);
extern void *func_001B4E58(int);
extern u8 *func_001E53D0(int, int *);
extern void func_00107378(void *, float (*)[4]);
extern void func_002DD0B0(void *, void *);
extern void func_002DCEC8(void *, void *);
extern void func_002DD998(void *, void *, float);
extern float func_001109E0(void *);
extern float func_001109B0(void *);
extern void func_01B01038(void *, void *);
extern int func_001BB930(int a, int b, u32 *o0, u32 *o1, u32 *o2, u32 *o3, u32 *o4, u32 *o5);
extern void func_01B02A80(void *, void *, int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = func_002B49A0(res, 6, idx);
}

static __inline__ void init_resources(int id, u8 **block1, u8 **block2,
                                     u8 **block3, int *id_slot)
{
    D_01B007E0 = D_01BC9520;
    *block1 = D_01B007E0 + 0x80000;
    *block2 = *block1 + 0x80000;
    *block3 = *block2 + 0x80000;
    *id_slot = id;
    D_01B007F4 = D_01B06160;
}

int func_01B02030(int a0)
{
    float mat[4][4];
    int sp40;
    int sp44;
    u8 *p;

    init_resources(a0, &D_01B007E4, &D_01B007E8, &D_01B007EC, &D_01B007F0);
    func_002B4980(D_01B007F4);
    func_002D02E8(D_01B007F4, 0, 1000, 0x2000);
    func_002944B0(D_01B007F4, 0, 1000, 0x2000);
    load_se(&D_01B007F8, D_01B007F4, 0);
    D_01B007FC = func_002B49A0(D_01B007F4, 5, 0);
    D_01B00800 = func_002B49A0(D_01B007F4, 8, 0);
    func_002678E0(D_01B00800, D_01B00040);
    func_00267A68(&D_01B00808, D_01B00800, D_01B007E0, 0x80000);
    D_01B00808.w20 = D_01B00800->w14;
    D_01B00808.w24 = D_01B00800->w18;
    D_01B00808.w28 = D_01B00800->w1C;
    func_001134A8(0x3015);
    func_00105018(0x3015, 1);
    D_01B00A40 = func_001CE048(D_01B007F0);
    D_01B00A44 = func_001B4E58(D_01B00A40);
    p = func_001E53D0(D_01B007F0, &sp40);
    D_01B00A48 = *p;
    D_01B00A4C = func_001B4E58(D_01B00A48);
    func_00107378(D_01B00A4C, mat);
    func_002DD0B0(D_01B00A60, mat[2]);
    func_002DCEC8(D_01B00A60, D_01B00A60);
    func_002DD998(D_01B00A60, D_01B00A60, -1.0f);
    func_002DD0B0(D_01B00A50, mat[3]);
    D_01B00A70 = func_001109E0(D_01B00A4C);
    D_01B00A74 = func_001109B0(D_01B00A4C);
    func_01B01038(D_01B009D0, D_01B00A4C);
    func_001BB930(D_01B007F0, D_01B00A48, 0, 0, &sp44, 0, 0, 0);
    {
        s32 f = (sp44 >> 14) & 1;
        D_01B009C4 = f;
    }
    func_01B02A80(D_01B00AB8, D_01B006B0, 7);
    return 1;
}
