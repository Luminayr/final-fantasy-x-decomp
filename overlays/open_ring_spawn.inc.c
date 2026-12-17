#include "rcef_overlay.h"
#include "vu0.h"

#define VEC3_COPY(d, a) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tsqc2 $vf31, 0(%0)" : : "r"(d), "r"(a) : "memory")
#define VEC3_ADD(d, a, b) \
    __asm__ volatile(".set noreorder\n\tlqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvadd.xyz $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)\n\t.set reorder" \
                     : : "r"(d), "r"(a), "r"(b) : "memory")
#define MFC1_NV(v, f) __asm__("mfc1 %0, %1" : "=r"(v) : "f"(f))

extern float OPEN_RING_ANG_TBL[3];
extern float OPEN_RING_DIST;
extern float OPEN_RING_VEL_Y;
extern int OPEN_RING_FRAME;
extern int OPEN_RING_DUR;

extern void OPEN_RING_START_FN(W3Task *);
extern void OPEN_RING_NEXT_FN(W3Task *);
extern void OPEN_RING_PARTICLE_FN(W3Task *);
extern void OPEN_RING_TRAIL_FN(W3Task *);

extern void func_001A2F50(int, int, float *, float *);
extern float func_001A3620(int, float, float, float);
extern float func_002E8648(float);
extern float func_002E89C0(float);

#ifdef OPEN_RING_EXTRA_DECL
OPEN_RING_EXTRA_DECL
#endif

