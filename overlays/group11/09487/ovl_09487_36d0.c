#include "common.h"

#include "ovl_resident.h"
extern int D_01B00658;
extern float D_01B0074C;
extern float D_01B00750;
extern int D_01B00768;
extern float D_01B00A00[4];

extern void func_01B04BB8(void *);
extern void *func_00107378(int, void *);
extern int func_00107BE8(int, int);
struct Chr;
extern float func_001109E0(struct Chr *chr);

void func_01B036A0(void)
{
    func_00107BE8(D_01B00658, 0);
    D_01B00768 = 0;
}

#define SHARED_FN func_01B036D0
#include "shared/func_01B036D0_09487.inc.c"
#undef SHARED_FN
