#include "trail_scene.h"
#include "vu0.h"

extern s32 D_01B00B20[];
extern float D_01B00B38[];
extern void D_01B07978(P8PObj *);

extern s32 func_00116068(void);
extern s32 func_001C00A0(s32);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern void func_01B04478(void *, void *, s32);
extern s32 func_01B04838(s32);
extern void func_01B080C8(void *, void *, void *);
extern void func_01B081D0(void *, void *, void *);
extern void func_01B0AAC8(void *, s32);

void func_01B02830(void) {
    TrailScene *s = D_01B0B398;
    P8PObj *w = &s->objects[16];
    /* DEBT(REG): keep the translation address in a0 for the quadword copy. */
    register P8Vec *dst __asm__("$4");
    P8Vec *src;
    /* DEBT(REG): use v1 for the high scene offset after the copy. */
    register u32 off __asm__("$3");
    u8 *hi;

    func_01B07360(&D_01B0B2D0, w, 0x10, 0, 0, 0, 0.5f);
    dst = &w->trans;
    src = &s->origin;
    MMI_COPY_LQ_A3(dst, src);
    TRAIL_SQ_A3(dst, src);
    /* DEBT(FAKE): form the 0x8000 base here to reach scene yaw at 0xEC00. */
    __asm__("ori %0, $0, 0x8000" : "=r"(off));
    hi = (u8 *)s + off;
    *(w->rot.f + 1) = *(float *)(hi + 0x6C00);
    *(s32 *)(hi + 0x5758) = 0;
}

void func_01B028B0(BounceFlight *arg0, float *arg1) {
    P8PObj *w;
    s32 idx;

    idx = func_001C00A0(func_01B04838(-1)) - 0x4029;
    w = &arg0->impact;
    func_01B07360(&D_01B0B2D0, w, D_01B00B20[idx], 0, 0, D_01B07978, D_01B00B38[idx]);
    MMI_COPY_LQ_A3(&w->trans, &arg0->motion.destination);
    MMI_COPY_SQ_A3(&w->trans);
    *w->rot.f = arg1[0];
    *(w->rot.f + 1) = arg1[1];
    w->param.chr = func_01B04838(arg0->target);
}

void func_01B02970(P8Task *arg0) {
    P9Vec prev;
    BounceFlight *obj;
    TrailScene *s;
    BounceGroup *sub;
    P9Vec *pos;
    P9Vec *vel;
    float floorY;
    float a;
    s32 alpha;

    obj = arg0->arg.work;
    s = D_01B0B398;
    sub = &s->bounce;

    if (obj->remaining > 0 && func_00116068() != 0) {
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
        /* DEBT(REG): transfer the VU length through a3 to the FPU. */
        register u32 lenBits __asm__("$7");
        /* DEBT(REG): keep the transferred length in f3 for normalization. */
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
            /* DEBT(REG): keep the floor intersection fraction in f4. */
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
        MIPS_MTC1(len, lenBits);

        {
            /* DEBT(REG): load the rebound weight into f2 before division. */
            register float w __asm__("$f2") = obj->motion.rebound.w;
            /* DEBT(REG): keep the normalization ratio in f4 for scaling. */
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
    func_01B04478(&obj->angles, pos, alpha);

    if (obj->remaining <= 0) {
        sub->completed++;
        func_01B07080(arg0);
    }
}

void func_01B02CD0(P8Task *arg0) {
    P9Vec pos;
    P9Vec rot;
    P9Vec zero;
    BounceFlight *obj;
    TrailScene *s;
    BounceGroup *sub;
    P9Vec *v270;
    P9Vec *v260;
    /* DEBT(REG): preserve the angle pointer in s0 across the impact call. */
    register P9Vec *anglesPtr __asm__("$16");
    float t;
    s32 i;

    obj = arg0->arg.work;
    s = D_01B0B398;
    sub = &s->bounce;

    if (obj->remaining > 0 && func_00116068() != 0) {
        obj->remaining--;
    }

    v270 = &obj->motion.destination;
    v260 = &obj->position;
    anglesPtr = &obj->angles;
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

    func_01B04478(anglesPtr, &pos, 0x80);

    if (obj->remaining <= 0) {
        /* DEBT(REG): keep the random z component in f3 through the threshold checks. */
        register float rz __asm__("$f3");
        /* DEBT(REG): transfer the VU length through a3 to the FPU. */
        register u32 lenBits __asm__("$7");
        float len;

        func_01B028B0(obj, &anglesPtr->x);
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
            /* DEBT(REG): scale z in f0 before storing the vector. */
            register float pz __asm__("$f0") = rz * 6.0f;
            pos.z = -pz;
        }
        pos.w = 1.0f;
        func_01B081D0(anglesPtr, &obj->velocity, &pos);
        func_01B080C8(&rot, &zero, &pos);

        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = -0.7f;
        pos.w = 1.0f;
        MMI_COPY_LQ_A3(&obj->direction, &zero);
        MMI_COPY_SQ_A3(&obj->direction);
        func_01B081D0(&rot, &obj->direction, &pos);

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
        MIPS_MTC1(len, lenBits);
        obj->motion.rebound.w = len;

        obj->angularVelocity.x = (func_002B3DB0(0.1f) + 0.05f) * 3.1415927f;
        obj->angularVelocity.y = -(func_002B3DF8(0.1f) + 0.05f) * 3.1415927f;
        obj->angularVelocity.z = 0.0f;
        obj->remaining = 0x28;

        if (sub->mode == 1) {
            TrailFlash *sub2 = &s->flash;
            sub2->unk98 = 0x48;
            sub2->startColor.rgba[3] = 0x80;
            sub2->startColor.rgba[2] = 0x80;
            sub2->startColor.rgba[1] = 0x80;
            sub2->startColor.rgba[0] = 0x80;
            sub2->endColor.rgba[0] = 0x80;
            sub2->endColor.rgba[1] = 0x80;
            sub2->endColor.rgba[2] = 0x80;
            sub2->endColor.rgba[3] = 0;
            sub2->unk88 = 0;
            sub2->unk99 = 0;
            func_01B0AAC8(sub2, 0x14);
        }

        arg0->top->fn = func_01B02970;
    }
}
