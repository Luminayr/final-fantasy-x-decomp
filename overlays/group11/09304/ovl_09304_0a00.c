#include "p8_motion.h"
#include "particle_projectile.h"
/* Battle-effect overlay 09304: 0x01B00A00..0x01B00DC4 */
#include "common.h"

extern u8 g_data_0040[];
extern u8 g_data_0540[];
extern s32 g_tbl_0558[];
extern const P8MotCmd g_data_0588[];
extern void g_data_0dc8(P8Task *);
extern void g_data_0df8(P8Task *);
extern P8Motion g_data_59d8;
extern ParticleProjectile g_proj_5a00[];
extern u8 *g_ptr_7250;
extern P8PppMgr g_mgr_7258;
extern P8PObj g_slot_73d0;
extern float g_vec_74a0[4];
extern u8 *g_ptr_7630;
extern u8 *g_ptr_7634;
extern u8 g_buf_c960[];
extern u8 g_buf_01B58C00[];

extern void *func_002B49A0(void *, int, int);
extern float func_002B3DB0(float);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DD020(float *, float *, float *);
extern void func_002DD0B0(float *, float *);
extern void func_002DD128(float *);
extern void func_002DD318(float *, float *, float);

extern void func_01B00E78(ParticleProjectile *);
extern float func_01B01228(int);
extern void func_01B01350(int, float *, int);
extern void func_01B02D38(int, P8Motion *, const P8MotCmd *);
extern void func_01B033F8(void *, void *, void *);
extern P8Task *func_01B03910(P8TaskFn);
extern void func_01B03AD8(void *);
extern void func_01B03B98(void *, void *, void *, int);
extern P8PObj *func_01B03C70(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern ShapeAnimation **func_01B04200(P8PppMgr *, int);
extern void func_01B049A0(float *, float *, float *);
extern void func_01B04AA8(float *, float *, float *);
extern void func_01B05218(AnimatedTrail *, ShapeAnimation *, float *);
extern void func_01B056A8(void *, int, float);

int func_01B00A00(void)
{
    float mtx[16];
    float vec40[4];
    float vec50[4];
    float vec60[4];
    u8 *base;
    P8PppMgr *mgr = &g_mgr_7258;
    float *vec = g_vec_74a0;
    int i;
    s32 *tbl;
    ParticleProjectile *proj;
    /* DEBT(REG): Hold the orbit offset in s5 across transform calls. */
    register float *v60 __asm__("$21");
    float *v50;
    P8Task *p;

    base = g_buf_01B58C00;
    {
        /* DEBT(REG): Use a1 for the packet buffer during heap setup. */
        register u8 *_a1 __asm__("$5") = base + 0x40000;
        g_ptr_7634 = _a1;
    }
    g_ptr_7250 = base + 0x140000;
    g_ptr_7630 = base;

    mgr->cfg = func_002B49A0(g_buf_c960, 8, 0);
    func_01B03B98(mgr, g_data_0040, g_ptr_7630, 0x40000);
    func_01B03C70(mgr, &g_slot_73d0, 1, 0x12, 0, 0, 0.12f);

    func_01B01350(-1, vec, 0);
    g_slot_73d0.rot.v.y = func_01B01228(-1);
    g_slot_73d0.trans.f[1] -= 10.0f;

    base += 0x160000;
    func_01B033F8(base, g_buf_c960, g_data_0540);
    g_slot_73d0.attachment = base;

    v50 = vec50;
    func_01B01350(0, v50, 1);
    func_01B049A0(vec40, vec, v50);
    vec40[0] = 0.0f;
    vec60[0] = 0.0f;
    vec60[1] = 0.0f;
    vec60[2] = -12.0f;
    func_01B04AA8(vec40, vec, vec60);
    v60 = vec60;
    proj = g_proj_5a00;
    func_01B049A0(vec40, v50, vec);

    func_002DD128(mtx);
    func_002DD318(mtx, mtx, vec40[1]);

    tbl = g_tbl_0558;
    for (i = 0; i < 5; i++, proj++, tbl++) {
        s32 val = *tbl + 0x14;

        func_01B03C70(mgr, &proj->object, 2, val, 0, 0, 0.01f);
        func_002DD0B0(proj->object.trans.f, vec);

        vec60[0] = func_002B3DB0(1.0f);
        vec60[1] = func_002B3DB0(2.2f);
        vec60[2] = -2.0f;
        vec60[3] = 1.0f;
        func_002DCE08(v60, mtx, v60);
        vec60[3] = 0.0f;

        func_002DD020(proj->object.trans.f, proj->object.trans.f, v60);
        func_002DD0B0(proj->target, v50);
        func_002DD020(proj->target, proj->target, v60);

        proj->index = i;
        proj->manager = &g_mgr_7258;
        proj->onHit = func_01B00E78;
        proj->delay = val;
        proj->trailScale = 0.03f;
        proj->onMove = 0;
        proj->flags = 1;

        func_01B05218(&proj->trail, *func_01B04200(mgr, 0), proj->object.trans.f);

        proj->trail.spacing = 0.5f;
        proj->trail.startColor.rgba[0] = 0x20;
        proj->trail.startColor.rgba[2] = 0xC0;
        proj->trail.steps = 0x40;
        proj->trail.startColor.rgba[1] = 0x40;

        func_01B056A8(proj, 1, 8.0f);
    }

    func_01B02D38(-1, &g_data_59d8, g_data_0588);

    p = func_01B03910(g_data_0dc8);
    p->group = 1;
    func_01B03AD8(p);

    p = func_01B03910(g_data_0df8);
    p->group = 2;
    func_01B03AD8(p);

    return 0;
}
