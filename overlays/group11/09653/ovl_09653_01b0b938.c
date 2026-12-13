#include "../../scene_translation.h"
#include "../../scene_controller_state.h"
#include "../../effect_character.h"
#include "../../particle_tracker.h"
#include "../../blur_node.h"
#include "../../model_light_fade.h"
#include "../../color_and_scalar_fade.h"
#include "../../color_transition.h"
#include "../../character_node_init.h"
#include "../../particle_node_init.h"
#include "../../effect_resource_nodes.h"
#include "../../scene_animation_restart.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    u8 pad1C[0x0C];
    s32 w28;        /* 0x28 */
    s32 w2C;        /* 0x2C */
} ObjB938;

typedef struct {
    void *p0;
    ObjB938 *obj;
} ArgB938;

typedef BlurPositionNode Node30;


extern struct Oef2Hdr *D_01B00848;
extern s32 D_01B00850[2];
extern u8 D_01B00860[];
extern u8 D_01B008B0[];
extern s32 D_01B0090C;
extern u8 D_01B00A30[];
extern u8 D_01B00A60[];
extern ComponentTransformNode D_01B00AC0;
extern u8 D_01B00D00[];
extern u8 D_01B00D20[];
extern ParticleNode D_01B00D40;
struct Pool;
extern struct Pool D_01B00D80;
extern struct Pool D_01B01FE0;
extern ParticleNode D_01B05130;
extern ParticleNode D_01B05190;
extern LinkedEffectNode D_01B051F0[2];
extern ParticleTracker D_01B05290;
extern ParticleTracker D_01B052D0;
extern SceneCharacterTransform D_01B06BE0;
extern ModelLight D_01B06D40;
extern u8 D_01B06E00[];
extern BlurNode D_01B06E40;
extern ColorTransition D_01B06F40;
extern u8 D_01B07000[];
extern P5Chr D_01B070A0;
extern SceneTranslation D_01B07140;
extern u8 D_01B07190[];
extern Node30 D_01B07280[9];
extern u8 D_01B07760[];
extern ComponentTransformNode D_01B077C0[6];
extern AnimationNode D_01B08CC0[6];
extern ResourceNode D_01B09B30[3];
extern SceneControllerState D_01B09BD8; /* Updated by func_01B0A900. */
extern SceneControllerState D_01B09DD0; /* Updated by func_01B0A638. */
extern SceneControllerState D_01B09E08; /* Updated by func_01B0AD20. */
extern SceneControllerState D_01B09E50; /* Updated by func_01B0B008. */
extern u8 D_01B1B6F0[];
extern void *D_01B1B71C;

extern void func_0014D3F0(s32, s32, s32);
extern int MsGetSummonerNum(int);
extern void func_00282060(struct Pool *, u8, u8);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern void func_002DD0B0(void *, void *);

extern void func_01B0AEF0(void *, void *, void *, void *, void *, void *);
extern void func_01B0D1B0(ParticleTrackerInit *);
extern void func_01B0D230(ParticleTracker **);
extern void func_01B0D358(ParticleTracker **);
extern void func_01B0EDC0(ParticleNodeInit *);
extern void func_01B0EE80(ParticleNode **);
extern void func_01B0F068(ParticleNode **);
extern void func_01B0F0D0(LinkedEffectInit *);
extern void func_01B0F140(LinkedEffectNode **);
extern void func_01B0F290(LinkedEffectNode **);
extern void func_01B0F318(BlurNodeInit *);
extern void func_01B0F3A0(BlurNode **);
extern void func_01B0F970(BlurNode **);
extern void func_01B0F9D8(ColorAndScalarFade *);
extern void func_01B0FA60(ColorTransitionInit *);
extern void func_01B0FCA8(ColorTransitionMessage *);
typedef struct {
    P5Chr *object;
    s32 bone;
    float *position;
} BonePositionMessage;

extern void func_01B10BE0(BonePositionMessage *);
extern void func_01B110E8(CharacterNodeInit *);
extern void func_01B11188(void *);
extern void func_01B11290(void *);
extern void func_01B14098(LightFadeWithThreshold *);
extern void func_01B14B40(P6AttachArg *);
extern void func_01B15010(SceneTranslationInit *);
extern void func_01B16360(ComponentTransformInit *);
extern void func_01B163B0(ComponentTransformNode **);
extern void func_01B163E8(P6Iter *);
extern void func_01B16458(ComponentTransformNode **);
extern void func_01B17C18(TransformNodeInit *);

extern void func_01B18A90(ResourceCountdown *);
extern void func_01B18AC8(ResourceNodeInit *);
extern void func_01B19338(AnimationNodeInit *);
extern void func_01B19388(AnimationNode **);
extern void func_01B19490(AnimationNode **);
extern void func_01B1A390(void *);

