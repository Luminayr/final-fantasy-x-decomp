#include "common.h"

extern s32 func_01B048D0(s32);
struct Chr;
extern float func_001109E0(struct Chr *chr);
extern float func_001107D0(s32);

float func_01B04DF8(s32 arg0) {
    s32 x = func_01B048D0(arg0);

    return func_001109E0((struct Chr *)x) * func_001107D0(x);
}
