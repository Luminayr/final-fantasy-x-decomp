#include "v6_runtime.h"

extern Oef2Hdr D_01B0CF30;
extern u8 D_01C2FCC0[];

OvlR6Obj *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);

void func_01B00828(OvlR6Obj *);
void func_002B4630(Oef2Hdr *, void *);
extern u8 D_01B3EAE0[];
void func_01B01268(int a)
{
    V6DebugState *hw = &D_2008250;
    void *end = D_01C2FCC0;
    Oef2Hdr *h;

    if (D_007649A0 == 0) {
        (&D_00703E20)->ovl = &D_01B0CF30;
    } else if (hw->h40 & 0x10) {
        (&D_00703E20)->ovl = hw->wA8;
    } else {
        (&D_00703E20)->ovl = &D_01B0CF30;
    }
    h = (&D_00703E20)->ovl;
    op_oef2_set2(h);
    func_002B4630(h, D_01B3EAE0);
    func_01B00828(opu_init(1, op_oef2_a_get(h, 1, 0), h, end, 0x200, 0, a));
}
