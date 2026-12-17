/* Overlay 09621 func_01B05808 (0x01B05808..0x01B06960, 4440 bytes).
 * DEBT(ORDER): uses empty __asm__ barriers, explicit register
 * pins, and casts to match ee-gcc 2.9-991111 scheduling and reload1.c spill slots.
 */
#include "common.h"
#include "effect_resource_nodes.h"
#include "vector_ops.h"

#include "ovl_resident.h"
typedef float Vec[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad00[0x20];
    Vec value;
} VectorNode_09621_5808;

typedef struct {
    u8 pad00[0x20];
    s32 angles[3];
    u8 pad2C[4];
} RotationNode_09621_5808;

typedef struct {
    u8 pad00[0x20];
    Vec position;
    Vec offset;
    u8 pad40[0x10];
} PositionNode_09621_5808;

typedef struct {
    u8 pad00[0x134];
    s32 camera;
    u8 pad138[8];
} CameraNode;

typedef struct {
    u8 pad00[0xF0];
    u32 flags;
    u8 padF4[0xC];
} EffectNode_09621_5808;

typedef struct {
    u8 pad00[0x18];
    u32 stage;
    s32 delay;
    s32 speedX;
    s32 speedY;
    float base;
    float speed;
    float accel;
    u8 pad34[0xC];
    Vec center;
    Vec direction;
    CameraNode camera;
    VectorNode_09621_5808 focus;
    VectorNode_09621_5808 glow;
    VectorNode_09621_5808 flareScale;
    VectorNode_09621_5808 flareOffset;
    RotationNode_09621_5808 cameraRotation;
    RotationNode_09621_5808 bodyRotation;
    ComponentTransformNode cameraTransform;
    ComponentTransformNode bodyTransform;
    ComponentTransformNode flareTransform;
    PositionNode_09621_5808 eye;
    PositionNode_09621_5808 target;
    EffectNode_09621_5808 effect;
    ResourceNode sound;
    void *actor;
    void *pulseTarget;
} Work_09621_5808;

typedef struct {
    void *task;
    Work_09621_5808 *work;
} Task_09621_5808;

typedef struct {
    u8 pad00[0x2C];
    float alpha;
    u8 pad30[0xC];
    float targetAlpha;
    u8 pad40[0x20];
    float scalar;
    float targetScalar;
    u8 pad68[8];
    void *source;
} Blur_09621_5808;

typedef struct {
    void *target;
    float initialX, finalX, initialY, finalY, initialGain, finalGain, duration;
    int flags;
} PulseArgs_09621_5808;

typedef struct {
    void *object, *parent, *source;
} NodeInit_09621_5808;

typedef union {
    PulseArgs_09621_5808 pulse;
    struct {
        NodeInit_09621_5808 init;
        ComponentTransformInit command __attribute__((aligned(16)));
    } attach;
    struct { void *object; void *value; } pair;
    struct { void *object; int value; } word;
    struct { void *object; void *parent; float value; } camera;
    struct { void *object; float depth; float rate; int mode; } depth;
    struct { void *object; int mode; float colorRate; float scalarRate; } fade;
    struct { void *object; u8 dirty, tick; } update;
    struct { ResourceNode *object; int delay; } start;
    ComponentTransformInit transform;
    AnimationNodeInit effect;
    ResourceNodeInit resource;
    Vec v[3];
    struct { Vec position; Vec sum; Vec origin; } center;
} Args;

extern u8 D_01B00BB0[], D_01B00BD0[], D_01B00BF0[], D_01B00970[], D_01B00910[], D_01B00940[], D_01B008E0[],
    D_01B007C8[], D_01B00CE0;
extern Blur_09621_5808 D_01B00C60;
extern AnimationPrograms *D_01B17EB4;
extern void *D_01B17EB8;
extern u8 D_01B17E88[];
extern float D_01B17E80;
extern struct Oef2Hdr *D_01B0070C;
extern int D_01B007C0;
extern Vec D_01B00900, D_01B00CF0, D_01B00D10;

