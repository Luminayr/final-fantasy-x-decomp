#include "task_transition.h"
#include "p9_motion_types.h"

typedef struct {
    u8 pad00[0x04];
    int count;
} OvlHdr;

typedef struct {
    u8 pad00[0xB0];
    u16 hB0;
    u8 padB2[0x0E];
} OvlEntryC0;

typedef struct {
    u8 pad00[0xA0];
    int wA0;
    int wA4;
} OvlArg;

typedef struct {
    ShapePlayer animation;
    u8 pad0C[4];
    float position[4];
    float velocity[3], angle;
    float scale;
    u8 pad34[4];
    int life, colorDuration, colorFrame;
    ShapeColor startColor, endColor;
} OvlPart;

extern OvlHdr g_04d8;
extern OvlEntryC0 g_6a40[];
extern u8 g_6a18[];
extern int g_7f84;
extern P8PppMgr g_7ba8;
extern void fn_08e0(P8Task *);

extern int func_01B03278(void *);
extern int func_01B041D8(void *, int);
extern OvlPart *func_01B05BC8(void);
extern int func_001B6790(int, void *);
extern ShapeAnimation **func_01B04688(P8PppMgr *, int);
extern void func_01B054C0(ShapePlayer *, ShapeAnimation *);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);

void ovl_09294_0c78(P8Task *task)
{
    int ok;
    int i;
    int r0;
    int r1;

    ok = 1;
    for (i = 0; i < g_04d8.count + 1; i++) {
        if (!((i + g_6a40)->hB0 & 0x8000)) {
            ok = 0;
            break;
        }
    }
    r0 = func_01B03278(g_6a18);
    r1 = func_01B041D8(&g_7ba8, g_7f84);
    if (r1 == 1 && ok == 1 && r0 == 1) {
        SetTaskCountdown(task, 3, fn_08e0);
    }
}

void ovl_09294_0da0(OvlArg *arg)
{
    float pos[4];
    OvlPart *p;

    if (arg->wA4 & 1) {
        return;
    }
    p = func_01B05BC8();
    if (p == 0) {
        return;
    }
    func_001B6790(arg->wA0, pos);
    func_01B054C0(&p->animation, *func_01B04688(&g_7ba8, 3));
    p->position[0] = pos[0];
    p->position[1] = pos[1] - 4.0f;
    p->position[2] = pos[2];
    p->position[3] = 1.0f;
    p->velocity[0] = 0.0f;
    p->velocity[2] = 0.0f;
    p->velocity[1] = -0.2f;
    p->angle = func_002B3DB0(3.1415927f);
    p->scale = (func_002B3DF8(0.4f) + 1.0f) * 0.3f;
    p->life = 16;
    p->colorDuration = 8;
    p->colorFrame = -8;
    p->startColor.rgba[3] = 64;
    p->endColor.rgba[3] = 0;
}
