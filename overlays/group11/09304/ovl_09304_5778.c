#include "particle_projectile.h"
#include "vu0.h"

extern void func_002DD020(float *, float *, float *);
extern void func_002DD038(float *, float *, float *);
extern void func_01B040E0(P8PppMgr *, P8PObj *);
extern void func_01B03990(P8Task *);
extern void func_002DD128(float *);
extern void func_01B05298(AnimatedTrail *, float *, float *);
extern void fn_5938(P8Task *);

static inline float vu0_vec3_len(float *v)
{
    /* DEBT(REG): Transfer QMFC2 bits through a3 to MTC1. */
    register u32 bits __asm__("$7");
    float f;
    VU0_LQC2(1, 0, v);
    VU0_OP("vmul.xyz $vf1, $vf1, $vf1");
    VU0_OP("vaddy.x $vf1, $vf1, $vf1y");
    VU0_OP("vaddz.x $vf1, $vf1, $vf1z");
    VU0_OP("vsqrt Q, $vf1x");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.x $vf1, $vf0, Q");
    VU0_QMFC2(bits, 1);
    __asm__ volatile("mtc1 %1, %0" : "=f"(f) : "r"(bits));
    return f;
}

void ovl_09304_5778(P8Task *t)
{
    float mat[16];
    float tmp[4];
    /* DEBT(REG): Preserve the projectile in s0 across move and impact callbacks. */
    register ParticleProjectile *o __asm__("$16") = t->arg.work;

    if (o->delay > 0) {
        o->delay--;
        return;
    }

    if (o->delay == 0) {
        MMI_COPY_LQ_A3(tmp, o->object.trans.f);
        MMI_COPY_SQ_A3(tmp);
    } else {
        func_002DD020(tmp, o->object.trans.f, o->velocity);
    }

    func_002DD038(tmp, tmp, o->target);
    if (vu0_vec3_len(tmp) > o->speed) {
        if (o->delay == 0) {
            o->delay = -1;
        } else {
            func_002DD020(o->object.trans.f, o->object.trans.f, o->velocity);
        }
        if (o->onMove != 0) {
            o->onMove(o);
        }
    } else {
        MMI_COPY_LQ_A3(o->object.trans.f, o->target);
        MMI_COPY_SQ_A3(o->object.trans.f);
        o->object.trans.f[3] = 1.0f;
        if (o->onHit != 0) {
            o->onHit(o);
        }
        if (!(o->flags & 2)) {
            func_01B040E0(o->manager, &o->object);
        }
        if (o->flags & 1) {
            t->top->fn = fn_5938;
        } else {
            o->flags |= 0x8000;
            func_01B03990(t);
            return;
        }
    }

    if (o->flags & 1) {
        float s;
        func_002DD128(mat);
        s = o->trailScale;
        mat[10] = s;
        mat[5] = s;
        mat[0] = s;
        func_01B05298(&o->trail, mat, o->object.trans.f);
    }
}
