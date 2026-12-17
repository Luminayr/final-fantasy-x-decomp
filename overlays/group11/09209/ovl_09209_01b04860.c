#include "common.h"
#include "vu0.h"

extern u8 *g_ptr_bd58;

void ovl_09209_01b04860(void)
{
    u8 *s = g_ptr_bd58;
    u8 *p = s + 912;

    *(float *)(p + 108) = 0.26f;
    *(float *)(p + 104) = 0.26f;
    *(float *)(p + 100) = 0.26f;
    *(float *)(p + 96) = 0.26f;
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(s + 1120), "r"(s + 2544)
                     : "$7", "memory");
    *(float *)(p + 232) = 140.0f;
    *(float *)(p + 212) -= 15.0f;
}
