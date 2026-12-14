#include "particle_step.h"
#include "particle_runtime.h"
#include "animated_particle.h"

extern HeapCfg *D_01B004BC;
extern HeapMgr D_01B004C0;
extern Slot80 D_01B004F0;
extern int D_01B051A4;
extern float D_01B053D0[4];
extern char D_01B07008[];

extern u8 D_006A3930;
extern u8 D_006A3970;
extern u8 D_006A39B0;
extern u8 D_006A3A70;
extern u8 D_006A3AB0;

extern int func_01B063F0(char *, ...);
extern AnimatedParticle *func_01B06B48(void *, void *);
extern void func_001A9EE0(void *);
extern void func_001AACA0(void *);
extern void func_002675B0(void *);
extern float func_002D56C0(float);
extern void func_002DCE38(void *, void *, void *);
extern int func_002EFD78(void);

int func_01B053F8(void)
{
    return 1;
}

void func_01B05400(void *a0, void *a1, float *a2)
{
    AnimatedParticle *p;

    p = func_01B06B48(a0, a1);
    if (p == 0) {
        return;
    }
    p->remaining = 0x14;
    p->life = 0x14;
    p->flags = 2;
    p->pos[0] = a2[0] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 1.70000005f;
    p->pos[1] = a2[1] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 1.70000005f;
    p->pos[2] = a2[2] + (((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f * 1.70000005f;
    p->anim.rotation = func_002D56C0(((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 360.0f);
    p->anim.scale = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 0.0625f * 0.100000001f;
}

void func_01B05588(void)
{
    func_01B063F0(D_01B07008, D_01B051A4);
    D_006A3924 = &D_01B004C0;
    func_00267658(&D_01B004F0, 0x1000, D_01B004BC->parts[0], 1);
    D_01B004F0.pose.position.x = 0.0f;
    D_01B004F0.pose.position.y = 0.0f;
    D_01B004F0.pose.position.z = 0.0f;
    D_01B004F0.pose.position.w = 1.0f;
    D_01B004F0.pose.angles[0] = 0;
    D_01B004F0.pose.angles[1] = 0;
    D_01B004F0.pose.angles[2] = 0;
    D_01B004F0.pose.angles[3] = 1;
    D_01B004F0.pose.scale[0] = 0.0187500007f;
    D_01B004F0.pose.scale[1] = 0.0187500007f;
    D_01B004F0.pose.scale[2] = 0.0187500007f;
    D_01B004F0.pose.scale[3] = 1.0f;
    D_01B053D0[0] = 0.0f;
    D_01B053D0[1] = -503.5f;
    D_01B053D0[2] = 0.0f;
    D_01B053D0[3] = 1.0f;
}

int func_01B05660(void)
{
    D_006A3924 = &D_01B004C0;
    BindParticleResources(&D_01B004C0, D_01B004BC);
    func_001AACA0(&D_006A3A70);
    func_001A9EE0(&D_006A3970);
    D_01B004F0.pose.position.x = D_01B053D0[0];
    D_01B004F0.pose.position.y = D_01B053D0[1];
    D_01B004F0.pose.position.z = D_01B053D0[2];
    func_002675B0(&D_01B004F0);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &D_01B004C0;
    func_00267FA0(&D_01B004F0, PARTICLE_STEP_CALLBACKS);
    return 1;
}
