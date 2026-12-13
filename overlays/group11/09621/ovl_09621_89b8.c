/*
 * DEBT(ovl_09621_89b8): Uses register-pinned locals, empty __asm__ barriers,
 * volatile stores, strict-aliasing casts, and symbol aliases to match ee-gcc
 * 2.9 register allocation and scheduling for func_01B089B8 (4264 B).
 */
#include "common.h"
#include "effect_resource_nodes.h"
#include "transform_node_init.h"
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
    u8 pad00[0x150];
    s32 source;
    s32 mode;
    u8 pad158[8];
} LinkNode;

typedef struct {
    u8 pad00[0xE8];
    u32 flags;
    u8 padEC[0x14];
} EffectNode;

typedef struct {
    u8 pad00[0x30];
    float color[4];
    u8 pad40[0x20];
    float scale[4];
    u8 pad70[0x80];
} Blur;

typedef struct {
    u8 pad00[0x20];
    float color[4];
    float target[4];
    u8 pad40[0x20];
} Fade;

typedef struct {
    u8 pad00[0x28];
    s32 state;
    u8 pad2C[0x24];
} Follower;

typedef struct {
    u8 pad00[0x60];
    s32 state;
    u8 pad64[0x1FEC];
} Spawner;

typedef struct {
    u8 pad00[0x1C];
    s32 delay;
    u8 pad20[4];
} Spark;

typedef struct {
    u8 pad00[0x58];
    s32 source;
} Actor;

typedef struct {
    u8 pad00[0x18];
    u32 stage;
    s32 tick;
    s32 delay;
    u8 pad24[0xC];
    u8 camera[0x20];
    u8 beams[8][0xA0];
    s32 beamCount;
    u8 pad554[0x1C];
    Actor *actor;
    u8 pad574[0xC];
    VectorNode position;
    VectorNode scale;
    VectorNode glowScale;
    VectorNode bodyPosition;
    VectorNode bodyScale;
    RotationNode bodyRotation;
    LinkNode leftLink;
    LinkNode rightLink;
    PositionNode left;
    PositionNode right;
    EffectNode leftEffect;
    EffectNode rightEffect;
    EffectNode bodyEffect;
    ComponentTransformNode leftTransform;
    ComponentTransformNode rightTransform;
    ComponentTransformNode effectTransform;
    ComponentTransformNode bodyTransform;
    Blur blur;
    Fade fade;
    ResourceNode sound;
    ResourceNode chime;
    void *pulseTarget;
    u8 pad1404[0xC];
    Follower follower;
    Spawner spawner;
    u8 burst[0x520];
    Spark sparks[1];
} Work;

typedef struct {
    void *task;
    Work *work;
} Task;

typedef struct {
    void *target;
    float initialX, finalX, initialY, finalY, initialGain, finalGain, duration;
    int flags;
} PulseArgs;

typedef union {
    struct { void *object; void *parent; void *source; void *link; u8 active; } camera;
    struct { void *object; void *parent; } init;
    struct { void *object; void *value; } pair;
    struct { void *object; int value; } word;
    struct { void *object; float rate; int mode; } fade;
    struct { void *object; int mode; float rate; float scale; } blur;
    struct { void *object; void *color; float rate; int mode; } tint;
    struct { void *object; void *parent; void *a; void *b; void *c; } link;
    ComponentTransformInit transform;
    AnimationNodeInit effect;
    ResourceNodeInit resource;
    struct { Vec position; Vec sum; Vec origin; } center;
    struct { Vec pad[2]; PulseArgs args; } pulse;
} Args;

extern u8 D_01B00BB0[], D_01B00BF0[], D_01B00970[], D_01B00910[], D_01B00940[], D_01B008E0[],
    D_01B007C8[];
extern u8 D_01B00C60[];
extern void *D_01B007BC;
extern void *D_01B17EB4;
extern u8 D_01B17E88[];
extern u8 D_01B00BF0_g1[] __asm__("D_01B00BF0");
extern u8 D_01B17E88_g1[] __asm__("D_01B17E88");
extern u8 D_01B00BF0_g2[] __asm__("D_01B00BF0");
extern u8 D_01B17E88_g2[] __asm__("D_01B17E88");
extern void *D_01B17EB4_g2 __asm__("D_01B17EB4");
extern struct Oef2Hdr *D_01B0070C, *D_01B00708;
extern int D_01B007C0;
extern u32 D_01B00D38;
extern Vec D_01B00900, D_01B00D10;

extern void func_001B5810(int, int);
extern void func_001B72F0(int, void *);
extern int func_001CE920(int);
extern void func_00293F10(int);
extern void func_002D02E8(struct Oef2Hdr *, int, int, int);
extern int func_002D0570(int);
extern void func_002DD0B0(void *, void *);
extern void func_01B06C08(void *, void *, void *);
extern void func_01B06F40(void *, void *);
extern void func_01B07438(void *, void *, void *);
extern void func_01B08700(void *, void *, void *, void *);
extern void func_01B0A090(void *);
extern void func_01B0A660(void *);
extern void func_01B0A750(void *);
extern void func_01B0A958(void *);
extern void func_01B0A9A8(void *);
extern void func_01B0AA80(void *);
extern void func_01B0ABA0(void *);
extern void func_01B0B1A0(void *);
extern void func_01B0B220(void *);
extern void func_01B0B758(void *);
extern void func_01B0BAC8(void *);
extern void func_01B0BBD8(void *);
extern void func_01B0BD18(void *);
extern void func_01B0D4C0(void *);
extern void func_01B0D6B8(void *);
extern void func_01B0DA00(void *);
extern void func_01B10B58(void *);
extern void func_01B11028(void *);
extern void func_01B116C0(void *);
extern void func_01B12B10(void *);
extern void func_01B143C8(void *);
extern void func_01B15240(void *);
extern void func_01B15278(void *);
extern void func_01B15A40(void *);
extern void func_01B15AE8(void *);
extern void func_01B15B38(void *);
extern void func_01B15C40(void *);
extern void func_01B16B40(void *);

/* DEBT(FAKE): the release words at 0x60 and, after them, the slots the original's register allocator spills to */
enum { SLOT_TASK = 13, SLOT_SOUND, SLOT_RIGHT, SLOT_LEFT_TRANSFORM, SLOT_RESULT, SLOT_RELEASE, SLOT_BLUR, SLOT_POSITION, SLOT_COUNT };
/* DEBT(FAKE): volatile read of a spill slot (reload at this use) */
#define ACD_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define SEQ() __asm__ volatile("")
/* DEBT(ORDER): makes x opaque so the compiler keeps it in its own register */
#define HIDE(x) __asm__("" : "+r"(x))
/* DEBT(ORDER): assigns v to x through an empty asm statement, so no other copy of v is reused for x */
#define LET(x, v) __asm__("" : "=r"(x) : "0"(v))

