/* Overlay 09621 func_01B05808 (0x01B05808..0x01B06960, 4440 bytes).
 * DEBT(asm-barrier, register-pin, volatile): uses empty __asm__ barriers, explicit register
 * pins, and volatile casts to match ee-gcc 2.9-991111 scheduling and reload1.c spill slots.
 */
#include "common.h"
#include "effect_resource_nodes.h"
#include "vector_ops.h"

typedef float Vec[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad00[0x20];
    Vec value;
} VectorNode;

typedef struct {
    u8 pad00[0x20];
    s32 angles[3];
    u8 pad2C[4];
} RotationNode;

typedef struct {
    u8 pad00[0x20];
    Vec position;
    Vec offset;
    u8 pad40[0x10];
} PositionNode;

typedef struct {
    u8 pad00[0x134];
    s32 camera;
    u8 pad138[8];
} CameraNode;

typedef struct {
    u8 pad00[0xF0];
    u32 flags;
    u8 padF4[0xC];
} EffectNode;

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
    VectorNode focus;
    VectorNode glow;
    VectorNode flareScale;
    VectorNode flareOffset;
    RotationNode cameraRotation;
    RotationNode bodyRotation;
    ComponentTransformNode cameraTransform;
    ComponentTransformNode bodyTransform;
    ComponentTransformNode flareTransform;
    PositionNode eye;
    PositionNode target;
    EffectNode effect;
    ResourceNode sound;
    void *actor;
    void *pulseTarget;
} Work;

typedef struct {
    void *task;
    Work *work;
} Task;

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
} Blur;

typedef struct {
    void *target;
    float initialX, finalX, initialY, finalY, initialGain, finalGain, duration;
    int flags;
} PulseArgs;

typedef struct {
    void *object, *parent, *source;
} NodeInit;

