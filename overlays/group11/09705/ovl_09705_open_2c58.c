/* Battle-effect overlay 09705: 0x01B02C58..0x01B02D3C */
#include "particle_runtime.h"

extern float D_01B007D0[][4];
extern HeapCfg *D_01B01064;
extern HeapMgr D_01B01068;
extern int D_01B012A0;
extern char D_01B03B28[];
extern char D_01B03BE0[];

void func_002DD0B0(float *, float *);
int func_01B02240(void);
int func_01B03748(char *, ...);
void func_01B03778(char *);

int func_01B02C58(Slot80 *p)
{
    int slot;

    func_01B03748(D_01B03BE0, D_01B012A0);
    D_006A3924 = &D_01B01068;
    func_00267658(p, 0x1000, D_01B01064->parts[1], 1);
    slot = func_01B02240();
    if (slot == -1) {
        func_01B03778(D_01B03B28);
    }
    func_002DD0B0(&p->pose.position.x, D_01B007D0[slot]);
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.127597004f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
