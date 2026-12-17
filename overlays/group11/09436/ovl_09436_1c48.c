#include "color_track.h"
#include "common.h"

typedef struct {
    u8 pad00[0xFF0];
    ColorTrack ff0;
} OvlWork_09436_1c48;

extern OvlWork_09436_1c48 *D_01B09358;

extern void func_01B08BF8(void *, int);

void func_01B01C48(void)
{
    ColorTrack *v0 = &D_01B09358->ff0;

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
    func_01B08BF8(v0, 0x1E);
}
