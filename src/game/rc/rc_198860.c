/* tu_155 0x198860-0x198cd8: medium; unk_198860 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"

OpMdDrawReq *func_00198860(R2ObjA8 *sim) {
    return &sim->model->drawState.request;
}

void func_00198870(RcPaletteAnimation *p)
{
    func_002EF0D0(p, 0, sizeof(*p));
}

void func_00198880(RcPaletteAnimation *p)
{
}

void func_00198888(RcPaletteAnimation *b, int n)
{
    b->img = func_00199ED8();
    func_00199FD8(b->img, 0x2E00, 1, 0, 0, 0, 0x10, 0x10, n + 1);
}

u8 *func_001988E8(RcPaletteAnimation *b, int n) {
    return func_0019A408(b->img, n);
}

void func_00198908(RcPaletteAnimation *n) {
    if (n->flags & 1) {
        func_00198A68(n);
        return;
    }
    switch (n->mode) {
    case 1:
        func_00198AE8(n);
        break;
    case 2:
        func_00198BC8(n);
        break;
    default:
        func_00198978(n);
        break;
    }
}

typedef struct RcPalette {
    u32 colors[256];
} RcPalette;

u8 *func_00198CB0(RcPaletteAnimation *b);

void func_00198978(RcPaletteAnimation *n) {
    RcPalette *src;
    RcPalette *dst;

    src = (RcPalette *)func_001988E8(n, n->sourceFrame);
    dst = (RcPalette *)func_00198CB0(n);
    *dst = *src;
    func_0019A1A0(n->img, n->img->frameCount - 1);
}

void func_00198A68(RcPaletteAnimation *n) {
    u32 *src;
    u32 *dst;
    int i;

    src = (u32 *)func_001988E8(n, n->sourceFrame);
    dst = (u32 *)func_00198CB0(n);
    for (i = 0; i < 0x100; i++) {
        *dst++ = (*src++ & 0xFF000000) | 0x00FFFFFF;
    }
    func_0019A1A0(n->img, n->img->frameCount - 1);
}

static inline void advancePalette(RcPaletteAnimation *anim)
{
    u16 ticks = ++anim->ticks;

    if (anim->delay < (s16)ticks) {
        u32 offset = (u16)anim->colorOffset;

        offset++;
        anim->colorOffset = offset;
        if ((s16)offset >= 256) {
            anim->colorOffset = offset - 256;
        }
        anim->ticks = 0;
    }
}

/* DEBT(CAST): adding byte offsets as EE words keeps the offset first in addu. */
static inline void *paletteAt(u8 *base, int bytes)
{
    return (void *)(bytes + (u32)base);
}

void func_00198AE8(RcPaletteAnimation *anim)
{
    u8 *src = func_001988E8(anim, anim->sourceFrame);
    u8 *dst = func_00198CB0(anim);
    int offset = anim->colorOffset;
    int bytes = (256 - offset) * 4;
    W3Img *img;

    func_002EEF1C(dst, paletteAt(src, offset * 4), bytes);
    func_002EEF1C(paletteAt(dst, bytes), src, anim->colorOffset * 4);
    img = anim->img;
    func_0019A1A0(img, img->frameCount - 1);
    advancePalette(anim);
}

void func_00198BC8(RcPaletteAnimation *anim)
{
    u8 *src = func_001988E8(anim, anim->sourceFrame);
    u8 *dst = func_00198CB0(anim);
    int offset = anim->colorOffset;
    int bytes = (256 - offset) * 4;
    W3Img *img;

    func_002EEF1C(dst, paletteAt(src, offset * 4), bytes);
    func_002EF0D0(dst + bytes, 0, anim->colorOffset * 4);
    img = anim->img;
    func_0019A1A0(img, img->frameCount - 1);
    advancePalette(anim);
}

void func_00198CA8(RcPaletteAnimation *blk, int v) {
    blk->sourceFrame = v;
}

u8 *func_00198CB0(RcPaletteAnimation *b) {
    W3Img *img = b->img;

    return func_0019A408(img, img->frameCount - 1);
}
