#include "p8_types.h"

typedef struct {
    u8 pad00[0xEC0];
    P8Task *pEC0;
    u8 padEC4[0x10];
    int wED4;
} OvlWork_09644_1710;

extern void D_01B01620(P8Task *);
extern OvlWork_09644_1710 *D_01B08A90;

extern P8Task *func_01B043C0(P8TaskFn);
extern void func_01B04588(P8Task *);

void ovl_09644_1710(void)
{
    OvlWork_09644_1710 *s2 = D_01B08A90;
    P8Task *s0;

    s2->wED4 = 1;
    s0 = func_01B043C0(D_01B01620);
    s0->group = 1;
    func_01B04588(s0);
    s2->pEC0 = s0;
}
