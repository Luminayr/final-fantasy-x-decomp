#include "effect_character.h"
#include "particle_tracker.h"
#include "model_light_fade.h"
#include "blur_node.h"
#include "color_transition.h"
#include "character_node_init.h"
#include "particle_node_init.h"
#include "effect_resource_nodes.h"
#include "scene_translation.h"
#include "scene_controller_state.h"
#include "scene_animation_restart.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    u8 pad1C[0x0C];
    s32 totalFrames;        /* 0x28 */
    s32 stateFrames;        /* 0x2C */
    float vec30[4]; /* 0x30 */
    float vec40[4]; /* 0x40 */
} ObjB4A0;

typedef struct {
    void *p0;
    ObjB4A0 *obj;
} ArgB4A0;

typedef struct {
    u8 pad00[0x16B0];
    float vec16B0[4];
} Table5450;

typedef BlurPositionNode Node30;

extern struct Oef2Hdr *D_01B00848;
extern s32 D_01B00850[2];
extern ParticlePathTiming D_01B00860;
extern ParticlePathTiming D_01B008B0;
extern s32 D_01B00908;
extern u8 D_01B00918;
extern u8 D_01B00A30[];
extern u8 D_01B00A60[];
extern ComponentTransformNode D_01B00AC0;
extern u8 D_01B00D00[];
extern P6Node D_01B00D20;
extern ParticleNode D_01B00D40;
struct Pool;
extern struct Pool D_01B00D80;
extern struct Pool D_01B01FE0;
extern ParticleNode D_01B05130;
extern ParticleNode D_01B05190;
extern LinkedEffectNode D_01B051F0[2];
extern ParticleTracker D_01B05290[2];
extern Table5450 D_01B05450;
extern SceneCharacterTransform D_01B06BF0;
extern ModelLight D_01B06D50;
extern u8 D_01B06E10[];
extern BlurNode D_01B06E50;
extern ColorTransition D_01B06F50;
extern P5Chr D_01B07010;
extern P5Chr D_01B070B0;
extern SceneTranslation D_01B07150;
extern u8 D_01B071A0[];
extern Node30 D_01B07290[9];
extern u8 D_01B07770[];
extern ComponentTransformNode D_01B077D0[6];
extern AnimationNode D_01B08CD0[6];
extern ResourceNode D_01B09B40[3];
extern SceneControllerState D_01B09BE8; /* Updated by func_01B0A478. */
extern u8 D_01B09C20[];
extern s32 D_01B09C38; /* State at D_01B09C20 + 0x18. */
extern SceneControllerState D_01B09C68; /* Updated by func_01B0AA28. */
extern u8 D_01B1B400[];
extern AnimationPrograms *D_01B1B42C;

extern void func_0014D3F0(s32, s32, s32);
extern s32 func_001AF358(void);
extern int func_001B6790(int, float *);
extern int MsSetChrPos(u8, float *);
extern int func_001C5E90(s32, s32, s32);
extern void MsEffectEndMotion(s32, s32);
extern int MsGetSummonerNum(int);
extern void func_00282060(struct Pool *, u8, u8);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B0A910(void *, void *, void *, void *, void *, void *);

extern void func_01B0CD80(ParticleTrackerInit *);
extern void func_01B0CE00(ParticleTracker **);
extern void func_01B0CF28(ParticleTracker **);
extern void func_01B0EAC8(ParticleNodeInit *);
extern void func_01B0EB88(ParticleNode **);
extern void func_01B0ED70(ParticleNode **);
extern void func_01B0EDD8(LinkedEffectInit *);
extern void func_01B0EE48(LinkedEffectNode **);
extern void func_01B0EF98(LinkedEffectNode **);
extern void func_01B0F020(BlurNodeInit *);
extern void func_01B0F0A8(BlurNode **);
extern void func_01B0F678(BlurNode **);
extern void func_01B0F6E0(ColorAndScalarFade *);

extern void func_01B0F768(ColorTransitionInit *);
extern void func_01B0F9B0(ColorTransitionMessage *);
typedef struct {
    P5Chr *object;
    s32 bone;
    float *position;
} BonePositionMessage;

extern void func_01B108E8(BonePositionMessage *);

extern void func_01B10DF0(CharacterNodeInit *);
extern void func_01B10E90(P5Chr **);
extern void func_01B10F98(P5Chr **);
extern void func_01B13DA0(LightFadeWithThreshold *);
typedef struct {
    Node30 *node;
    void *parent;
} ScaleNodeInit;

extern void func_01B14848(ScaleNodeInit *);
extern void func_01B14D18(SceneTranslationInit *);

extern void func_01B16068(ComponentTransformInit *);
extern void func_01B160B8(ComponentTransformNode **);
typedef struct {
    ComponentTransformNode *node;
    u8 changed; /* Written by the callback before it visits the transform components. */
    u8 value;
} NodeValueMessage;

extern void func_01B160F0(NodeValueMessage *);
extern void func_01B16160(ComponentTransformNode **);
extern void func_01B17920(TransformNodeInit *);

extern void func_01B18798(ResourceCountdown *);
extern void func_01B187D0(ResourceNodeInit *);
extern void func_01B19040(AnimationNodeInit *);
extern void func_01B19090(AnimationNode **);
extern void func_01B19198(AnimationNode **);
extern void func_01B1A098(void *);

