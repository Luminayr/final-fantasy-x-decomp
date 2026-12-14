#include "common.h"

extern int D_01B1DBA0, D_01B1DBA4, D_01B1DBA8;
void func_01B06478(void);
void func_01B06878(int);

void func_01B06918(int a)
{
    D_01B1DBA0 = a;
    func_01B06478();
    D_01B1DBA4 = 0;
    D_01B1DBA8 = 0;
    func_01B06878(D_01B1DBA0);
}
