#include "model_particle_scene.h"
#include "vu0.h"

typedef struct Ovl09607Info {
    int w00;
    int w04;
} Ovl09607Info;

extern Ovl09607Info D_01B00E98;
extern u8 D_01B0BB70[];
extern ParticleScene9607 *D_01B0BC98;

void func_01B05D60(int a0, int a1);
void func_01B072F0(void *a0, void *a1, int a2, int a3, int a4, int a5, float a6);
void func_01B0A9A0(ColorTrack *a0, int a1);
void func_01B0AB10(ParticleTimer *a0, int a1);
void func_01B0AC18(ParticleShake *a0, int a1);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

void func_01B028A0(void)
{
    ParticleScene9607 *w = D_01B0BC98;
    ColorTrack *f;
    ParticleTimer *oc;
    ParticleShake *sh;
    ParticleModel *s;
    int i;

    f = &w->colors[0];
    f->start[2] = 0xFF;
    f->start[1] = 0xFF;
    f->start[0] = 0xFF;
    f->start[3] = 0x80;
    f->end[0] = 0xFF;
    f->end[1] = 0xFF;
    f->end[2] = 0xFF;
    f->end[3] = 0;
    f->flags = 0;
    f->opacity = 0x48;
    f->step = 0;
    func_01B0A9A0(f, 0x10);

    oc = &w->phaseTimer;
    oc->duration = 0x64;
    oc->mode = 3;
    oc->phase = 0.0f;
    oc->delay = 0;
    func_01B0AB10(oc, 0x64);

    sh = &w->shakes[0];
    func_01B0AC18(sh, 0x30);
    sh->flags |= 3;
    sh->start[0] = 4.0f;
    sh->start[1] = 2.0f;
    sh->end[0] = 4.0f;
    sh->end[1] = 2.0f;
    sh->end[2] = 0;
    sh->start[2] = 0;

    s = &w->sourceModel;
    func_01B072F0(D_01B0BB70, s, 5, 0, 0, 0, 0.15f);
    {
        /* DEBT(REG): Keep the model position in v1 across the quadword copy. */
        register float *p __asm__("$3") = s->position;
        copy_vec(p, w->ground);
        s->heading = w->heading;
        s->position[1] -= 60.0f;
        copy_vec(w->origin, p);
    }

    s = &w->groundModel;
    func_01B072F0(D_01B0BB70, s, 4, 0, 0, 0, 0.5f);
    {
        /* DEBT(REG): Keep the model position in v1 across the quadword copy. */
        register float *p __asm__("$3") = s->position;
        MMI_COPY_LQ_A3(p, w->ground);
        MMI_COPY_SQ_A3(p);
    }
    s->heading = w->heading;
    s->position[1] -= 20.0f;

    for (i = 0; i < D_01B00E98.w04; i++) {
        func_01B05D60(i, 6);
    }
}
