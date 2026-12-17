#include "p8_motion.h"
#include "p8_types.h"

typedef struct {
    u8 pad00[0x110];
    s32 w110;
} State9319_09319_0df0;

extern void D_01B00B30(P8Task *);
extern P8Motion D_01B056C8;
extern State9319_09319_0df0 *D_01B056EC;
extern u8 D_01B056F8[];
extern u8 *D_01B05C04;

extern int func_01B03350(P8Motion *);
extern int func_01B042B0(void *, void *);

void ovl_09319_0df0(P8Task *a0)
{
    int r1 = func_01B03350(&D_01B056C8);
    int r2 = func_01B042B0(D_01B056F8, D_01B05C04);

    if (r2 == 1 && r1 == 1 && D_01B056EC->w110 == 1) {
        a0->arg.value = 3;
        a0->top->fn = D_01B00B30;
    }
}
