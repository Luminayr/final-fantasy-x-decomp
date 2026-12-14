#include "beam_projectile.h"
/* 09176 beam/projectile update task (604 B). */

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

typedef struct {
    u8 pad00[0x10];
    float vx;
    float vy;
    float vz;
    int w1C;
    int w20;
    float f24;
    int w28;
    float f2C;
    u8 s30[0x0C];
    float f3C;
    u8 pad40[0x0C];
    int w4C;
    int w50;
    u8 pad54[0x17];
    unsigned char b6B;
} OvlPart;

extern u8 g_ovl_res[];

extern float func_001ACED8(void);
extern void func_002DD0B0(void *, void *);
extern void func_002DD128(void *);
extern void fn_ovl_0c30(BeamWork *);
extern void fn_ovl_0f20(BeamWork *);
extern void fn_ovl_3de0(P8Task *);
extern float fn_ovl_4be0(float, float, float, float, float);
extern void fn_ovl_5488(void *, void *);
extern void fn_ovl_56e8(AnimatedTrail *, void *, void *);
extern OvlPart *fn_ovl_5e10(void);

void ovl_09177_1180(P8Task *task)
{
    sceVu0FMATRIX mat;
    sceVu0FVECTOR pos;
    BeamWork *work = task->arg.work;

    if (work->launchDelay > 0) {
        work->launchDelay--;
        if (work->launchDelay == 0) {
            fn_ovl_0c30(work);
        }
        return;
    }
    if (work->flightDelay > 0) {
        work->flightDelay--;
        return;
    }

    work->t += work->dt;
    if (work->t > 1.0f) {
        work->t = 1.0f;
    }
    pos[0] = fn_ovl_4be0(work->control[0].f[0], work->control[1].f[0], work->control[2].f[0], work->control[3].f[0], work->t);
    pos[1] = fn_ovl_4be0(work->control[0].f[1], work->control[1].f[1], work->control[2].f[1], work->control[3].f[1], work->t);
    pos[2] = fn_ovl_4be0(work->control[0].f[2], work->control[1].f[2], work->control[2].f[2], work->control[3].f[2], work->t);
    pos[3] = 1.0f;

    if (work->flightFrames == 0) {
        if (work->trail.steps > 0) {
            work->trail.steps /= 2;
        } else {
            fn_ovl_3de0(task);
            return;
        }
    } else {
        int i;
        work->flightFrames--;
        if (work->flightFrames == 0) {
            fn_ovl_0f20(work);
        }
        for (i = 0; i < 6; i++) {
            OvlPart *part = fn_ovl_5e10();
            if (part == 0) {
                break;
            }
            fn_ovl_5488(part->s30, func_002B49A0(g_ovl_res, 9, 1));
            func_002DD0B0(part, pos);
            part->vx = (func_001ACED8() - 1.5f) * 0.5f;
            part->vy = (func_001ACED8() - 1.0f) * 0.4f;
            part->vz = (func_001ACED8() - 1.5f) * 0.5f;
            part->w1C = 0;
            part->w20 = 0;
            part->f24 = -0.02f;
            part->w28 = 0;
            part->f2C = 1.0f;
            part->f3C = 0.015f;
            part->w4C = 32;
            part->w50 = 32;
            part->b6B = 0;
        }
    }

    func_002DD128(mat);
    mat[2][2] = 0.03f;
    mat[1][1] = 0.03f;
    mat[0][0] = 0.03f;
    fn_ovl_56e8(&work->trail, mat, pos);
}