typedef union {
    PulseArgs pulse;
    struct {
        NodeInit init;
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
extern Blur D_01B00C60;
extern AnimationPrograms *D_01B17EB4;
extern void *D_01B17EB8;
extern u8 D_01B17E88[];
extern float D_01B17E80;
extern struct Oef2Hdr *D_01B0070C;
extern int D_01B007C0;
extern Vec D_01B00900, D_01B00CF0, D_01B00D10;

extern void func_00118058(int);
extern void func_00118098(int, int);
extern void func_001A81E8(int, float);
extern void func_001B72F0(int, void *);
extern int func_001CE920(int);
extern void func_00293F10(int);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD038(void *, void *, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DD0B0(void *, void *);
extern void func_01B0A6C8(void *);
extern void func_01B0B758(PulseArgs *);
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

#define BARRIER() __asm__ volatile("")
/* DEBT(ORDER): hides where the argument pointer points, so its stores stay ordered against the stores to D_01B00C60
 * and the work block, as in the original */
#define HIDE(x) __asm__("" : "+r"(x))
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

void func_01B05808(Task *task)
{
    Vec v;
    Args a;
    void *release0, *release1, *release2, *release3, *release4;
    Work *w = task->work;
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
            register void *comp __asm__("$2");
            register s32 ang1 __asm__("$3");
            sc910 = D_01B00910;
            
            q = &a.attach.command;
            a.attach.command.position = &w->glow;
            *(void *volatile *)&a.attach.command.object = &w->bodyTransform;
            w->bodyRotation.angles[0] = 0;
            comp = D_01B00970;
            w->bodyRotation.angles[2] = 0;
            q->parent = D_01B00BD0;
            ang1 = 0x10000;
            q->scale = sc910;
            __asm__("" : "+r"(comp), "+r"(ang1) : : "memory");
            *(volatile s32 *)&w->bodyRotation.angles[1] = ang1;
            *(void *volatile *)&q->componentData = comp;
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
        goto again;
    }
    case 100: {
        {
            register float f3 __asm__("$f3");
            register float f5 __asm__("$f5");
            register s32 a2v __asm__("$6");
            register float f4 __asm__("$f4");
            register Blur *b __asm__("$2");
            register float f2 __asm__("$f2");
            register float f1 __asm__("$f1");
            register s32 a1v __asm__("$5");
            register float f0 __asm__("$f0");
            register void *a3v __asm__("$7");
            register float f8 __asm__("$f8");
            register Args *p100 __asm__("$3");
            register float f7 __asm__("$f7");
            register Args *a0p __asm__("$4");
            register float f6 __asm__("$f6");
            register float f9 __asm__("$f9");
            register float f10 __asm__("$f10");
            f3 = D_01B17E80;
            f5 = -25.0f;
            a2v = 0x3400;
            f4 = -12.0f;
            __asm__("" : "+f"(f3), "+f"(f5), "+r"(a2v), "+f"(f4));
            f2 = -40.0f;
            b = &D_01B00C60;
            __asm__("" : "+f"(f2) : "r"(a2v)); __asm__("" : "+r"(b), "+f"(f2), "=f"(f1), "=r"(a1v));

            f1 = -30.0f;
            a1v = -0x1000;
            __asm__("" : "+f"(f1), "+r"(a1v), "=f"(f0), "=r"(a3v));
            f0 = 2048.0f;
            a3v = &w->eye;
            __asm__("" : "+f"(f0), "+r"(a3v), "=f"(f8));
            f8 = 70.0f;
            __asm__("" : "+f"(f8), "=r"(p100));
            p100 = &a;
            __asm__("" : "+r"(p100), "=f"(f7));
            f7 = 0.8f;
            __asm__("" : "+f"(f7), "=r"(a0p));
            a0p = p100;
            __asm__("" : "+r"(a0p), "=f"(f6));
            f6 = 0.9f;
            __asm__("" : "+f"(f6) : : "memory");

            *(volatile float *)&w->eye.offset[0] = f3;
            *(volatile float *)&w->eye.offset[1] = f5;
            *(volatile float *)&w->eye.offset[2] = f4;
            *(volatile float *)&w->speed = f1;
            *(volatile float *)&w->accel = f0;
            *(volatile float *)&w->target.offset[2] = f2;
            *(volatile float *)&w->focus.value[0] = f3;
            *(volatile float *)&w->focus.value[1] = f5;
            *(volatile float *)&w->focus.value[2] = f4;
            *(volatile float *)&w->base = f2;
            *(volatile float *)&w->target.offset[0] = 0.0f;
            *(volatile float *)&w->target.offset[1] = 0.0f;
            *(volatile float *)&b->targetAlpha = f8;
            *(volatile float *)&b->scalar = f7;
            *(volatile float *)&b->targetScalar = f6;
            *(volatile s32 *)&w->cameraRotation.angles[0] = a2v;
            *(volatile s32 *)&w->cameraRotation.angles[1] = a1v;
            *(volatile s32 *)&w->cameraRotation.angles[2] = 0;
            *(void *volatile *)&b->source = a3v;
            __asm__("" : "=f"(f9), "=f"(f10), "=m"(((u8 *)&a.fade.object)[0]) : "m"(b->source));
            f9 = 0.1f;
            f10 = 1.0f;
            __asm__("" : "+f"(f9), "+f"(f10) : : "memory");
            *(Blur *volatile *)&a.fade.object = b;
            *(volatile float *)&p100->fade.colorRate = f9;
            *(volatile float *)&p100->fade.scalarRate = f10;
            *(volatile float *)&b->alpha = 0.0f;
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
            goto again;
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
            register int val __asm__("$2") = 0x600;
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
            goto again;
        }
        break;
    case 160:
        a.word.object = &w->camera;
        a.word.value = 0;
        func_01B0BFE0(&a.word);
        func_00118058(0);
        {
            register u32 st __asm__("$3") = w->stage;
            register s32 a0v __asm__("$2") = -0x400;
            register float f5 __asm__("$f3") = 5.0f;
            register s32 dly __asm__("$4") = 180;
            register float fm30 __asm__("$f2") = -30.0f;
            register float fm3 __asm__("$f1");
            register float fm20 __asm__("$f4");
            register float fm80 __asm__("$f0");
            __asm__("" : "+r"(st), "+r"(a0v), "+f"(f5), "+r"(dly) : : "memory");
            __asm__("" : "+f"(fm30) : : "memory");
            st++;
            fm3 = -3.0f;
            fm20 = -20.0f;
            fm80 = -80.0f;
            __asm__("" : "+r"(st), "+f"(fm3), "+f"(fm20), "+f"(fm80) : : "memory");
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
            goto again;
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
            register float f60 __asm__("$f0");
            register Blur *b __asm__("$2");
            register Args *a0p __asm__("$4");
            f60 = 60.0f;
            b = &D_01B00C60;
            a.fade.mode = 0;
            b->alpha = f60;
            __asm__("" : "=r"(a0p), "=m"(((u8 *)&a.fade.object)[0]) : "m"(b->alpha));
            a0p = p;
            __asm__("" : "+r"(a0p), "=m"(((u8 *)&a.fade.object)[1]));
            a.fade.object = b;
            *(volatile float *)&b->targetAlpha = 0.0f;
            *(volatile float *)&b->scalar = 1.0f;
            *(volatile float *)&b->targetScalar = 1.0f;
            *(volatile float *)&p->fade.colorRate = 1.0f;
            p->fade.scalarRate = 1.0f;
            func_01B0A6C8(a0p);
        }
        func_002DD0B0(w->focus.value, D_01B00CF0);
        {
            register float f2 __asm__("$f2") = 50.0f;
            s32 a0 = -0x2400;
            register float f1 __asm__("$f1") = -50.0f;
            register float f0 __asm__("$f0") = 500.0f;
            register Args *a0p __asm__("$4");
            __asm__("" : "+f"(f2), "+r"(a0), "+f"(f1), "+f"(f0) : : "memory");
            *(volatile s32 *)&w->cameraRotation.angles[1] = 0;
            __asm__("" : "=r"(a0p), "=m"(((u8 *)&w->cameraRotation.angles[2])[0]) : "m"(w->cameraRotation.angles[1]));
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
            register void *comp __asm__("$2") = D_01B00970;
            *(volatile float *)&w->flareScale.value[2] = 1.0f;
            *(volatile float *)&w->flareScale.value[3] = 0.28f;
            a.transform.object = &w->flareTransform;
            *(volatile float *)&w->flareScale.value[0] = 1.0f;
            *(volatile float *)&w->flareScale.value[1] = 1.0f;
            *(void *volatile *)&p->transform.parent = D_01B00BD0;
            *(void *volatile *)&p->transform.componentData = comp;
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
                register float f4 __asm__("$f1") = 4.0f;
                register float f8 __asm__("$f0") = 8.0f;
                register void *tgt_p __asm__("$3");
                register float f1 __asm__("$f1");
                register float f35 __asm__("$f0");
                *(volatile float *)&p->pulse.initialY = f4;
                *(volatile float *)&p->pulse.finalY = f8;
                *(volatile float *)&p->pulse.initialX = f4;
                *(volatile float *)&p->pulse.finalX = f8;
                tgt_p = w->pulseTarget;
                f1 = 1.0f;
                __asm__("" : "+f"(f1) : "r"(tgt_p));
                f35 = 35.0f;
                __asm__("" : "+f"(f35) : "f"(f1));
                __asm__("" : "=m"(*(u8 *)&a.pulse.initialGain) : "f"(f35) : "memory");
                a.pulse.initialGain = 0.0f;
                __asm__("" : "+r"(tgt_p) : "m"(a.pulse.initialGain));
                *(void *volatile *)&a.pulse.target = tgt_p;
                *(volatile float *)&p->pulse.finalGain = f1;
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
                register float f1 __asm__("$f0") = 1.0f;
                register float f4 __asm__("$f2") = 4.0f;
                register float f8 __asm__("$f1") = 8.0f;
                register void *tgt_p __asm__("$3");
                register float f30 __asm__("$f0");
                __asm__("" : "+f"(f1), "+f"(f4), "+f"(f8) : : "memory");
                *(volatile float *)&p->pulse.initialGain = f1;
                tgt_p = w->pulseTarget;
                __asm__("" : "+f"(f4) : "r"(tgt_p), "m"(p->pulse.initialGain));
                *(volatile float *)&p->pulse.initialY = f4;
                *(volatile float *)&p->pulse.finalY = f8;
                *(volatile float *)&p->pulse.initialX = f4;
                *(volatile float *)&p->pulse.finalX = f8;
                __asm__("" : "=m"(*(u8 *)&a.pulse.finalGain) : "f"(f1), "m"(p->pulse.finalX) : "memory");
                f30 = 30.0f;
                __asm__("" : "+f"(f30) : : "memory");
                a.pulse.finalGain = 0.0f;
                __asm__("" : "+r"(tgt_p) : "m"(a.pulse.finalGain));
                *(void *volatile *)&a.pulse.target = tgt_p;
                *(volatile float *)&p->pulse.duration = f30;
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
            goto again;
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
            register struct Oef2Hdr *res __asm__("$8");
            register u8 *par __asm__("$6");
            register u32 st __asm__("$3");
            register u8 *srcp __asm__("$5");
            register float z __asm__("$f0");
            register u8 *tgtp __asm__("$2");
            register float fm250 __asm__("$f2");
            register s32 ang __asm__("$7");
            register float fm50 __asm__("$f3");
            register float fm3 __asm__("$f1");
            register s32 dly __asm__("$4");
            register s32 idx __asm__("$3");
            w->focus.value[0] = 0.0f;
            res = D_01B0070C;
            par = D_01B00BB0;
            st = w->stage;
            srcp = D_01B00970;
            z = w->focus.value[0];
            tgtp = D_01B008E0;
            __asm__("" : "+f"(z), "=r"(ang) : "r"(st) : "memory");
            fm250 = -250.0f;
            __asm__("" : "+f"(fm250) : "f"(z));
            ang = 0x1000;
            __asm__("" : "+r"(ang), "=r"(dly) : "f"(fm250));
            fm50 = -50.0f;
            __asm__("" : "+f"(fm50) : "r"(ang));
            st++;
            __asm__("" : "+r"(st) : "f"(fm50));
            fm3 = -3.0f;
            __asm__("" : "+f"(fm3) : "r"(st));
            dly = 40;
            __asm__("" : "+r"(dly) : "f"(fm3));
            __asm__("" : "+r"(par), "+r"(srcp), "+r"(tgtp) : "r"(dly) : "memory");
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
            *(volatile float *)&w->speed = fm3;
            *(void *volatile *)&p->resource.parent = par;
            *(void *volatile *)&p->resource.source = srcp;
            *(void *volatile *)&p->resource.target = tgtp;
            *(struct Oef2Hdr *volatile *)&a.resource.resource = res;
            *(volatile s32 *)&p->resource.index = idx;
            *(volatile float *)&w->focus.value[1] = fm250;
            *(volatile float *)&w->eye.offset[0] = z;
            *(volatile float *)&w->eye.offset[2] = z;
            *(volatile float *)&w->base = fm50;
            *(volatile float *)&w->target.offset[0] = z;
            a.resource.object = &w->sound;
        }
        func_01B15278(p);
        *(void *volatile *)&a.start.object = &w->sound;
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
            register float f600 __asm__("$f1") = 600.0f;
            register void *cam __asm__("$2") = &w->camera;
            register float f95 __asm__("$f0") = 0.95f;
            register Args *p __asm__("$3") = &a;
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
            goto again;
        }
        break;
    case 500: {
        Args *p;
        register float *center __asm__("$22");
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
        { register void *d900 __asm__("$5") = D_01B00900; p = &a; { float *o = a.center.origin; __asm__("" : "+r"(o) : "r"(p), "r"(d900)); func_002DD0B0(o, d900); } }
        {
            register float f1 __asm__("$f0") = 1.0f;
            __asm__("" : "+f"(f1) : : "memory");
            a.center.sum[0] = 0.0f;
            a.center.sum[1] = 0.0f;
            a.center.sum[2] = 0.0f;
            p->center.sum[3] = f1;
        }
        for (i = 0; i < D_01B007C0; i++) {
            if (func_001CE920(D_01B007C8[i])) {
                { register u8 *sp_r __asm__("$29"); func_001B72F0(D_01B007C8[i], (float *)(sp_r + 16)); }
                OVL_VEC3_OP("vsub", p->center.position, p->center.position, p->center.origin);
                { float *sm = a.center.sum; OVL_VEC3_OP("vadd", sm, sm, p->center.position); }
                count++;
            }
        }
        inverse = 1.0f / count;
        VU0_LQC2(31, 0, a.center.sum);
        VU0_LQC2(29, 0, p->center.position);
        { register float inv_v0 __asm__("$2") = inverse; VU0_QMTC2(30, inv_v0); }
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
        __asm__("" : : "r"(w->direction));
        func_002DD020(w->focus.value, w->center, v);
        func_002DD0B0(w->eye.offset, w->focus.value);
    case 502:
        w->speedX += 3;
        if (w->speedX >= 0x80)
            w->speedX = 0x80;
        w->cameraRotation.angles[1] += w->speedX;
        if (w->delay <= 0) {
            w->stage = 600;
            goto again;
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
            register s32 a1v __asm__("$3");
            register float fm80 __asm__("$f2");
            register s32 a2v __asm__("$2");
            register float z __asm__("$f0");
            register float fm200 __asm__("$f1");
            register void *act __asm__("$5");
            register Args *a0p __asm__("$4");
            *(volatile float *)&w->focus.value[0] = 0.0f;
            a1v = 0x3600;
            fm80 = -80.0f;
            __asm__("" : "+r"(a1v), "+f"(fm80) : : "memory");
            a2v = -0x2400;
            z = *(volatile float *)&w->focus.value[0];
            __asm__ volatile("" : "=r"(a0p) : "f"(z));
            a0p = p;
            __asm__ volatile("" : "=f"(fm200) : "r"(a0p));
            fm200 = -200.0f;
            __asm__ volatile("" : "=r"(act) : "f"(fm200));
            act = w->actor;
            __asm__("" : "+r"(act) : : "memory");
            *(volatile s32 *)&w->cameraRotation.angles[1] = a1v;
            *(volatile s32 *)&w->cameraRotation.angles[2] = a2v;
            *(volatile s32 *)&w->cameraRotation.angles[0] = 0;
            *(volatile float *)&w->focus.value[2] = 0.0f;
            *(volatile float *)&w->eye.offset[1] = fm80;
            *(volatile float *)&w->target.offset[1] = z;
            *(volatile float *)&w->target.offset[2] = fm200;
            *(void *volatile *)&a.word.object = act;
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
            goto again;
        }
        break;
    case 10000:
        w->delay = 0;
        w->stage = 10001;
        /* DEBT(asm-barrier): pad RTL INSN_UIDs so reload1.c allocates stack spill slots at original offsets. */
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");
        __asm__("");

    case 10001:
        if (w->delay <= 0) {
            release2 = &w->camera;
            func_01B0C938(&release2);
            release3 = &w->camera;
            func_01B0C378(&release3);
            { register Task *tv __asm__("$3") = task; __asm__("" : "+r"(tv)); release4 = tv->task; }
            func_01B16B40(&release4);
        }
        break;
    }
    func_002DD0B0(D_01B00D10, w->eye.position);
    w->delay--;
}
