#include "common.h"

extern s8 *func_001E4F58(s32, s32 *);

s32 func_01B00F80(s32 a0) {
    s32 cnt1;
    s32 cnt2;
    register s8 *p __asm__("$7"); /* DEBT(REG): pin to match ee-gcc register allocation */
    s32 i;

    p = func_001E4F58(9, &cnt1);
    for (i = 0; i < cnt1; i++) {
        if (a0 == p[i]) {
            return 1;
        }
    }
    p = func_001E4F58(11, &cnt2);
    for (i = 0; i < cnt2; i++) {
        if (a0 == p[i]) {
            return 0;
        }
    }
    return -1;
}
