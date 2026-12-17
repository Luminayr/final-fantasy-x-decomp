#include "color_track.h"
#include "common.h"

typedef struct {
    u8 pad00[0xCE0];
    ColorTrack ce0;
    u8 padD80[0xC0];
    u8 fE40[0x10];
} OvlWork_09644_1578;

extern OvlWork_09644_1578 *D_01B08A90;

extern void func_00118098(int, int);
extern void func_01B07DD0(void *, int);
extern void func_01B08090(void *, int, int, float, float);

void ovl_09644_1578(void)
{
    OvlWork_09644_1578 *w = D_01B08A90;
    ColorTrack *s0;

    func_00118098(0, 0x10000);
    func_00118098(1, 0x20000);
    func_01B08090(w->fE40, 1, 0, 1.0f, 0.3f);
    s0 = &w->ce0;
    s0->start[3] = 0x80;
    s0->start[2] = 0xFF;
    s0->start[1] = 0xFF;
    s0->start[0] = 0xFF;
    s0->end[0] = 0xFF;
    s0->end[1] = 0xFF;
    s0->end[2] = 0xFF;
    s0->end[3] = 0;
    s0->delay = 0;
    s0->blend = 0x44;
    s0->fix = 0;
    func_01B07DD0(s0, 0x14);
}
