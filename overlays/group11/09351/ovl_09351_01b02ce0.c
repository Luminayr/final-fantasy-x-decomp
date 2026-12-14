#include "model_particle_scene.h"

extern ParticleScene9351 *g_st_e828;
extern void g_sym_2860(P8Task *);

extern void g_fn_6698(int, int, int, void *);
extern void g_fn_2ae0(BeamPath *, float *, float *, float);
extern P8Task *g_fn_87b8(P8TaskFn);
extern void g_fn_8980(P8Task *);
extern void g_fn_c650(ParticleTimer *, int);

void func_01B02CE0(void)
{
    float start[4];
    ParticleScene9351 *scene = g_st_e828;
    float *end;
    ParticleTimer *timer;

    g_fn_6698(-1, 17, 0, start);
    end = scene->groundCopy;
    g_fn_2ae0(&scene->beams[0], start, end, 90.0f);

    g_fn_6698(-1, 55, 0, start);
    g_fn_2ae0(&scene->beams[1], start, end, -90.0f);

    g_fn_8980(g_fn_87b8(g_sym_2860));

    timer = &scene->beamTimer;
    timer->phase = 0.0f;
    timer->duration = 60;
    timer->mode = 2;
    timer->delay = 0;
    g_fn_c650(timer, 14);
}