extern void func_00118058(int);
extern int func_001CE920(int);
extern void func_00293F10(int);
extern void func_01B0A6C8(void *);
extern void func_01B0B758(PulseArgs_09621_5808 *);
extern void func_01B0BD80(void *);
extern void func_01B0BDA0(void *);
extern void func_01B0BE20(void *);
extern void func_01B0BE38(void *);
extern void func_01B0BFE0(void *);
extern void func_01B0C1C0(void *);
extern void func_01B0C270(void *);
extern void func_01B0C378(void *);
extern void func_01B0C938(void *);
extern void func_01B0D610(void *);
extern void func_01B0DA00(void *);
extern void func_01B10B58(void *);
extern void func_01B11028(void *);
extern void func_01B110B0(void *);
extern void func_01B116C0(void *);
extern void func_01B12B10(void *);
extern void func_01B15240(void *);
extern void func_01B15278(void *);
extern void func_01B15AE8(void *);
extern void func_01B15B38(void *);
extern void func_01B15C40(void *);
extern void func_01B16B40(void *);

#define BARRIER() __asm__("") /* DEBT(ORDER): barrier to match ee-gcc scheduling */
/* DEBT(ORDER): hides where the argument pointer points, so its stores stay ordered against the stores to D_01B00C60
 * and the work block, as in the original */
#define HIDE(x) __asm__("" : "+r"(x)) /* DEBT(ORDER): barrier to match ee-gcc scheduling */
#define INIT(objectPtr, fn) { \
    a.attach.init.object = objectPtr; \
    p->attach.init.parent = D_01B00BD0; \
    fn(p); \
}

#define FADE(rate) { \
    a.fade.object = &D_01B00C60; \
    p->fade.scalarRate = 1.0f; \
    a.fade.mode = 0; \
    p->fade.colorRate = rate; \
    func_01B0A6C8(p); \
}

/* f and e are the same message: the original stores the transform and resource through the frame
   and the rest through the message pointer. */
static __inline__ void start_effect(AnimationNodeInit *f, AnimationNodeInit *e, AnimationNode *object, ComponentTransformNode *transform, int index)
{
    e->object = object;
    e->parent = D_01B00BF0;
    f->transform = transform;
    f->resource = D_01B17EB4;
    e->data = D_01B17E88;
    e->index = index;
}

