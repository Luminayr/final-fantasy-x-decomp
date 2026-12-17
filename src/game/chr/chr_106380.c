/* tu_005 0x106380-0x106440: medium; unk_106380 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

void func_00106380(Blk64 *src)
{
    D_0057E8B0 = *src;
}

void func_001063D0(Blk64 *src)
{
    D_0057E8F0 = *src;
}

Blk64 *func_00106420(void)
{
    return &D_0057E8F0;
}

Blk64 *func_00106430(void)
{
    return &D_0057E8B0;
}
