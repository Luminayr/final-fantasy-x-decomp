#include "p8_motion.h"
#include "p9_vm.h"
#include "common.h"

typedef struct {
    u8 pad00[0x3388];
    int w3388;
} OvlWork_09476_0c18;

extern P9Vm D_01B087E8;
extern P8Motion D_01B08848;
extern OvlWork_09476_0c18 *D_01B08868;

extern void func_01B00DC0(void);
extern int func_01B03910(P8Motion *);
extern void func_01B044B0(void *);
extern int func_01B082A0(P9Vm *);

void ovl_09476_0c18(void *a0)
{
    OvlWork_09476_0c18 *s1 = D_01B08868;
    int s0 = func_01B082A0(&D_01B087E8);
    int v0 = func_01B03910(&D_01B08848);

    if (s0 != 0 && v0 != 0) {
        s1->w3388 = 1;
        func_01B00DC0();
        func_01B044B0(a0);
    }
}
