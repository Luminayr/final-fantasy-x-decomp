#include "ffx/particle_step.h"
#include "common.h"

typedef struct {
    u8 pad00[0x40];
    float pos[4];
    u8 pad50[0x30];
} Obj2210;

extern void *D_006A3924;
extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern void *D_01B00658;
extern float D_01B0083C;
extern void *D_01B0086C;
extern u8 D_01B00878[];
extern Obj2210 D_01B00930[];
extern u8 D_01B00AC0[];
extern s32 D_01B00B84;

extern void func_00107428(void *, s32, void *, void *);
extern void func_00294968(void *, void *, s32);
extern void func_00117F58(s32, s32, s32, s32);
extern void func_002675B0(void *);
extern void func_002DCE38(void *, void *, void *);
extern s32 func_00267FA0(void *, s32);

s32 func_01B02210(Obj2210 *s1) {
    float v[4];
    s32 idx;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = D_01B0083C * 1000.0f;
    v[3] = 1.0f;
    idx = s1 - D_01B00930;
    if (idx == 0) {
        func_00107428(D_01B00658, 0x2A, v, s1->pos);
    }
    if (idx == 1) {
        if (D_01B00B84 == 0x80) {
            func_00294968(D_01B0086C, D_01B00AC0, 0x100);
        }
        D_01B00B84 -= 12;
        D_01B00B84 = D_01B00B84 < 0 ? 0 : (D_01B00B84 > 0x80 ? 0x80 : D_01B00B84);
        func_00117F58(0x60, 0x60, 0x60, D_01B00B84);
    }
    func_002675B0(s1);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    {
        void *h = D_01B00878;
        *(volatile void **)&D_006A3924 = h;
    }
    return func_00267FA0(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
