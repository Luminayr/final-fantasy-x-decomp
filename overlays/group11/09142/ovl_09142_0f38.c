#include "common.h"

extern s32 func_001B4E18(s32);
extern void *func_001B4E58(s32);
extern float func_001109E0(void *);

float func_01B00F38(s32 a0)
{
    s32 id = func_001B4E18(a0);
    void *p = func_001B4E58(a0);
    float ret;

    switch (id) {
        case 0x1015:
            ret = func_001109E0(p) + 20.0f;
            break;
        case 0x1077:
            ret = func_001109E0(p) - 40.0f;
            break;
        case 0x1127:
            ret = func_001109E0(p) + 20.0f;
            break;
        default:
            ret = func_001109E0(p);
            break;
    }
    return ret;
}
