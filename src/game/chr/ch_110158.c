/* tu_014 0x110158-0x1106a8: medium; ~Ch (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_shade.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"

float func_00110158(Chr *chr)
{
    return chr->f510;
}

void func_00110160(Chr *chr, float v)
{
    chr->f510 += v;
}

void func_00110170(Chr *chr)
{
    chr->u828.s.h82E = -1;
}

float Ch_GetJimen(Chr *chr)
{
    return chr->f178;
}

void Ch_SetPos(Chr *chr, float x, float z)
{
    chr->position.value.x = x;
    chr->position.value.z = z;
    chr->previousPosition = chr->position;
    chr->u828.s.h82E = -1;
    chr->flags.raw |= 0x2000000;
}

void func_001101C0(void)
{
    D_00303860 = 0x1;
}

void Ch_SetPos3(Chr *chr, float x, float y, float z)
{
    if (D_00303860 != 0) {
        D_00303860 = 0;
        return;
    }
    chr->position.value.x = x;
    chr->position.value.y = y;
    chr->position.value.z = z;
    chr->previousPosition = chr->position;
    chr->u828.s.h82E = -1;
    chr->flags.raw |= 0x2000000;
}

void Ch_GetPos(Chr *chr, float *x, float *y, float *z)
{
    if (x) {
        *x = chr->position.value.x;
    }
    if (y) {
        *y = chr->position.value.y;
    }
    if (z) {
        *z = chr->position.value.z;
    }
}

void Ch_SetSp(Chr *chr, float v)
{
    chr->f160 = v;
}

void func_00110260(Chr *chr, float v)
{
    chr->position.value.y += v;
}

void func_00110270(Chr *chr, float v)
{
    chr->displacement[1] = v * 0.05f;
}

float func_00110280(Chr *chr)
{
    return chr->f160;
}

float func_00110288(Chr *chr)
{
    float f = chr->f164;

    while (f > 3.141592f) {
        f -= 6.283184f;
    }
    while (f < -3.141592f) {
        f += 6.283184f;
    }
    return f;
}

float func_001102F8(Chr *chr)
{
    return chr->f174;
}

void func_00110300(Chr *chr, float v)
{
    chr->f164 = v;
}

void func_00110308(Chr *chr, float v)
{
    chr->f174 = v;
}

void Ch_SetDirF(void *chr, float v)
{
    func_00110300(chr, v);
    func_00110308(chr, v);
}

s32 Ch_EnRotHokan(Chr *chr, s32 v)
{
    s32 old = FLAGS_BIT(chr, 10);

    FLAGS_SET(chr, 10, v);
    return old;
}

void Ch_ResetMotion(Chr *chr)
{
    chr->vm.h1C = 0;
    chr->vm.b2A = 0; /* DEBT(ORDER): scheduler needs this order to emit the original sequence */
    chr->vm.w24 = 1;
}

void func_00110390(FloatTween *t, float v, s32 frames)
{
    t->dst = v;
    t->frames = frames;
    if (frames == 0) {
        t->cur = v;
    }
}

void func_001103A8(Chr *chr, float v, s32 frames)
{
    func_00110390(&chr->tweens[CHR_TWEEN_SHADE_SCALE], v, frames);
}

void func_00110478(Chr *chr, float v, s32 frames);

void func_001103B0(Chr *chr, float v, s32 frames)
{
    Chr *p;

    for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
        if (p->active && p != chr && p->p1A8 == chr) {
            func_00110478(p, v, frames);
        }
    }
}

void func_00110478(Chr *chr, float v, s32 frames)
{
    func_00110390(&chr->tweens[CHR_TWEEN_LINKED_SCALE], v, frames);
    func_001103B0(chr, v, frames);
}

void Ch_SetShadeCol(Chr *chr, float x, float y, float z, s32 frames)
{
    func_00110390(&chr->tweens[CHR_TWEEN_SHADE_R], x, frames);
    func_00110390(&chr->tweens[CHR_TWEEN_SHADE_G], y, frames);
    func_00110390(&chr->tweens[CHR_TWEEN_SHADE_B], z, frames);
}

void func_00110530(Chr *chr, float x, float y, float z)
{
    chr->fC0 = x;
    chr->fC4 = y;
    chr->fC8 = z;
}

void func_00110540(Chr *chr, float v, s32 frames)
{
    func_00110390(&chr->tweens[CHR_TWEEN_ALPHA], v, frames);
}

void func_00110548(Chr *chr, float v, s32 frames)
{
    func_00110390(&chr->tweens[CHR_TWEEN_EFFECT], v, frames);
}

void Ch_SetMotionType(Chr *chr, int v)
{
    chr->b192 = v;
}

void Ch_SetFieldMode(Chr *chr, int v)
{
    chr->fieldMode = v;
}

s8 func_00110560(Chr *chr)
{
    return chr->fieldMode;
}

void func_00110568(Chr *chr, float v)
{
    chr->f178 = v;
}

void Ch_EnMapID(Chr *chr, int v)
{
    FLAGS_SET(chr, 7, 1 - v);
    if (FLAGS_BIT(chr, 7)) {
        chr->normal[0] = 0;
        chr->normal[1] = -1.0f;
        chr->normal[2] = 0;
        Ch_IdEnableShade(chr, 0);
    } else {
        Ch_IdEnableShade(chr, 1);
    }
}

void func_001105D8(Chr *chr, s32 v)
{
}

s32 Ch_EnBodyHit(Chr *chr, int b)
{
    s64 old = chr->flags.raw;

    chr->flags.raw = (old & ~0x100) | (((1 - b) & 1) << 8);
    return (s32)(old >> 8) & 1;
}

s32 func_00110618(Chr *chr)
{
    return ~(s32)(chr->flags.raw >> 8) & 1;
}

s32 func_00110630(Chr *chr)
{
    return FLAGS_BIT(chr, 11);
}

s32 Ch_EnClip(Chr *chr, s32 v)
{
    s32 old = FLAGS_BIT(chr, 11);

    FLAGS_SET(chr, 11, v);
    return old;
}

void func_00110678(Chr *chr, s32 v)
{
    Ch_EnMapID(chr, ~v & 1);
}

void func_00110688(Chr *chr, s32 v)
{
    func_001105D8(chr, ~v & 1);
}

void func_00110698(Chr *chr, s32 v)
{
    Ch_EnBodyHit(chr, ~v & 1);
}