void func_01B05808(Task_09621_5808 *task)
{
    Vec v;
    Args a;
    void *release0, *release1, *release2, *release3, *release4;
    Work_09621_5808 *w = task->work;
    int i, count;

again:
    switch (w->stage) {
    case 0: {
        Args *p;
        ComponentTransformInit *q;
        u8 *sc910;

        func_00293F10(0);
        p = &a;
        a.attach.init.object = &w->glow;
        p->attach.init.parent = D_01B00BD0;
        func_01B10B58(p);
        p->pair.object = w->actor;
        a.pair.value = w->glow.value;
        func_01B0DA00(p);
        w->glow.value[3] = 1.0f;
        a.attach.init.object = &w->bodyRotation;
        p->attach.init.parent = D_01B00BD0;
        func_01B116C0(p);
        {
            void *comp;
            s32 ang1;
            sc910 = D_01B00910;
            
            q = &a.attach.command;
            a.attach.command.position = &w->glow;
            *(void**)&a.attach.command.object = &w->bodyTransform;
            w->bodyRotation.angles[0] = 0;
            comp = D_01B00970;
            w->bodyRotation.angles[2] = 0;
            q->parent = D_01B00BD0;
            ang1 = 0x10000;
            q->scale = sc910;
            __asm__("" : "+r"(comp) :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            w->bodyRotation.angles[1] = ang1;
            q->componentData = comp;
            a.attach.command.rotation = &w->bodyRotation;
            func_01B12B10(q);
        }
        a.attach.init.object = &w->focus;
        p->attach.init.parent = D_01B00BD0;
        func_01B10B58(p);
        w->focus.value[3] = 1.0f;
        a.attach.init.object = &w->cameraRotation;
        p->attach.init.parent = D_01B00BD0;
        func_01B116C0(p);
        a.transform.position = &w->focus;
        a.transform.rotation = &w->cameraRotation;
        p->transform.scale = sc910;
        a.transform.object = &w->cameraTransform;
        p->transform.parent = D_01B00BD0;
        a.transform.componentData = &w->bodyTransform;
        func_01B12B10(p);
        w->cameraTransform.state = 4;
        a.attach.init.source = &w->bodyTransform;
        a.attach.init.object = &w->eye;
        p->attach.init.parent = D_01B00BD0;
        func_01B11028(p);
        a.attach.init.source = &w->cameraTransform;
        a.attach.init.object = &w->target;
        p->attach.init.parent = D_01B00BD0;
        func_01B11028(p);
        p->camera.parent = D_01B00BD0;
        p->camera.value = 600.0f;
        a.camera.object = &w->camera;
        func_01B0C270(p);
        a.word.object = &w->camera;
        D_01B17EB8 = &w->camera;
        a.word.value = 0;
        func_01B0BE20(p);
        a.word.object = &w->camera;
        a.word.value = 0;
        func_01B0BE38(p);
        a.pair.object = &w->camera;
        a.pair.value = &w->eye;
        func_01B0BD80(p);
        a.pair.object = &w->camera;
        a.pair.value = &w->target;
        func_01B0BDA0(p);
        w->stage = 100;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 100: {
        {
            float f3;
            float f5;
            s32 a2v;
            float f4;
            Blur_09621_5808 *b;
            float f2;
            register float f1 __asm__("$f1"); /* DEBT(REG): pin to match ee-gcc allocation */
            register s32 a1v __asm__("$5"); /* DEBT(REG): pin to match ee-gcc allocation */
            register float f0 __asm__("$f0"); /* DEBT(REG): pin to match ee-gcc allocation */
            register void *a3v __asm__("$7"); /* DEBT(REG): pin to match ee-gcc allocation */
            float f8;
            register Args *p100 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc allocation */
            float f7;
            Args *a0p;
            register float f6 __asm__("$f6"); /* DEBT(REG): pin to match ee-gcc allocation */
            register float f9 __asm__("$f9"); /* DEBT(REG): pin to match ee-gcc allocation */
            register float f10 __asm__("$f10"); /* DEBT(REG): pin to match ee-gcc allocation */
            f3 = D_01B17E80;
            f5 = -25.0f;
            a2v = 0x3400;
            f4 = -12.0f;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            f2 = -40.0f;
            b = &D_01B00C60;
            __asm__("" : "+f"(f2) : "r"(a2v)); __asm__("" : "+r"(b), "+f"(f2), "=f"(f1), "=r"(a1v)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */

            f1 = -30.0f;
            a1v = -0x1000;
            __asm__("" : "+f"(f1), "=f"(f0), "=r"(a3v)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            f0 = 2048.0f;
            a3v = &w->eye;
            __asm__("" : "+f"(f0), "=f"(f8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            f8 = 70.0f;
            __asm__("" : "+f"(f8), "=r"(p100)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p100 = &a;
            __asm__("" : "+r"(p100), "=f"(f7)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            f7 = 0.8f;
            __asm__("" : "+f"(f7), "=r"(a0p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a0p = p100;
            __asm__("" : "+r"(a0p), "=f"(f6)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            f6 = 0.9f;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */

            *(volatile float *)&w->eye.offset[0] = f3;
            *(volatile float *)&w->eye.offset[1] = f5;
            *(volatile float *)&w->eye.offset[2] = f4;
            *(volatile float *)&w->speed = f1;
            *(volatile float *)&w->accel = f0;
            *(volatile float *)&w->target.offset[2] = f2;
            w->focus.value[0] = f3;
            w->focus.value[1] = f5;
            w->focus.value[2] = f4;
            w->base = f2;
            w->target.offset[0] = 0.0f;
            w->target.offset[1] = 0.0f;
            *(volatile float *)&b->targetAlpha = f8;
            *(volatile float *)&b->scalar = f7;
            *(volatile float *)&b->targetScalar = f6;
            *(volatile s32 *)&w->cameraRotation.angles[0] = a2v;
            *(volatile s32 *)&w->cameraRotation.angles[1] = a1v;
            *(volatile s32 *)&w->cameraRotation.angles[2] = 0;
            b->source = a3v;
            __asm__("" : "=m"(((u8 *)&a.fade.object)[0]));
            f9 = 0.1f;
            f10 = 1.0f;
            __asm__("" : "+f"(f9), "+f"(f10)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(Blur_09621_5808 *volatile *)&a.fade.object = b;
            *(volatile float *)&p100->fade.colorRate = f9;
            *(volatile float *)&p100->fade.scalarRate = f10;
            b->alpha = 0.0f;
            a.fade.mode = 0;
            func_01B0A6C8(a0p);
        }
        w->delay = 29;
        w->stage++;
    }
    case 101:
        w->target.offset[2] = w->base + w->speed;
        w->cameraRotation.angles[1] = -(int)(4096.0f - (2048.0f - w->accel));
        w->speed *= 0.9f;
        w->accel *= 0.9f;
        if (w->delay <= 0) {
            w->stage = 150;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 150: {
        Args *p;

        p = &a;
        a.fade.object = &D_01B00C60;
        *(volatile float *)&p->fade.scalarRate = 1.0f;
        *(volatile float *)&D_01B00C60.alpha = 0.0f;
        *(volatile float *)&D_01B00C60.targetAlpha = 0.0f;
        __asm__("" : "=m"(*(u8 *)&a.fade.mode) : : "memory");
        a.fade.mode = 0;
        p->fade.colorRate = 1.0f;
        func_01B0A6C8(p);
        w->cameraRotation.angles[2] = 0;
        w->target.offset[0] = 0.0f;
        w->target.offset[1] = 0.0f;
        w->focus.value[0] = -15.0f;
        w->focus.value[1] = 25.7f;
        w->focus.value[2] = -57.0f;
        w->cameraRotation.angles[0] = -0x400;
        w->cameraRotation.angles[1] = -0x3000;
        w->target.offset[2] = -124.0f;
        func_00118058(1);
        func_00118098(0, 0x5000);
        func_00118098(1, 0x1D000);
        {
            register int val __asm__("$2") = 0x600; /* DEBT(REG): pin to match ee-gcc allocation */
            a.word.object = &w->camera;
            p->word.value = val;
            func_01B0BFE0(p);
        }
        w->delay = 140;
        w->stage++;
    }
    case 151:
        w->cameraRotation.angles[1] += 0x10;
        if (w->delay <= 0) {
            w->stage = 160;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 160:
        a.word.object = &w->camera;
        a.word.value = 0;
        func_01B0BFE0(&a.word);
        func_00118058(0);
        {
            u32 st = w->stage;
            register s32 a0v __asm__("$2") = -0x400; /* DEBT(REG): pin to match ee-gcc allocation */
            float f5 = 5.0f;
            s32 dly = 180;
            float fm30 = -30.0f;
            float fm3;
            register float fm20 __asm__("$f4"); /* DEBT(REG): pin to match ee-gcc allocation */
            float fm80;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            st++;
            fm3 = -3.0f;
            fm20 = -20.0f;
            fm80 = -80.0f;
            __asm__("" : "+f"(fm3), "+f"(fm20), "+f"(fm80) : "r"(st) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(volatile float *)&w->eye.offset[0] = f5;
            *(volatile float *)&w->eye.offset[1] = fm30;
            *(volatile float *)&w->eye.offset[2] = fm3;
            *(volatile s32 *)&w->cameraRotation.angles[0] = a0v;
            *(volatile float *)&w->target.offset[2] = fm20;
            *(volatile float *)&w->speed = fm80;
            *(volatile s32 *)&w->delay = dly;
            *(volatile u32 *)&w->stage = st;
            *(volatile float *)&w->focus.value[0] = f5;
            *(volatile float *)&w->focus.value[1] = fm30;
            *(volatile float *)&w->focus.value[2] = fm3;
            *(volatile s32 *)&w->cameraRotation.angles[1] = 0;
            *(volatile s32 *)&w->cameraRotation.angles[2] = 0;
            *(volatile float *)&w->base = fm20;
            w->target.offset[0] = 0.0f;
            w->target.offset[1] = 0.0f;
        }
    case 161:
        w->target.offset[2] = w->base + (-80.0f - w->speed);
        w->cameraRotation.angles[1] -= 8;
        w->speed *= 0.97f;
        if (w->delay <= 0) {
            w->delay = 70;
            w->base = w->target.offset[2];
            w->speed = 250.0f;
            w->stage++;
        }
        break;
    case 162:
        w->speed *= 0.95f;
        w->cameraRotation.angles[1] -= 0x40;
        w->target.offset[2] = w->base - (250.0f - w->speed);
        if (w->delay <= 0) {
            w->stage = 170;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 170: {
        Args *p;

        func_001A81E8(w->camera.camera, 300.0f);
        p = &a;
        p->depth.depth = 300.0f;
        a.depth.object = &w->camera;
        a.depth.rate = 0.0f;
        a.depth.mode = 0;
        func_01B0C1C0(p);
        {
            float f60;
            register Blur_09621_5808 *b __asm__("$2"); /* DEBT(REG): pin to match ee-gcc allocation */
            Args *a0p;
            f60 = 60.0f;
            b = &D_01B00C60;
            a.fade.mode = 0;
            b->alpha = f60;
            __asm__("" : "=m"(((u8 *)&a.fade.object)[0]));
            a0p = p;
            __asm__("" : "+r"(a0p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a.fade.object = b;
            *(volatile float *)&b->targetAlpha = 0.0f;
            *(volatile float *)&b->scalar = 1.0f;
            *(volatile float *)&b->targetScalar = 1.0f;
            p->fade.colorRate = 1.0f;
            p->fade.scalarRate = 1.0f;
            func_01B0A6C8(a0p);
        }
        func_002DD0B0(w->focus.value, D_01B00CF0);
        {
            float f2 = 50.0f;
            s32 a0 = -0x2400;
            float f1 = -50.0f;
            float f0 = 500.0f;
            Args *a0p;
            __asm__("" : "+f"(f0) : "f"(f2), "f"(f1) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            w->cameraRotation.angles[1] = 0;
            __asm__("" : "=r"(a0p), "=m"(((u8 *)&w->cameraRotation.angles[2])[0]));
            a0p = p;
            __asm__("" : "+r"(a0p), "=m"(((u8 *)&w->cameraRotation.angles[2])[1]));
            *(volatile s32 *)&w->cameraRotation.angles[2] = 0;
            *(volatile s32 *)&w->cameraRotation.angles[0] = a0;
            *(volatile float *)&w->target.offset[0] = f2;
            *(volatile float *)&w->target.offset[1] = f1;
            *(volatile float *)&w->target.offset[2] = f0;
            a.attach.init.object = &w->flareOffset;
            p->attach.init.parent = D_01B00BD0;
            func_01B10B58(a0p);
        }
        a.update.object = &w->target;
        a.update.tick = D_01B00CE0 + 1;
        func_01B110B0(p);
        func_002DD0B0(w->flareOffset.value, w->target.position);
        w->flareScale.value[0] = 1.0f;
        w->flareScale.value[1] = 1.0f;
        w->flareScale.value[2] = 1.0f;
        w->flareScale.value[3] = 0.28f;
        INIT(&w->flareScale, func_01B10B58);
        {
            register void *comp __asm__("$2") = D_01B00970; /* DEBT(REG): pin to match ee-gcc allocation */
            *(volatile float *)&w->flareScale.value[2] = 1.0f;
            w->flareScale.value[3] = 0.28f;
            a.transform.object = &w->flareTransform;
            *(volatile float *)&w->flareScale.value[0] = 1.0f;
            *(volatile float *)&w->flareScale.value[1] = 1.0f;
            p->transform.parent = D_01B00BD0;
            p->transform.componentData = comp;
        }
        a.transform.position = &w->flareOffset;
        p->transform.rotation = D_01B00940;
        a.transform.scale = &w->flareScale;
        func_01B12B10(p);
        start_effect(&a.effect, &p->effect, (AnimationNode *)&w->effect, &w->flareTransform, 3);
        func_01B15AE8(p);

        w->delay = 50;
        w->stage++;
    }
    case 171:
        if (w->delay <= 0) {
            Args *p = &a;
            {
                float f4 = 4.0f;
                register float f8 __asm__("$f0") = 8.0f; /* DEBT(REG): pin to match ee-gcc allocation */
                void *tgt_p;
                float f1;
                register float f35 __asm__("$f0"); /* DEBT(REG): pin to match ee-gcc allocation */
                *(volatile float *)&p->pulse.initialY = f4;
                *(volatile float *)&p->pulse.finalY = f8;
                *(volatile float *)&p->pulse.initialX = f4;
                *(volatile float *)&p->pulse.finalX = f8;
                tgt_p = w->pulseTarget;
                f1 = 1.0f;
                __asm__("" : "+f"(f1) : "r"(tgt_p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                f35 = 35.0f;
                __asm__("" : "+f"(f35) : "f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                __asm__("" : "=m"(*(u8 *)&a.pulse.initialGain) : "f"(f35));
                a.pulse.initialGain = 0.0f;
                __asm__("" : "+r"(tgt_p) : "m"(a.pulse.initialGain)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                a.pulse.target = tgt_p;
                p->pulse.finalGain = f1;
                *(volatile float *)&p->pulse.duration = f35;
                a.pulse.flags = 0;
            }
            func_01B0B758(&p->pulse);
            w->delay = 70;
            w->stage++;
        }
        v[1] = 100.0f;
        v[2] = -20.0f;
        v[0] = 0.0f;
        v[3] = 0.0f;
        func_002DCE08(v, w->cameraTransform.matrix, v);
        func_002DD020(w->eye.offset, D_01B00CF0, v);
        break;
    case 172:
        if (w->delay < 41) {
            Args *p = &a;
            {
                register float f1 __asm__("$f0") = 1.0f; /* DEBT(REG): pin to match ee-gcc allocation */
                float f4 = 4.0f;
                register float f8 __asm__("$f1") = 8.0f; /* DEBT(REG): pin to match ee-gcc allocation */
                void *tgt_p;
                register float f30 __asm__("$f0"); /* DEBT(REG): pin to match ee-gcc allocation */
                __asm__("" : "+f"(f1), "+f"(f4)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p->pulse.initialGain = f1;
                tgt_p = w->pulseTarget;
                __asm__("" : "+f"(f4) : "r"(tgt_p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(volatile float *)&p->pulse.initialY = f4;
                *(volatile float *)&p->pulse.finalY = f8;
                p->pulse.initialX = f4;
                *(volatile float *)&p->pulse.finalX = f8;
                __asm__("" : "=m"(*(u8 *)&a.pulse.finalGain) : "f"(f1));
                f30 = 30.0f;
                __asm__("" : "+f"(f30) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                a.pulse.finalGain = 0.0f;
                __asm__("" : "+r"(tgt_p) : "m"(a.pulse.finalGain)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                a.pulse.target = tgt_p;
                p->pulse.duration = f30;
                a.pulse.flags = 0;
            }
            func_01B0B758(&a.pulse);
            w->stage++;
        }
    case 173:
        v[1] = 100.0f;
        v[2] = -20.0f;
        v[0] = 0.0f;
        v[3] = 0.0f;
        func_002DCE08(v, w->cameraTransform.matrix, v);
        func_002DD020(w->eye.offset, D_01B00CF0, v);
        if (w->delay <= 0) {
            w->stage = 410;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 410: {
        Args *p;

        func_001A81E8(w->camera.camera, 380.0f);
        p = &a;
        p->depth.depth = 380.0f;
        a.depth.object = &w->camera;
        a.depth.rate = 0.0f;
        a.depth.mode = 0;
        func_01B0C1C0(p);
        {
            struct Oef2Hdr *res;
            u8 *par;
            register u32 st __asm__("$3"); /* DEBT(REG): pin to match ee-gcc allocation */
            u8 *srcp;
            float z;
            u8 *tgtp;
            float fm250;
            register s32 ang __asm__("$7"); /* DEBT(REG): pin to match ee-gcc allocation */
            float fm50;
            float fm3;
            register s32 dly __asm__("$4"); /* DEBT(REG): pin to match ee-gcc allocation */
            register s32 idx __asm__("$3"); /* DEBT(REG): pin to match ee-gcc allocation */
            w->focus.value[0] = 0.0f;
            res = D_01B0070C;
            par = D_01B00BB0;
            st = w->stage;
            srcp = D_01B00970;
            z = w->focus.value[0];
            tgtp = D_01B008E0;
            __asm__("" : "+f"(z), "=r"(ang) :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            fm250 = -250.0f;
            __asm__("" : "+f"(fm250)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            ang = 0x1000;
            __asm__("" : "+r"(ang), "=r"(dly) : "f"(fm250)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            fm50 = -50.0f;
            __asm__("" : "+f"(fm50) : "r"(ang)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            st++;
            __asm__("" : "+r"(st) : "f"(fm50)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            fm3 = -3.0f;
            __asm__("" : "+f"(fm3) : "r"(st)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            dly = 40;
            __asm__("" : "+r"(dly) : "f"(fm3)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            __asm__("" : "+r"(tgtp) : "r"(dly), "r"(par), "r"(srcp) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(volatile s32 *)&w->delay = dly;
            *(volatile u32 *)&w->stage = st;
            *(volatile s32 *)&w->cameraRotation.angles[1] = ang;
            idx = 2;
            *(volatile s32 *)&w->cameraRotation.angles[0] = ang;
            *(volatile s32 *)&w->cameraRotation.angles[2] = 0;
            *(volatile float *)&w->focus.value[2] = 0.0f;
            *(volatile float *)&w->eye.offset[1] = fm250;
            *(volatile float *)&w->target.offset[1] = z;
            *(volatile float *)&w->target.offset[2] = fm50;
            w->speed = fm3;
            p->resource.parent = par;
            p->resource.source = srcp;
            p->resource.target = tgtp;
            *(struct Oef2Hdr**)&a.resource.resource = res;
            p->resource.index = idx;
            *(volatile float *)&w->focus.value[1] = fm250;
            *(volatile float *)&w->eye.offset[0] = z;
            *(volatile float *)&w->eye.offset[2] = z;
            w->base = fm50;
            *(volatile float *)&w->target.offset[0] = z;
            a.resource.object = &w->sound;
        }
        func_01B15278(p);
        *(void**)&a.start.object = &w->sound;
        w->sound.flags |= 6;
        a.start.delay = 0;
        func_01B15240(p);
    }
    case 411:
        if (w->delay < 40) {
            release0 = &w->effect;
            func_01B15C40(&release0);
            release1 = &w->effect;
            func_01B15B38(&release1);
            w->stage++;
        }
    case 412:
        w->base += w->speed;
        w->target.offset[2] = w->base;
        w->speed *= 0.98f;
        if (w->delay <= 0) {
            register float f600 __asm__("$f1") = 600.0f; /* DEBT(REG): pin to match ee-gcc allocation */
            register void *cam __asm__("$2") = &w->camera; /* DEBT(REG): pin to match ee-gcc allocation */
            float f95 = 0.95f;
            register Args *p __asm__("$3") = &a; /* DEBT(REG): pin to match ee-gcc allocation */
            a.depth.object = cam;
            p->depth.depth = f600;
            p->depth.rate = f95;
            a.depth.mode = 0;
            func_01B0C1C0(p);
            w->delay = 40;
            w->stage++;
            w->speedX = 0;
            w->speedY = 0;
        }
        break;
    case 413:
        w->base += w->speed;
        w->target.offset[2] = w->base;
        w->speed *= 0.98f;
        w->speedX += 0x10;
        w->cameraRotation.angles[0] += w->speedX;
        if (w->cameraRotation.angles[0] >= 0x2E00)
            w->cameraRotation.angles[0] = 0x2E00;
        w->speedY += 4;
        w->cameraRotation.angles[1] -= w->speedY;
        if (w->cameraRotation.angles[1] <= 0x600)
            w->cameraRotation.angles[1] = 0x600;
        if (w->delay <= 0) {
            w->delay = 30;
            w->base = w->target.offset[2];
            w->stage = 414;
            w->speed = 250.0f;
            w->accel = -w->speed;
        }
        break;
    case 414:
        w->cameraRotation.angles[0] += 0x100;
        if (w->cameraRotation.angles[0] >= 0x2E00)
            w->cameraRotation.angles[0] = 0x2E00;
        w->cameraRotation.angles[1] -= 0x40;
        if (w->cameraRotation.angles[1] <= 0x600)
            w->cameraRotation.angles[1] = 0x600;
        w->accel *= 0.9f;
        w->target.offset[2] = w->base - (w->speed + w->accel);
        if (w->delay <= 0) {
            w->stage = 500;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 500: {
        Args *p;
        register float *center __asm__("$22"); /* DEBT(REG): pin to match ee-gcc allocation */
        float inverse;

        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = -280.0f;
        v[3] = 0.0f;
        count = 0;
        func_002DCE08(v, w->cameraTransform.matrix, v);
        func_002DD020(w->focus.value, w->focus.value, v);
        center = w->center;
        func_002DD020(w->eye.offset, w->eye.offset, v);
        w->target.offset[2] -= -280.0f;
        { void *d900 = D_01B00900; p = &a; { float *o = a.center.origin; __asm__("" : "+r"(o) : "r"(p), "r"(d900)); func_002DD0B0(o, d900); } } /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            float f1 = 1.0f;
            __asm__("" : "+f"(f1) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a.center.sum[0] = 0.0f;
            a.center.sum[1] = 0.0f;
            a.center.sum[2] = 0.0f;
            p->center.sum[3] = f1;
        }
        for (i = 0; i < D_01B007C0; i++) {
            if (func_001CE920(D_01B007C8[i])) {
                { register u8 *sp_r __asm__("$29"); func_001B72F0(D_01B007C8[i], (float *)(sp_r + 16)); } /* DEBT(REG): pin to match ee-gcc allocation */
                OVL_VEC3_OP("vsub", p->center.position, p->center.position, p->center.origin);
                { float *sm = a.center.sum; OVL_VEC3_OP("vadd", sm, sm, p->center.position); }
                count++;
            }
        }
        inverse = 1.0f / count;
        VU0_LQC2(31, 0, a.center.sum);
        VU0_LQC2(29, 0, p->center.position);
        { register float inv_v0 __asm__("$2") = inverse; VU0_QMTC2(30, inv_v0); } /* DEBT(REG): pin to match ee-gcc allocation */
        VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
        VU0_SQC2(29, 0, p->center.position);
        { register float *orig_p = p->center.origin; OVL_VEC3_OP("vadd", center, orig_p, p->center.position); }
        center[3] = 1.0f;
        func_002DD038(center, center, w->bodyTransform.matrix[3]);
        w->center[3] = 1.0f;
        func_002DD038(w->direction, w->focus.value, center);
        w->stage++;
        w->speedX = 0;
        w->base = 1.0f;
        w->delay = 290;
    }
    case 501:
        w->base -= 0.005f;
        if (w->base <= 0.0f) {
            w->base = 0.0f;
            w->stage++;
        }
        func_002DD068(v, w->direction, w->base);
        __asm__("" : : "r"(w->direction)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        func_002DD020(w->focus.value, w->center, v);
        func_002DD0B0(w->eye.offset, w->focus.value);
    case 502:
        w->speedX += 3;
        if (w->speedX >= 0x80)
            w->speedX = 0x80;
        w->cameraRotation.angles[1] += w->speedX;
        if (w->delay <= 0) {
            w->stage = 600;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 600: {
        Args *p;

        p = &a;
        a.fade.object = &D_01B00C60;
        *(volatile float *)&p->fade.scalarRate = 1.0f;
        *(volatile float *)&D_01B00C60.alpha = 0.0f;
        *(volatile float *)&D_01B00C60.targetAlpha = 0.0f;
        __asm__("" : "=m"(*(u8 *)&a.fade.mode) : : "memory");
        a.fade.mode = 0;
        p->fade.colorRate = 1.0f;
        func_01B0A6C8(p);
        {
            s32 a1v;
            float fm80;
            register s32 a2v __asm__("$2"); /* DEBT(REG): pin to match ee-gcc allocation */
            float z;
            register float fm200 __asm__("$f1"); /* DEBT(REG): pin to match ee-gcc allocation */
            void *act;
            register Args *a0p __asm__("$4"); /* DEBT(REG): pin to match ee-gcc allocation */
            w->focus.value[0] = 0.0f;
            a1v = 0x3600;
            fm80 = -80.0f;
            __asm__("" : "+f"(fm80) :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a2v = -0x2400;
            z = w->focus.value[0];
            __asm__("" :  : "f"(z)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a0p = p;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            fm200 = -200.0f;
            __asm__ volatile("" : "=r"(act)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            act = w->actor;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(volatile s32 *)&w->cameraRotation.angles[1] = a1v;
            *(volatile s32 *)&w->cameraRotation.angles[2] = a2v;
            *(volatile s32 *)&w->cameraRotation.angles[0] = 0;
            *(volatile float *)&w->focus.value[2] = 0.0f;
            *(volatile float *)&w->eye.offset[1] = fm80;
            *(volatile float *)&w->target.offset[1] = z;
            w->target.offset[2] = fm200;
            a.word.object = act;
            *(volatile float *)&w->focus.value[1] = fm80;
            *(volatile float *)&w->eye.offset[0] = z;
            *(volatile float *)&w->eye.offset[2] = z;
            *(volatile float *)&w->target.offset[0] = z;
            a.word.value = 0;
            func_01B0D610(&a0p->word);
        }
        w->delay = 90;
        w->stage++;
    }
    case 601:
        if (w->delay <= 0) {
            w->stage = 10000;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 10000:
        w->delay = 0;
        w->stage = 10001;
        /* DEBT(ORDER): pad RTL INSN_UIDs so reload1.c allocates stack spill slots at original offsets. */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */

    case 10001:
        if (w->delay <= 0) {
            release2 = &w->camera;
            func_01B0C938(&release2);
            release3 = &w->camera;
            func_01B0C378(&release3);
            { register Task_09621_5808 *tv __asm__("$3") = task; __asm__("" : "+r"(tv)); release4 = tv->task; } /* DEBT(REG): pin to match ee-gcc allocation */
            func_01B16B40(&release4);
        }
        break;
    }
    func_002DD0B0(D_01B00D10, w->eye.position);
    w->delay--;
}
