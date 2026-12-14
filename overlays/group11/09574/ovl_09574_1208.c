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

extern u8 D_01B8BC10[];
extern u8 D_01B04890[];
extern u8 D_01B00040[];
extern u8 D_01B006A8[];
extern u8 D_01B00720[];
extern u8 D_01B00930[];
extern u8 D_01B00A40[];

extern u8 *D_01B007C0;
extern u8 *D_01B007C4;
extern int D_01B007C8;
extern u8 *D_01B007CC;
extern void *D_01B007D0;
extern void *D_01B007D4;
extern OvlObj7D8 *D_01B007D8;
extern TtHeap D_01B007E0;
extern int D_01B00914;
extern void *D_01B00918;
extern int D_01B0091C;
extern void *D_01B00920;
extern int D_01B00924;
extern int D_01B00928;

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
extern void func_01B01C30(void *, void *, int);

static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, 6, idx);
}

static __inline__ void init_resources(u8 **work, int id, int *id_slot)
{
    /* DEBT(ORDER): preserve the resource binding before arena initialization. */
    *(u8 *volatile *)&D_01B007CC = D_01B04890;
    *work = D_01B8BC10;
    D_01B007C4 = D_01B8BC10 + 0x80000;
    *id_slot = id;
}

static __inline__ void finish_setup(int input)
{
    int value;
    int *out;
    /* DEBT(FAKE): keep the branch selector in the call argument register. */
    register int mode __asm__("$4");
    out = &D_01B00928;
    value = input;
    mode = D_01B00924;
    value >>= 2;
    value &= 1;
    *out = value;
    if (mode == 0) {
        func_01B01C30(D_01B00930, D_01B006A8, 5);
    } else {
        func_01B01C30(D_01B00A40, D_01B00720, 5);
    }
}

int func_01B01208(int a0)
{
    int sp00;
    int sp04;
    u8 *p;
    int v;

    init_resources(&D_01B007C0, a0, &D_01B007C8);
    op_oef2_set2((char *)D_01B04890);
    func_002D02E8(D_01B007CC, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(D_01B007CC, 0, 1000, 0x2000);
    load_se(&D_01B007D0, D_01B007CC, 0);
    load_se(&D_01B007D4, D_01B007CC, 1);
    D_01B007D8 = op_oef2_a_get(D_01B007CC, 8, 0);
    _pppInitData(D_01B007D8, D_01B00040);
    pppInitEnv(&D_01B007E0, D_01B007D8, D_01B007C0, 0x80000);
    D_01B007E0.w20 = D_01B007D8->w14;
    D_01B007E0.w24 = D_01B007D8->w18;
    D_01B007E0.w28 = D_01B007D8->w1C;
    D_01B00914 = MsGetEff2Chr(D_01B007C8);
    D_01B00918 = MsGetChrHandle(D_01B00914);
    p = MsGetTargetList(D_01B007C8, &sp00);
    D_01B0091C = *p;
    D_01B00920 = MsGetChrHandle(D_01B0091C);
    v = MsGetMotionNum(D_01B00914);
    if (v == 0xB1) {
        D_01B00924 = 0;
    } else if (v == 0xB9) {
        D_01B00924 = 1;
    }
    func_001BB930(D_01B007C8, D_01B0091C, &sp04, 0, 0, 0, 0, 0);
    finish_setup(sp04);
    return 1;
}
