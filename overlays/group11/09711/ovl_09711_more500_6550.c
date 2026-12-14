#include "common.h"

extern int D_01B1D4A0, D_01B1D4A4, D_01B1D4A8;
void func_01B060B0(void);
void func_01B064B0(int);

void func_01B06550(int a)
{
    D_01B1D4A0 = a;
    func_01B060B0();
    D_01B1D4A4 = 0;
    D_01B1D4A8 = 0;
    func_01B064B0(D_01B1D4A0);
}