void func_01B089B8(Task *task)
{
    Vec v;
    Args a;
    void *r[SLOT_COUNT];
    Work *w;
    int i;

    *(Task *volatile *)&r[SLOT_TASK] = task;
    w = *(Work *volatile *)&task->work;

again:
    switch (w->stage) {
    case 0: {
        /* DEBT(REG): Keep p in a saved register across the call sequence. */
        register Args *p __asm__("$16");
        /* DEBT(REG): Keep parent in a saved register across the call sequence. */
        register u8 *parent __asm__("$17");
        /* DEBT(REG): Keep bodyPosition in a saved register across the call sequence. */
        register VectorNode *bodyPosition __asm__("$22");
        /* DEBT(REG): Keep bodyRotation in a saved register across the call sequence. */
        register RotationNode *bodyRotation __asm__("$18");
        /* DEBT(REG): Keep bodyScale in a saved register across the call sequence. */
        register VectorNode *bodyScale __asm__("$21");
        /* DEBT(REG): Keep bodyTransform in a saved register across the call sequence. */
        register ComponentTransformNode *bodyTransform __asm__("$20");
        /* DEBT(REG): Keep componentData in a saved register across the call sequence. */
        register u8 *componentData __asm__("$19");
        /* DEBT(REG): Keep target in a saved register across the call sequence. */
        register u8 *target __asm__("$18");
        void *source;
        u32 stage;

        parent = D_01B00BB0;
        p = &a;
        p->camera.parent = parent;
        a.camera.object = w->camera;
        a.camera.source = D_01B007BC;
        a.camera.link = 0;
        a.camera.active = 0;
        bodyPosition = &w->bodyPosition;
        bodyRotation = &w->bodyRotation;
        bodyScale = &w->bodyScale;
        bodyTransform = &w->bodyTransform;
        /* DEBT(ORDER): Keep bodyPosition, bodyRotation, bodyScale, bodyTransform live at this point. */
        __asm__("" : "+r"(bodyPosition), "+r"(bodyRotation), "+r"(bodyScale), "+r"(bodyTransform));
        func_01B0BAC8(p);
        {
            /* DEBT(REG): Form the address in place to avoid a pointer copy. */
            register ResourceNode *snd __asm__("$3") = &w->sound;
            /* DEBT(REG): Pass the message without a late move into a0. */
            register Args *a0p __asm__("$4");
            a.init.object = bodyPosition;
            r[SLOT_SOUND] = snd;
            /* DEBT(FAKE): Reserve output registers before the following assignments. */
            __asm__("" : "+r"(p), "=r"(a0p) : "m"(r[SLOT_SOUND]));
            a0p = p;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(a0p) : : "memory");
            p->init.parent = parent;
            func_01B10B58(a0p);
        }
        a.pair.object = w->actor;
        a.pair.value = w->bodyPosition.value;
        func_01B0DA00(p);
        a.init.object = bodyRotation;
        w->bodyPosition.value[3] = 1.0f;
        p->init.parent = parent;
        func_01B116C0(p);
        {
            /* DEBT(REG): Keep v available for the angles[1] store. */
            register s32 v __asm__("$2") = 0x10000;
            /* DEBT(REG): Pass the message without a late move into a0. */
            register Args *a0p __asm__("$4");
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(v) : : "memory");
            *(volatile s32 *)&w->bodyRotation.angles[0] = 0;
            *(volatile s32 *)&w->bodyRotation.angles[2] = 0;
            /* DEBT(ORDER): Separate consecutive setup steps for the scheduler. */
            SEQ();
            a0p = p;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(a0p) : : "memory");
            *(volatile s32 *)&w->bodyRotation.angles[1] = v;
            a.init.object = bodyScale;
            p->init.parent = parent;
            func_01B10B58(a0p);
        }
        a.pair.object = w->actor;
        a.pair.value = w->bodyScale.value;
        func_01B0D4C0(p);
        componentData = D_01B00970;
        a.transform.rotation = bodyRotation;
        a.transform.object = bodyTransform;
        a.transform.position = bodyPosition;
        a.transform.scale = bodyScale;
        p->transform.parent = parent;
        p->transform.componentData = componentData;
        func_01B12B10(p);
        /* DEBT(ORDER): Keep bodyPosition, bodyScale live at this point. */
        __asm__("" : : "r"(bodyPosition), "r"(bodyScale));
        a.pair.object = w->actor;
        a.pair.value = bodyTransform;
        func_01B0D6B8(p);
        {
            /* DEBT(REG): Keep lb available for the b store. */
            register u8 *lb __asm__("$2") = D_01B00940;
            /* DEBT(REG): Keep rl available for the object store. */
            register LinkNode *rl __asm__("$4") = &w->rightLink;
            /* DEBT(REG): Keep lc available for the c store. */
            register u8 *lc __asm__("$3");
            /* DEBT(ORDER): Separate consecutive setup steps for the scheduler. */
            SEQ();
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(lb), "+r"(rl) : : "memory");
            target = D_01B008E0;
            *(u8 *volatile *)&p->link.b = lb;
            lc = D_01B00910;
            *(LinkNode *volatile *)&a.link.object = rl;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(lc), "+r"(target) : : "memory");
            *(u8 *volatile *)&p->link.c = lc;
            *(u8 *volatile *)&p->link.parent = parent;
            p->link.a = target;
            func_01B143C8(p);
        }
        {
            /* DEBT(REG): Form the address in place to avoid a pointer copy. */
            register Actor *actor __asm__("$4") = w->actor;
            /* DEBT(REG): Keep m70 available for the mode store. */
            register s32 m70 __asm__("$3") = 70;
            /* DEBT(REG): Keep fp available for the object store. */
            register Fade *fp __asm__("$6") = &w->fade;
            /* DEBT(REG): Keep pBF0 available for the parent store. */
            register u8 *pBF0 __asm__("$2");
            /* DEBT(REG): Keep asrc available for the source store. */
            register s32 asrc __asm__("$5");
            pBF0 = D_01B00BF0;
            asrc = actor->source;

            *(volatile s32 *)&w->rightLink.mode = m70;
            *(volatile s32 *)&w->rightLink.source = asrc;
            a.init.object = fp;
            p->init.parent = pBF0;
            func_01B0A750(p);
        }
        func_01B07438(&w->follower, w->actor, bodyTransform);
        {
            /* DEBT(REG): Keep res available for the resource store. */
            register struct Oef2Hdr *res __asm__("$3") = D_01B0070C;
            /* DEBT(REG): Keep st10 available for the stage store. */
            register u32 st10 __asm__("$4") = 10;
            /* DEBT(REG): Pass the message without a late move into a0. */
            register Args *a0p __asm__("$4");
            /* DEBT(REG): Keep snd available for the object store. */
            register ResourceNode *snd __asm__("$5");
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(res), "+r"(st10) : : "memory");
            *(volatile u32 *)&w->stage = st10;
            *(u8 *volatile *)&p->resource.parent = parent;
            a0p = p;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(a0p) : : "memory");
            *(u8 *volatile *)&p->resource.source = componentData;
            *(u8 *volatile *)&p->resource.target = target;
            *(struct Oef2Hdr *volatile *)&a.resource.resource = res;
            snd = ACD_V(ResourceNode *, r[SLOT_SOUND]);
            *(volatile s32 *)&a.resource.index = 0;
            a.resource.object = snd;
            func_01B15278(a0p);
        }
        {
            u32 f = w->sound.flags;
            ResourceNode *so = ACD_V(ResourceNode *, r[SLOT_SOUND]);
            *(ResourceNode *volatile *)&a.word.object = so;
            *(volatile u32 *)&w->sound.flags = f | 6;
            a.word.value = 0;
            func_01B15240(p);
        }
        break;
    }
    case 10: {
        Args *p = &a;
        /* DEBT(REG): Keep link in a saved register across the call sequence. */
        register LinkNode *link __asm__("$17");
        /* DEBT(REG): Keep left in a saved register across the call sequence. */
        register PositionNode *left __asm__("$22");
        /* DEBT(REG): Keep rightTransform in a saved register across the call sequence. */
        register ComponentTransformNode *rightTransform __asm__("$21");
        /* DEBT(REG): Keep glowScale in a saved register across the call sequence. */
        register VectorNode *glowScale __asm__("$20");
        /* DEBT(REG): Keep leftEffect in a saved register across the call sequence. */
        register EffectNode *leftEffect __asm__("$23");
        /* DEBT(REG): Keep pBB0 in a saved register across the call sequence. */
        register u8 *pBB0 __asm__("$18");
        /* DEBT(REG): Keep p940 in a saved register across the call sequence. */
        register u8 *p940 __asm__("$19");

        {
            /* DEBT(REG): Keep la available for the a store. */
            register u8 *la __asm__("$2") = D_01B008E0;
            /* DEBT(REG): Keep lc available for the c store. */
            register u8 *lc __asm__("$3") = D_01B00910;
            /* DEBT(REG): Form the address in place to avoid a pointer copy. */
            register PositionNode *rp __asm__("$5");
            /* DEBT(REG): Pass the message without a late move into a0. */
            register Args *a0p __asm__("$4");
            /* DEBT(ORDER): Keep la, lc, p live at this point. */
            __asm__("" : "+r"(la), "+r"(lc) : "r"(p));
            *(u8 *volatile *)&p->link.a = la;
            /* DEBT(FAKE): Model a partial store to preserve field ordering. */
            __asm__("" : "=m"(((u8 *)&p->link.c)[0]), "=r"(link) : "m"(p->link.a));
            link = &w->leftLink;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(link), "+r"(lc) : : "memory");
            *(u8 *volatile *)&p->link.c = lc;
            /* DEBT(ORDER): Keep the field access before the next operation. */
            __asm__ volatile("" : : "m"(p->link.c));
            rp = &w->right;
            /* DEBT(ORDER): Keep rp live at this point. */
            __asm__ volatile("" : "+r"(rp));
            pBB0 = D_01B00BB0;
            p940 = D_01B00940;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(rp), "+r"(pBB0), "+r"(p940) : : "memory");
            *(LinkNode *volatile *)&a.link.object = link;
            *(void *volatile *)&r[SLOT_RIGHT] = rp;
            {
                /* DEBT(REG): Form the address in place to avoid a pointer copy. */
                register ComponentTransformNode *lt __asm__("$2");
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&p->link.parent)[0]), "=r"(lt) : "m"(r[SLOT_RIGHT]));
                lt = &w->leftTransform;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(lt) : : "memory");
                *(u8 *volatile *)&p->link.parent = pBB0;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&p->link.b)[0]), "=r"(a0p) : "m"(p->link.parent));
                a0p = p;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(a0p) : : "memory");
                *(u8 *volatile *)&p->link.b = p940;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&r[SLOT_LEFT_TRANSFORM])[0]), "=r"(left) : "m"(p->link.b));
                left = &w->left;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(left) : : "memory");
                *(void *volatile *)&r[SLOT_LEFT_TRANSFORM] = lt;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&r[SLOT_LEFT_TRANSFORM])[1]), "=r"(glowScale) : "m"(r[SLOT_LEFT_TRANSFORM]));
                glowScale = &w->glowScale;
                func_01B143C8(a0p);
            }
        }
        {
            /* DEBT(REG): Keep f165 available for the offset[0] store. */
            register float f165 __asm__("$f21");
            /* DEBT(REG): Keep fm14 available for the offset[1] store. */
            register float fm14 __asm__("$f20");
            /* DEBT(FAKE): Reserve output registers before the following assignments. */
            __asm__ volatile("" : "=f"(f165), "=r"(leftEffect), "=r"(rightTransform));
            f165 = 1.65f;
            /* DEBT(ORDER): Keep f165 live at this point. */
            __asm__ volatile("" : "+f"(f165));
            /* DEBT(ORDER): Keep f165 live at this point. */
            __asm__("" : "+f"(f165));
            {
                /* DEBT(REG): Form the address in place to avoid a pointer copy. */
                register Actor *act __asm__("$2") = *(Actor *volatile *)&w->actor;
                /* DEBT(REG): Keep m12 available for the mode store. */
                register s32 m12 __asm__("$5") = 12;
                a.init.object = left;
                p->init.parent = pBB0;
                leftEffect = &w->leftEffect;
                {
                    /* DEBT(REG): Keep asrc available for the source store. */
                    register s32 asrc __asm__("$3") = act->source;
                    /* DEBT(FAKE): Reserve output registers before the following assignments. */
                    __asm__("" : "+r"(asrc), "=r"(rightTransform));
                    rightTransform = &w->rightTransform;
                    /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                    __asm__("" : "+r"(rightTransform), "+r"(m12) : : "memory");
                    *(volatile s32 *)&w->leftLink.mode = m12;
                    w->leftLink.source = asrc;
                }
                a.link.a = link;
                func_01B11028(p);
            }
            /* DEBT(FAKE): Reserve output registers before the following assignments. */
            __asm__ volatile("" : "=f"(fm14));
            fm14 = -0.14f;
            {
                /* DEBT(REG): Keep fm04 available for the offset[2] store. */
                register float fm04 __asm__("$f0") = -0.4f;
                /* DEBT(REG): Pass the message without a late move into a0. */
                register Args *a0p __asm__("$4");
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+f"(fm14), "+f"(fm04), "=r"(a0p) : : "memory");
                a0p = p;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(a0p) : : "memory");
                *(volatile float *)&w->left.offset[0] = f165;
                *(volatile float *)&w->left.offset[1] = fm14;
                *(volatile float *)&w->left.offset[2] = fm04;
                *(LinkNode *volatile *)&a.link.a = link;
                {
                    /* DEBT(REG): Keep rp available for the object store. */
                    register PositionNode *rp __asm__("$3") = ACD_V(PositionNode *, r[SLOT_RIGHT]);
                    p->init.object = rp;
                }
                p->init.parent = pBB0;
                func_01B11028(a0p);
            }
            w->right.offset[0] = f165;
            w->right.offset[1] = fm14;
            w->right.offset[2] = 0.4f;
        }
        a.init.object = glowScale;
        p->init.parent = pBB0;
        func_01B10B58(p);
        {
            /* DEBT(REG): Keep lt available for the object store. */
            register ComponentTransformNode *lt __asm__("$4") = ACD_V(ComponentTransformNode *, r[SLOT_LEFT_TRANSFORM]);
            /* DEBT(REG): Keep f1 available for the value[2] store. */
            register float f1 __asm__("$f0") = 1.0f;
            /* DEBT(REG): Keep f05 available for the value[3] store. */
            register float f05 __asm__("$f1") = 0.05f;
            /* DEBT(REG): Pass the message without a late move into a0. */
            register Args *a0p __asm__("$4");
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(lt), "+f"(f1), "+f"(f05) : : "memory");
            *(ComponentTransformNode *volatile *)&p->transform.object = lt;
            *(volatile float *)&w->glowScale.value[2] = f1;
            /* DEBT(FAKE): Model a partial store to preserve field ordering. */
            __asm__("" : "=m"(((u8 *)&w->glowScale.value[3])[0]), "=r"(a0p) : "m"(w->glowScale.value[2]));
            a0p = p;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(a0p) : : "memory");
            *(volatile float *)&w->glowScale.value[3] = f05;
            a.transform.position = left;
            w->glowScale.value[1] = f1;
            w->glowScale.value[0] = f1;
            p->transform.parent = pBB0;
            p->transform.componentData = D_01B00970;
            p->transform.rotation = p940;
            a.transform.scale = glowScale;
            func_01B12B10(a0p);
        }
        {
            /* DEBT(REG): Form the address in place to avoid a pointer copy. */
            register void *r2 __asm__("$2");
            /* DEBT(REG): Form the address in place to avoid a pointer copy. */
            register void *r3 __asm__("$3");
            /* DEBT(REG): Pass the message without a late move into a0. */
            register Args *a0p __asm__("$4");
            u8 *par;
            u8 *dat;
            /* DEBT(FAKE): Reserve output registers before the following assignments. */
            __asm__ volatile("" : "=r"(a0p), "=r"(r3));
            r3 = ACD_V(ComponentTransformNode *, r[SLOT_LEFT_TRANSFORM]);
            r2 = D_01B17EB4;
            /* DEBT(ORDER): Keep r2, r3, a0p live at this point. */
            __asm__("" : "+r"(r2), "+r"(r3) : "r"(a0p));
            a0p = p;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__ volatile("" : "+r"(a0p), "+r"(r2), "+r"(r3) : : "memory");
            *(ComponentTransformNode *volatile *)&a.effect.transform = (ComponentTransformNode *)r3;
            *(AnimationPrograms *volatile *)&a.effect.resource = (AnimationPrograms *)r2;
            par = D_01B00BF0_g1;
            dat = D_01B17E88_g1;
            *(AnimationNode *volatile *)&a.effect.object = (AnimationNode *)leftEffect;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : : "r"(par), "r"(dat), "r"(r3), "m"(a.effect.object) : "memory");
            r3 = (void *)6;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : "+r"(r3) : "r"(par), "r"(dat), "r"(a0p) : "memory");
            *(u8 *volatile *)&p->effect.parent = par;
            *(u8 *volatile *)&p->effect.data = dat;
            p->effect.index = (int)r3;
            func_01B15AE8(a0p);
        }
        a.transform.object = rightTransform;
        p->transform.parent = pBB0;
        p->transform.componentData = D_01B00970;
        {
            /* DEBT(REG): Keep rp available for the position store. */
            register PositionNode *rp __asm__("$5") = ACD_V(PositionNode *, r[SLOT_RIGHT]);
            a.transform.position = rp;
        }
        p->transform.rotation = p940;
        a.transform.scale = glowScale;
        func_01B12B10(p);
        {
            /* DEBT(REG): Keep res available for the resource store. */
            register AnimationPrograms *res __asm__("$3");
            /* DEBT(REG): Form the address in place to avoid a pointer copy. */
            register EffectNode *re __asm__("$2");
            /* DEBT(REG): Pass the message without a late move into a0. */
            register Args *a0p __asm__("$4");
            u8 *par;
            u8 *dat;
                        res = D_01B17EB4_g2;
            par = D_01B00BF0_g2;
            re = &w->rightEffect;
            a0p = p;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__ volatile("" : "+r"(res), "+r"(re), "+r"(a0p) : "r"(par) : "memory");
            *(AnimationNode *volatile *)&a.effect.object = (AnimationNode *)re;
            *(u8 *volatile *)&p->effect.parent = par;
            *(AnimationPrograms *volatile *)&a.effect.resource = res;
            dat = D_01B17E88_g2;
            *(ComponentTransformNode *volatile *)&a.effect.transform = rightTransform;
            /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
            __asm__("" : : "r"(dat), "r"(res), "m"(a.effect.transform) : "memory");
            res = (AnimationPrograms *)6;
            *(u8 *volatile *)&p->effect.data = dat;
            p->effect.index = (int)res;
            func_01B15AE8(a0p);
        }
        w->stage = 20;
        goto again;
    }
    case 20:
        w->delay = 110;
        w->stage = 21;
    case 21:
        if (w->delay <= 0) {
            Args *p = &a;
            /* DEBT(REG): Keep sc in a saved register across the call sequence. */
            register VectorNode *sc __asm__("$18");
            /* DEBT(REG): Keep exf in a saved register across the call sequence. */
            register ComponentTransformNode *exf __asm__("$22");
            /* DEBT(REG): Keep pBF0 in a saved register across the call sequence. */
            register u8 *pBF0 __asm__("$19");
            /* DEBT(REG): Keep be in a saved register across the call sequence. */
            register EffectNode *be __asm__("$20");
            /* DEBT(REG): Keep f1_0 available for the value[3] store. */
            register float f1_0 __asm__("$f20");
            /* DEBT(REG): Keep pBB0 in a saved register across the call sequence. */
            register u8 *pBB0 __asm__("$17");

            {
                /* DEBT(REG): Form the address in place to avoid a pointer copy. */
                register VectorNode *pos __asm__("$4");
                /* DEBT(REG): Pass the message without a late move into a0. */
                register Args *a0p __asm__("$4");
                pos = &w->position;
                /* DEBT(ORDER): Keep pos live at this point. */
                __asm__("" : "+r"(pos));
                pBB0 = D_01B00BB0;
                /* DEBT(ORDER): Keep pos, pBB0, p live at this point. */
                __asm__("" : "+r"(pos), "+r"(pBB0) : "r"(p));
                *(void *volatile *)&r[SLOT_POSITION] = pos;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&a.init.object)[0]), "=r"(sc) : "m"(r[SLOT_POSITION]));
                sc = &w->scale;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(sc), "+r"(pos) : : "memory");
                *(VectorNode *volatile *)&a.init.object = pos;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&p->init.parent)[0]), "=r"(exf) : "m"(a.init.object));
                exf = &w->effectTransform;
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+r"(exf), "=r"(a0p) : : "memory");
                a0p = p;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(a0p) : : "memory");
                p->init.parent = pBB0;
                func_01B10B58(a0p);
            }
            {
                /* DEBT(REG): Keep f0 available for the value[0] store. */
                register float f0 __asm__("$f0");
                /* DEBT(REG): Form the address in place to avoid a pointer copy. */
                register Blur *bl __asm__("$2");
                /* DEBT(REG): Keep f1 available for the value[1] store. */
                register float f1 __asm__("$f1");
                /* DEBT(REG): Keep f2 available for the value[2] store. */
                register float f2 __asm__("$f2");
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__ volatile("" : "=f"(f1_0));
                f1_0 = 1.0f;
                /* DEBT(ORDER): Keep f1_0 live at this point. */
                __asm__ volatile("" : "+f"(f1_0));
                f0 = -15.0f;
                /* DEBT(ORDER): Keep f0 live at this point. */
                __asm__("" : "+f"(f0));
                bl = &w->blur;
                f1 = 19.7f;
                {
                    /* DEBT(REG): Reserve scratch space during address setup. */
                    register u32 ha0 __asm__("$4");
                    /* DEBT(REG): Reserve scratch space during address setup. */
                    register u32 hv1 __asm__("$3");
                    /* DEBT(FAKE): Reserve output registers before the following assignments. */
                    __asm__("" : "+f"(f0), "+r"(bl), "+f"(f1), "=r"(pBF0), "=r"(ha0), "=r"(hv1));
                    f2 = -57.0f;
                    /* DEBT(ORDER): Keep f2 live at this point. */
                    __asm__("" : "+f"(f2));
                    pBF0 = D_01B00BF0;
                    /* DEBT(ORDER): Keep pBF0, ha0, hv1 live at this point. */
                    __asm__("" : "+r"(pBF0) : "r"(ha0), "r"(hv1));
                }
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+f"(f0), "+f"(f1), "+f"(f2) : : "memory");
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(bl), "+r"(pBF0) : : "memory");
                {
                    /* DEBT(REG): Pass the message without a late move into a0. */
                    register Args *a0p __asm__("$4");
                    *(volatile float *)&w->position.value[3] = f1_0;
                    /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                    __asm__("" : "=m"(((u8 *)&w->position.value[0])[0]), "=r"(a0p) : "m"(w->position.value[3]));
                    a0p = p;
                    /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                    __asm__("" : "+r"(a0p) : : "memory");
                    *(volatile float *)&w->position.value[0] = f0;
                    /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                    __asm__("" : "=m"(((u8 *)&w->position.value[1])[0]), "=r"(be) : "m"(w->position.value[0]));
                    be = &w->bodyEffect;
                    /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                    __asm__("" : "+r"(be) : : "memory");
                    *(volatile float *)&w->position.value[1] = f1;
                    *(volatile float *)&w->position.value[2] = f2;
                    *(VectorNode *volatile *)&a.init.object = sc;
                    *(void *volatile *)&r[SLOT_BLUR] = bl;
                    p->init.parent = pBB0;
                    func_01B10B58(a0p);
                }
            }
            {
                /* DEBT(REG): Keep f6 available for the value[3] store. */
                register float f6 __asm__("$f0") = 6.0f;
                /* DEBT(REG): Keep bt available for the componentData store. */
                register void *bt __asm__("$3");
                void *rot;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+f"(f6), "+r"(bt) : : "memory");
                bt = &w->bodyTransform;
                /* DEBT(ORDER): Keep f6 live at this point. */
                __asm__ volatile("" : "+f"(f6));
                {
                    /* DEBT(REG): Pass the message without a late move into a0. */
                    register Args *a0p __asm__("$4");
                    *(volatile float *)&w->scale.value[0] = f1_0;

                    rot = D_01B00940;
                    *(volatile float *)&w->scale.value[1] = f1_0;
                    *(volatile float *)&w->scale.value[2] = f1_0;
                    /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                    __asm__("" : "=m"(((u8 *)&w->scale.value[3])[0]), "=r"(a0p) : "m"(w->scale.value[2]));
                    a0p = p;
                    /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                    __asm__("" : "+r"(a0p) : : "memory");
                    *(volatile float *)&w->scale.value[3] = f6;
                    p->transform.parent = pBB0;
                    a.transform.componentData = bt;
                    {
                        /* DEBT(REG): Keep pv available for the position store. */
                        register VectorNode *pv __asm__("$3") = ACD_V(VectorNode *, r[SLOT_POSITION]);
                        a.transform.position = pv;
                    }
                    p->transform.rotation = rot;
                    a.transform.scale = sc;
                    a.transform.object = exf;
                    func_01B12B10(a0p);
                }
            }
            {
                /* DEBT(REG): Keep res available for the resource store. */
                register AnimationPrograms *res __asm__("$2");
                /* DEBT(REG): Keep dat available for the data store. */
                register u8 *dat __asm__("$3");
                /* DEBT(REG): Keep idx available for the index store. */
                register int idx __asm__("$5");
                /* DEBT(REG): Pass the message without a late move into a0. */
                register Args *a0p __asm__("$4");
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__ volatile("" : "=r"(dat));
                {
                    /* DEBT(REG): Keep the overlay address high halves separate. */
                    register u32 h1 __asm__("$4") = 0x01B10000;
                    /* DEBT(REG): Keep the overlay address high halves separate. */
                    register u32 h2 __asm__("$5") = 0x01B10000;
                    /* DEBT(ORDER): Keep h1, h2 live at this point. */
                    __asm__("" : "+r"(h1), "+r"(h2));
                    res = *(AnimationPrograms **)(h1 + 32436);
                    dat = (u8 *)(h2 + 32392);
                }
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(res), "+r"(dat) : : "memory");
                *(AnimationNode *volatile *)&a.effect.object = (AnimationNode *)be;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&a.effect.transform)[0]), "=r"(idx) : "m"(a.effect.object));
                idx = 7;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(idx) : : "memory");
                *(ComponentTransformNode *volatile *)&a.effect.transform = exf;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&a.effect.resource)[0]), "=r"(a0p) : "m"(a.effect.transform));
                a0p = p;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(a0p) : : "memory");
                *(AnimationPrograms *volatile *)&a.effect.resource = res;
                *(u8 *volatile *)&p->effect.data = dat;
                *(volatile int *)&p->effect.index = idx;
                p->effect.parent = pBF0;
                func_01B15AE8(a0p);
            }
            a.init.object = ACD_V(Blur *, r[SLOT_BLUR]);
            p->init.parent = pBF0;
            func_01B0ABA0(p);
            {
                /* DEBT(REG): Keep f8 available for the finalY store. */
                register float f8 __asm__("$f0") = 8.0f;
                /* DEBT(REG): Keep q in a saved register across the call sequence. */
                register PulseArgs *q __asm__("$18");
                /* DEBT(REG): Keep f2 available for the finalX store. */
                register float f2 __asm__("$f2");
                /* DEBT(REG): Pass the message without a late move into a0. */
                register PulseArgs *a0q __asm__("$4");
                /* DEBT(REG): Keep f4 available for the initialY store. */
                register float f4 __asm__("$f1");
                /* DEBT(REG): Keep tgt available for the target store. */
                register void *tgt __asm__("$2");
                /* DEBT(REG): Keep f15 available for the duration store. */
                register float f15 __asm__("$f0");
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+f"(f8), "=r"(q));
                q = &a.pulse.args;
                /* DEBT(ORDER): Prevent reuse of the earlier pointer expression. */
                HIDE(q);
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+r"(q), "=f"(f2));
                f2 = 2.0f;
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+f"(f2), "=r"(a0q));
                a0q = q;
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+r"(a0q), "=f"(f4));
                f4 = 4.0f;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+f"(f4) : : "memory");
                *(volatile float *)&q->finalY = f8;
                tgt = *(void *volatile *)&w->pulseTarget;
                *(volatile float *)&q->finalX = f2;
                *(volatile float *)&q->initialY = f4;
                *(volatile float *)&q->initialGain = f1_0;
                *(volatile float *)&q->initialX = f1_0;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&a.pulse.args.finalGain)[0]), "=f"(f15) : "m"(q->initialX) : "memory");
                f15 = 15.0f;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+f"(f15) : : "memory");
                *(volatile s32 *)&a.pulse.args.finalGain = 0;
                *(void *volatile *)&a.pulse.args.target = tgt;
                *(volatile float *)&q->duration = f15;
                a.pulse.args.flags = 0;
                func_01B0B758(a0q);
            }
            w->stage = 40;
            goto again;
        }
        break;
    case 40:
        w->delay = 60;
        w->stage = 41;
    case 41:
        w->stage++;
        break;
    case 42:
        if (w->delay <= 0) {
            w->position.value[0] = 5.0f;
            w->position.value[1] = -30.0f;
            w->position.value[2] = -3.0f;
            w->position.value[3] = 1.0f;
            func_01B06C08(w->burst, &w->bodyTransform, &w->position);
            w->stage = 30;
            goto again;
        }
        break;
    case 30:
        w->delay = 177;
        w->stage = 31;
    case 31:
        if (w->delay <= 0) {
            Args *p = &a;

            {
                /* DEBT(REG): Keep f0 available for the color[0] store. */
                register float f0 __asm__("$f0") = 0.0f;
                /* DEBT(REG): Keep fp available for the object store. */
                register Fade *fp __asm__("$3") = &w->fade;
                /* DEBT(REG): Keep f255 available for the target[0] store. */
                register float f255 __asm__("$f1") = 255.0f;
                /* DEBT(REG): Keep m1 available for the mode store. */
                register int m1 __asm__("$5");
                /* DEBT(REG): Keep rate available for the rate store. */
                register float rate __asm__("$f2");
                /* DEBT(REG): Pass the message without a late move into a0. */
                register Args *a0p __asm__("$4");
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+f"(f0), "+r"(fp), "+f"(f255) : : "memory");
                *(volatile float *)&w->fade.color[0] = f0;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&w->fade.target[0])[0]), "=r"(m1) : "m"(w->fade.color[0]));
                m1 = 1;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(m1) : : "memory");
                *(volatile float *)&w->fade.target[0] = f255;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&w->fade.color[3])[0]), "=r"(a0p) : "m"(w->fade.target[0]));
                a0p = p;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(a0p) : : "memory");
                *(volatile float *)&w->fade.color[3] = f0;
                *(volatile float *)&w->fade.color[2] = f0;
                *(volatile float *)&w->fade.color[1] = f0;
                *(volatile float *)&w->fade.target[3] = f255;
                *(volatile float *)&w->fade.target[2] = f255;
                *(volatile float *)&w->fade.target[1] = f255;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=f"(rate), "=m"(((u8 *)&a.fade.object)[0]) : "m"(w->fade.target[1]));
                rate = 0.2f;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+f"(rate) : : "memory");
                a.fade.object = fp;
                p->fade.rate = rate;
                /* DEBT(ORDER): Keep the field access before the next operation. */
                __asm__("" : "+r"(m1) : "m"(p->fade.rate));
                p->fade.mode = m1;
                func_01B0A958(a0p);
            }
            w->delay = 4;
            w->stage++;
        }
        break;
    case 32:
        if (w->delay <= 0) {
            Args *p;

            func_001B5810(21, 0);
            func_001B5810(22, 0);
            w->fade.target[0] = w->fade.target[1] = w->fade.target[2] = w->fade.target[3] = 0.0f;
            r[SLOT_BLUR] = &w->blur;
            p = &a;
            a.fade.object = &w->fade;
            p->fade.rate = 1.0f / 15.0f;
            p->fade.mode = 1;
            func_01B0A9A8(p);
            *(volatile float *)&w->blur.color[0] = 0.0f;
            *(volatile float *)&w->blur.scale[3] = 0.0f;
            *(volatile float *)&w->blur.scale[2] = 0.0f;
            *(volatile float *)&w->blur.scale[1] = 0.0f;
            *(volatile float *)&w->blur.scale[0] = 0.0f;
            *(volatile float *)&w->blur.color[2] = 0.0f;
            *(volatile float *)&w->blur.color[1] = 0.0f;
            *(volatile int *)&a.blur.mode = 0;
            p->blur.object = ACD_V(Blur *, r[SLOT_BLUR]);
            p->blur.rate = 1.0f;
            func_01B0B1A0(p);
            *(volatile float *)&w->scale.value[2] = 1.0f;
            *(volatile float *)&w->scale.value[3] = 0.36f;
            w->effectTransform.componentData = D_01B00970;
            w->effectTransform.position = D_01B008E0;
            w->scale.value[1] = 1.0f;
            w->scale.value[0] = 1.0f;
            if (!(w->bodyEffect.flags & 4)) {
                r[0] = &w->bodyEffect;
                func_01B15C40(&r[0]);
            }
            r[1] = &w->bodyEffect;
            func_01B15B38(&r[1]);
            {
                /* DEBT(REG): Keep exf in a saved register across the call sequence. */
                register ComponentTransformNode *exf __asm__("$22") = &w->effectTransform;
                /* DEBT(REG): Keep res available for the resource store. */
                register AnimationPrograms *res __asm__("$6");
                /* DEBT(REG): Keep par available for the parent store. */
                register u8 *par __asm__("$2");
                /* DEBT(REG): Keep dat available for the data store. */
                register u8 *dat __asm__("$5");
                /* DEBT(REG): Keep idx available for the index store. */
                register int idx __asm__("$3");
                /* DEBT(REG): Pass the message without a late move into a0. */
                register Args *a0p __asm__("$4");
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__ volatile("" : "+r"(exf), "=r"(dat), "=r"(par));
                res = D_01B17EB4;
                /* DEBT(ORDER): Keep res, par live at this point. */
                __asm__("" : "+r"(res) : "r"(par));
                par = D_01B00BF0;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__ volatile("" : "+r"(res), "+r"(par) : "r"(dat) : "memory");
                {
                    /* DEBT(REG): Keep be in a saved register across the call sequence. */
                    register AnimationNode *be __asm__("$20") = (AnimationNode *)&w->bodyEffect;
                    *(AnimationNode *volatile *)&a.effect.object = be;
                }
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__ volatile("" : "=r"(a0p) : "m"(a.effect.object));
                dat = D_01B17E88;
                /* DEBT(ORDER): Keep dat, a0p live at this point. */
                __asm__ volatile("" : "+r"(dat) : "r"(a0p));
                *(u8 *volatile *)&p->effect.parent = par;
                *(ComponentTransformNode *volatile *)&a.effect.transform = exf;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&a.effect.resource)[0]), "=r"(idx) : "m"(a.effect.transform));
                idx = 3;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(idx) : : "memory");
                *(AnimationPrograms *volatile *)&a.effect.resource = res;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&p->effect.data)[0]), "=r"(a0p) : "m"(a.effect.resource));
                a0p = p;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(a0p) : : "memory");
                p->effect.index = idx;
                p->effect.data = dat;
                func_01B15AE8(a0p);
            }
            func_01B08700(&w->spawner, &w->rightLink, &w->bodyTransform, w->pulseTarget);
            w->stage = 50;
            goto again;
        }
        break;
    case 50:
        if (D_01B00D38 >= 170) {
            a.word.value = 0;
            a.word.object = &w->bodyEffect;
            func_01B15A40(&a);
            w->stage++;
        }
        break;
    case 51:
        if (D_01B00D38 >= 410) {
            {
                /* DEBT(REG): Keep be in a saved register across the call sequence. */
                register EffectNode *be __asm__("$20") = &w->bodyEffect;
                /* DEBT(REG): Pass the message without a late move into a0. */
                register Args *p __asm__("$4");
                /* DEBT(REG): Keep one available for the value store. */
                register int one __asm__("$2");
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+r"(be), "=r"(p));
                p = &a;
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+r"(p), "=r"(one));
                one = 1;
                /* DEBT(ORDER): Keep one, be live at this point. */
                __asm__("" : "+r"(one), "+r"(be));
                a.word.object = be;
                p->word.value = one;
                func_01B15A40(p);
            }
            w->stage = 60;
            goto again;
        }
        break;
    case 60:
        w->delay = 125;
        w->stage = 61;
    case 61:
        if (w->delay < 11)
            w->stage++;
        break;
    case 62:
        if (w->delay <= 0) {
            Args *p;
            /* DEBT(REG): Keep origin in a saved register across the call sequence. */
            register float *origin __asm__("$18");
            /* DEBT(REG): Keep sum in a saved register across the call sequence. */
            register float *sum __asm__("$17");
            /* DEBT(REG): Keep k in a saved register across the call sequence. */
            register int k __asm__("$19");
            /* DEBT(REG): Keep n in a saved register across the call sequence. */
            register int n __asm__("$21");
            /* DEBT(REG): Keep effect in a saved register across the call sequence. */
            register EffectNode *effect __asm__("$20");
            /* DEBT(REG): Keep transform in a saved register across the call sequence. */
            register ComponentTransformNode *transform __asm__("$22");
            /* DEBT(REG): Address the centre buffers relative to sp. */
            register u8 *stack __asm__("$29");
            float *result, *position;
            float inverse;
            /* DEBT(REG): Form the address in place to avoid a pointer copy. */
            register float *pv __asm__("$4");
            /* DEBT(REG): Reserve scratch space during address setup. */
            register u32 hv1 __asm__("$3");

            p = &a;
            /* DEBT(ORDER): Prevent reuse of the earlier pointer expression. */
            HIDE(p);
            func_002DD0B0(a.center.origin, D_01B00900);
            k = 0;
            {
                /* DEBT(REG): Keep f1 available for the sum[3] store. */
                register float f1 __asm__("$f0") = 1.0f;
                /* DEBT(ORDER): Keep k, f1 live at this point. */
                __asm__("" : "+r"(k), "+f"(f1));
                pv = w->position.value;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(pv) : "f"(f1) : "memory");
                *(volatile float *)&a.center.sum[0] = 0.0f;
                *(void *volatile *)&r[SLOT_RESULT] = pv;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&a.center.sum[1])[0]), "=r"(n) : "m"(r[SLOT_RESULT]));
                n = 0;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(n) : : "memory");
                a.center.sum[1] = 0.0f;
                a.center.sum[2] = 0.0f;
                p->center.sum[3] = f1;
            }
            /* DEBT(FAKE): the original computes these loop-invariant pointers on both paths around the loop */
            if (0 < D_01B007C0) {
                /* DEBT(ORDER): Keep pv live at this point. */
                __asm__("" : : "r"(pv));
                r[SLOT_POSITION] = &w->position;
                r[SLOT_BLUR] = &w->blur;
                r[SLOT_RELEASE] = &r[3];
                transform = &w->effectTransform;
                /* DEBT(ORDER): Keep the field access before the next operation. */
                __asm__("" : : "m"(r[SLOT_POSITION]), "r"(transform));
                effect = &w->bodyEffect;
                origin = (float *)(stack + 0x30);
                sum = (float *)(stack + 0x20);
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "=r"(hv1), "=r"(pv) : "m"(r[SLOT_POSITION]), "m"(r[SLOT_BLUR]), "m"(r[SLOT_RELEASE]));
            /* DEBT(FAKE): a goto loop, so the loop optimizer does not hoist the stack addresses */
            next:
                {
                    u8 *ptr = &D_01B007C8[k];
                    /* DEBT(ORDER): Keep ptr, hv1, pv live at this point. */
                    __asm__("" : "+r"(ptr) : "r"(hv1), "r"(pv));
                    if (func_001CE920(*ptr)) {
                        /* DEBT(REG): Keep pv0 available for the pv1 store. */
                        register float *pv0 __asm__("$2");
                        /* DEBT(REG): Form the address in place to avoid a pointer copy. */
                        register float *pv1 __asm__("$3");
                        func_001B72F0(*ptr, a.center.position);
                        pv0 = a.center.position;
                        OVL_VEC3_OP("vsub", pv0, pv0, origin);
                        pv1 = pv0;
                        /* DEBT(ORDER): Keep pv1 live at this point. */
                        __asm__("" : "+r"(pv1));
                        OVL_VEC3_OP("vadd", sum, sum, pv1);
                        n++;
                    }
                }
                {
                    /* DEBT(REG): Materialize the integer in the register used by the store. */
                    register int cnt __asm__("$2");
                    /* DEBT(FAKE): Reserve output registers before the following assignments. */
                    __asm__("" : "=r"(hv1));
                    k++;
                    /* DEBT(ORDER): Keep k live at this point. */
                    __asm__("" : "+r"(k));
                    cnt = D_01B007C0;
                    /* DEBT(FAKE): Reserve output registers before the following assignments. */
                    __asm__("" : "+r"(cnt), "=r"(pv) : "r"(hv1));
                    if (k < cnt)
                        goto next;
                }
            } else {
                /* DEBT(REG): Form the address in place to avoid a pointer copy. */
                register VectorNode *p5 __asm__("$5") = &w->position;
                /* DEBT(REG): Form the address in place to avoid a pointer copy. */
                register Blur *b2 __asm__("$2") = &w->blur;
                /* DEBT(REG): Form the address in place to avoid a pointer copy. */
                register void **r3 __asm__("$3") = &r[3];
                r[SLOT_POSITION] = p5;
                r[SLOT_BLUR] = b2;
                r[SLOT_RELEASE] = r3;
                transform = &w->effectTransform;
                effect = &w->bodyEffect;
                origin = (float *)(stack + 0x30);
                sum = (float *)(stack + 0x20);
            }
            inverse = 1.0f / n;
            {
                /* DEBT(REG): Keep pos_a0 available for the pos_v0 store. */
                register float *pos_a0 __asm__("$4") = a.center.position;
                /* DEBT(REG): Keep inv_v0 in its original temporary without a move. */
                register float inv_v0 __asm__("$2");
                /* DEBT(REG): Form the address in place to avoid a pointer copy. */
                register float *res_a1 __asm__("$5");
                /* DEBT(REG): Form the address in place to avoid a pointer copy. */
                register float *pos_v0 __asm__("$2");
                /* DEBT(REG): Keep f25 available for the value[3] store. */
                register float f25 __asm__("$f0");
                VU0_LQC2(31, 0, sum);
                VU0_LQC2(29, 0, pos_a0);
                inv_v0 = inverse;
                VU0_QMTC2(30, inv_v0);
                VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
                VU0_SQC2(29, 0, pos_a0);
                res_a1 = ACD_V(float *, r[SLOT_RESULT]);
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+r"(res_a1), "=r"(pos_v0));
                pos_v0 = pos_a0;
                /* DEBT(ORDER): Keep pos_v0 live at this point. */
                __asm__("" : "+r"(pos_v0));
                OVL_VEC3_OP("vadd", res_a1, origin, pos_v0);
                f25 = 0.7f / 25.0f;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+f"(f25) : : "memory");
                *(volatile float *)&res_a1[3] = 1.0f;
                *(volatile float *)&w->scale.value[2] = 1.0f;
                *(volatile float *)&w->scale.value[3] = f25;
            }
            {
                /* DEBT(REG): Keep flg in its original temporary without a move. */
                register u32 flg __asm__("$2") = w->bodyEffect.flags;
                /* DEBT(REG): Keep vp available for the position store. */
                register VectorNode *vp __asm__("$3") = ACD_V(VectorNode *, r[SLOT_POSITION]);
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(flg), "+r"(vp) : : "memory");
                flg &= 4;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(flg) : : "memory");
                *(volatile float *)&w->scale.value[0] = 1.0f;
                *(VectorNode *volatile *)&w->effectTransform.position = vp;
                w->scale.value[1] = 1.0f;
                if (!flg) {
                    r[2] = effect;
                    func_01B15C40(&r[2]);
                }
            }
            r[3] = effect;
            i = 0;
            func_01B15B38(ACD_V(void **, r[SLOT_RELEASE]));
            {
                /* DEBT(REG): Keep res available for the resource store. */
                register AnimationPrograms *res __asm__("$6");
                /* DEBT(REG): Keep par available for the parent store. */
                register u8 *par __asm__("$2");
                /* DEBT(REG): Keep dat available for the data store. */
                register u8 *dat __asm__("$3");
                /* DEBT(REG): Keep idx available for the index store. */
                register int idx __asm__("$5");
                /* DEBT(REG): Pass the message without a late move into a0. */
                register Args *a0p __asm__("$4");
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__ volatile("" : "=r"(dat), "=r"(par), "=r"(idx) : "r"(i));
                {
                    /* DEBT(REG): Keep the overlay address high halves separate. */
                    register u32 h1 __asm__("$4") = 0x01B10000;
                    /* DEBT(REG): Keep the overlay address high halves separate. */
                    register u32 h2 __asm__("$5") = 0x01B00000;
                    /* DEBT(ORDER): Keep h1, h2 live at this point. */
                    __asm__("" : "+r"(h1), "+r"(h2));
                    res = *(AnimationPrograms **)(h1 + 32436);
                    par = (u8 *)(h2 + 3056);
                }
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__ volatile("" : "+r"(res), "+r"(par) : "r"(dat) : "memory");
                *(AnimationNode *volatile *)&a.effect.object = (AnimationNode *)effect;
                dat = D_01B17E88;
                *(u8 *volatile *)&p->effect.parent = par;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(dat) : "r"(idx), "m"(p->effect.parent) : "memory");
                *(ComponentTransformNode *volatile *)&a.effect.transform = transform;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&a.effect.resource)[0]), "=r"(idx) : "m"(a.effect.transform));
                idx = 8;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(idx) : : "memory");
                *(AnimationPrograms *volatile *)&a.effect.resource = res;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&p->effect.data)[0]), "=r"(a0p) : "m"(a.effect.resource));
                a0p = p;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(a0p) : : "memory");
                p->effect.data = dat;
                p->effect.index = idx;
                func_01B15AE8(a0p);
            }
            func_002D02E8(D_01B0070C, 21, 25, 2);
            {
                /* DEBT(REG): Avoid a floating-point move before using f200. */
                register float f200 __asm__("$f0") = 200.0f;
                /* DEBT(REG): Pass the message without a late move into a0. */
                register Args *a0p __asm__("$4");
                /* DEBT(REG): Keep bl available for the object store. */
                register Blur *bl __asm__("$2");
                /* DEBT(REG): Avoid a floating-point move before using f128. */
                register float f128 __asm__("$f1");
                /* DEBT(REG): Keep f02 available for the rate store. */
                register float f02 __asm__("$f2");
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+f"(f200), "=r"(a0p));
                a0p = p;
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+r"(a0p), "=r"(bl));
                bl = ACD_V(Blur *, r[SLOT_BLUR]);
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+r"(bl), "=f"(f128));
                f128 = 128.0f;
                /* DEBT(FAKE): Reserve output registers before the following assignments. */
                __asm__("" : "+f"(f128), "=f"(f02));
                f02 = 0.02f;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+f"(f02) : : "memory");
                *(volatile float *)&v[2] = f200;
                *(volatile float *)&v[3] = f128;
                *(volatile float *)&v[0] = f200;
                *(volatile float *)&v[1] = f200;
                *(Blur *volatile *)&a.tint.object = bl;
                *(volatile float *)&p->tint.rate = f02;
                a.tint.color = v;
                a.tint.mode = 0;
                func_01B0AA80(a0p);
            }
            if (0 < w->beamCount) for (; i < w->beamCount; i++)
                func_01B06F40(&w->sparks[i], w->beams[i]);
            w->delay = 90;
            w->stage++;
        }
        break;
    case 63:
        if (w->delay <= 0) {
            if (func_002D0570(2) == 0) {
                /* DEBT(REG): Keep p in a saved register across the call sequence. */
                register Args *p __asm__("$17");
                /* DEBT(REG): Keep effect in a saved register across the call sequence. */
                register EffectNode *effect __asm__("$23");
                ResourceNode *chime;

                {
                    /* DEBT(REG): Keep bl available for the object store. */
                    register Blur *bl __asm__("$2") = &w->blur;
                    /* DEBT(REG): Keep m1 available for the mode store. */
                    register int m1 __asm__("$3");
                    /* DEBT(REG): Pass the message without a late move into a0. */
                    register Args *a0p __asm__("$4");
                    float f1;
                    /* DEBT(FAKE): Reserve output registers before the following assignments. */
                    __asm__("" : "+r"(bl), "=r"(p));
                    p = &a;
                    /* DEBT(ORDER): Prevent reuse of the earlier pointer expression. */
                    HIDE(p);
                    /* DEBT(FAKE): Reserve output registers before the following assignments. */
                    __asm__("" : "+r"(p), "=r"(m1) : : "memory");
                    *(Blur *volatile *)&a.tint.object = bl;
                    m1 = 1;
                    /* DEBT(FAKE): Reserve output registers before the following assignments. */
                    __asm__("" : "+r"(m1), "=f"(f1) : "m"(a.tint.object));
                    f1 = 1.0f;
                    /* DEBT(FAKE): Reserve output registers before the following assignments. */
                    __asm__("" : "+f"(f1), "=r"(a0p));
                    a0p = p;
                    /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                    __asm__("" : "+r"(a0p) : : "memory");
                    *(volatile int *)&p->tint.mode = m1;
                    a.tint.color = v;
                    p->tint.rate = f1;
                    func_01B0AA80(a0p);
                    w->leftTransform.position = &w->position;
                    *(volatile float *)&w->glowScale.value[2] = f1;
                    *(volatile float *)&w->glowScale.value[3] = 0.07f;
                    *(volatile float *)&w->glowScale.value[0] = f1;
                    *(volatile float *)&w->glowScale.value[1] = f1;
                }
                ((VectorNode *)w->leftTransform.scale)->value[3] *= 0.9f * 0.8f;
                if (!(w->leftEffect.flags & 4)) {
                    effect = &w->leftEffect;
                    r[4] = effect;
                    func_01B15C40(&r[4]);
                } else {
                    effect = &w->leftEffect;
                }
                r[5] = effect;
                func_01B15B38(&r[5]);
                {
                    /* DEBT(REG): Keep res available for the resource store. */
                    register AnimationPrograms *res __asm__("$7");
                    /* DEBT(REG): Keep par available for the parent store. */
                    register u8 *par __asm__("$3");
                    /* DEBT(REG): Keep xf available for the transform store. */
                    register ComponentTransformNode *xf __asm__("$2");
                    /* DEBT(REG): Keep dat available for the data store. */
                    register u8 *dat __asm__("$5");
                    /* DEBT(REG): Keep idx available for the index store. */
                    register int idx __asm__("$6");
                    /* DEBT(REG): Pass the message without a late move into a0. */
                    register Args *a0p __asm__("$4");
                    chime = &w->chime;
                    /* DEBT(ORDER): Keep chime live at this point. */
                    __asm__ volatile("" : "+r"(chime));
                    res = D_01B17EB4;
                    par = D_01B00BF0;
                    /* DEBT(FAKE): Reserve output registers before the following assignments. */
                    __asm__ volatile("" : "+r"(res), "+r"(par), "=r"(xf) : "r"(chime) : "memory");
                    *(AnimationNode *volatile *)&a.effect.object = (AnimationNode *)effect;
                    xf = &w->leftTransform;
                    *(u8 *volatile *)&p->effect.parent = par;
                    /* DEBT(ORDER): Keep the field access before the next operation. */
                    __asm__ volatile("" : : "m"(p->effect.parent));
                    dat = D_01B17E88;
                    *(ComponentTransformNode *volatile *)&a.effect.transform = xf;
                    /* DEBT(ORDER): Keep the field access before the next operation. */
                    __asm__("" : "+r"(dat) : "m"(a.effect.transform));
                    *(AnimationPrograms *volatile *)&a.effect.resource = res;
                    /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                    __asm__("" : "=m"(((u8 *)&p->effect.data)[0]), "=r"(idx) : "m"(a.effect.resource));
                    idx = 12;
                    /* DEBT(FAKE): Reserve output registers before the following assignments. */
                    __asm__("" : "+r"(idx), "=r"(a0p));
                    a0p = p;
                    /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                    __asm__("" : "+r"(a0p) : : "memory");
                    *(u8 *volatile *)&p->effect.data = dat;
                    *(volatile int *)&p->effect.index = idx;
                    /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                    __asm__("" : "=m"(((u8 *)&a.effect.index)[1]), "=r"(i) : "m"(p->effect.index));
                    i = 0;
                    func_01B15AE8(a0p);
                }
                {
                    /* DEBT(REG): Keep par available for the parent store. */
                    register u8 *par __asm__("$4") = D_01B00BB0;
                    ((ResourceNodeInit *)p)->parent = par;
                    ((ResourceNodeInit *)p)->source = D_01B00970;
                    ((ResourceNodeInit *)p)->target = D_01B008E0;
                    *(struct Oef2Hdr **)&a.resource.resource = D_01B0070C;
                    ((ResourceNodeInit *)p)->index = 3;
                    *(ResourceNode **)&a.resource.object = chime;
                    func_01B15278(p);
                }
                {
                    /* DEBT(REG): Keep cf in its original temporary without a move. */
                    register u32 cf __asm__("$2") = w->chime.flags;
                    /* DEBT(REG): Pass the message without a late move into a0. */
                    register Args *a0p __asm__("$4") = p;
                    /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                    __asm__("" : "+r"(cf), "+r"(a0p) : : "memory");
                    *(void *volatile *)&a.word.object = chime;
                    *(volatile u32 *)&w->chime.flags = cf | 6;
                    a.word.value = 0;
                    func_01B15240(a0p);
                }
                for (; i < w->beamCount; i++)
                    w->sparks[i].delay = 50;
                w->delay = 62;
                w->stage++;
            }
        }
        break;
    case 64:
        if (w->delay <= 0) {
            /* DEBT(REG): Keep effect in a saved register across the call sequence. */
            register EffectNode *effect __asm__("$23");

            if (!(w->leftEffect.flags & 4)) {
                effect = &w->leftEffect;
                r[6] = effect;
                func_01B15C40(&r[6]);
            } else {
                effect = &w->leftEffect;
            }
            r[7] = effect;
            func_01B15B38(&r[7]);
            func_002D02E8(D_01B00708, 0, 1, 2);
            {
                /* DEBT(REG): Keep st available for the stage store. */
                register u32 st __asm__("$3") = w->stage + 1;
                /* DEBT(ORDER): Keep st live at this point. */
                __asm__("" : "+r"(st));
                w->stage = st;
            }
        }
        break;
    case 65:
        if (func_002D0570(2) == 0) {
            {
                /* DEBT(REG): Keep res available for the resource store. */
                register AnimationPrograms *res __asm__("$8");
                /* DEBT(REG): Keep f05 available for the value[3] store. */
                register float f05 __asm__("$f0");
                /* DEBT(REG): Keep obj available for the object store. */
                register AnimationNode *obj __asm__("$6");
                /* DEBT(REG): Keep par available for the parent store. */
                register u8 *par __asm__("$3");
                /* DEBT(REG): Keep p available for the a0p store. */
                register Args *p __asm__("$2");
                /* DEBT(REG): Keep xf available for the transform store. */
                register ComponentTransformNode *xf __asm__("$7");
                /* DEBT(REG): Keep dat available for the data store. */
                register u8 *dat __asm__("$5");
                /* DEBT(REG): Pass the message without a late move into a0. */
                register Args *a0p __asm__("$4");
                res = D_01B17EB4;
                f05 = 0.05f;
                obj = (AnimationNode *)&w->leftEffect;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__ volatile("" : "+r"(res), "+f"(f05), "+r"(obj) : : "memory");
                *(volatile float *)&w->glowScale.value[3] = f05;
                /* DEBT(ORDER): Keep the field access before the next operation. */
                __asm__ volatile("" : : "m"(w->glowScale.value[3]));
                par = D_01B00BF0;
                p = &a;
                /* DEBT(ORDER): Prevent reuse of the earlier pointer expression. */
                HIDE(p);
                *(AnimationNode *volatile *)&a.effect.object = obj;
                /* DEBT(ORDER): Keep the field access before the next operation. */
                __asm__("" : "+r"(p), "+r"(par) : "m"(a.effect.object));
                xf = &w->leftTransform;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(par), "+r"(p), "+r"(xf) : : "memory");
                *(u8 *volatile *)&p->effect.parent = par;
                /* DEBT(ORDER): Keep the field access before the next operation. */
                __asm__ volatile("" : : "m"(p->effect.parent));
                dat = D_01B17E88;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(dat) : : "memory");
                *(ComponentTransformNode *volatile *)&a.effect.transform = xf;
                *(AnimationPrograms *volatile *)&a.effect.resource = res;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&p->effect.data)[0]), "=r"(a0p) : "m"(a.effect.resource));
                a0p = p;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(a0p) : : "memory");
                *(u8 *volatile *)&p->effect.data = dat;
                /* DEBT(FAKE): Model a partial store to preserve field ordering. */
                __asm__("" : "=m"(((u8 *)&a.effect.index)[0]), "=r"(i) : "m"(p->effect.data));
                i = 0;
                /* DEBT(ORDER): Keep memory accesses on their original side of register setup. */
                __asm__("" : "+r"(i) : : "memory");
                a.effect.index = 0;
                func_01B15AE8(a0p);
            }
            if (w->beamCount > 0) {
                do {
                    w->sparks[i].delay = 10000;
                    i++;
                } while (i < w->beamCount);
            }
            w->delay = 90;
            w->stage++;
        }
        break;
    case 66:
        if (w->delay <= 0) {
            w->stage = 10000;
            goto again;
        }
        break;
    case 10000: {
        Args *p = &a;

        w->blur.scale[2] = 1.0f;
        w->blur.scale[1] = 1.0f;
        w->blur.scale[0] = 1.0f;
        w->blur.color[2] = 1.0f;
        w->blur.color[1] = 1.0f;
        w->blur.color[0] = 1.0f;
        w->blur.scale[3] = 1.0f;
        w->blur.color[3] = 1.0f;
        a.blur.object = &w->blur;
        p->blur.rate = 0.05f;
        p->blur.scale = 1.0f;
        a.blur.mode = 0;
        func_01B0B220(p);
        w->stage++;
        break;
    }
    case 10001:
        if (w->follower.state == 20000 && w->spawner.state == 20000 && (w->leftEffect.flags & 4)) {
            r[8] = w->camera;
            func_01B0BD18(&r[8]);
            r[9] = w->camera;
            func_01B0BBD8(&r[9]);
            {
                /* DEBT(REG): Form the address in place to avoid a pointer copy. */
                register Task *tv __asm__("$4") = ACD_V(Task *, r[SLOT_TASK]);
                /* DEBT(ORDER): Keep tv live at this point. */
                __asm__("" : "+r"(tv));
                r[10] = tv->task;
            }
            func_01B16B40(&r[10]);
            func_00293F10(1);
            r[11] = D_01B00C60;
            func_01B0A660(&r[11]);
            r[12] = D_01B00C60;
            func_01B0A090(&r[12]);
        }
        break;
    }
    if (w->stage >= 60 && w->stage < 10000)
        func_002DD0B0(w->position.value, D_01B00D10);
    w->tick++;
    w->delay--;
}
