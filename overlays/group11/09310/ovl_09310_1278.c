#include "p8_motion.h"
#include "blur_track.h"
#include "p8_particle_setup.h"
#include "vu0.h"

typedef struct {
    int w00;
    int count;
} Info510;

typedef struct {
    u8 pad00[0x30];
    float pos[4];
    float rot[4];
    float base[4];
    float ang[4];
    float off[4];
    float speed;
    int timer;
    u8 pad88[0x08];
} Elem90;

extern Info510 D_01B00510;
extern u8 D_01B00040[];
extern u8 D_01B004A0[];
extern const P8MotCmd D_01B004B8[];
extern P8Motion D_01B06C48;
extern Elem90 D_01B06C70[];
extern BlurTrack D_01B070F0;
extern u8 D_01B07110[];
extern u8 *D_01B07150;
extern u8 *D_01B07154;
extern float D_01B07158;
extern int D_01B0715C;
extern int D_01B07160;
extern int D_01B07164;
extern int D_01B07168;
extern int D_01B0716C;
extern P8PppMgr D_01B07170;
extern P8PObj D_01B071B0;
extern u8 *D_01B072E0;
extern u8 *D_01B072E4;
extern u8 D_01B0CBD0[];
extern u8 D_01B7A3C0[];

extern void func_002DCE08(float *, float *, float *);
extern void func_002DD128(float *);
extern void func_002DD318(float *, float *, float);
extern void func_01B01710(P8Task *);
extern void func_01B01740(P8Task *);
extern void func_01B01B00(P8Task *);
extern void func_01B01D88(void);
extern float func_01B02250(int);
extern void func_01B02378(int, float *, int);
extern void func_01B03468(int, int);
extern void func_01B035E8(int, void *);
extern void func_01B03B68(int, void *, float *);
extern void func_01B03D60(int, P8Motion *, const P8MotCmd *);
extern void func_01B04420(void *, void *, void *);
extern P8Task *func_01B04938(P8TaskFn);
extern void func_01B04B00(P8Task *);
extern void func_01B04BC0(void *, void *, void *, int);
extern void func_01B04C98(void *, void *, int, int, int, void *, float);
extern void func_01B05238(void);
extern void func_01B05AD0(float *, float *, float *);
extern void func_01B066D0(void *, int);
extern void func_01B06B28(BlurTrack *, int);

static inline float wrap_angle(float v)
{
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    return v;
}

int func_01B01278(void)
{
    float m0[16];
    float v40[4];
    float v50[4];
    Elem90 *e;
    P8PppMgr *w7170;
    P8PObj *w;
    P8Task *t;
    u8 *base;
    int i;

    base = D_01B7A3C0;
    D_01B072E4 = base + 0x40000;
    D_01B07150 = base + 0x140000;
    D_01B072E0 = base;
    D_01B07154 = base + 0x160000;

    w7170 = &D_01B07170;
    w7170->cfg = P8ParticleConfig(D_01B0CBD0, 0);
    func_01B04BC0(w7170, D_01B00040, D_01B072E0, 0x40000);
    w = &D_01B071B0;
    func_01B04C98(w7170, w, 0, 0x76, 0x25, func_01B05238, 0.2f);

    func_01B02378(-1, w->trans.f, 0);
    w->rot.f[0] = 0.5235988f;
    w->rot.f[1] = func_01B02250(-1);
    e = D_01B06C70;
    w->trans.f[1] -= 30.0f;
    w->offset.f[2] += 45.0f;
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(v40), "r"(w->trans.f)
                     : "$7", "memory");
    func_01B05AD0(w->rot.f, v40, w->offset.f);

    for (i = 0; i < D_01B00510.count; i++, e++) {
        func_01B035E8(i, e);
        e->rot[0] = 0.0f;
        e->rot[1] = wrap_angle(w->rot.f[1] + 3.1415927f);
        e->rot[2] = 0.0f;
        e->rot[3] = 0.0f;
        func_01B03B68(i, e, e->rot);
        func_01B02378(i, e->pos, 0);
        func_01B02378(i, e->base, 0);
        e->ang[0] = -0.5235988f;
        e->ang[1] = wrap_angle(w->rot.f[1] + 3.1415927f);
        e->ang[2] = 0.0f;
        e->ang[3] = 0.0f;

        func_002DD128(m0);
        func_002DD318(m0, m0, -w->rot.f[1]);
        func_002DCE08(v50, m0, e->base);

        e->off[0] = v50[0];
        e->ang[2] = 3.1415927f;
        e->base[0] = 0.0f;
        v50[0] = 0.0f;

        func_002DD128(m0);
        func_002DD318(m0, m0, w->rot.f[1]);
        func_002DCE08(e->base, m0, v50);

        e->off[1] = 0.0f;
        e->off[2] = 0.0f;
        e->off[3] = 1.0f;
        e->speed = 0.0f;
        e->timer = 8;
    }

    func_01B01D88();
    func_01B03468(-1, 1);
    func_01B04420(D_01B07110, D_01B0CBD0, D_01B004A0);
    func_01B03D60(-1, &D_01B06C48, D_01B004B8);

    t = func_01B04938(func_01B01710);
    t->group = 1;
    func_01B04B00(t);

    t = func_01B04938(func_01B01B00);
    func_01B04B00(t);

    func_01B066D0(base + 0x1A0000, 0x100);
    {
        BlurTrack *p = &D_01B070F0;
        /* DEBT(REG): Keep c76 in $5 to avoid an extra move. */
        register int c76 __asm__("$5") = 0x76;
        int c50 = 0x50;
        BlurTrack *a0p;
        /* DEBT(ORDER): Keep c50 live across this instruction boundary. */
        __asm__ volatile("" : "+r"(c50));
        p->delay = c76;
        D_01B070F0.onFinish = 0;
        /* DEBT(ORDER): Prevent the compiler from moving adjacent memory accesses across this point. */
        __asm__ volatile("");
        a0p = p;
        /* DEBT(ORDER): Keep a0p live across this instruction boundary. */
        __asm__ volatile("" : "+r"(a0p));
        p->start = c50;
        p->end = 0;
        func_01B06B28(a0p, 0x50);
    }

    t = func_01B04938(func_01B01740);
    t->group = 2;
    func_01B04B00(t);

    D_01B0715C = 0x9B;
    D_01B07160 = 0x46;
    D_01B07164 = 0x64;
    D_01B0716C = 0x20;
    D_01B07158 = 0.0f;
    D_01B07168 = 0;
    return 0;
}
