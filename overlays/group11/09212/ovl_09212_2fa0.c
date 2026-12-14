#include "p8_types.h"
#include "model_trail.h"
#include "vu0.h"

#define MMI_COPY_LQ_A3_M(src, dst) __asm__ volatile("lq $7, 0(%1)" : : "r"(dst), "r"(src) : "$7", "memory")
#define MMI_COPY_SQ_A3_M(dst) __asm__ volatile("sq $7, 0($3)" : "=m"(*(dst)) : : "memory")

extern u8 *D_01B0A8E8;
extern u8 D_01B0A7A0[];

void **func_01B06A48(void *a0, int a1);
void func_01B01DC8(ModelTrail *trail, TrailRes *resource);
void func_01B06928(void *a0, void *a1);
void func_01B064B8(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void func_01B05388(int a0, void *a1, void *a2);
P8Task *func_01B06158(P8TaskFn);
void func_01B06320(P8Task *);
void func_01B02F80(P8Task *);

void func_01B02FA0(void)
{
    FadeScene *scene = (FadeScene *)D_01B0A8E8;
    void *s4;
    ModelTrail *trail;
    FadeActor *first;
    FadeActor *second;
    float ang;
    P8Task *t;
    int i;

    s4 = *func_01B06A48(D_01B0A7A0, 8);
    trail = scene->set.trails;
    for (i = 0; i < 4; i++) {
        func_01B01DC8(trail, s4);
        trail->steps = 0x96;
        trail->spacing = 2.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    scene->set.enabled = 1;
    func_01B06928(D_01B0A7A0, &scene->actors[1]);
    first = &scene->actors[6];
    func_01B064B8(D_01B0A7A0, first, 6, 0, 0, 0, 0.3f);
    {
        u8 *dst = (u8 *)scene->actors[6].position;
        u8 *src = (u8 *)scene->origin;
        MMI_COPY_LQ_A3_M(src, dst);
        MMI_COPY_SQ_A3_M(dst);
    }
    first->position[1] += -850.0f;
    first->rotation[1] = scene->set.yaw;
    first->scale[1] *= 1.5f;
    second = &scene->actors[7];
    func_01B064B8(D_01B0A7A0, second, 7, 0, 0, 0, 0.075f);
    {
        u8 *dst = (u8 *)scene->actors[7].position;
        u8 *src = (u8 *)scene->origin;
        MMI_COPY_LQ_A3_M(src, dst);
        MMI_COPY_SQ_A3_M(dst);
    }
    second->position[1] += -1070.0f;
    second->rotation[1] = scene->set.yaw;
    scene->position[1] = scene->origin[1] - 1100.0f;
    ang = scene->set.yaw + 2.8274333f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    scene->angles[1] = ang;
    func_01B05388(-1, scene->model, scene->angles);
    INIT_TRAIL_LIGHTING(scene);
    scene->set.state = 1;
    scene->set.fadeFrames = 100;
    t = func_01B06158(func_01B02F80);
    scene->set.drawTask = t;
    func_01B06320(t);
}
