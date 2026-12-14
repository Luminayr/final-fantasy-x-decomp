#include "ffx/types.h"

int Sg_GetCurExecFrames(void);
int func_0029B830(int a);
void MsEffectReady(int id, int flag);
int MsEffectMotionLevel(int id);
extern int D_01B007E4;
extern int D_01B007E8;
extern int D_01B007EC;
extern int D_01B007F8;

int func_01B032B8(void)
{
    return 1;
}

int func_01B032C0(void)
{
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (D_01B007E4 == 0) {
        if (func_0029B830(0x2000) != 0) {
            return 1;
        }
        D_01B007E4 = D_01B007E4 + 1;
    }
    if (D_01B007E8 == 0) {
        D_01B007E8 = 1;
        MsEffectReady(D_01B007F8, 0);
    }
    if (D_01B007EC == 0) {
        if (MsEffectMotionLevel(D_01B007F8) > 0) {
            D_01B007EC = D_01B007EC + 1;
            return D_01B007EC;
        }
        return 1;
    }
    return D_01B007EC;
}
