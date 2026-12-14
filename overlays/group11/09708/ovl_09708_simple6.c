#include "ffx/types.h"

int Sg_GetCurExecFrames(void);
int func_0029B830(int a);
void MsEffectReady(int id, int flag);
int MsEffectMotionLevel(int id);
extern int D_01B00654;
extern int D_01B00658;
extern int D_01B0065C;
extern int D_01B00668;

int func_01B01DC8(void)
{
    return 1;
}

int func_01B01DD0(void)
{
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (D_01B00654 == 0) {
        if (func_0029B830(0x2000) != 0) {
            return 1;
        }
        D_01B00654 = D_01B00654 + 1;
    }
    if (D_01B00658 == 0) {
        D_01B00658 = 1;
        MsEffectReady(D_01B00668, 0);
    }
    if (D_01B0065C == 0) {
        if (MsEffectMotionLevel(D_01B00668) > 0) {
            D_01B0065C = D_01B0065C + 1;
            return D_01B0065C;
        }
        return 1;
    }
    return D_01B0065C;
}
