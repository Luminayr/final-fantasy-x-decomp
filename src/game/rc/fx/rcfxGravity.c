/* tu_175 0x1a5358-0x1a55a8: medium; rcfxGravity (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/v2.h"
#include "ffx/g2.h"
#include "vu0.h"


void func_001A5358(RcfxForce *force, R2Obj1A44 *particles)
{
    RcfxWind *wind = (RcfxWind *)force;
    Vec4 t0;
    Vec4 t1;
    float t = particles->time;
    Vec4 *nrm = particles->normals;
    s32 cnt = particles->count;
    Vec4 *dst = particles->force;
    float s;
    s32 i;

    if (wind->endTime < t) {
        wind->startTime = wind->endTime;
        wind->startValue = wind->endValue;
        wind->endTime = wind->endTime + wind->interval;
        wind->endValue = 1.0f - (func_002EFD78() * 4.656613e-10f) * 2.0f;
    }
    t = (t - wind->startTime) / wind->interval;
    t = t * t * (3.0f - (t + t));
    s = wind->startValue + (wind->endValue - wind->startValue) * t;
    {
        Vec4 *tp = &t1;
        Vec4 *src = &wind->variation;
        u32 bits;

        MIPS_MFC1(bits, s);
        VU0_LQC2(31, 0, src);
        VU0_QMTC2_NI(30, bits);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, tp);
    }

    __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                     "lqc2     $vf30, 0(%1)\n"
                     "vadd.xyz $vf31, $vf31, $vf30"
                     :
                     : "r"(&wind->direction), "r"(&t1)
                     : "memory");
    VU0_SQC2_NR(31, 0, &t0);

    if (nrm != 0) {
        for (i = 0; i < cnt; i++) {
            float f = func_0018F0E8(&t0, &nrm[i]);
            VU0_LQC2_INPUTS(31, &nrm[i], f, &t1);
            VU0_QMTC2_NI(30, f);
            VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
            VU0_SQC2(31, 0, &t1);

            VU0_LQC2(31, 0, &dst[i]);
            VU0_LQC2(30, 0, &t1);
            VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
            VU0_SQC2(31, 0, &dst[i]);
        }
    } else if (cnt > 0) {
        Vec4 *p = dst;
        Vec4 *q = &t0;
        i = cnt;
        do {
            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "lqc2     $vf30, 0(%1)\n"
                             "vadd.xyz $vf31, $vf31, $vf30\n"
                             "sqc2     $vf31, 0(%0)"
                             :
                             : "r"(p), "r"(q)
                             : "memory");
            p++;
            i--;
            /* DEBT(FAKE): reproduce the handwritten VU0 loop padding before the branch. */
            VU0_OP("nop");
            VU0_OP_NR("nop");
        } while (i != 0);
    }
}

RcfxGravity *rcfxGravityNew(void) {
    RcfxGravity *p = _rcAlloc(sizeof(*p), D_0056DE60, 0x12);

    func_001A5558(p);
    return p;
}

void func_001A5550(RcfxForce *p) {
    func_0018FC10(p);
}

void func_001A5558(RcfxGravity *o) {
    o->base.id = 0x30002;
    o->base.destroy = func_001A5550;
    o->base.apply = func_001A55A8;
    o->base.w8 = 0;
    o->base.wC = 0;
    o->base.reset = 0;
    o->base.priority = 0;
    o->acceleration.z = o->acceleration.w = 0.0f;
    o->acceleration.y = 0.0f;
    o->acceleration.x = 0.0f;
}
