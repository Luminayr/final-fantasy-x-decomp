#include "v6_runtime.h"

extern Oef2Hdr *D_00703E24;

/* 0x01B00DD8 */
void func_01B00DD8(void)
{
}

/* 0x01B00DE0: find the ppp env for sub a0 (-1 = none) */
int func_01B00DE0(void *sub)
{
    Oef2Hdr *env = D_00703E24;
    int i;

    if (env != 0) {
        for (i = 0; i < env->cnt[8]; i++) {
            if (op_oef2_a_get(env, 8, i) == sub) {
                return i;
            }
        }
    }
    return -1;
}
