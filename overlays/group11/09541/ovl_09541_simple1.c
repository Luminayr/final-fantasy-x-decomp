#include "ffx/types.h"

int Sg_GetCurExecFrames(void);
int func_0029B830(int a);
void MsEffectReady(int id, int flag);
int MsEffectMotionLevel(int id);
extern int D_01B003BC;
extern int D_01B003C0;
extern int D_01B003C4;
extern int D_01B003D0;

int func_01B00AE0(void)
{
    return 1;
}

int func_01B00AE8(void)
{
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (D_01B003BC == 0) {
        if (func_0029B830(0x2000) != 0) {
            return 1;
        }
        D_01B003BC = D_01B003BC + 1;
    }
    if (D_01B003C0 == 0) {
        D_01B003C0 = 1;
        MsEffectReady(D_01B003D0, 0);
    }
    if (D_01B003C4 == 0) {
        if (MsEffectMotionLevel(D_01B003D0) > 0) {
            D_01B003C4 = D_01B003C4 + 1;
            return D_01B003C4;
        }
        return 1;
    }
    return D_01B003C4;
}