typedef union {
    ColorTransitionInit colorInit;
    P6AttachArg scaleInit;
    CharacterNodeInit character;
    ParticleTrackerInit tracker;
    BlurNodeInit blur;
    SceneTranslationInit translation;
    BonePositionMessage bonePosition;
    P6Iter visit;
    ColorTransitionMessage color;
    ColorAndScalarFade colorFade;
    LightFadeWithThreshold lightFade;
    ResourceCountdown countdown;
    ResourceNodeInit resource;
    AnimationNodeInit animation;
    ParticleNodeInit particle;
    LinkedEffectInit linkedInit;
    ComponentTransformInit transform;
    struct {
        u8 pad00[0x10];
        TransformNodeInit message;
    } m60;
} Msg50;

void func_01B0B938(ArgB938 *arg)
{
    /* DEBT(FAKE): Reserve the unused stack prefix before the message at sp+0x50. */
    u8 pad00[0x50];
    Msg50 m50;
    AnimationNode *animationBeforeRestart;
    AnimationNode *trackerAnimationDetach;
    AnimationNode *trackerAnimationAfterDetach;
    ComponentTransformNode *trackerTransformDetach;
    ComponentTransformNode *trackerTransformAfterDetach;
    AnimationNode *previousAnimationBeforeRestart;
    AnimationNode *firstAnimationDetach;
    AnimationNode *firstAnimationAfterDetach;
    BlurNode *blurDetach;
    BlurNode *blurAfterDetach;
    AnimationNode *animationDetach;
    AnimationNode *animationAfterDetach;
    AnimationNode *previousAnimationDetach;
    AnimationNode *previousAnimationAfterDetach;
    ParticleTracker *trackerDetach;
    ParticleTracker *trackerAfterDetach;
    ParticleTracker *secondTrackerDetach;
    ParticleTracker *secondTrackerAfterDetach;
    ParticleNode *particleDetach;
    ParticleNode *particleAfterDetach;
    ParticleNode *secondParticleDetach;
    ParticleNode *secondParticleAfterDetach;
    LinkedEffectNode *linkedDetach;
    LinkedEffectNode *linkedAfterDetach;
    LinkedEffectNode *secondLinkedDetach;
    LinkedEffectNode *secondLinkedAfterDetach;
    void *mE8;
    void *mEC;
    void *mF0;
    ComponentTransformNode *firstComponent = &D_01B077C0[0];
    BlurNode *p6e40 = &D_01B06E40;
    Node30 *p7280 = &D_01B07280[0];
    SceneTranslation *p7140 = &D_01B07140;
    ParticleTracker *p5290 = &D_01B05290;
    ColorTransition *p6f40 = &D_01B06F40;
    P5Chr *p70a0 = &D_01B070A0;
    Node30 *p73d0 = &D_01B07280[7];
    SceneCharacterTransform *p6be0 = &D_01B06BE0;
    Node30 *p7310 = &D_01B07280[3];
    ModelLight *p6d40 = &D_01B06D40;
    Node30 *p72e0 = &D_01B07280[2];
    Node30 *p7370 = &D_01B07280[5];
    Node30 *p73a0 = &D_01B07280[6];
    Node30 *p7400 = &D_01B07280[8];
    ComponentTransformNode *p7bb0 = &D_01B077C0[3];
    ComponentTransformNode *p7d00 = &D_01B077C0[4];
    ParticleNode *p5190 = &D_01B05190;
    struct Pool *effectPool = &D_01B00D80;
    struct Pool *secondaryPool = &D_01B01FE0;
    ParticleNode *p5130 = &D_01B05130;
    LinkedEffectNode *p51f0 = &D_01B051F0[0];
    ParticleTracker *p52d0 = &D_01B052D0;
    LinkedEffectNode *p5240 = &D_01B051F0[1];
    ComponentTransformNode *p7910 = &D_01B077C0[1];
    Node30 *p72b0 = &D_01B07280[1];
    u8 *p7000 = D_01B07000;
    ComponentTransformNode *p7a60 = &D_01B077C0[2];
    ComponentTransformNode *p7e50 = &D_01B077C0[5];
    AnimationNode *firstAnimation = &D_01B08CC0[0];
    AnimationNode *p8ec0 = &D_01B08CC0[2];
    AnimationNode *p8fc0 = &D_01B08CC0[3];
    u8 *firstLinkedSource = D_01B06E00;
    AnimationNode *p90c0 = &D_01B08CC0[4];
    AnimationNode *p91c0 = &D_01B08CC0[5];
    u8 *p7760 = D_01B07760;
    u8 *p7190 = D_01B07190;
    void *p08b0 = D_01B008B0;
    void *p0860 = D_01B00860;
    ObjB938 *s4 = arg->obj;

retry:
    switch (s4->state) {
        case 0:
            if (MsGetSummonerNum(D_01B0090C) == 0xFF) {
                CharacterNodeInit *message = &m50.character;
                message->parent = D_01B00D00;
                message->characterId = 1;
                message->object = p7000;
                m50.character.flags = 0;
                func_01B110E8(message);
            } else {
                s32 v = MsGetSummonerNum(D_01B0090C);
                Msg50 *m = &m50;
                m->character.parent = D_01B00D00;
                m50.character.object = p7000;
                m50.character.flags = 0;
                m50.character.characterId = v;
                func_01B110E8(&m->character);
            }
            s4->state = 10;
            /* fallthrough */
        case 10: {
            Msg50 *m = &m50;
            {
                TransformNodeInit *message;
                message = &m50.m60.message;
                m50.m60.message.object = p6be0;
                message->parent = D_01B00D20;
                message->position = D_01B00A30;
                message->scale = D_01B00A60;
                m50.m60.message.rotation = p7760;
                func_01B17C18(message);
            }
            {
                SceneTranslationInit *tr = &m50.translation;
                p6be0->character = p70a0->chr;
                tr->parent = (P6Node *)D_01B00D20;
                m50.translation.object = p7140;
                m50.translation.source = &p6be0->node;
                p6be0->joint = 114;
                func_01B15010(&m->translation);
            }
            {
                LinkedEffectInit *li = &m50.linkedInit;
                li->parent = D_01B00D00;
                p7140->translation[0] = -0.25f;
                p7140->translation[1] = 4.0f;
                p7140->translation[2] = -0.1f;
                m50.linkedInit.node = p51f0;
                m50.linkedInit.source = firstLinkedSource;
                m50.linkedInit.link = 0;
                func_01B0F0D0(&m50.linkedInit);
            }
            m->linkedInit.parent = D_01B00D00;
            m50.linkedInit.node = p5240;
            m50.linkedInit.source = p7190;
            m50.linkedInit.link = p51f0;
            func_01B0F0D0(&m50.linkedInit);
            func_00282060(effectPool, 1, 96);
            func_00282060(secondaryPool, 4, 64);
            {
                ParticleNodeInit *pn = &m50.particle;
                m50.particle.node = p5130;
                m50.particle.p4C = p5240;
                m->particle.parent = &D_01B00D40;
                m50.particle.p44 = p7140;
                m50.particle.pool = effectPool;
                m50.particle.p40 = p0860;
                m50.particle.p48 = p6be0;
                func_01B0EDC0(&m50.particle);
            }
            m->particle.parent = &D_01B00D40;
            m->particle.node = p5190;
            m50.particle.p4C = p5240;
            m50.particle.p44 = p7140;
            m50.particle.pool = secondaryPool;
            m50.particle.p40 = p08b0;
            m50.particle.p48 = p6be0;
            func_01B0EDC0(&m50.particle);
            {
                ParticleTrackerInit *message = &m50.tracker;
                message->parent = &D_01B00D40;
                message->node = p5290;
                m50.tracker.particle = p5130;
                func_01B0D1B0(message);
            }
            {
                ParticleTrackerInit *message = &m50.tracker;
                message->parent = &D_01B00D40;
                message->node = p52d0;
                m50.tracker.particle = p5130;
                func_01B0D1B0(message);
            }
            func_01B0AEF0(&D_01B09E08, p5130, p5190, p51f0, p5240, p5290);
            s4->w2C = 0;
            s4->state++;
            /* fallthrough */
        }
        case 11: {
            Msg50 *m = &m50;
            /* DEBT(ORDER): Materialize the parent address before storing the scale node. */
            asm("" : : "r"(D_01B00D00));
            m50.scaleInit.node = &p7280->node;
            m->scaleInit.parent = (P6Node *)D_01B00D00;
            /* DEBT(ORDER): Keep the node store out of the call delay slot so it holds the argument move. */
            asm("" : : "m"(m50.scaleInit.node));
            func_01B14B40(&m->scaleInit);
            m->transform.parent = D_01B00D00;
            m50.transform.object = firstComponent;
            m->transform.componentData = &D_01B00AC0;
            p7280->v.x = 1.0f;
            p7280->v.y = 1.0f;
            p7280->v.w = 0.08000000566244125f;
            p7280->v.z = 1.0f;
            m50.transform.position = p7140;
            m50.transform.rotation = p7760;
            m50.transform.scale = p7280;
            func_01B16360(&m->transform);
            s4->state++;
            /* fallthrough */
        }
        case 12: {
            ComponentTransformInit *transform = &m50.transform;
            Msg50 *m = &m50;
            m50.scaleInit.node = &p73d0->node;
            m->scaleInit.parent = (P6Node *)D_01B00D00;
            func_01B14B40(&m->scaleInit);
            m->scaleInit.parent = (P6Node *)D_01B00D00;
            p73d0->v.w = 0.05f;
            p73d0->v.x = 1.0f;
            p73d0->v.y = 1.0f;
            p73d0->v.z = 1.0f;
            m->scaleInit.node = &p73a0->node;
            func_01B14B40(&m->scaleInit);
            {
                BonePositionMessage *message = &m50.bonePosition;
                m50.bonePosition.position = &p73a0->v.x;
                m50.bonePosition.bone = D_01B00850[1];
                message->object = p70a0;
                func_01B10BE0(message);
            }
            {
                /* DEBT(REG): Keep the transform command address in a0 so the argument move precedes position. */
                register ComponentTransformInit *arg0 asm("$4");
                m->transform.parent = D_01B00D00;
                m->transform.object = p7d00;
                p73a0->v.w = 1.0f;
                transform->componentData = &D_01B00AC0;
                arg0 = transform;
                m50.transform.position = p73a0;
                m50.transform.rotation = p7760;
                /* DEBT(FAKE): Keep the component store after W while scale stays in the call delay slot. */
                asm("" : "=m"(m->transform.scale));
                m50.transform.scale = p73d0;
                /* DEBT(ORDER): Raise arg0 priority in sched2 so move a0, s3 precedes sw a1, 92(sp). */
                asm("" : "+r"(arg0));
                asm("" : "+r"(arg0));
                asm("" : "+r"(arg0));
                func_01B16360(arg0);
            }
            s4->state++;
            /* fallthrough */
        }
        case 13: {
            Msg50 *m = &m50;
            ComponentTransformInit *transform = &m50.transform;
            m50.scaleInit.node = &p7370->node;
            m->scaleInit.parent = (P6Node *)D_01B00D00;
            func_01B14B40(&m->scaleInit);
            m50.bonePosition.bone = D_01B00850[0];
            m->bonePosition.object = p70a0;
            m50.bonePosition.position = &p7370->v.x;
            func_01B10BE0(&m->bonePosition);
            {
                register u8 *obj13 asm("$3");
                ComponentTransformNode *c13;
                register float f13 asm("$f0");
                register u8 *pos13 asm("$5");
                register u8 *rot13 asm("$7");
                register ComponentTransformInit *arg13 asm("$4");
                m->transform.parent = D_01B00D00;
                c13 = &D_01B00AC0;
                obj13 = (u8 *)0x01B00000;
                asm("" : "+r"(obj13));
                asm volatile("" : "+r"(c13));
                f13 = 1.0f;
                asm volatile("" : "+f"(f13));
                obj13 += 0x7BB0;
                asm volatile("" : "+r"(obj13));
                pos13 = (u8 *)0x01B00000;
                asm volatile("" : "+r"(pos13));
                *(void *volatile *)&m50.transform.object = obj13;
                pos13 += 0x7370;
                asm volatile("" : "+r"(pos13));
                rot13 = (u8 *)0x01B00000;
                asm volatile("" : "+r"(rot13));
                *(volatile float *)(pos13 + 0x2C) = f13;
                rot13 += 0x7760;
                asm volatile("" : "+r"(rot13));
                *(void *volatile *)&transform->componentData = c13;
                arg13 = transform;
                asm volatile("" : "+r"(arg13));
                *(void *volatile *)&m50.transform.position = pos13;
                *(void *volatile *)&m50.transform.rotation = rot13;
                m50.transform.scale = p73d0;
                func_01B16360(arg13);
            }
            s4->state = 20;
            goto retry;
        }
        case 20:
            s4->state = 21;
            s4->w2C = 0;
            /* fallthrough */
        case 21:
            s4->state++;
            /* fallthrough */
        case 22: {
            Msg50 *m = &m50;
            m->scaleInit.node = &p72b0->node;
            m->scaleInit.parent = (P6Node *)D_01B00D00;
            func_01B14B40(&m->scaleInit);
            {
                /* DEBT(REG): Keep the component address in v0 until the transform command stores it. */
                register ComponentTransformNode *component asm("$2") = &D_01B00AC0;
                m->transform.parent = D_01B00D00;
                m50.transform.object = p7910;
                m->transform.componentData = component;
                p72b0->v.x = 1.0f;
                p72b0->v.y = 1.0f;
                p72b0->v.z = 1.0f;
                p72b0->v.w = 0.03f;
                m50.transform.position = p7140;
                m50.transform.rotation = p7760;
                m50.transform.scale = p72b0;
            }
            func_01B16360(&m->transform);
            s4->w2C = 0;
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
            s4->w2C = 0;
            s4->state = 31;
            /* fallthrough */
        case 31:
            s4->w2C = 0;
            s4->state++;
            /* fallthrough */
        case 32: {
            Msg50 *m = &m50;
            m->colorInit.transition = p6f40;
            m->colorInit.parent = (P6Node *)&D_01B00D40;
            func_01B0FA60(&m->colorInit);
            m->scaleInit.parent = (P6Node *)D_01B00D00;
            p6f40->current.a = 128.0f;
            p6f40->current.r = p6f40->current.g = p6f40->current.b = 255.0f;
            p6f40->target.r = p6f40->target.g = p6f40->target.b = 255.0f;
            p6f40->target.a = 0.0f;
            m->scaleInit.node = &p72e0->node;
            func_01B14B40(&m->scaleInit);
            func_002DD0B0(&p72e0->v.x, &p7140->node.v);
            m->scaleInit.parent = (P6Node *)D_01B00D00;
            m50.scaleInit.node = &p7310->node;
            func_01B14B40(&m->scaleInit);
            m->transform.parent = D_01B00D00;
            m50.transform.object = p7a60;
            m->transform.componentData = &D_01B00AC0;
            p7310->v.x = 1.0f;
            p7310->v.y = 1.0f;
            p7310->v.z = 1.0f;
            p7310->v.w = 0.048f;
            m50.transform.position = p7140;
            m50.transform.rotation = p7760;
            m50.transform.scale = p7310;
            func_01B16360(&m->transform);
            {
                AnimationNodeInit *message = &m50.animation;
                register AnimationPrograms *resource asm("$5") = D_01B1B71C;
                register void *table asm("$2") = D_01B1B6F0;
                register ComponentTransformNode *node asm("$7");
                register AnimationNodeInit *arg0 asm("$4");
                register u8 *obj32 asm("$5");
                asm("" : "+r"(table));
                *(ParticleNode *volatile *)&message->parent = &D_01B00D40;
                node = &D_01B077C0[2];
                *(volatile s32 *)&message->index = 10;
                *(AnimationPrograms *volatile *)&m50.animation.resource = resource;
                arg0 = message;
                asm volatile("" : "+r"(arg0));
                obj32 = (u8 *)0x01B10000;
                asm volatile("" : "+r"(obj32));
                *(void *volatile *)&message->data = table;
                obj32 += -28992;
                asm volatile("" : "+r"(obj32));
                *(ComponentTransformNode *volatile *)&m50.animation.transform = node;
                m50.animation.object = (AnimationNode *)obj32;
                func_01B19338(arg0);
            }
            /* DEBT(ORDER): Keep the companion signal and Z scale before the state increment,
             * then write the Y scale before clearing the frame counter. */
            {
                register float w asm("$f0") = 0.4f;
                register u8 *pos asm("$3");
                register u8 *comp asm("$2");
                register u32 st asm("$2");
                (*(volatile u32 *)&D_01B09E08.state) = 10;
                pos = (u8 *)0x01B00000;
                asm volatile("" : "+r"(pos));
                pos += 0x7140;
                asm volatile("" : "+r"(pos));
                (*(volatile float *)&p73d0->v.z) = 1.0f;
                st = (*(volatile u32 *)&s4->state);
                (*(volatile float *)&p73d0->v.w) = w;
                st++;
                (*(volatile float *)&p73d0->v.x) = 1.0f;
                (*(volatile u32 *)&s4->state) = st;
                comp = (u8 *)0x01B00000;
                asm volatile("" : "+r"(comp));
                (*(volatile float *)&p73d0->v.y) = 1.0f;
                comp += 0x7BB0;
                asm volatile("" : "+r"(comp));
                (*(volatile s32 *)&s4->w2C) = 0;
                *(void *volatile *)&((ComponentTransformNode *)comp)->position = pos;
            }
            /* fallthrough */
        }
        case 33:
            s4->state = 40;
            goto retry;
        case 40: {
            Msg50 *m = &m50;
            m50.scaleInit.node = (P6Node *)p7400;
            m->scaleInit.parent = (P6Node *)D_01B00D00;
            func_01B14B40(&m->scaleInit);
            {
                ComponentTransformInit *message = &m50.transform;
                ComponentTransformNode *obj40 = p7e50;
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
                n40 += 0x7400;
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
                pos40 += 0x6E00;
                asm("" : "+r"(pos40), "+m"(m50));
                *(volatile float *)(n40 + 0x2C) = f012;
                asm("" : "+r"(rot40), "+m"(m50));
                rot40 += 0x7760;
                asm("" : "+r"(rot40), "+m"(m50) : : "$4");
                *(void *volatile *)&m->transform.parent = D_01B00D00;
                *(volatile float *)(n40 + 0x20) = f1;
                *(volatile float *)(n40 + 0x24) = f1;
                m50.transform.position = (void *)pos40;
                m50.transform.rotation = (void *)rot40;
                m50.transform.scale = (Node30 *)n40;
                func_01B16360(message);
            }
            {
                register u8 *vc40 asm("$4") = (u8 *)0x01B00000;
                register u32 mk40 asm("$2");
                asm volatile("" : "+r"(vc40));
                mk40 = 0xFF;
                asm volatile("" : "+r"(mk40));
                vc40 += 0x7E50;
                asm volatile("" : "+r"(vc40));
                *(volatile u8 *)&m50.visit.mark = (u8)mk40;
                *(void *volatile *)&m->visit.cur = vc40;
                func_01B163E8(&m->visit);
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
                asm volatile("" : "+r"(res40_hi));
                par40 = (u8 *)0x01B00000;
                asm volatile("" : "+r"(par40));
                res40 = *(void *volatile *)(res40_hi - 18660);
                par40 += 0x0D40;
                asm volatile("" : "+r"(par40));
                *(void *volatile *)&message->parent = par40;
                idx40 = 3;
                asm volatile("" : "+r"(idx40));
                *(void *volatile *)&m50.animation.resource = res40;
                dat40 = (u8 *)0x01B20000;
                asm volatile("" : "+r"(dat40));
                *(volatile s32 *)&message->index = idx40;
                dat40 += -18704;
                asm volatile("" : "+r"(dat40));
                obj40b = (u8 *)0x01B10000;
                asm volatile("" : "+r"(obj40b));
                tr40b = (u8 *)0x01B00000;
                asm volatile("" : "+r"(tr40b));
                *(void *volatile *)&message->data = dat40;
                obj40b += -28224;
                asm volatile("" : "+r"(obj40b));
                tr40b += 0x7E50;
                asm volatile("" : "+r"(tr40b));
                arg40 = message;
                asm volatile("" : "+r"(arg40));
                *(void *volatile *)&m50.animation.object = obj40b;
                m50.animation.transform = (ComponentTransformNode *)tr40b;
                func_01B19338(arg40);
            }
            D_01B09BD8.state = 30;
            D_01B09DD0.state = 50;
            s4->w2C = 0;
            s4->state++;
            /* fallthrough */
        }
        case 41:
            s4->state++;
            /* fallthrough */
        case 42:
            s4->state++;
            /* fallthrough */
        case 43:
            D_01B09BD8.state = 10;
            s4->w2C = 0;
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
            p7280->v.x = 1.0f;
            p7280->v.y = 1.0f;
            p7280->v.z = 1.0f;
            p7280->v.w = 0.0385f;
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
                    prepareProgram4(&m50.animation, message, firstAnimation, firstComponent,
                                    D_01B1B71C, D_01B1B6F0, &D_01B00D40);
                    func_01B19338(message);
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
                    restartNode = &D_01B09B30[0];
                    target = p7140;
                    *(void *volatile *)&m->resource.parent = D_01B00D00;
                    m->resource.source = &D_01B00AC0;
                    *(void *volatile *)&m50.resource.target = target;
                    *(struct Oef2Hdr *volatile *)&m50.resource.resource = header;
                    /* DEBT(ORDER): Consume _d4 after the resource store so the index and object stores follow it. */
                    asm("" : "+m"(m50.resource.resource) : "r"(_d4));
                    m->resource.index = resourceIndex;
                    m50.resource.object = restartNode;
                    func_01B18AC8(&m->resource);
                }
                m50.countdown.object = restartNode;
                m50.countdown.frames = 0;
                func_01B18A90(&m50.countdown);
            }
            s4->w2C = 0;
            s4->state++;
            break;
        }
        case 52:
            if (p7310->v.w > 0.03f) {
                p7310->v.w -= 0.001f;
            }
            if (s4->w2C >= 67) {
                p73d0->v.x = 1.0f;
                p73d0->v.y = 1.0f;
                p73d0->v.z = 1.0f;
                D_01B09DD0.state = 60;
                D_01B09E08.state = 30;
                D_01B09E50.state = 400;
                p7d00->position = p5290;
                animationBeforeRestart = p90c0;
                p73d0->v.w = 0.044999998062849045f;
                func_01B19388(&animationBeforeRestart);
                {
                    AnimationNodeInit *message = &m50.animation;
                    prepareRestart(&m50.animation, message, p90c0, p7d00,
                                   D_01B1B71C, D_01B1B6F0, &D_01B00D40, 6);
                    func_01B19338(message);
                }
                {
                    ResourceNodeInit *message = &m50.resource;
                    /* DEBT(REG): Keep the header in a2 while preparing the resource arguments. */
                    /* DEBT(ORDER): Load the header before writing the parent pointer. */
                    register struct Oef2Hdr *resource asm("$6") = *(struct Oef2Hdr *volatile *)&D_01B00848;
                    /* DEBT(REG): Keep index 5 in a1 through the target and header stores. */
                    register int index asm("$5") = 5;
                    /* DEBT(REG): Keep the node in s1 across resource setup and countdown. */
                    register ResourceNode *node asm("$17") = &D_01B09B30[2];
                    /* DEBT(ORDER): Write the parent before the component source. */
                    *(void *volatile *)&message->parent = D_01B00D00;
                    /* DEBT(ORDER): Keep the source store after the parent store. */
                    *(void *volatile *)&message->source = &D_01B00AC0;
                    m50.resource.target = p5290;
                    m50.resource.resource = resource;
                    message->index = index;
                    m50.resource.object = node;
                    func_01B18AC8(message);
                }
                m50.countdown.frames = 0;
                m50.countdown.object = &D_01B09B30[2];
                func_01B18A90(&m50.countdown);
                s4->state++;
            }
            break;
        case 53:
            if (p5290->flags & 1) {
                trackerAnimationDetach = p90c0;
                func_01B19490(&trackerAnimationDetach);
                trackerAnimationAfterDetach = p90c0;
                func_01B19388(&trackerAnimationAfterDetach);
                trackerTransformDetach = p7d00;
                func_01B16458(&trackerTransformDetach);
                trackerTransformAfterDetach = p7d00;
                func_01B163B0(&trackerTransformAfterDetach);
                s4->state = 60;
                goto retry;
            }
            break;
        case 60:
            s4->state = 61;
            /* fallthrough */
        case 61: {
            p73d0->v.w = 0.28f;
            p73d0->v.x = 1.0f;
            p73d0->v.y = 1.0f;
            p73d0->v.z = 1.0f;
            func_002DD0B0(&p7370->v.x, p5290->position);
            p7bb0->position = p7370;
            previousAnimationBeforeRestart = p8fc0;
            func_01B19388(&previousAnimationBeforeRestart);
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
                    register void *resource asm("$6") = *(void *volatile *)&D_01B1B71C;
                    /* DEBT(REG): Keep the data address in a1 while preparing the transform. */
                    register u8 *data asm("$5") = D_01B1B6F0;
                    m50.animation.object = p8fc0;
                    /* DEBT(ORDER): Store the parent after the animation program lookup. */
                    *(void *volatile *)&message->parent = &D_01B00D40;
                    m50.animation.resource = resource;
                    message->data = data;
                    m50.animation.transform = p7bb0;
                    m50.animation.index = 0;
                    func_01B19338(message);
                }
                {
                    /* DEBT(REG): Keep the program header in a2 while filling the resource message. */
                    /* DEBT(ORDER): Load the header before writing the parent pointer. */
                    register struct Oef2Hdr *header asm("$6") = *(struct Oef2Hdr *volatile *)&D_01B00848;
                    restartNode = &D_01B09B30[1];
                    /* DEBT(ORDER): Keep the parent store ahead of the source store. */
                    *(void *volatile *)&m->resource.parent = D_01B00D00;
                    m50.resource.source = p7bb0;
                    m->resource.target = D_01B00A30;
                    resourceIndex = 3;
                    m50.resource.resource = header;
                    m->resource.index = resourceIndex;
                    restartSceneResource(&m->resource, restartNode, func_01B18AC8);
                }
                m50.countdown.object = restartNode;
                m50.countdown.frames = 0;
                func_01B18A90(&m->countdown);
            }
            s4->w2C = 0;
            s4->state++;
            break;
        }
        case 62:
            if (s4->w2C >= 8) {
                Msg50 *m = &m50;
                m50.blur.position = p7370;
                m->blur.parent = &D_01B00D40;
                m->blur.transform = &D_01B00AC0;
                m50.blur.object = p6e40;
                func_01B0F318(&m->blur);
                START_BLUR_FADE_29(m50, m, colorFade, p6e40, func_01B0F9D8);
                s4->w2C = 0;
                s4->state++;
            }
            /* fallthrough */
        case 63:
            if (s4->w2C >= 30) {
                Msg50 *m = &m50;
                /* DEBT(REG): Keep the step in f2 while f0 and f1 hold the two color values. */
                register float step asm("$f2");
                initWhiteFade(p6f40);
                orderWhiteFade(&m50.color, p6f40, &p6f40->target.a);
                step = 1.0f / 30.0f;
                m50.color.transition = p6f40;
                m->color.step = step;
                m->color.repetitions = 1;
                func_01B0FCA8(&m->color);
                s4->state++;
            }
            break;
        case 64:
            if (s4->w2C >= 58) {
                firstAnimationDetach = p8ec0;
                func_01B19490(&firstAnimationDetach);
                firstAnimationAfterDetach = p8ec0;
                func_01B19388(&firstAnimationAfterDetach);
                s4->state = 70;
                goto retry;
            }
            break;
        case 70:
            D_01B09BD8.state = 20;
            D_01B09E50.state = 700;
            s4->w2C = 0;
            s4->state++;
            break;
        case 71:
            if (s4->w2C > 0) {
                blurDetach = p6e40;
                func_01B0F970(&blurDetach);
                blurAfterDetach = p6e40;
                func_01B0F3A0(&blurAfterDetach);
                animationDetach = p91c0;
                func_01B19490(&animationDetach);
                animationAfterDetach = p91c0;
                func_01B19388(&animationAfterDetach);
                previousAnimationDetach = p8fc0;
                func_01B19490(&previousAnimationDetach);
                previousAnimationAfterDetach = p8fc0;
                func_01B19388(&previousAnimationAfterDetach);
                trackerDetach = p5290;
                func_01B0D358(&trackerDetach);
                trackerAfterDetach = p5290;
                func_01B0D230(&trackerAfterDetach);
                secondTrackerDetach = p52d0;
                func_01B0D358(&secondTrackerDetach);
                secondTrackerAfterDetach = p52d0;
                func_01B0D230(&secondTrackerAfterDetach);
                particleDetach = p5130;
                func_01B0F068(&particleDetach);
                particleAfterDetach = p5130;
                func_01B0EE80(&particleAfterDetach);
                secondParticleDetach = p5190;
                func_01B0F068(&secondParticleDetach);
                secondParticleAfterDetach = p5190;
                func_01B0EE80(&secondParticleAfterDetach);
                linkedDetach = p51f0;
                func_01B0F290(&linkedDetach);
                linkedAfterDetach = p51f0;
                func_01B0F140(&linkedAfterDetach);
                secondLinkedDetach = p5240;
                func_01B0F290(&secondLinkedDetach);
                secondLinkedAfterDetach = p5240;
                func_01B0F140(&secondLinkedAfterDetach);
                s4->state++;
            }
            break;
        case 72:
            if (s4->w2C >= 2) {
                Msg50 *m = &m50;
                /* DEBT(REG): Keep the step in f2 while f0 and f1 hold the two color values. */
                register float step asm("$f2");
                initWhiteFadeOut(p6f40);
                orderWhiteFade(&m50.color, p6f40, &p6f40->current.a);
                step = 0.1f;
                m50.color.transition = p6f40;
                m->color.step = step;
                m->color.repetitions = 1;
                func_01B0FCA8(&m->color);
                s4->state++;
            }
            break;
        case 73:
            if (s4->w2C >= 75) {
                Msg50 *m = &m50;
                p6d40->factors[3] = 1.0f;
                p6d40->factors[2] = 1.0f;
                p6d40->factors[1] = 1.0f;
                p6d40->factors[0] = 1.0f;
                p6d40->color[2] = 1.0f;
                p6d40->color[1] = 1.0f;
                p6d40->color[0] = 1.0f;
                m50.lightFade.fade.object = p6d40;
                m->lightFade.fade.rate = 0.1f;
                m->lightFade.endThreshold = 1.0f;
                m50.lightFade.fade.mode = 0;
                func_01B14098(&m->lightFade);
                s4->state++;
            }
            break;
        case 74:
            if (s4->w2C >= 90) {
                s4->state = 10000;
                goto retry;
            }
            break;
        case 10000:
            /* DEBT(ORDER): Keep the 9DD0 shutdown store last in the EE schedule. */
            *(volatile u32 *)&D_01B09DD0.state = 10000;
            D_01B09BD8.state = 10000;
            D_01B09E08.state = 10000;
            D_01B09E50.state = 10000;
            mE8 = p7000;
            func_01B11290(&mE8);
            mEC = p7000;
            func_01B11188(&mEC);
            mF0 = arg->p0;
            func_01B1A390(&mF0);
            break;
    }

    s4->w28 = (s32)((u32)s4->w28 + 1U);
    s4->w2C = (s32)((u32)s4->w2C + 1U);
}
