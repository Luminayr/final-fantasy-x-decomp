/* tu_174 0x1a4fc8-0x1a5358: medium; rcfxWind (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/v2.h"
#include "ffx/g2.h"

#include "vu0.h"

void func_001A4FC8(RcfxForce *force, R2Obj1A44 *particles)
{
    RcfxNail *nail = (RcfxNail *)force;
    s32 i;
    u32 b18 = (u32)particles->positions;

    for (i = 0; i < nail->count; i++) {
        u32 src = (nail->indices[i] << 4) + b18;
        u32 dst = (i * 16) + (u32)nail->local;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "sqc2     $vf31, 0(%1)"
                         :
                         : "r"(src), "r"(dst)
                         : "memory");
        if (nail->anchor != 0) {
            func_0018F038(&nail->target[i], &nail->local[i], nail->anchor);
        } else {
            u32 d2 = (i * 16) + (u32)nail->target;
            u32 s2 = (i * 16) + (u32)nail->local;
            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "sqc2     $vf31, 0(%1)"
                             :
                             : "r"(s2), "r"(d2)
                             : "memory");
        }
        {
            u32 d3 = (i * 16) + (u32)nail->current;
            u32 s3 = (i * 16) + (u32)nail->target;
            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "sqc2     $vf31, 0(%1)"
                             :
                             : "r"(s3), "r"(d3)
                             : "memory");
            /* DEBT(ORDER): keep both vector addresses live through the last copy. */
            __asm__ volatile("" : : "r"(d3), "r"(s3));
        }
    }
    nail->lastTime = particles->time;
}

void func_001A50B8(RcfxForce *force, R2Obj1A44 *particles)
{
    RcfxNail *nail = (RcfxNail *)force;
    Vec4 tmp0;
    Vec4 tmp1;
    u32 p28 = (u32)nail->target;
    u32 p2C = (u32)nail->current;
    u32 p24 = (u32)nail->local;
    void *p34 = nail->anchor;
    s32 cnt = nail->count;
    u32 b24 = (u32)particles->force;
    u32 b18 = (u32)particles->positions;
    s32 i;
    u32 ti;

    if (p34 != 0) {
        for (i = 0; i < cnt; i++) {
            func_0018F038((void *)(p28 + (i << 4)), (void *)(p24 + (i << 4)), nail->anchor);
        }
    } else if (cnt > 0) {
        u32 src = p24;
        u32 dst = p28;
        i = cnt;
        do {
            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "sqc2     $vf31, 0(%1)"
                             :
                             : "r"(src), "r"(dst)
                             : "memory");
            src += 16;
            dst += 16;
            i--;
            /* DEBT(FAKE): reproduce the handwritten VU0 copy loop padding. */
            __asm__ volatile("nop");
        } while (i != 0);
    }

    {
        float prev = nail->lastTime;
        register float denom __asm__("$f0"); /* DEBT(REG): place the remaining interval in f0 for interpolation */
        float b0;
        i = 0;
        denom = particles->endTime - prev;
        b0 = particles->time;
        prev = b0 - prev;
        prev = prev / denom;
        __asm__ volatile("mfc1 %0, %1" : "=r"(ti) : "f"(prev));
        nail->lastTime = b0;
    }

    if (cnt > 0) {
        do {
            s32 idx = nail->indices[i];
            u32 v1 = (i * 16) + p28;
            u32 v0 = (i * 16) + p2C;
            u32 dst18;
            Vec4 *dst24;
            float z;

            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "lqc2     $vf30, 0(%1)\n"
                             "vsub.xyz $vf31, $vf31, $vf30\n"
                             "sqc2     $vf31, 0(%2)"
                             :
                             : "r"(v1), "r"(v0), "r"(&tmp0)
                             : "memory");

            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "qmtc2.ni %1, $vf30\n"
                             "vmulx.xyz $vf31, $vf31, $vf30x\n"
                             "sqc2     $vf31, 0(%2)"
                             :
                             : "r"(&tmp0), "r"(ti), "r"(&tmp1)
                             : "memory");

            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "lqc2     $vf30, 0(%1)\n"
                             "vadd.xyz $vf31, $vf31, $vf30\n"
                             "sqc2     $vf31, 0(%0)"
                             :
                             : "r"(v0), "r"(&tmp1)
                             : "memory");

            dst18 = (idx << 4) + b18;
            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "sqc2     $vf31, 0(%1)"
                             :
                             : "r"(v0), "r"(dst18)
                             : "memory");

            dst24 = (Vec4 *)((idx << 4) + b24);
            z = 0.0f;
            dst24->w = z;
            dst24->z = z;
            dst24->y = z;
            dst24->x = z;
            i++;
        } while (i < cnt);
    }
}

RcfxWind *rcfxWindNew(void) {
    RcfxWind *p = _rcAlloc(sizeof(*p), D_0056DE50, 0x15);

    func_001A52B0(p);
    return p;
}

void func_001A52A8(RcfxForce *p) {
    func_0018FC10(p);
}

void func_001A52B0(RcfxWind *o) {
    o->base.id = 0x30006;
    o->base.destroy = func_001A52A8;
    o->base.w8 = 0;
    o->base.wC = 0;
    o->base.reset = 0;
    o->base.apply = func_001A5358;
    o->base.priority = 0;
    o->direction.x = 1.0f;
    o->direction.y = 0.0f;
    o->direction.z = 0.0f;
    o->direction.w = 0.0f;
    o->variation.x = 0.0f;
    o->variation.y = 0.0f;
    o->variation.z = 0.1f;
    o->variation.w = 0.0f;
    o->interval = 1.0f;
    o->endTime = o->direction.y;
    o->startTime = o->direction.y;
    o->endValue = o->direction.y;
    o->startValue = o->direction.y;
}

void rcfxWindCalc(RcfxWind *wind, const Vec4 *direction, const Vec4 *variation, float windInterval)
{
    Vec4 *dst = &wind->direction;
    Vec4 *spread;

    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "sqc2     $vf31, 0(%1)"
                     :
                     : "r"(direction), "r"(dst)
                     : "memory");
    spread = &wind->variation;
    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "sqc2     $vf31, 0(%1)"
                     :
                     : "r"(variation), "r"(spread)
                     : "memory");
    wind->interval = windInterval;
}
