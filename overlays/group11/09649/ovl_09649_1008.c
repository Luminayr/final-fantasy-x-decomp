#include "p8_motion.h"
#include "p9_vm.h"
#include "model_particle_scene.h"

extern u8 *D_01B00B04;
extern u8 *D_01B0B174;
extern P9Vm D_01B0B178;
extern P8Motion D_01B0B1D8;
extern ParticleScene9649 *D_01B0B1F8;
extern u8 *D_01B0B200;
extern u8 *D_01B0B204;

extern void func_01B01CE0(void);
extern int func_01B05B38(P8Motion *);
extern void func_01B066D8(P8Task *);
extern void func_01B07D40(void);
extern void func_01B08568(void);
extern s32 func_01B09F68(P9Vm *);

void func_01B01008(P8Task *a0)
{
    ParticleScene9649 *s0 = D_01B0B1F8;

    func_01B07D40();
    D_01B00B04 = D_01B0B204;
    D_01B0B200 = D_01B0B174;
    if (func_01B09F68(&D_01B0B178) == 0) {
        func_01B05B38(&D_01B0B1D8);
        func_01B08568();
    } else if (s0->finished == 1) {
        s0->acknowledged = 1;
        func_01B01CE0();
        func_01B066D8(a0);
    }
}
