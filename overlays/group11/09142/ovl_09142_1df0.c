#include "common.h"

typedef struct {
    u8 pad00[0x10];
    int *w10;
} TtCfg;

typedef struct {
    s32 pad00[0x10];
    float pos[4];
    s32 rot[4];
    float scale[4];
} Obj1DF0;

extern void *D_006A3924;
extern s32 D_01B00658;
extern const s32 D_01B0082C;
extern s32 D_01B00830;
extern float D_01B00834;
extern void *D_01B00868;
extern void *D_01B00870;
extern TtCfg *D_01B00874;
extern u8 D_01B00878[];
extern s32 D_01B00AB4;
extern u8 D_01B00AC0[];
extern void * const D_01B00B34;
extern u8 D_01B00BB0[];

extern void func_00267658(void *, int, int, int);
extern void func_001C69C8(void *, s32, s32);
struct Chr;
struct Vec4;
extern void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
struct Chr;
extern void func_001072F8(struct Chr *chr, int i, void *dst);
extern void func_01B02E90(void *, float);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_01B02ED0(void *, void *);
extern void func_002DD080(void *, void *, void *);
extern void func_00294968(void *, void *, s32);

s32 func_01B01DF0(Obj1DF0 *a0)
{
    float m0[16];
    float m1[16];
    float v80[4];
    float v90[4];
    TtCfg *cfg = D_01B00874;
    int *w10 = cfg->w10;

    *(volatile void **)&D_006A3924 = D_01B00878;
    func_00267658(a0, 0x1000, w10[1], 1);
    a0->pos[0] = 0.0f;
    *(volatile float *)&a0->scale[3] = 1.0f;
    a0->pos[3] = 1.0f;
    {
        void *p = D_01B00B34;
        register s32 one __asm__("$2") = 1;
        float sc = 0.04f;
        a0->rot[3] = one;
        __asm__("" : "+r"(a0) : "r"(p));
        *(volatile float *)&a0->scale[2] = sc;
        a0->scale[0] = sc;
        *(volatile float *)&a0->scale[1] = sc;
        a0->pos[1] = 0.0f;
        *(volatile float *)&a0->pos[2] = 0.0f;
        a0->rot[0] = 0;
        *(volatile s32 *)&a0->rot[1] = 0;
        *(volatile s32 *)&a0->rot[2] = 0;
        func_001C69C8(p, 5, 1);
    }
    v90[0] = D_01B00834;
    v90[1] = 0.0f;
    v90[2] = 0.0f;
    v90[3] = 0.0f;
    {
        register s32 a1 __asm__("$5") = D_01B0082C;
        s32 a0_val = D_01B00658;
        __asm__("" : "+r"(a0_val) : "r"(a1));
        func_00107428((struct Chr *)a0_val, a1, 0, (struct Vec4 *)v80);
    }
    func_001072F8((struct Chr *)D_01B00658, D_01B00830, m0);
    func_01B02E90(m1, 1000.0f);
    func_002DCE38(m0, m0, m1);
    func_002DCE08(v90, m0, v90);
    func_002DD020(v80, v90, v80);
    func_01B02E90(m1, 0.048000001f);
    func_002DCE38(m0, m0, m1);
    func_01B02ED0(m0, &m0[8]);
    m0[12] = m0[13] = m0[14] = 0.0f;
    func_002DD080(D_01B00BB0, m0, v80);
    if (D_01B00AB4 != 0) {
        func_00294968(D_01B00868, D_01B00AC0, 0x100);
    } else {
        func_00294968(D_01B00870, D_01B00AC0, 0x100);
    }
    return 1;
}
