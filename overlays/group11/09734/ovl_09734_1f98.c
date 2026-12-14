#include "common.h"

typedef struct {
    u8 pad00[0x14];
    int w14;
    void **w18;
    char *w1C;
} OvlObj7FC;

typedef struct {
    u8 pad00[0x20];
    int w20;
    void **w24;
    char *w28;
} TtHeap;

extern u8 D_01BC9220[];
extern u8 D_01B05E60[];
extern u8 D_01B00040[];
extern u8 D_01B009C0[];
extern u8 D_01B00A40[];
extern u8 D_01B00A50[];
extern u8 D_01B00AA8[];
extern u8 D_01B006B0[];

extern u8 *D_01B007E0;
extern u8 *D_01B007E4;
extern u8 *D_01B007E8;
extern u8 *D_01B007EC;
extern int D_01B007F0;
extern u8 *D_01B007F4;
extern void *D_01B007F8;
extern OvlObj7FC *D_01B007FC;
extern TtHeap D_01B00800;
extern int D_01B009B4;
extern int D_01B00A30;
extern void *D_01B00A34;
extern int D_01B00A38;
extern void *D_01B00A3C;
extern float D_01B00A60;
extern float D_01B00A64;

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
extern void func_01B00FF0(void *, void *);
extern int func_001BB930(int a, int b, u32 *o0, u32 *o1, u32 *o2, u32 *o3, u32 *o4, u32 *o5);
extern void func_01B02938(void *, void *, int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = func_002B49A0(res, 6, idx);
}

int func_01B01F98(int a0)
{
    float mat[4][4];
    int sp40;
    int sp44;
    u8 *p;

    D_01B007E0 = D_01BC9220;
    D_01B007E4 = D_01B007E0 + 0x80000;
    D_01B007E8 = D_01B007E4 + 0x80000;
    D_01B007EC = D_01B007E8 + 0x80000;
    D_01B007F0 = a0;
    D_01B007F4 = D_01B05E60;
    func_002B4980(D_01B007F4);
    func_002D02E8(D_01B007F4, 0, 1000, 0x2000);
    func_002944B0(D_01B007F4, 0, 1000, 0x2000);
    load_se(&D_01B007F8, D_01B007F4, 0);
    D_01B007FC = func_002B49A0(D_01B007F4, 8, 0);
    func_002678E0(D_01B007FC, D_01B00040);
    func_00267A68(&D_01B00800, D_01B007FC, D_01B007E0, 0x80000);
    D_01B00800.w20 = D_01B007FC->w14;
    D_01B00800.w24 = D_01B007FC->w18;
    D_01B00800.w28 = D_01B007FC->w1C;
    func_001134A8(0x3015);
    func_00105018(0x3015, 1);
    D_01B00A30 = func_001CE048(D_01B007F0);
    D_01B00A34 = func_001B4E58(D_01B00A30);
    p = func_001E53D0(D_01B007F0, &sp40);
    D_01B00A38 = *p;
    D_01B00A3C = func_001B4E58(D_01B00A38);
    func_00107378(D_01B00A3C, mat);
    func_002DD0B0(D_01B00A50, mat[2]);
    func_002DCEC8(D_01B00A50, D_01B00A50);
    func_002DD998(D_01B00A50, D_01B00A50, -1.0f);
    func_002DD0B0(D_01B00A40, mat[3]);
    D_01B00A60 = func_001109E0(D_01B00A3C);
    D_01B00A64 = func_001109B0(D_01B00A3C);
    func_01B00FF0(D_01B009C0, D_01B00A3C);
    func_001BB930(D_01B007F0, D_01B00A38, 0, 0, &sp44, 0, 0, 0);
    {
        register int f __asm__("$3") = (sp44 >> 14) & 1;
        D_01B009B4 = f;
    }
    func_01B02938(D_01B00AA8, D_01B006B0, 7);
    return 1;
}
