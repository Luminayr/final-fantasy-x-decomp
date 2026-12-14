#include "init_model_emitter.h"

extern ParticleScene9607 *D_01B0A988;
extern struct YiMesh1854D8 *D_01B0A98C;
extern P8Task *func_01B05D88(P8TaskFn);
extern void func_01B05F50(P8Task *);
extern void func_01B02C28(P8Task *);
extern void func_01B01F40(P8Task *);

void func_01B02CA8(void)
{
    ParticleScene9607 *scene = D_01B0A988;
    P8Task *task;

    func_00173CD8(D_01B0A98C, scene->bounds.min, scene->bounds.max, 128,
                  0x201D0UL, 0x007F0000007F0000UL, 1.0f);
    InitModelEmitter(&scene->emitter, &scene->facing[1]);

    task = func_01B05D88(func_01B02C28);
    func_01B05F50(task);
    scene->updateTask = task;

    task = func_01B05D88(func_01B01F40);
    task->arg.half[0] = 0;
    task->arg.half[1] = 0;
    func_01B05F50(task);
}
