/* tu_153 0x197cd8-0x197cf8: low; unk_197CD8 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

void func_00197CD8(struct W3Sub *sub) {
    D_0065FD30 = sub->f6C;
}

void func_00197CE8(struct W3Sub *sub) {
    sub->f6C = D_0065FD30;
}
