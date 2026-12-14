#include "p8_motion.h"
#include "task_transition.h"

extern u8 D_01B069F8[];
extern void *D_01B06DD4;
extern P8Motion D_01B05FE8;
extern void D_01B00A20(P8Task *);

extern s32 func_01B040C0(void *, void *);
extern int func_01B03160(P8Motion *);

void ovl_09287_0d70(P8Task *s1)
{
    s32 s0 = func_01B040C0(D_01B069F8, D_01B06DD4);
    s32 v1 = func_01B03160(&D_01B05FE8);

    if (v1 == 1 && s0 == 1) {
        SetTaskCountdown(s1, 3, D_01B00A20);
    }
}
