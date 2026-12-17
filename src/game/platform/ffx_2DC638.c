/* tu_350 0x2dc580-0x2dce38: medium; ~FFXVu0ApplyMatrix (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"

void func_002DC638(void)
{
    int status;

    VU0_CFC2_NI(status, 28);
    status |= 0x200;
    VU0_CTC2_NI(28, status);
}
