#include "common.h"

extern int D_01B1DA80, D_01B1DA84, D_01B1DA88;
void func_01B06478(void);
void func_01B06878(int);

void func_01B06918(int a)
{
    D_01B1DA80 = a;
    func_01B06478();
    D_01B1DA84 = 0;
    D_01B1DA88 = 0;
    func_01B06878(D_01B1DA80);
}
