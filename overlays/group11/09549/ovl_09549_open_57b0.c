#include "particle_step.h"
#include "particle_runtime.h"

extern HeapCfg *D_01B004BC;
extern HeapMgr D_01B004C0;
extern Slot80 D_01B00570;
extern float D_01B053E0[4];
extern char D_01B07038[];

extern u8 D_006A3930;
extern u8 D_006A3970;
extern u8 D_006A39B0;
extern u8 D_006A3A70;
extern u8 D_006A3AB0;

extern int func_01B063F0(char *, ...);
extern void func_001A9EE0(void *);
extern void func_001AACA0(void *);
extern void func_002675B0(void *);
extern void func_002DCE38(void *, void *, void *);

void func_01B057B0(void)
{
    func_01B063F0(D_01B07038);
    D_006A3924 = &D_01B004C0;
    func_00267658(&D_01B00570, 0x1000, D_01B004BC->parts[1], 1);
    D_01B00570.pose.position.x = 0.0f;
    D_01B00570.pose.position.y = 0.0f;
    D_01B00570.pose.position.z = 0.0f;
    D_01B00570.pose.position.w = 1.0f;
    D_01B00570.pose.angles[0] = 0;
    D_01B00570.pose.angles[1] = 0;
    D_01B00570.pose.angles[2] = 0;
    D_01B00570.pose.angles[3] = 1;
    D_01B00570.pose.scale[0] = 0.03125f;
    D_01B00570.pose.scale[1] = 0.0375000015f;
    D_01B00570.pose.scale[2] = 0.03125f;
    D_01B00570.pose.scale[3] = 1.0f;
    D_01B053E0[0] = 0.0f;
    D_01B053E0[1] = -505.0f;
    D_01B053E0[2] = 0.0f;
    D_01B053E0[3] = 1.0f;
}

int func_01B05888(void)
{
    D_006A3924 = &D_01B004C0;
    BindParticleResources(&D_01B004C0, D_01B004BC);
    func_001AACA0(&D_006A3A70);
    func_001A9EE0(&D_006A3970);
    D_01B00570.pose.position.x = D_01B053E0[0];
    D_01B00570.pose.position.y = D_01B053E0[1];
    D_01B00570.pose.position.z = D_01B053E0[2];
    func_002675B0(&D_01B00570);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &D_01B004C0;
    func_00267FA0(&D_01B00570, PARTICLE_STEP_CALLBACKS);
    return 1;
}
