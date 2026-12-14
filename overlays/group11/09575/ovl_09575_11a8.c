#include "common.h"

typedef struct {
    u8 pad00[0x14];
    int w14;
    void **w18;
    char *w1C;
} OvlObj7D8;

typedef struct {
    u8 pad00[0x20];
    int w20;
    void **w24;
    char *w28;
} TtHeap;

extern u8 D_01B93DE0[];
extern u8 D_01B047B0[];
extern u8 D_01B00040[];
extern u8 D_01B00630[];
extern u8 D_01B006A8[];
extern u8 D_01B008D0[];
extern u8 D_01B009E0[];

extern u8 *D_01B00748;
extern u8 *D_01B0074C;
extern int D_01B00750;
extern u8 *D_01B00754;
extern void *D_01B00758;
extern void *D_01B0075C;
extern OvlObj7D8 *D_01B00760;
extern TtHeap D_01B00768;
extern int D_01B008A4;
extern void *D_01B008A8;
extern int D_01B008AC;
extern void *D_01B008B0;
extern int D_01B008B4;
extern int D_01B008BC;

extern void op_oef2_set2(char *);
extern int func_002D02E8(void *, u16, u16, int);
extern int op_oef2_sound_cue_multi(void *, u16, u16, int);
extern void *op_oef2_a_get(void *, int, int);
extern void _pppInitData(void *, void *);
extern void pppInitEnv(void *, void *, void *, int);
extern int MsGetEff2Chr(int);
extern void *MsGetChrHandle(int);
extern u8 *MsGetTargetList(int, int *);
extern int MsGetMotionNum(int);
extern int func_001BB930(int a, int b, u32 *o0, u32 *o1, u32 *o2, u32 *o3, u32 *o4, u32 *o5);
extern void func_01B01BD0(void *, void *, int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, 6, idx);
}

static __inline__ void init_resources(int id, u8 **resource_slot, u8 **work1_slot, int *id_slot)
{
    *resource_slot = D_01B047B0;
    *work1_slot = D_01B93DE0;
    D_01B0074C = D_01B93DE0 + 0x80000;
    *id_slot = id;
}

int func_01B011A8(int a0)
{
    int sp00;
    int sp04;
    u8 *p;
    int v;

    init_resources(a0, &D_01B00754, &D_01B00748, &D_01B00750);
    op_oef2_set2((char *)D_01B00754);
    func_002D02E8(D_01B00754, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(D_01B00754, 0, 1000, 0x2000);
    load_se(&D_01B00758, D_01B00754, 0);
    load_se(&D_01B0075C, D_01B00754, 1);
    D_01B00760 = op_oef2_a_get(D_01B00754, 8, 0);
    _pppInitData(D_01B00760, D_01B00040);
    pppInitEnv(&D_01B00768, D_01B00760, D_01B00748, 0x80000);
    D_01B00768.w20 = D_01B00760->w14;
    D_01B00768.w24 = D_01B00760->w18;
    D_01B00768.w28 = D_01B00760->w1C;
    D_01B008A4 = MsGetEff2Chr(D_01B00750);
    D_01B008A8 = MsGetChrHandle(D_01B008A4);
    p = MsGetTargetList(D_01B00750, &sp00);
    D_01B008AC = *p;
    D_01B008B0 = MsGetChrHandle(D_01B008AC);
    v = MsGetMotionNum(D_01B008A4);
    if (v == 0xB1) {
        D_01B008B4 = 0;
    } else if (v == 0xB9) {
        D_01B008B4 = 1;
    }
    if (D_01B008B4 == 0) {
        func_01B01BD0(D_01B008D0, D_01B00630, 5);
    } else {
        func_01B01BD0(D_01B009E0, D_01B006A8, 5);
    }
    func_001BB930(D_01B00750, D_01B008AC, &sp04, 0, 0, 0, 0, 0);
    D_01B008BC = sp04 & 1;
    return 1;
}
