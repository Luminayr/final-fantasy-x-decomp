#include "v6_runtime.h"

extern Oef2Hdr D_01B0D110;
extern u8 D_01C54610[];
extern u8 D_01BAB4F0[];

OvlR6Obj *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);
void func_01B00A58(OvlR6Obj *);
void func_002B4630(Oef2Hdr *, void *);

void func_01B01498(int a)
{
    V6DebugState *hw = &D_2008250;
    void *end = D_01C54610;
    Oef2Hdr *h;
    void *p;

    if (D_007649A0 == 0) {
        (&D_00703E20)->ovl = &D_01B0D110;
    } else if (hw->h40 & 0x10) {
        (&D_00703E20)->ovl = hw->wA8;
    } else {
        (&D_00703E20)->ovl = &D_01B0D110;
    }
    h = (&D_00703E20)->ovl;
    op_oef2_set2(h);
    p = op_oef2_a_get(h, 1, 0);
    func_002B4630(h, D_01BAB4F0);
    func_01B00A58(opu_init(1, p, h, end, 0x200, 0, a));
}