void OPEN_RING_SPAWN_FN(RcefObj *o, float ang, int idx, int count)
{
    float v0[4];
    float pos[4];
    float vel[4];
    float tmp[4];
    float ang_r = ang;
    float sc;
    float rng_k;
    float one_f;
    float sc_v;
    float *vel_p;
#ifdef OPEN_RING_USE_POS_P
    register float *pos_p __asm__("$16"); /* DEBT(REG): pin to match ee-gcc allocation */
#endif
    int inv_i;
    int t_i;
    float c;

    if (idx != 0) {
        ang_r += (float)func_002EFD78() * 4.6566128730773926e-10f * 0.34906584f - 0.17453292f;
    }
    vel[0] = -func_002E89C0(ang_r) * OPEN_RING_DIST;
    vel[1] = OPEN_RING_VEL_Y;
    one_f = 1.0f;
    c = func_002E8648(ang_r);
    {
        float f_inv = (float)OPEN_RING_DUR;
        float dist;
        dist = OPEN_RING_DIST;
        c = -c;
        vel_p = vel;
        f_inv = one_f / f_inv;
        __asm__("" : "+f"(c) : "f"(f_inv)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        vel[2] = c * dist;
        __asm__("" : "+f"(f_inv) : "m"(vel[2])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        MFC1_NV(inv_i, f_inv);
    }
    VEC3_SCALE(vel_p, vel_p, inv_i);
    v0[0] = OPEN_RING_V0_X;
    v0[1] = 0.0f;
    v0[2] = 0.0f;
    v0[3] = 0.0f;
#ifdef OPEN_RING_USE_POS_P
    pos_p = pos;
    func_001A2F50(D_00313CB0.caster, OPEN_RING_BONE, v0, pos_p);
#else
    func_001A2F50(D_00313CB0.caster, OPEN_RING_BONE, v0, pos);
#endif
    rng_k = 4.6566128730773926e-10f;
    {
        float r0 = (float)func_002EFD78();
        float k360 = 360.0f;
        r0 *= rng_k;
        ang_r = r0 * k360;
    }
    sc = (float)func_002EFD78();
    {
        float k02 = 0.2f;
        register float k014 __asm__("$f5") = 0.14f; /* DEBT(REG): pin to match ee-gcc allocation */
        float f_cnt = (float)count;
        register float k15 __asm__("$f4") = 1.5f; /* DEBT(REG): pin to match ee-gcc allocation */
        register float f_idx __asm__("$f1") = (float)idx; /* DEBT(REG): pin to match ee-gcc allocation */
        register float k05 __asm__("$f2"); /* DEBT(REG): pin to match ee-gcc allocation */
        register float f_dur __asm__("$f6"); /* DEBT(REG): pin to match ee-gcc allocation */
        register float *tmp_p __asm__("$2"); /* DEBT(REG): pin to match ee-gcc allocation */
        __asm__("" : "+f"(k02), "+f"(k014) : "f"(sc)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__("" : "+f"(f_cnt), "+f"(k15) : "f"(k014)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        sc = sc * rng_k;
        __asm__("" : "+f"(f_idx), "+f"(sc) : "f"(k15) : "$f2", "$f6", "$2"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        k05 = 0.5f;
        f_dur = (float)OPEN_RING_DUR;
        tmp_p = tmp;
        __asm__("" : "+f"(f_dur), "+r"(tmp_p), "+f"(f_idx) : "f"(k05)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        f_idx = f_idx / f_cnt;
        __asm__("" : "+f"(sc) : "f"(f_idx)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        sc *= k02;
        sc += k014;
        __asm__("" : "+f"(f_idx) : "f"(sc)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        MFC1_NV(t_i, f_idx);
        sc_v = sc * k15;
        sc = sc * k05;
        {
            float diff = sc_v - sc;
            sc_v = diff / f_dur;
        }
        VEC3_SCALE(tmp_p, vel_p, t_i);
#ifdef OPEN_RING_USE_POS_P
        VEC3_ADD(pos_p, pos_p, tmp_p);
#else
        VEC3_ADD(pos, pos, tmp_p);
#endif
    }
    vel[1] -= ((float)func_002EFD78() * rng_k * 15.0f) / (float)OPEN_RING_DUR;
    o->flagsBC |= 0x4000;
    o->pos[0] = pos[0];
    o->pos[1] = pos[1];
    o->pos[2] = pos[2];
    o->pos[3] = 0;
    o->vel[0] = vel[0];
    o->vel[1] = vel[1];
    o->vel[2] = vel[2];
    o->vel[3] = 0.0f;
    o->rot[0] = 0.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = ang_r;
    o->rot[3] = 0;
    o->scale[0] = sc;
    o->scale[1] = sc;
    o->scale[2] = sc;
    o->scale[3] = 0.0f;
    o->scale_vel[0] = sc_v;
    o->scale_vel[1] = sc_v;
    o->scale_vel[2] = sc_v;
    o->scale_vel[3] = 0;
    o->rgba[0] = 0.7f;
    o->rgba[1] = 1.1f;
    o->rgba[2] = one_f;
    o->rgba[3] = 0.4f;
    o->task.frame[o->task.sp].arg1 = idx;
    func_001A0000(&D_00313CB0, o, 0);
}

#ifndef OPEN_RING_CUSTOM_STEP
void OPEN_RING_STEP_FN(W3Task *t)
{
    float pos[4];
    float vel[4];
    float ang;
    RcefObj *o;
    int i;

    ang = func_001A3620(1, OPEN_RING_ANG_TBL[2], OPEN_RING_ANG_TBL[1], (float)OPEN_RING_FRAME / 38.0f);
    if (OPEN_RING_FRAME == 0) {
        func_0019FF90(&D_00313CB0, OPEN_RING_START_FN);
    }
    o = func_0019FF90(&D_00313CB0, OPEN_RING_PARTICLE_FN);
    OPEN_RING_SPAWN_FN(o, ang, 0, 2);
    if ((OPEN_RING_FRAME & 0xF) == 0) {
        VEC3_COPY(pos, o->pos);
        VEC3_COPY(vel, o->vel);
        o = func_0019FF90(&D_00313CB0, OPEN_RING_TRAIL_FN);
        o->pos[0] = pos[0];
        o->pos[1] = pos[1];
        o->pos[2] = pos[2];

        o->pos[3] = 0.0f;
        o->vel[0] = vel[0];
        o->vel[1] = vel[1];
        o->vel[2] = vel[2];
        o->vel[3] = 0.0f;
    }
    for (i = 1; i < 2; i++) {
        RcefObj *o3 = func_0019FF90(&D_00313CB0, OPEN_RING_PARTICLE_FN);
        OPEN_RING_SPAWN_FN(o3, ang, i, 2);
    }
    OPEN_RING_FRAME++;
    if (OPEN_RING_FRAME >= 38) {
        OPEN_RING_FRAME = 0;
        func_001A1D08(t, OPEN_RING_NEXT_FN);
    }
}
#endif
