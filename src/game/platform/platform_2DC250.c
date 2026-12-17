/* tu_349 0x2dc110-0x2dc580: medium; unk_2DC110 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"

void func_002DC250(int enabled) {
    u32 status;
    VU0_CFC2_NI(status, 28);
    if (enabled == 1) status |= 0x4;
    else status &= 0xFFFFFFFB;
    VU0_CTC2_NI(28, status);
}

void func_002DC280(int enabled) {
    u32 status;
    VU0_CFC2_NI(status, 28);
    if (enabled == 1) status |= 0x8;
    else status &= 0xFFFFFFF7;
    VU0_CTC2_NI(28, status);
}
