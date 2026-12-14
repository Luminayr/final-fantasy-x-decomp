#include "scene.h"

#include "p8_types.h"

extern u8 D_01B6F3C0[];
extern u8 *D_01B02DB0;
extern u8 *D_01B02DB4;
extern u8 D_01B07A10[];
extern u8 D_01B00040[];
extern void D_01B00900(P8Task *);
extern SceneParticle D_01B02C80;
extern ParticleManager D_01B02C48;

extern void *func_002B49A0(void *, int, int);
extern P8Task *func_01B01D58(P8TaskFn);
extern void func_01B01F20(P8Task *);

int func_01B00958(void)
{
    u8 *p = D_01B6F3C0;
    ParticleManager *mgr = &D_01B02C48;
    D_01B02DB4 = p + 0x40000;
    D_01B02DB0 = p;
    mgr->cfg = func_002B49A0(D_01B07A10, 8, 0);
    func_01B01FE0(mgr, D_01B00040, D_01B02DB0, 0x40000);
    func_01B020B8(mgr, &D_01B02C80, 0, 0, 0, 0, 0.06f);
    func_01B00CF0(0, D_01B02C80.translation, 1);
    func_01B01F20(func_01B01D58(D_01B00900));
    return 0;
}
