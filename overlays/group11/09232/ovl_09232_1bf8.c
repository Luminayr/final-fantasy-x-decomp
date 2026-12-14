#include "ffx/particle_step.h"
#include "common.h"

extern void *D_006A3924;
extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern u8 D_01B00808[];

extern void func_002675B0(void *);
extern void func_002DCE38(void *, void *, void *);
extern s32 func_00267FA0(void *, s32);

s32 func_01B01BF8(void *s1) {
    func_002675B0(s1);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    {
        void *h = D_01B00808;
        *(volatile void **)&D_006A3924 = h;
    }
    return func_00267FA0(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
