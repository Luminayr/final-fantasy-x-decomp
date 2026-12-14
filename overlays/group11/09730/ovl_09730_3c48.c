#include "particle_runtime.h"

extern float D_01B00748;
extern float D_01B00758;
extern float D_01B0075C;
extern HeapCfg *D_01B007B0;
extern HeapMgr D_01B007B8;
extern float D_01B00A00[4];
extern int D_01B00AA4;

extern u8 D_006A3930;
extern u8 D_006A3970;
extern u8 D_006A39B0;
extern u8 D_006A3A70;
extern u8 D_006A3AB0;

extern void func_00267530(void *);
extern void func_002675B0(void *);
extern int func_00267FA0(void *, int);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DD0B0(void *, void *);

int func_01B03C48(Slot80 *p)
{
    float s;

    func_002DD0B0(&p->pose.position.x, D_01B00A00);
    {
        float y = D_01B0075C;
        s = D_01B00748 * D_01B00758;
        p->pose.position.y += y;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
        p->pose.scale[3] = 1.0f;
    }
    func_002675B0(p);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    {
        HeapMgr *h = &D_01B007B8;
        D_006A3924 = h;
    }
    if (func_00267FA0(p, 0x30) != 0) {
        {
            HeapMgr *h = &D_01B007B8;
            D_006A3924 = h;
        }
        func_00267530(p);
        {
            HeapMgr *h = &D_01B007B8;
            D_006A3924 = h;
        }
        func_00267658(p, 0x1000, D_01B007B0->parts[2], 1);
    }
    if (D_01B00AA4 != 0) {
        if (FadeParticleAlpha(p, 0x88) <= 0) {
            return 0;
        }
    }
    return 1;
}
