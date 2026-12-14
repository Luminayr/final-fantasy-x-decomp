/* 09215 particle burst callback (560 B). */

#include "shape_particle.h"

typedef struct {
    u8 pad00[0xD0];
    u8 pos[0x10];
    u8 padE0[0x290];
    float sx;
    float sy;
    float sz;
} OvlObj;

extern u8 g_ovl_mgr[];

extern float func_001ACED8(void);
extern float func_002B3DB0(float);
extern void func_002DD0B0(void *, void *);
extern void **fn_ovl_44d8(void *, int);
extern void fn_ovl_5310(void *, void *);
extern ShapeParticle *fn_ovl_5d30(void);

void ovl_09215_1038(OvlObj *obj)
{
    int i;

    for (i = 0; i < 6; i++) {
        ShapeParticle *part = fn_ovl_5d30();
        if (part == 0) {
            return;
        }
        fn_ovl_5310(part, *fn_ovl_44d8(g_ovl_mgr, 0));
        func_002DD0B0(&part->position[0], obj->pos);
        part->velocity[0] = (func_001ACED8() - 1.5f) * 0.6f;
        part->velocity[1] = (func_001ACED8() - 1.5f) * 0.6f;
        part->velocity[2] = (func_001ACED8() - 1.5f) * 0.6f;
        part->angle = 0.0f;
        part->scale = 0.008f;
        part->life = 16;
        part->colorDuration = 16;
        part->endColor.rgba[3] = 0;
    }

    for (i = 0; i < 6; i++) {
        ShapeParticle *part = fn_ovl_5d30();
        if (part == 0) {
            return;
        }
        fn_ovl_5310(part, *fn_ovl_44d8(g_ovl_mgr, 1));
        func_002DD0B0(&part->position[0], obj->pos);
        part->position[0] += obj->sx * (func_001ACED8() - 1.5f);
        part->position[1] += obj->sy * (func_001ACED8() - 1.5f);
        part->position[2] += obj->sz * (func_001ACED8() - 1.5f);
        part->velocity[0] = (func_001ACED8() - 1.5f) * 0.6f;
        part->velocity[1] = (func_001ACED8() - 1.5f) * 0.6f;
        part->velocity[2] = (func_001ACED8() - 1.5f) * 0.6f;
        part->angle = func_002B3DB0(3.1415927410125732f);
        part->scale = 0.15f;
        part->life = 16;
        part->colorDuration = 16;
        part->endColor.rgba[3] = 0;
    }
}
