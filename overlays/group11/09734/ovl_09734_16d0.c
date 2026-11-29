#include "common.h"

typedef struct {
    u8 pad00[0x10];
    s32 *p10;
} Ovl09734Cfg;

typedef struct {
    u8 pad00[0x50];
    s32 w50, w54, w58, w5C;
    float f60, f64, f68, f6C;
} Ovl09734Part;

extern s32 D_01B007F8;
extern Ovl09734Cfg *D_01B007FC;
extern u8 D_01B00800[];
extern float D_01B00798;
extern float D_01B007A0;
extern float D_01B007A4;
extern float D_01B009C0[4];
extern void *D_006A3924;

void func_00267658(void *, s32, s32, s32);
void func_002DD0B0(void *, void *);
void func_00294968(s32, void *, s32);

s32 ovl_09734_16d0(Ovl09734Part *s0) {
    float v[4];
    float s;

    {
        s32 *p10 = D_01B007FC->p10;
        D_006A3924 = D_01B00800;
        func_00267658(s0, 0x1000, p10[0], 1);
    }
    s = D_01B007A0;
    s0->w50 = 0;
    s0->w54 = 0;
    s0->w58 = 0;
    s0->w5C = 1;
    s0->f60 = s;
    s0->f64 = s;
    s0->f68 = s;
    s0->f6C = 1.0f;
    func_002DD0B0(v, D_01B009C0);
    v[1] = D_01B009C0[1] + D_01B007A4 * D_01B00798;
    func_00294968(D_01B007F8, v, 256);
    return 1;
}
