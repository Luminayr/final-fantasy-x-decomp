#include "color_track.h"
#include "common.h"

typedef struct {
    u8 pad00[0xFF0];
    ColorTrack ff0;
} OvlWork_09493_15b0;

extern OvlWork_09493_15b0 *D_01B08E28;

extern void func_01B086C8(void *, int);

void ovl_09493_15b0(void)
{
    ColorTrack *v0 = &D_01B08E28->ff0;

    v0->start[3] = 0x80;
    v0->start[2] = 0xFF;
    v0->start[1] = 0xFF;
    v0->start[0] = 0xFF;
    v0->end[0] = 0xFF;
    v0->end[1] = 0xFF;
    v0->end[2] = 0xFF;
    v0->end[3] = 0;
    v0->delay = 0x18;
    v0->blend = 0x48;
    v0->fix = 0;
    func_01B086C8(v0, 0x1E);
}
