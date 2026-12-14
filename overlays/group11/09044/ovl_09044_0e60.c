#include "particle_slot.h"

extern T6_PrOps *D_01B00210[];
extern HeapCfg *D_01B09BB0[64];
extern HeapMgr D_01B0BEB0;
extern Oef2Hdr D_01B0C520;
extern u8 D_01B0CBC0[];

extern void *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);
extern void func_01B00438(void *);
extern int func_01B00DE0(void *);

void func_01B00E60(int a)
{
    V6DebugState *hw = &D_2008250;
    void *end = D_01B0CBC0;
    Oef2Hdr *h;

    if (D_007649A0 != 0) {
        (&D_00703E20)->ovl = hw->wA8;
    } else {
        (&D_00703E20)->ovl = &D_01B0C520;
    }
    h = (&D_00703E20)->ovl;
    op_oef2_set2(h);
    func_01B00438(opu_init(1, op_oef2_a_get(h, 1, 0), h, end, 0x200, 0, a));
}

void func_01B00F18(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0BEB0, func_01B00DE0, D_01B09BB0, D_01B00210);
}

void func_01B00FB0(void)
{
}
