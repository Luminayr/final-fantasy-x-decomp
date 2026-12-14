typedef struct { void * v; } ASlot;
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



extern u8 D_01B8BE20[], D_01B06B70[], D_01B00040[];
extern u8 *D_01B0084C;
extern u8 *D_01B00850;
extern u8 *D_01B00854;
extern u8 *D_01B00858;
extern void *D_01B00860;
extern int D_01B0085C;
extern void *D_01B00864, *D_01B00868;
extern OvlObj7D8 *D_01B00874;
extern TtHeap D_01B00878;
extern int D_01B00AB8, D_01B00A98;
extern void *D_01B00B30, *D_01B00A9C;
extern float D_01B00B70[4];
extern u8 D_01B00C48[], D_01B00660[];
extern void op_oef2_set2(char *);
extern int func_002D02E8(void *, u16, u16, int);
extern int op_oef2_sound_cue_multi(void *, u16, u16, int);
extern void *op_oef2_a_get(void *, int, int);
extern void _pppInitData(void *, void *);
extern void pppInitEnv(void *, void *, void *, int);
extern int func_001134A8(int);
extern void func_00105018(int, int);
extern unsigned char MsGetEff2Chr(int);
extern void *MsGetChrHandle(int);
extern void *func_001E5728(int, int *, int);
extern void func_01B03700(void *, void *);
extern void func_01B03300(void *, void *, int);


extern void *D_01B0086C, *D_01B00870;
extern int D_01B00B34, D_01B00AB4;
extern float D_01B00B60, D_01B00B64, D_01B00C40;
extern float D_01B00AC0[4], D_01B00AE0[4], D_01B00B40[4], D_01B00B50[4], D_01B00C00[4], D_01B00C10[4], D_01B00C20[4], D_01B00C30[4];
extern u8 D_01B00AF0[], D_01B00D58[], D_01B00720[];
extern u8 *func_001E53D0(int, int *);
extern void func_00107378(void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_002DCEC8(void *, void *);
extern void func_002DD998(void *, void *, float);
extern float func_001109E0(void *);
extern float func_001109B0(void *);
extern int func_01B02510(int);
extern void func_01B01280(void *, void *);
extern void func_01B013F8(void *, void *);
extern void func_00108910(void *, int, void *);
extern void func_01B015A0(void *, void *);
extern void func_01B01040(void *);
extern void func_001E4C30(int, float);
extern int func_001BB930(int a, int b, u32 *o0, u32 *o1, u32 *o2, u32 *o3, u32 *o4, u32 *o5);
static __inline__ void load_se(void **dst, void *res, int idx)
{
    *dst = op_oef2_a_get(res, 6, idx);
}

static __inline__ void init_resources(u8 **work, int id, u8 **middle, u8 *arena, int *id_slot, u8 **end, u8 **last)
{
    *work = arena;
    *middle = arena + 0x80000;
    *end = arena + 0x100000;
    *last = arena + 0x180000;
    *(void *volatile *)&(D_01B00860) = D_01B06B70;
    *id_slot = id;
}

int func_01B025C8(int id)
{
    float transform[4][4] __attribute__((aligned(16)));
    float scale[4] __attribute__((aligned(16)));
    volatile int source_type, target_type;
    struct { int count; int flags; } info __attribute__((aligned(16)));
    u8 *targets;
    init_resources(&D_01B0084C, id, &D_01B00850, D_01B8BE20, &D_01B0085C, &D_01B00854, &D_01B00858);
    op_oef2_set2((char *)D_01B06B70);
    func_002D02E8(D_01B00860, 0, 1000, 0x2000);
    op_oef2_sound_cue_multi(D_01B00860, 0, 1000, 0x2000);
    load_se(&D_01B00864, D_01B00860, 0);
    load_se(&D_01B00868, D_01B00860, 1);
    load_se(&D_01B0086C, D_01B00860, 2);
    load_se(&D_01B00870, D_01B00860, 3);
    D_01B00874 = op_oef2_a_get(D_01B00860, 8, 0);
    _pppInitData(D_01B00874, D_01B00040);
    pppInitEnv(&D_01B00878, D_01B00874, D_01B0084C, 0x80000);
    D_01B00878.w20 = D_01B00874->w14;
    D_01B00878.w24 = D_01B00874->w18;
    D_01B00878.w28 = D_01B00874->w1C;
    func_00105018(0x3015, 1);
    func_001134A8(0x3015);
    D_01B00AB8 = MsGetEff2Chr(D_01B0085C);
    targets = func_001E53D0(D_01B0085C, &info.count);
    D_01B00B34 = *targets;
    D_01B00B30 = MsGetChrHandle(D_01B00B34);
    func_00107378(D_01B00B30, transform);
    func_002DD0B0(D_01B00B50, transform[2]);
    func_002DCEC8(D_01B00B50, D_01B00B50);
    func_002DD998(D_01B00B50, D_01B00B50, -1.0f);
    func_002DD0B0(D_01B00B40, transform[3]);
    D_01B00B60 = func_001109E0(D_01B00B30);
    D_01B00B64 = func_001109B0(D_01B00B30);
    source_type = func_01B02510(D_01B00AB8);
    target_type = func_01B02510(D_01B00B34);
    if (source_type == 1 && target_type == 1) { func_01B01280(D_01B00AC0, D_01B00B30); } else if (source_type == 0 && target_type == 0) { func_01B01280(D_01B00AC0, D_01B00B30); } else { func_01B013F8(D_01B00AC0, D_01B00B30); }
    *((float *)((u8 *)scale + 0)) = 0.0010000001f;
    D_01B00AE0[0] = 1.0f;
    D_01B00AE0[1] = 1.0f;
    *((float *)((u8 *)scale + 4)) = 0.0010000001f;
    D_01B00AE0[2] = 1.0f;
    scale[2] = 0.0010000001f;
    D_01B00AE0[3] = 1.0f;
    scale[3] = 1.0f;
    func_00108910((void *)(((ASlot *)&D_01B00B30)->v), 0x10, D_01B00B70);
    func_01B015A0(D_01B00AF0, scale);
    func_01B01040(D_01B00AF0);
    func_001E4C30(0, D_01B00AC0[0]);
    func_001E4C30(1, D_01B00AC0[1]);
    func_001E4C30(2, D_01B00AC0[2]);
    func_001E4C30(3, D_01B00B70[0]);
    func_001E4C30(4, D_01B00B70[1]);
    func_001E4C30(5, D_01B00B70[2]);
    func_001E4C30(6, D_01B00C00[0]);
    func_001E4C30(7, D_01B00C00[2]);
    func_001E4C30(8, D_01B00C10[0]);
    func_001E4C30(9, D_01B00C10[2]);
    func_001E4C30(10, D_01B00C30[0]);
    func_001E4C30(11, D_01B00C30[2]);
    func_001E4C30(12, D_01B00C20[0]);
    func_001E4C30(13, D_01B00C20[2]);
    func_001E4C30(14, D_01B00C40);
    func_001BB930(D_01B0085C, D_01B00B34, &info.flags, 0, 0, 0, 0, 0);
    D_01B00AB4 = info.flags & 1;
    if (D_01B00AB4 != 0) {
        func_01B03300(D_01B00C48, D_01B00660, 8);
    } else {
        func_01B03300(D_01B00D58, D_01B00720, 6);
    }
    return 1;
}