typedef union {
    BlurNodeInit blur;
    ParticleTrackerInit trackerInit;
    LinkedEffectInit linkedInit;
    SceneTranslationInit positionInit;
    ScaleNodeInit scaleInit;
    ParticleNodeInit particle;
    ComponentTransformInit transform;
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
        void *p18;
    } p;
    CharacterNodeInit character;
    BonePositionMessage bonePosition;
    NodeValueMessage nodeValue;
    ColorTransitionInit colorInit;
    ColorTransitionMessage color;
    ColorAndScalarFade colorFade;
    LightFadeWithThreshold lightFade;
    ResourceCountdown countdown;
    ResourceNodeInit resource;
    AnimationNodeInit animation;
    TransformNodeInit nodeInit;
    struct {
        float v0[4];
        float v10[4];
    } v;
} Msg50;

void func_01B0B4A0(ArgB4A0 *arg)
{
    /* DEBT(FAKE): Reserve the unused prefix before the shared message at retail sp+0x50. */
    u8 pad00[0x50];
    Msg50 m50;
    AnimationNode *m70;
    AnimationNode *m74;
    AnimationNode *m78;
    ComponentTransformNode *m7C;
    ComponentTransformNode *m80;
    AnimationNode *m84;
    AnimationNode *m88;
    AnimationNode *m8C;
    BlurNode *m90;
    BlurNode *m94;
    AnimationNode *m98;
    AnimationNode *m9C;
    AnimationNode *mA0;
    AnimationNode *mA4;
    ParticleTracker *mA8;
    ParticleTracker *mAC;
    ParticleTracker *mB0;
    ParticleTracker *mB4;
    ParticleNode *mB8;
    ParticleNode *mBC;
    ParticleNode *mC0;
    ParticleNode *mC4;
    LinkedEffectNode *mC8;
    LinkedEffectNode *mCC;
    LinkedEffectNode *mD0;
    LinkedEffectNode *mD4;
    P5Chr *mD8;
    P5Chr *mDC;
    void *mE0;
    ComponentTransformNode *p7e60 = &D_01B077D0[5];
    Node30 *p7290 = &D_01B07290[0];
    BlurNode *p6e50 = &D_01B06E50;
    Table5450 *p5450 = &D_01B05450;
    struct Pool *p0d80 = &D_01B00D80;
    Node30 *p7380 = p7290 + 5;
    AnimationNode *p91d0 = &D_01B08CD0[5];
    Node30 *p73e0 = p7290 + 7;
    ObjB4A0 *s4 = arg->obj;
    Node30 *p7320 = p7290 + 3;
    Node30 *p73b0 = p7290 + 6;
    u8 *p7770 = D_01B07770;
    ComponentTransformNode *p77d0 = &D_01B077D0[0];
    ColorTransition *p6f50 = &D_01B06F50;
    ComponentTransformNode *p7bc0 = &D_01B077D0[3];
    ComponentTransformNode *p7d10 = &D_01B077D0[4];
    P5Chr *p7010 = &D_01B07010;
    AnimationNode *p8cd0 = &D_01B08CD0[0];
    ParticleNode *p5130 = &D_01B05130;
    Node30 *p7410 = p7290 + 8;
    AnimationNode *p8ed0 = &D_01B08CD0[2];
    ParticleNode *p5190 = &D_01B05190;
    struct Pool *p1fe0 = &D_01B01FE0;
    u8 *p6e10 = D_01B06E10;
    AnimationNode *p90d0 = &D_01B08CD0[4];
    ParticleTracker *p5290 = &D_01B05290[0];
    P5Chr *p70b0 = &D_01B070B0;
    ModelLight *p6d50 = &D_01B06D50;
    ComponentTransformNode *p7920 = &D_01B077D0[1];
    Node30 *p72c0 = p7290 + 1;
    SceneCharacterTransform *p6bf0 = &D_01B06BF0;
    AnimationNode *p8fd0 = &D_01B08CD0[3];
    SceneTranslation *p7150 = &D_01B07150;
    ComponentTransformNode *p7a70 = &D_01B077D0[2];
    LinkedEffectNode *p5240 = &D_01B051F0[1];
    Node30 *p72f0 = p7290 + 2;
    u8 *p71a0 = D_01B071A0;
    ParticleTracker *p52d0 = &D_01B05290[1];
    LinkedEffectNode *p51f0 = &D_01B051F0[0];
    ParticlePathTiming *p0860 = &D_01B00860;
    ParticlePathTiming *p08b0 = &D_01B008B0;

retry:
    switch (s4->state) {
        case 0:
            if (MsGetSummonerNum(D_01B00908) == 0xFF) {
                Msg50 *m = &m50;
                m->character.parent = D_01B00D00;
                m->character.characterId = 1;
                m50.character.object = p7010;
                m50.character.flags = 0;
                func_01B10DF0(&m->character);
            } else {
                s32 v = MsGetSummonerNum(D_01B00908);
                Msg50 *m = &m50;
                m->character.parent = D_01B00D00;
                m50.character.characterId = v;
                m50.character.flags = 0;
                m50.character.object = p7010;
                func_01B10DF0(&m->character);
            }
            {
                Msg50 *m = &m50;
                m50.v.v10[0] = 0.0f;
                m50.v.v10[1] = 0.0f;
                m50.v.v10[2] = 0.0f;
                m50.v.v10[3] = 0.0f;
                func_001B6790(D_01B00918, s4->vec30);
                func_002DD0B0(s4->vec40, p5450->vec16B0);
                if (func_001AF358() == 0x01590000) {
                    m50.v.v10[2] += 80.0f;
                    func_002DD020(m->v.v0, s4->vec30, m50.v.v10);
                    MsSetChrPos(D_01B00918, m->v.v0);
                    func_002DD020(p5450->vec16B0, p5450->vec16B0, m50.v.v10);
                }
            }
            s4->state = 10;
            /* fallthrough */
        case 10: {
            Msg50 *m = &m50;
            m->nodeInit.position = D_01B00A30;
            m->nodeInit.parent = &D_01B00D20;
            m->nodeInit.scale = D_01B00A60;
            m50.nodeInit.object = &p6bf0->node;
            m50.nodeInit.rotation = p7770;
            func_01B17920(&m->nodeInit);
            {
                SceneTranslationInit *tr = &m50.positionInit;
                p6bf0->character = p70b0->chr;
                tr->parent = &D_01B00D20;
                p6bf0->joint = 114;
                m50.positionInit.object = p7150;
                m50.positionInit.source = &p6bf0->node;
                func_01B14D18(&m->positionInit);
            }
            {
                LinkedEffectInit *message = &m50.linkedInit;
                p7150->translation[0] = -0.25f;
                message->parent = D_01B00D00;
                m->linkedInit.node = p51f0;
                p7150->translation[1] = 4.0f;
                m50.linkedInit.source = p6e10;
                p7150->translation[2] = -0.1f;
                m50.linkedInit.link = 0;
                func_01B0EDD8(message);
            }
            m->linkedInit.parent = D_01B00D00;
            m->linkedInit.node = p5240;
            m50.linkedInit.source = p71a0;
            m50.linkedInit.link = p51f0;
            func_01B0EDD8(&m->linkedInit);
            func_00282060(p0d80, 1, 96);
            func_00282060(p1fe0, 4, 64);

            m->particle.node = p5130;
            m50.particle.p4C = p5240;
            m->particle.parent = &D_01B00D40;
            m50.particle.p44 = p7150;
            m50.particle.pool = p0d80;
            m50.particle.p40 = p0860;
            m50.particle.p48 = p6bf0;
            func_01B0EAC8(&m->particle);

            m->particle.parent = &D_01B00D40;
            m50.particle.node = p5190;
            m50.particle.p4C = p5240;
            m50.particle.p44 = p7150;
            m50.particle.pool = p1fe0;
            m50.particle.p40 = p08b0;
            m50.particle.p48 = p6bf0;

            func_01B0EAC8(&m->particle);
            m->trackerInit.parent = &D_01B00D40;
            m->trackerInit.node = p5290;
            m50.trackerInit.particle = p5130;
            func_01B0CD80(&m->trackerInit);
            m->trackerInit.parent = &D_01B00D40;
            m->trackerInit.node = p52d0;
            m50.trackerInit.particle = p5130;

            func_01B0CD80(&m->trackerInit);
            func_01B0A910(D_01B09C20, p5130, p5190, p51f0, p5240, p5290);
            s4->stateFrames = 0;
            s4->state++;
            /* fallthrough */
        }
        case 11: {
            Msg50 *m = &m50;
            m50.scaleInit.node = p7290;
            m->scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            m->transform.parent = D_01B00D00;
            m->transform.object = p77d0;
            m->transform.componentData = &D_01B00AC0;
            p7290->v.x = 1.0f;
            p7290->v.y = 1.0f;
            m50.transform.position = p7150;
            p7290->v.w = 0.080000006f;
            m50.transform.rotation = p7770;
            m50.transform.scale = p7290;
            p7290->v.z = 1.0f;
            func_01B16068(&m->transform);
            s4->state++;
            /* fallthrough */
        }
        case 12: {
            Msg50 *m = &m50;
            ComponentTransformInit *transform = &m50.transform;
            m50.scaleInit.node = p73e0;
            m->scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            m->scaleInit.parent = D_01B00D00;
            p73e0->v.w = 0.05f;
            p73e0->v.x = 1.0f;
            p73e0->v.y = 1.0f;
            p73e0->v.z = 1.0f;
            m50.scaleInit.node = p73b0;
            func_01B14848(&m->scaleInit);
            m->bonePosition.object = p70b0;
            m50.bonePosition.bone = D_01B00850[1];
            m50.bonePosition.position = &p73b0->v.x;
            func_01B108E8(&m->bonePosition);
            transform->parent = D_01B00D00;
            m->transform.object = p7d10;
            p73b0->v.w = 1.0f;
            transform->componentData = &D_01B00AC0;
            m50.transform.position = p73b0;
            m50.transform.rotation = p7770;
            /* DEBT(FAKE): The empty output keeps the component store after W.
             * The actual scale store uses the stack slot in the call delay slot. */
            asm("" : "=m"(m->transform.scale));
            m50.transform.scale = p73e0;
            func_01B16068(transform);
            s4->state++;
            /* fallthrough */
        }
        case 13: {
            Msg50 *m = &m50;
            ComponentTransformInit *transform = &m50.transform;
            m50.scaleInit.node = p7380;
            m->scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            m50.bonePosition.bone = D_01B00850[0];
            m->bonePosition.object = p70b0;
            m50.bonePosition.position = &p7380->v.x;
            func_01B108E8(&m->bonePosition);
            {
                register u8 *obj13 asm("$7");
                register float f13 asm("$f0");
                register u8 *pos13 asm("$3");
                register ComponentTransformNode *c13 asm("$2");
                register u8 *rot13 asm("$5");
                register ComponentTransformInit *arg13 asm("$4");
                obj13 = (u8 *)0x01B00000;
                asm volatile("" : "+r"(obj13));
                *(void *volatile *)&m->transform.parent = D_01B00D00;
                f13 = 1.0f;
                asm volatile("" : "+f"(f13));
                obj13 += 0x7BC0;
                asm volatile("" : "+r"(obj13));
                pos13 = (u8 *)0x01B00000;
                asm volatile("" : "+r"(pos13));
                *(void *volatile *)&m50.transform.object = obj13;
                pos13 += 0x7380;
                asm volatile("" : "+r"(pos13));
                c13 = &D_01B00AC0;
                asm volatile("" : "+r"(c13));
                rot13 = (u8 *)0x01B00000;
                asm volatile("" : "+r"(rot13));
                *(volatile float *)(pos13 + 0x2C) = f13;
                *(void *volatile *)&transform->componentData = c13;
                asm volatile("" : "+r"(rot13) : "m"(transform->componentData));
                rot13 += 0x7770;
                asm volatile("" : "+r"(rot13));
                arg13 = transform;
                asm volatile("" : "+r"(arg13));
                *(void *volatile *)&m50.transform.position = pos13;
                *(void *volatile *)&m50.transform.rotation = rot13;
                m50.transform.scale = p73e0;
                func_01B16068(arg13);
            }
            s4->state = 20;
            goto retry;
        }
        case 20:
            s4->stateFrames = 0;
            s4->state = 21;
            /* fallthrough */
        case 21:
            s4->state++;
            /* fallthrough */
        case 22: {
            Msg50 *m = &m50;
            m50.scaleInit.node = p72c0;
            m->scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            {
                /* DEBT(REG): Keep the component address in v0 until the transform command stores it. */
                register ComponentTransformNode *component asm("$2") = &D_01B00AC0;
                m->transform.parent = D_01B00D00;
                m50.transform.object = p7920;
                m->transform.componentData = component;
                p72c0->v.x = 1.0f;
                p72c0->v.y = 1.0f;
                p72c0->v.z = 1.0f;
                p72c0->v.w = 0.03f;
                m50.transform.position = p7150;
                m50.transform.rotation = p7770;
                m50.transform.scale = p72c0;
            }
            func_01B16068(&m->transform);
            s4->stateFrames = 0;
            s4->state++;
            /* fallthrough */
        }
        case 23:
            s4->state++;
            /* fallthrough */
        case 24:
            s4->state = 30;
            goto retry;
        case 30:
            s4->state = 31;
            s4->stateFrames = 0;
            /* fallthrough */
        case 31:
            s4->stateFrames = 0;
            s4->state++;
            /* fallthrough */
        case 32: {
            Msg50 *m = &m50;
            m->colorInit.transition = p6f50;
            m->colorInit.parent = (P6Node *)&D_01B00D40;
            func_01B0F768(&m->colorInit);
            p6f50->current.a = 128.0f;
            p6f50->current.b = 255.0f;
            /* DEBT(ORDER): Store the scale parent before writing the current alpha. */
            *(void *volatile *)&m->scaleInit.parent = D_01B00D00;
            p6f50->current.g = 255.0f;
            p6f50->current.r = 255.0f;
            p6f50->target.b = 255.0f;
            p6f50->target.g = 255.0f;
            p6f50->target.a = 0.0f;
            m50.scaleInit.node = p72f0;
            p6f50->target.r = 255.0f;
            func_01B14848(&m->scaleInit);
            func_002DD0B0(&p72f0->v.x, &p7150->node.v);
            m->scaleInit.parent = D_01B00D00;
            m->scaleInit.node = p7320;
            func_01B14848(&m->scaleInit);
            {
                register u8 *obj32 asm("$5");
                register ComponentTransformNode *c32 asm("$2");
                register u8 *sc32 asm("$7");
                register float f048 asm("$f0");
                register u8 *pos32 asm("$2");
                register u8 *rot32 asm("$3");
                obj32 = (u8 *)0x01B00000;
                asm("" : "+r"(obj32));
                *(void *volatile *)&m->transform.parent = D_01B00D00;
                asm("" : "+r"(obj32) : "m"(m->transform.parent));
                obj32 += 0x7A70;
                asm("" : "+r"(obj32) : : "$2");
                c32 = &D_01B00AC0;
                asm("" : "+r"(obj32) : "r"(c32));
                *(void *volatile *)&m50.transform.object = obj32;
                asm("" : "+m"(m50.transform.object) : : "$7");
                sc32 = (u8 *)0x01B00000;
                asm("" : "+r"(sc32));
                *(void *volatile *)&m->transform.componentData = c32;
                asm("" : "+r"(sc32) : "m"(m->transform.componentData));
                sc32 += 0x7320;
                asm("" : "+r"(sc32) : : "$f0");
                f048 = 0.048f;
                asm("" : "+f"(f048) : : "$2", "$3");
                pos32 = (u8 *)0x01B00000;
                asm("" : "+r"(pos32));
                rot32 = (u8 *)0x01B00000;
                asm("" : "+r"(rot32) : "r"(pos32));
                asm("" : "+r"(sc32) : "r"(rot32));
                *(volatile float *)(sc32 + 0x20) = 1.0f;
                *(volatile float *)(sc32 + 0x2C) = f048;
                asm("" : "+r"(pos32) : "m"(*(float *)(sc32 + 0x2C)));
                pos32 += 0x7150;
                asm("" : "+r"(pos32));
                asm("" : "+r"(sc32) : "r"(pos32));
                *(volatile float *)(sc32 + 0x24) = 1.0f;
                asm("" : "+r"(rot32) : "m"(*(float *)(sc32 + 0x24)));
                rot32 += 0x7770;
                asm("" : "+r"(rot32));
                asm("" : "+r"(sc32) : "r"(rot32));
                *(volatile float *)(sc32 + 0x28) = 1.0f;
                asm("" : "+m"(*(float *)(sc32 + 0x28)) : : "$4");
                asm("" : "+r"(pos32) : "m"(*(float *)(sc32 + 0x28)));
                *(void *volatile *)&m50.transform.position = pos32;
                *(void *volatile *)&m50.transform.rotation = rot32;
                m50.transform.scale = (Node30 *)sc32;
                func_01B16068(&m->transform);
            }
            {
                AnimationNodeInit *message = &m50.animation;
                register AnimationPrograms *resource asm("$5") = D_01B1B42C;
                register void *table asm("$2") = D_01B1B400;
                register ComponentTransformNode *node asm("$7");
                register AnimationNodeInit *arg0 asm("$4");
                register u8 *obj32 asm("$5");
                asm("" : "+r"(table));
                *(ParticleNode *volatile *)&message->parent = &D_01B00D40;
                node = &D_01B077D0[2];
                *(volatile s32 *)&message->index = 10;
                *(AnimationPrograms *volatile *)&m50.animation.resource = resource;
                arg0 = message;
                asm volatile("" : "+r"(arg0));
                obj32 = (u8 *)0x01B10000;
                asm volatile("" : "+r"(obj32));
                *(void *volatile *)&message->data = table;
                obj32 += -28976;
                asm volatile("" : "+r"(obj32));
                *(ComponentTransformNode *volatile *)&m50.animation.transform = node;
                m50.animation.object = (AnimationNode *)obj32;
                func_01B19040(arg0);
            }
            {
                register float w asm("$f0") = 0.4f;
                register u8 *pos asm("$3");
                register u8 *comp asm("$2");
                register u32 st asm("$2");
                (*(volatile s32 *)&D_01B09C38) = 10;
                pos = (u8 *)0x01B00000;
                asm volatile("" : "+r"(pos));
                pos += 0x7150;
                asm volatile("" : "+r"(pos));
                (*(volatile float *)&p73e0->v.z) = 1.0f;
                st = (*(volatile u32 *)&s4->state);
                (*(volatile float *)&p73e0->v.w) = w;
                st++;
                (*(volatile float *)&p73e0->v.x) = 1.0f;
                (*(volatile u32 *)&s4->state) = st;
                comp = (u8 *)0x01B00000;
                asm volatile("" : "+r"(comp));
                (*(volatile float *)&p73e0->v.y) = 1.0f;
                comp += 0x7BC0;
                asm volatile("" : "+r"(comp));
                (*(volatile s32 *)&s4->stateFrames) = 0;
                *(void *volatile *)&((ComponentTransformNode *)comp)->position = pos;
            }
            /* fallthrough */
        }
        case 33:
            s4->state = 40;
            goto retry;
        case 40: {
            Msg50 *m = &m50;
            m50.scaleInit.node = p7410;
            m->scaleInit.parent = D_01B00D00;
            func_01B14848(&m->scaleInit);
            {
                void *obj40 = p7e60;
                ComponentTransformNode *c40 = &D_01B00AC0;
                register u8 *n40 asm("$7");
                register u8 *pos40 asm("$2");
                register u8 *rot40 asm("$3");
                register float f1 asm("$f0");
                register float f012 asm("$f1");
                *(void *volatile *)&m50.transform.object = obj40;
                asm("" : "+m"(m50) : : "$7");
                n40 = (u8 *)0x01B00000;
                asm("" : "+r"(n40), "+m"(m50));
                *(void *volatile *)&m->transform.componentData = c40;
                n40 += 0x7410;
                asm("" : "+r"(n40), "+m"(m50) : : "$f0");
                f1 = 1.0f;
                asm("" : "+f"(f1), "+m"(m50) : : "$2");
                pos40 = (u8 *)0x01B00000;
                asm("" : "+r"(pos40), "+m"(m50) : : "$f1");
                f012 = 0.12f;
                asm("" : "+f"(f012), "+m"(m50) : : "$3");
                rot40 = (u8 *)0x01B00000;
                asm("" : "+r"(rot40), "+m"(m50));
                *(volatile float *)(n40 + 0x28) = f1;
                asm("" : "+r"(pos40), "+m"(m50));
                pos40 += 0x6E10;
                asm("" : "+r"(pos40), "+m"(m50));
                *(volatile float *)(n40 + 0x2C) = f012;
                asm("" : "+r"(rot40), "+m"(m50));
                rot40 += 0x7770;
                asm("" : "+r"(rot40), "+m"(m50) : : "$4");
                *(void *volatile *)&m->transform.parent = D_01B00D00;
                *(volatile float *)(n40 + 0x20) = f1;
                *(volatile float *)(n40 + 0x24) = f1;
                m50.transform.position = (void *)pos40;
                m50.transform.rotation = (void *)rot40;
                m50.transform.scale = (void *)n40;
                func_01B16068(&m->transform);
            }
            {
                register u8 *vc40 asm("$4") = (u8 *)0x01B00000;
                register u32 mk40 asm("$2");
                asm volatile("" : "+r"(vc40));
                mk40 = 0xFF;
                asm volatile("" : "+r"(mk40));
                vc40 += 0x7E60;
                asm volatile("" : "+r"(vc40));
                *(volatile u8 *)&m50.nodeValue.value = (u8)mk40;
                *(void *volatile *)&m->nodeValue.node = vc40;
                func_01B160F0(&m->nodeValue);
            }
            {
                AnimationNodeInit *message = &m50.animation;
                register u8 *res40_hi asm("$4");
                register u8 *par40 asm("$2");
                register void *res40 asm("$6");
                register int idx40 asm("$5");
                register u8 *dat40 asm("$3");
                register u8 *obj40b asm("$5");
                register u8 *tr40b asm("$7");
                register AnimationNodeInit *arg40 asm("$4");
                res40_hi = (u8 *)0x01B20000;
                asm volatile("" : "+r"(res40_hi) : "g"(p91d0));
                par40 = (u8 *)0x01B00000;
                asm volatile("" : "+r"(par40));
                res40 = *(void *volatile *)(res40_hi - 19412);
                par40 += 0x0D40;
                asm volatile("" : "+r"(par40));
                *(void *volatile *)&message->parent = par40;
                idx40 = 3;
                asm volatile("" : "+r"(idx40));
                *(void *volatile *)&m50.animation.resource = res40;
                dat40 = (u8 *)0x01B20000;
                asm volatile("" : "+r"(dat40));
                *(volatile s32 *)&message->index = idx40;
                dat40 += -19456;
                asm volatile("" : "+r"(dat40));
                obj40b = (u8 *)0x01B10000;
                asm volatile("" : "+r"(obj40b));
                tr40b = (u8 *)0x01B00000;
                asm volatile("" : "+r"(tr40b));
                *(void *volatile *)&message->data = dat40;
                obj40b += -28208;
                asm volatile("" : "+r"(obj40b));
                tr40b += 0x7E60;
                asm volatile("" : "+r"(tr40b));
                arg40 = message;
                asm volatile("" : "+r"(arg40));
                *(void *volatile *)&m50.animation.object = obj40b;
                m50.animation.transform = (ComponentTransformNode *)tr40b;
                func_01B19040(arg40);
            }
            D_01B09BE8.state = 50;
            s4->stateFrames = 0;
            s4->state++;
            /* fallthrough */
        }
        case 41:
            s4->state++;
            /* fallthrough */
        case 42:
            asm("" : : "r"(p73e0));
            asm("" : : "r"(p73e0));
            s4->state++;
            /* fallthrough */
        case 43:
            s4->stateFrames = 0;
            s4->state++;
            /* fallthrough */
        case 44:
            s4->state = 50;
            goto retry;
        case 50:
            s4->state = 51;
            /* fallthrough */
        case 51: {
            func_0014D3F0(7, 1, (s32)op_oef2_a_get(D_01B00848, 5, 0));
            /* DEBT(FAKE): Reserve s1 for the resource node so the header base stays in s2. */
            asm volatile("" ::: "$17");
            p7290->v.x = 1.0f;
            p7290->v.y = 1.0f;
            p7290->v.z = 1.0f;
            {
                SceneTranslation *target;
                Msg50 *m = &m50;
                /* DEBT(REG): Keep the first resource node in s1 until its countdown starts. */
                register ResourceNode *restartNode asm("$17");
                /* DEBT(REG): Hold index 2 in a1 while preparing the target and header stores. */
                register int resourceIndex asm("$5");
                struct Oef2Hdr *header;
                {
                    AnimationNodeInit *message = &m50.animation;
                    prepareProgram4(&m50.animation, message, p8cd0, p77d0,
                                    D_01B1B42C, D_01B1B400, &D_01B00D40);
                    p7290->v.w = 0.0385f;
                    func_01B19040(message);
                }
                {
                    /* DEBT(REG): Reserve a0 across the resource message setup so reload keeps the header and parent stores in the original temporary registers. */
                    register int _d4 asm("$4");
                    /* DEBT(ORDER): Two independent empty memory asms after the animation call fill the post-call scheduling slots without polluting the call's LOG_LINKS. */
                    asm("" : "=r"(_d4) :: "memory");
                    asm("" : "+m"(m50.animation.index));
                    /* DEBT(ORDER): Volatile loads and stores pin the resource header, parent, target, and resource field order before the index and object stores. */
                    header = *(struct Oef2Hdr *volatile *)&D_01B00848;
                    resourceIndex = 2;
                    restartNode = &D_01B09B40[0];
                    target = p7150;
                    *(void *volatile *)&m->resource.parent = D_01B00D00;
                    m->resource.source = &D_01B00AC0;
                    *(void *volatile *)&m50.resource.target = target;
                    *(struct Oef2Hdr *volatile *)&m50.resource.resource = header;
                    /* DEBT(ORDER): Consume _d4 after the resource store so the index and object stores follow it. */
                    asm("" : "+m"(m50.resource.resource) : "r"(_d4));
                    m->resource.index = resourceIndex;
                    m50.resource.object = restartNode;
                    func_01B187D0(&m->resource);
                }
                m50.countdown.object = restartNode;
                m50.countdown.frames = 0;
                func_01B18798(&m50.countdown);
            }
            s4->stateFrames = 0;
            s4->state++;
            break;
        }
        case 52: {
            if (p7320->v.w > 0.03f) {
                p7320->v.w -= 0.001f;
            }
            if (s4->stateFrames >= 67) {
                D_01B09BE8.state = 60;
                D_01B09C38 = 30;
                p73e0->v.x = 1.0f;
                D_01B09C68.state = 400;
                p73e0->v.y = 1.0f;
                p7d10->position = p5290;
                p73e0->v.z = 1.0f;
                p73e0->v.w = 0.044999998f;
                m70 = p90d0;
                func_01B19090(&m70);
                {
                    AnimationNodeInit *message = &m50.animation;
                    prepareRestart(&m50.animation, message, p90d0, p7d10,
                                   D_01B1B42C, D_01B1B400, &D_01B00D40, 6);
                    func_01B19040(message);
                }
                {
                    ResourceNodeInit *message = &m50.resource;
                    /* DEBT(REG): Keep the header in a2 while preparing the resource arguments. */
                    /* DEBT(ORDER): Load the header before writing the parent pointer. */
                    register struct Oef2Hdr *resource asm("$6") = *(struct Oef2Hdr *volatile *)&D_01B00848;
                    /* DEBT(REG): Keep index 5 in a1 through the target and header stores. */
                    register int index asm("$5") = 5;
                    /* DEBT(REG): Keep the node in s1 across resource setup and countdown. */
                    register ResourceNode *node asm("$17") = &D_01B09B40[2];
                    /* DEBT(ORDER): Write the parent before the component source. */
                    *(void *volatile *)&message->parent = D_01B00D00;
                    /* DEBT(ORDER): Keep the source store after the parent store. */
                    *(void *volatile *)&message->source = &D_01B00AC0;
                    m50.resource.target = p5290;
                    m50.resource.resource = resource;
                    message->index = index;
                    m50.resource.object = node;
                    func_01B187D0(message);
                }
                m50.countdown.object = &D_01B09B40[2];
                m50.countdown.frames = 0;
                func_01B18798(&m50.countdown);
                s4->state++;
            }
            break;
        }
        case 53:
            if (p5290->flags & 1) {
                m74 = p90d0;
                func_01B19198(&m74);
                m78 = p90d0;
                func_01B19090(&m78);
                m7C = p7d10;
                func_01B16160(&m7C);
                m80 = p7d10;
                func_01B160B8(&m80);
                s4->state = 60;
                goto retry;
            }
            break;
        case 60:
            s4->state = 61;
            /* fallthrough */
        case 61: {
            p73e0->v.w = 0.28f;
            p73e0->v.x = 1.0f;
            p73e0->v.y = 1.0f;
            p73e0->v.z = 1.0f;
            func_002DD0B0(&p7380->v.x, p5290->position);
            p7bc0->position = p7380;
            m84 = p8fd0;
            func_01B19090(&m84);
            {
                /* DEBT(REG): Keep the node in s1 across resource setup and countdown. */
                register ResourceNode *restartNode asm("$17");
                /* DEBT(REG): Reuse a1 for the index store after the animation call. */
                register int resourceIndex asm("$5");
                Msg50 *m = &m50;
                {
                    AnimationNodeInit *message = &m50.animation;
                    /* DEBT(REG): Keep the animation programs in a2 while filling the message. */
                    /* DEBT(ORDER): Load the animation programs before storing the parent. */
                    register AnimationPrograms *resource asm("$6") = *(AnimationPrograms *volatile *)&D_01B1B42C;
                    /* DEBT(REG): Keep the data address in a1 while preparing the transform. */
                    register u8 *data asm("$5") = D_01B1B400;
                    m50.animation.object = p8fd0;
                    /* DEBT(ORDER): Store the parent after the animation program lookup. */
                    *(void *volatile *)&message->parent = &D_01B00D40;
                    m50.animation.resource = resource;
                    message->data = data;
                    m50.animation.transform = p7bc0;
                    m50.animation.index = 0;
                    func_01B19040(message);
                }
                {
                    /* DEBT(REG): Keep the program header in a2 while filling the resource message. */
                    /* DEBT(ORDER): Load the header before writing the parent pointer. */
                    register struct Oef2Hdr *header asm("$6") = *(struct Oef2Hdr *volatile *)&D_01B00848;
                    restartNode = &D_01B09B40[1];
                    /* DEBT(ORDER): Keep the parent store ahead of the source store. */
                    *(void *volatile *)&m->resource.parent = D_01B00D00;
                    m50.resource.source = p7bc0;
                    m->resource.target = D_01B00A30;
                    resourceIndex = 3;
                    m50.resource.resource = header;
                    m->resource.index = resourceIndex;
                    restartSceneResource(&m->resource, restartNode, func_01B187D0);
                }
                m50.countdown.object = restartNode;
                m50.countdown.frames = 0;
                func_01B18798(&m->countdown);
            }
            s4->stateFrames = 0;
            s4->state++;
            break;
        }
        case 62:
            if (s4->stateFrames >= 8) {
                Msg50 *m = &m50;
                m50.blur.position = p7380;
                m->blur.parent = &D_01B00D40;
                m->blur.transform = &D_01B00AC0;
                m->blur.object = p6e50;
                func_01B0F020(&m->blur);
                START_BLUR_FADE_29(m50, m, colorFade, p6e50, func_01B0F6E0);
                s4->stateFrames = 0;
                s4->state++;
            }
            /* fallthrough */
        case 63:
            if (s4->stateFrames >= 30) {
                Msg50 *m = &m50;
                /* DEBT(REG): Keep the step in f2 while f0 and f1 hold the two color values. */
                register float step asm("$f2");
                initWhiteFade(p6f50);
                orderWhiteFade(&m50.color, p6f50, &p6f50->target.a);
                step = 1.0f / 30.0f;
                m50.color.transition = p6f50;
                m->color.step = step;
                m->color.repetitions = 1;
                func_01B0F9B0(&m->color);
                s4->state++;
            }
            break;
        case 64:
            if (s4->stateFrames >= 58) {
                MsSetChrPos(D_01B00918, s4->vec30);
                func_002DD0B0(p5450->vec16B0, s4->vec40);
                m88 = p8ed0;
                func_01B19198(&m88);
                m8C = p8ed0;
                func_01B19090(&m8C);
                s4->state = 70;
                goto retry;
            }
            break;
        case 70:
            MsEffectEndMotion(p70b0->id, 0);
            D_01B09C68.state = 700;
            s4->stateFrames = 0;
            s4->state++;
            break;
        case 71:
            if (s4->stateFrames > 0) {
                m90 = p6e50;
                func_01B0F678(&m90);
                m94 = p6e50;
                func_01B0F0A8(&m94);
                m98 = p91d0;
                func_01B19198(&m98);
                m9C = p91d0;
                func_01B19090(&m9C);
                mA0 = p8fd0;
                func_01B19198(&mA0);
                mA4 = p8fd0;
                func_01B19090(&mA4);
                mA8 = p5290;
                func_01B0CF28(&mA8);
                mAC = p5290;
                func_01B0CE00(&mAC);
                mB0 = p52d0;
                func_01B0CF28(&mB0);
                mB4 = p52d0;
                func_01B0CE00(&mB4);
                mB8 = p5130;
                func_01B0ED70(&mB8);
                mBC = p5130;
                func_01B0EB88(&mBC);
                mC0 = p5190;
                func_01B0ED70(&mC0);
                mC4 = p5190;
                func_01B0EB88(&mC4);
                mC8 = p51f0;
                func_01B0EF98(&mC8);
                mCC = p51f0;
                func_01B0EE48(&mCC);
                mD0 = p5240;
                func_01B0EF98(&mD0);
                mD4 = p5240;
                func_01B0EE48(&mD4);
                s4->state++;
            }
            break;
        case 72:
            if (s4->stateFrames >= 2) {
                Msg50 *m = &m50;
                /* DEBT(REG): Keep the step in f2 while f0 and f1 hold the two color values. */
                register float step asm("$f2");
                initWhiteFadeOut(p6f50);
                orderWhiteFade(&m50.color, p6f50, &p6f50->current.a);
                step = 0.1f;
                m50.color.transition = p6f50;
                m->color.step = step;
                m->color.repetitions = 1;
                func_01B0F9B0(&m->color);
                func_001C5E90(D_01B00908, -5, 0);
                p6d50->factors[2] = 1.0f;
                p6d50->factors[1] = 1.0f;
                p6d50->factors[0] = 1.0f;
                p6d50->color[2] = 1.0f;
                p6d50->color[1] = 1.0f;
                p6d50->color[0] = 1.0f;
                m50.lightFade.fade.object = p6d50;
                p6d50->factors[3] = 1.0f;
                m->lightFade.fade.rate = 0.02f;
                m->lightFade.endThreshold = 1.0f;
                m50.lightFade.fade.mode = 0;
                func_01B13DA0(&m->lightFade);
                s4->state++;
            }
            break;
        case 73:
            if (s4->stateFrames >= 50) {
                s4->state = 10000;
                goto retry;
            }
            break;
        case 10000: {
            D_01B09BE8.state = 10000;
            D_01B09C38 = 10000;
            D_01B09C68.state = 10000;
            mD8 = p7010;
            func_01B10F98(&mD8);
            mDC = p7010;
            func_01B10E90(&mDC);
            mE0 = arg->p0;
            func_01B1A098(&mE0);
            break;
        }
    }

    s4->stateFrames = (s32)((u32)s4->stateFrames + 1U);
    s4->totalFrames = (s32)((u32)s4->totalFrames + 1U);
}
