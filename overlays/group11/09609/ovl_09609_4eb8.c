#include "p8_motion.h"
#include "scene.h"
#include "vu0.h"

extern s32 D_01B00DF0[];
extern float D_01B00E08[];
extern const P8MotCmd D_01B00FF8[];
extern void D_01B0A4D8(P8PObj *);
extern P8Motion D_01B0DF58;
extern u8 D_01B17DF0[];
extern u8 D_01C03DD0[];

extern s32 func_001C00A0(s32);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern void func_01B06A18(void);
extern void func_01B06FA8(void *, void *, s32);
extern s32 func_01B073A8(s32);
extern void func_01B07AF8(s32, s32, void *);
extern void func_01B08FE0(int, P8Motion *, const P8MotCmd *);
extern void func_01B09608(void *, s32, void *, s32);
extern void func_01B098A8(void *, s32, s32);
extern float func_01B0AB78(float, float, float, float);
extern void func_01B0ADC0(void *, void *, void *);
extern void func_01B0AEC8(void *, void *, void *);
extern void func_01B0D740(void *, s32);

void func_01B04EB8(void) {
    FlightScene *s = D_01B0DF78;
    P8PObj *w = &s->objects[13];
    /* DEBT(REG): Pass the translation address in a0 to the quadword copy. */
    register P8Vec *dst __asm__("$4");
    P8Vec *src;
    /* DEBT(REG): Keep the high scene offset in v1 across the origin copy. */
    register u32 off __asm__("$3");
    u8 *hi;

    func_01B09F18(&D_01B0DEB0, w, 0xD, 0, 0, 0, 0.5f);
    dst = &w->trans;
    src = &s->origin;
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
    off = 0x8000;
    hi = (u8 *)s + off;
    *(s32 *)(hi + (offsetof(FlightScene, bounce.mode) - 0x8000)) = 0;
    w->rot.v.y = *(float *)(hi + (offsetof(FlightScene, yaw) - 0x8000));
}

void func_01B04F38(BounceFlight *arg0, float *arg1) {
    P8PObj *w;
    s32 idx;
    s32 se;

    idx = func_001C00A0(func_01B073A8(-1)) - 0x4029;
    w = &arg0->impact;
    func_01B09F18(&D_01B0DEB0, w, D_01B00DF0[idx], 0, 0, D_01B0A4D8, D_01B00E08[idx]);
    MMI_COPY_LQ_A3(&w->trans, &arg0->motion.destination);
    MMI_COPY_SQ_A3(&w->trans);
    *w->rot.f = arg1[0];
    *(w->rot.f + 1) = arg1[1];
    w->param.chr = func_01B073A8(arg0->target);

    if (D_01B0DF78->bounce.mode == 0) {
        se = 0xD;
        func_01B098A8(D_01B17DF0, 1, 0);
    } else {
        se = 0xB;
        func_01B098A8(D_01B17DF0, 1, 1);
    }
    func_01B09608(D_01C03DD0, se, &w->trans, 0x100);
}

