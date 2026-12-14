#include "common.h"

extern int D_01B00B84;
struct Chr;
extern struct Chr *MsGetChrHandle(int arg);
extern void func_0010C790(int, int);

int func_01B0ED78(void)
{
    func_0010C790((int)MsGetChrHandle(D_01B00B84), 0);
    return 0;
}
