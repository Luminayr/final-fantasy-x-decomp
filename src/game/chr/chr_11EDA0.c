/* tu_034 0x11eda0-0x11ee40: low; unk_11EDA0 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

void func_0011EDA0(void) {
}

void func_0011EDA8(int unused0, s32 arg1, void *unused)
{
    s32 remaining;

    remaining = arg1;
    if (remaining > 0)
    {
        do
        {
            remaining -= 1;
        } while (remaining != 0);
    }
}

void func_0011EDD8(s32 a, s32 n)
{
    s32 remaining;

    remaining = n;
    if (remaining > 0)
    {
        do
        {
            remaining -= 1;
        } while (remaining != 0);
    }
}

void func_0011EE08(s32 a, s32 n)
{
    func_0011EDD8(a, n);
}

void func_0011EE10(int unused0, s32 arg1)
{
    s32 remaining;

    remaining = arg1;
    if (remaining > 0)
    {
        do
        {
            remaining -= 1;
        } while (remaining != 0);
    }
}
