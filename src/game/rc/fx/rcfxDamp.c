/* tu_176 0x1a55a8-0x1a56f8: medium; rcfxDamp (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/v2.h"
#include "vu0.h"

void func_001A55A8(RcfxForce *base, R2Obj1A44 *particles)
{
    RcfxGravity *gravity = (RcfxGravity *)base;
    Vec4 *dst = particles->force;
    float scale = particles->mass;
    int n = particles->count;
    u_long128 tmp;
    int i;

    for (i = 0; i < n; i++) {
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(&gravity->acceleration) : "memory");
        __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(scale));
        __asm__ volatile("vmulx.xyz $vf31, $vf31, $vf30x");
        __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(&tmp) : "memory");
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(i * sizeof(*dst) + (u32)dst) : "memory");
        __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(&tmp) : "memory");
        __asm__ volatile("vadd.xyz $vf31, $vf31, $vf30");
        __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(i * sizeof(*dst) + (u32)dst) : "memory");
    }
}

RcfxDamp *rcfxDampNew(void) {
    RcfxDamp *p = _rcAlloc(sizeof(*p), D_0056DE70, 0x12);

    func_001A5650(p);
    return p;
}

void func_001A5648(RcfxForce *p) {
    func_0018FC10(p);
}

void func_001A5650(RcfxDamp *o) {
    o->base.id = 0x30003;
    o->base.destroy = func_001A5648;
    o->base.w8 = 0;
    o->base.wC = 0;
    o->base.reset = 0;
    o->base.apply = func_001A5698;
    o->base.priority = 0;
    o->damping = 0.0001f;
}

void func_001A5698(RcfxForce *base, R2Obj1A44 *particles)
{
    RcfxDamp *damp = (RcfxDamp *)base;
    int n = particles->count;
    register Vec4 *src0 __asm__("$3") = particles->velocity; /* DEBT(REG): load velocity through v1 before reusing it for the count */
    Vec4 *dst = particles->force;
    u_long128 tmp;

    if (n > 0) {
        Vec4 *src = src0;
        register int cnt __asm__("$3") = n; /* DEBT(REG): reuse v1 as the countdown register */
        u_long128 *tp = &tmp;

        /* DEBT(ORDER): transfer the velocity pointer before reusing v1 for the loop. */
        __asm__("" : "+r"(src), "+r"(cnt), "+r"(tp));
        do {
            float scale = damp->damping;
            register u32 sbits __asm__("$7"); /* DEBT(REG): pass damping bits to VU0 through a3 */

            __asm__ volatile("mfc1 %0, %1" : "=r"(sbits) : "f"(scale));
            __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(src) : "memory");
            __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(sbits));
            __asm__ volatile("vmulx.xyz $vf31, $vf31, $vf30x");
            __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(tp) : "memory");
            __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(dst) : "memory");
            __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(tp) : "memory");
            __asm__ volatile("vsub.xyz $vf31, $vf31, $vf30");
            __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(dst) : "memory");
            dst++;
            cnt--;
            /* DEBT(ORDER): advance the velocity pointer in the branch delay slot. */
            __asm__ volatile("" : "+r"(dst), "+r"(cnt));
            src++;
        } while (cnt != 0);
    }
}

