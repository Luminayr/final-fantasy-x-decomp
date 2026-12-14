#include "ffx/particle_step.h"
#include "common.h"

extern void *D_006A3924;
extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern u8 D_01B00878[];
extern u8 D_01B00BB0[];

extern void func_01B04148(void *, float);
extern void func_002DD0C0(void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern s32 func_00267FA0(void *, s32);

s32 func_01B01FE0(void *s2) {
    func_01B04148(D_01B00BB0, 208.333333f);
    func_002DD0C0(D_006A3930, D_01B00BB0);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    {
        void *h = D_01B00878;
        *(volatile void **)&D_006A3924 = h;
    }
    return func_00267FA0(s2, PARTICLE_STEP_CALLBACKS) == 0;
}
