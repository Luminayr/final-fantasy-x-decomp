/* tu_173 0x1a4dd8-0x1a4fc8: medium; rcfxNail (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_fx_ext.h"

RcfxNail *rcfxNailNew(void) {
    RcfxNail *p = _rcAlloc(sizeof(*p), D_0056DE40, 0x12);

    func_001A4E40(p);
    return p;
}

void func_001A4E18(RcfxForce *force) {
    RcfxNail *p = (RcfxNail *)force;
    func_001A4EA0(p);
    func_0018FC10(p);
}

void func_001A4E40(RcfxNail *o) {
    o->base.id = 0x30004;
    o->base.destroy = func_001A4E18;
    o->base.reset = func_001A4FC8;
    o->base.apply = func_001A50B8;
    o->base.priority = 2;
    o->base.w8 = 0;
    o->base.wC = 0;
    o->count = 0;
    o->indices = 0;
    o->local = 0;
    o->target = 0;
    o->current = 0;
    o->lastTime = 0;
    o->anchor = 0;
}

void func_001A4EA0(RcfxNail *p) {
    if (p->indices) {
        func_0018FC10(p->indices);
        p->indices = 0;
    }
    if (p->local) {
        func_0018FC10(p->local);
        p->local = 0;
    }
    if (p->target) {
        func_0018FC10(p->target);
        p->target = 0;
    }
    if (p->current) {
        func_0018FC10(p->current);
        p->current = 0;
    }
}

void func_001A4F20(RcfxNail *o, s32 n) {
    o->count = n;
    o->indices = _rcRealloc(o->indices, n * 4, D_0056DE40, 0x3D);
    o->local = _rcRealloc(o->local, n * 16, D_0056DE40, 0x3E);
    o->target = _rcRealloc(o->target, n * 16, D_0056DE40, 0x3F);
    o->current = _rcRealloc(o->current, n * 16, D_0056DE40, 0x40);
}
