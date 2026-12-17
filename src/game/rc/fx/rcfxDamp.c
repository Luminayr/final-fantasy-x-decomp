/* tu_176 0x1a55a8-0x1a56f8: medium; rcfxDamp (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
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
        VU0_LQC2(31, 0, &gravity->acceleration);
        VU0_QMTC2_NI(30, scale);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, &tmp);
        VU0_LQC2(31, 0, i * sizeof(*dst) + (u32)dst);
        VU0_LQC2(30, 0, &tmp);
        VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, i * sizeof(*dst) + (u32)dst);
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

            MIPS_MFC1(sbits, scale);
            VU0_LQC2(31, 0, src);
            VU0_QMTC2_NI(30, sbits);
            VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
            VU0_SQC2(31, 0, tp);
            VU0_LQC2(31, 0, dst);
            VU0_LQC2(30, 0, tp);
            VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
            VU0_SQC2(31, 0, dst);
            dst++;
            cnt--;
            /* DEBT(ORDER): advance the velocity pointer in the branch delay slot. */
            __asm__ volatile("" : "+r"(dst), "+r"(cnt));
            src++;
        } while (cnt != 0);
    }
}

