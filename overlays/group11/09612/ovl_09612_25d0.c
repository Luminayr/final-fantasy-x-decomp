#include "particle_part_scene.h"
#include "ffx/types.h"

extern PartScene9612 *D_01B0A568;
extern void func_01B023B8(ParticlePart *, void *, void *);

void func_01B025D0(ScriptWork *work, void *context)
{
    PartScene9612 *s = D_01B0A568;
    int idx = work->cls->callbackIndex - 0x16;
    func_01B023B8(&s->parts.first[idx], work->data, work->data + 0x30);
}

void func_01B02600(ScriptWork *work, void *context)
{
    PartScene9612 *s = D_01B0A568;
    int idx = work->cls->callbackIndex - 4;
    func_01B023B8(&s->parts.second[idx], work->data, work->data + 0x30);
}
