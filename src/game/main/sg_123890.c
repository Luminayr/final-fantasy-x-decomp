#include "common.h"
#include "ffx/q0.h"

s32 sg_getvtex(void)
{
    return D_00580E00;
}

s32 sg_getnorm(void)
{
    return D_00580E04;
}

/* The next routine starts on a 16-byte boundary. */
__asm__(".align 4");
