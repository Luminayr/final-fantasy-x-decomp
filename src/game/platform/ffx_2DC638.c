/* tu_350 0x2dc580-0x2dce38: medium; ~FFXVu0ApplyMatrix (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/w11.h"
#include "ffx/v7.h"

void func_002DC638(void)
{
    int status;

    __asm__ volatile("cfc2.ni %0, $vi28" : "=r"(status));
    status |= 0x200;
    __asm__ volatile("ctc2.ni %0, $vi28" : : "r"(status));
}