void func_01B05058(P8Task *arg0) {
    P9Vec prev;
    BounceFlight *obj;
    FlightScene *s;
    BounceGroup *sub;
    P9Vec *pos;
    P9Vec *vel;
    float floorY;
    float a;
    s32 alpha;

    obj = arg0->arg.work;
    s = D_01B0DF78;
    sub = &s->bounce;

    if (obj->remaining > 0) {
        obj->remaining--;
    }

    pos = &obj->position;
    MMI_COPY_LQ_A3(&prev, pos);
    MMI_COPY_SQ_A3(&prev);

    vel = &obj->velocity;
    obj->velocity.y += 0.4f;
    VU0_LQC2(1, 0, pos);
    VU0_LQC2(2, 0, vel);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, pos);

    floorY = s->origin.v.y - 2.0f;
    if (obj->position.y >= floorY) {
        /* DEBT(REG): Transfer the VU length through a3 before mtc1. */
        register u32 lenBits __asm__("$7");
        /* DEBT(REG): Receive the speed in f3 before normalizing the rebound. */
        register float len __asm__("$f3");

        obj->motion.rebound.y = obj->velocity.y * -0.75f;
        obj->motion.rebound.x = obj->velocity.x * 0.95f;
        obj->motion.rebound.z = obj->velocity.z * 0.95f;
        if (obj->motion.rebound.y > 0.0f) {
            obj->motion.rebound.y = 0.0f;
        }
        if (obj->direction.x < 0.0f) {
            if (obj->motion.rebound.x < 0.0f) {
                obj->motion.rebound.x = 0.0f;
            }
        } else {
            if (obj->motion.rebound.x >= 0.0f) {
                obj->motion.rebound.x = 0.0f;
            }
        }
        if (obj->direction.z < 0.0f) {
            if (obj->motion.rebound.z < 0.0f) {
                obj->motion.rebound.z = 0.0f;
            }
        } else {
            if (obj->motion.rebound.z >= 0.0f) {
                obj->motion.rebound.z = 0.0f;
            }
        }

        MMI_COPY_LQ_A3(vel, &obj->motion.rebound);
        MMI_COPY_SQ_A3(vel);

        if (obj->motion.rebound.y > 0.0f) {
            /* DEBT(REG): Keep the floor intersection fraction in f4 for both axes. */
            register float t __asm__("$f4");
            t = (obj->position.y - floorY) / (obj->position.y - prev.y);
            obj->position.x = prev.x + (obj->position.x - prev.x) * t;
            obj->position.z = prev.z + (obj->position.z - prev.z) * t;
        }
        obj->position.y = floorY;

        VU0_LQC2(1, 0, vel);
        VU0_OP("vmul.xyz $vf1, $vf1, $vf1");
        VU0_OP("vaddy.x $vf1, $vf1, $vf1");
        VU0_OP("vaddz.x $vf1, $vf1, $vf1");
        VU0_OP("vsqrt Q, $vf1x");
        VU0_OP("vwaitq");
        VU0_OP("vaddq.x $vf1, $vf0, Q");
        VU0_QMFC2(lenBits, 1);
        __asm__ volatile("mtc1 %1, %0" : "=f"(len) : "r"(lenBits));

        {
            /* DEBT(REG): Load the previous speed into f2 before division. */
            register float w __asm__("$f2") = obj->motion.rebound.w;
            /* DEBT(REG): Keep the speed ratio in f4 during angular damping. */
            register float r __asm__("$f4") = len / w;
            obj->angularVelocity.x *= r;
            obj->angularVelocity.y *= r;
        }
    }

    {
        float d = obj->angularVelocity.x;
        float *p = &obj->angles.x;
        a = *p + d;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        *p = a;
    }

    {
        float d = obj->angularVelocity.z;
        float *p = &obj->angles.y;
        a = *p + d;
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        *p = a;
    }

    alpha = 0x80;
    if (obj->remaining < 20) {
        alpha = (obj->remaining * 0x80) / 20;
    }
    func_01B06FA8(&obj->angles, pos, alpha);

    if (obj->remaining <= 0) {
        sub->completed++;
        func_01B09C38(arg0);
    }
}

void func_01B053A0(P8Task *arg0) {
    P9Vec pos;
    BounceFlight *obj;
    BounceGroup *sub;
    float t;
    s32 i;

    obj = arg0->arg.work;
    sub = &D_01B0DF78->bounce;

    if (obj->remaining > 0) {
        obj->remaining--;
        if (obj->remaining == 8) {
            func_01B08FE0(-1, &D_01B0DF58, D_01B00FF8);
            sub->delay = 0x1F;
        }
        if (obj->remaining == 0) {
            func_01B06A18();
        }
    }

    {
        float *dst = &pos.x;
        float *p1 = &obj->motion.destination.x;
        float *p0 = &obj->position.x;
        t = (float)obj->remaining / (float)obj->duration;
        for (i = 0; i < 3; i++) {
            *dst++ = *p0++ * (1.0f - t) + *p1++ * t;
        }
    }

    pos.y = func_01B0AB78(obj->position.y, obj->position.y - 15.0f, obj->motion.destination.y, t);
    pos.w = 1.0f;

    if (obj->remaining <= 0) {
        sub->delay--;
        func_01B07AF8(-1, 5, &pos);
    }

    if (obj->remaining > 0) {
        func_01B06FA8(&obj->angles, &pos, 0x80);
    }

    if (obj->remaining <= 0 && sub->delay <= 0) {
        sub->completed++;
        func_01B09C38(arg0);
    }
}

