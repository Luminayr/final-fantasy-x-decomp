#include "common.h"

extern u8 *func_001E4F58(s32, s32 *);

s32 func_01B00F80(s32 a0) {
    s32 cnt1;
    s32 cnt2;
    s8 *p1;
    s8 *p2;
    s32 i;

    p1 = func_001E4F58(9, &cnt1);
    for (i = 0; i < cnt1; i++) {
        if (a0 == p1[i]) {
            return 1;
        }
    }
    p2 = func_001E4F58(11, &cnt2);
    for (i = 0; i < cnt2; i++) {
        if (a0 == p2[i]) {
            return 0;
        }
    }
    return -1;
}