void func_01B05530(P8Task *arg0) {
    P9Vec pos;
    P9Vec rot;
    P9Vec zero;
    BounceFlight *obj;
    FlightScene *s;
    BounceGroup *sub;
    /* DEBT(REG): Keep the destination vector in s6 across the impact call. */
    register P9Vec *v270 __asm__("$22");
    P9Vec *v260;
    P9Vec *v280;
    float t;
    s32 i;

    obj = arg0->arg.work;
    s = D_01B0DF78;
    sub = &s->bounce;

    if (obj->remaining > 0) {
        obj->remaining--;
    }

    v270 = &obj->motion.destination;
    v260 = &obj->position;
    v280 = &obj->angles;
    {
        float *dst = &pos.x;
        float *p1 = &v260->x;
        float *p0 = &v270->x;
        t = (float)obj->remaining / (float)obj->duration;
        for (i = 0; i < 3; i++) {
            *dst++ = *p0++ * (1.0f - t) + *p1++ * t;
        }
    }
    pos.w = 1.0f;

    func_01B06FA8(v280, &pos, 0x80);

    if (obj->remaining <= 0) {
        func_01B04F38(obj, &v280->x);

        if (sub->mode == 1) {
            TrailFlash *sub2 = &s->flash;
            sub2->drawArgs[0] = 0x48;
            sub2->startColor.rgba[3] = 0x80;
            sub2->startColor.rgba[2] = 0x80;
            sub2->startColor.rgba[1] = 0x80;
            sub2->startColor.rgba[0] = 0x80;
            sub2->endColor.rgba[0] = 0x80;
            sub2->endColor.rgba[1] = 0x80;
            sub2->endColor.rgba[2] = 0x80;
            sub2->endColor.rgba[3] = 0;
            sub2->delay = 0;
            sub2->drawArgs[1] = 0;
            func_01B0D740(sub2, 0x14);
            obj->remaining = obj->duration = obj->duration + 8;
            func_01B07AF8(-1, 0xB, v260);
            arg0->top->fn = func_01B053A0;
        } else {
            /* DEBT(REG): Preserve the random rotation in f3 through the clamp. */
            register float rz __asm__("$f3");
            /* DEBT(REG): Transfer the VU length through a3 before mtc1. */
            register u32 lenBits __asm__("$7");
            float len;

            MMI_COPY_LQ_A3(v260, &pos);
            MMI_COPY_SQ_A3(v260);

            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            zero.w = 1.0f;
            MMI_COPY_LQ_A3(&obj->velocity, &zero);
            MMI_COPY_SQ_A3(&obj->velocity);

            pos.x = func_002B3DB0(1.0f);
            pos.y = -(func_002B3DB0(1.0f) + 3.0f);
            rz = func_002B3DB0(0.2f) + 0.1f;
            if (rz < 0.05f && rz > -0.05f) {
                rz = 0.1f;
            }
            {
                /* DEBT(REG): Keep the scaled Z coordinate in f0 until the vector store. */
                register float pz __asm__("$f0") = rz * 10.0f;
                pos.z = -pz;
            }
            pos.w = 1.0f;
            func_01B0AEC8(v280, &obj->velocity, &pos);
            func_01B0ADC0(&rot, &zero, &pos);

            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = -0.7f;
            pos.w = 1.0f;
            MMI_COPY_LQ_A3(&obj->direction, &zero);
            MMI_COPY_SQ_A3(&obj->direction);
            func_01B0AEC8(&rot, &obj->direction, &pos);

            MMI_COPY_LQ_A3(v270, &obj->velocity);
            MMI_COPY_SQ_A3(v270);

            VU0_LQC2(1, 0, &obj->velocity);
            VU0_OP("vmul.xyz $vf1, $vf1, $vf1");
            VU0_OP("vaddy.x $vf1, $vf1, $vf1");
            VU0_OP("vaddz.x $vf1, $vf1, $vf1");
            VU0_OP("vsqrt Q, $vf1x");
            VU0_OP("vwaitq");
            VU0_OP("vaddq.x $vf1, $vf0, Q");
            VU0_QMFC2(lenBits, 1);
            __asm__ volatile("mtc1 %1, %0" : "=f"(len) : "r"(lenBits));
            obj->motion.rebound.w = len;

            obj->angularVelocity.x = (func_002B3DB0(0.1f) + 0.05f) * 3.1415927f;
            obj->angularVelocity.y = -(func_002B3DF8(0.1f) + 0.05f) * 3.1415927f;
            obj->angularVelocity.z = 0.0f;
            obj->remaining = 0x28;
            arg0->top->fn = func_01B05058;
        }
    }
}
