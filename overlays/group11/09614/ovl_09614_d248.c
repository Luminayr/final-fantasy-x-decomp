#include "vu0.h"
#include "../../directional_sprite_emitter.h"
#include "../../scene_controller_state.h"
#include "../../model_light_fade.h"
#include "../../scene_translation.h"
#include "../../effect_resource_nodes.h"
/* Group 11 effect 09614. State controller at 0x01B0D248. */
#include "../../color_transition.h"
#include "../../character_node_init.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

struct Chr;
struct Oef2Hdr;

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    float zStep;    /* 0x1C */
    float yStep;    /* 0x20 */
    u8 pad24[0x04];
    u32 updateCount; /* 0x28 */
    s32 timer;       /* 0x2C */
} EffectController;

typedef struct {
    void *p0;
    EffectController *obj;
} EffectControllerArg;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
    float f68;
    float f6C;
} Obj42B0;

typedef struct {
    u8 pad00[0x58];
    struct Chr *chr;
    u8 pad5C[0x10];
    s32 w6C;
} Obj4B90;

typedef struct {
    u8 pad00[0x20];
    float vector[4];
} Node30;

typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2C[0x04];
} Rot30;


typedef struct {
    ComponentTransformNode *object;
    void *parent;
    void *source;
    Node30 *position;
    Rot30 *rotation;
    Node30 *scale;
} TransformLinkMessage;

typedef struct {
    void *object;
    void *parent;
    s32 value;
} EffectInitMessage;

typedef struct {
    Obj4B90 *object;
    s32 flag;
} EffectFlagMessage;

extern ResourceNode D_01B0AB50[6];
extern void Ch_MotionSetHokan(struct Chr *, s32);
extern void func_0014D3F0(s32, s32, s32);
extern s32 func_001CE050(s32, s32);
extern s32 MsEffectCheckMotion(s32);
extern void op_et_bindeff(struct Chr *);
extern void *op_oef2_a_get(struct Oef2Hdr *, s32, s32);
extern s32 func_002D0570(s32);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_002DD0C0(void *, void *);

extern void func_01B0F038(EffectInitMessage *);
extern void func_01B0F0A0(void *);
extern void func_01B0F188(void *);
extern void func_01B0F720(DirectionalSpriteEmitterInit *);
extern void func_01B111B8(void *);
extern void func_01B111D8(void *);
extern void func_01B11260(void *);
extern void func_01B11830(void *);
extern void func_01B11898(void *);
extern void func_01B11920(void *);
extern void func_01B11B28(ColorTransitionMessage *);
extern void func_01B11B78(ColorTransitionMessage *);
extern void func_01B126C0(void *);
extern void func_01B12730(EffectFlagMessage *);
extern void func_01B12768(void *);
extern void func_01B127D8(void *);
extern void func_01B12810(void *);
extern void func_01B128B8(void *);
extern void func_01B12AB0(void *);
extern void func_01B12AE8(void *);
extern void func_01B12B58(void *);
extern void func_01B12C00(void *);
extern void func_01B12CA8(void *);
extern void func_01B12D88(void *);
extern void func_01B12E30(void *);
extern void func_01B12FB8(CharacterNodeInit *);
extern void func_01B13058(void *);
extern void func_01B13160(void *);
extern void func_01B15D58(ModelLightInit *);
extern void func_01B15E88(LightFadeSetup *);
extern void func_01B15F68(LightFadeWithThreshold *);
extern void func_01B16A10(void *);

extern void func_01B16EE0(SceneTranslationInit *);
extern void func_01B17578(void *);
extern void func_01B18230(TransformLinkMessage *);
extern void func_01B182B8(void *);
extern void func_01B19AE8(void *);
extern void func_01B1A960(ResourceCountdown *);
extern void func_01B1A998(ResourceNodeInit *);
extern void func_01B1B128(void *);
extern void func_01B1B160(void *);
extern void func_01B1B208(AnimationNodeInit *);
extern void func_01B1B258(void *);
extern void func_01B1B360(void *);
extern void func_01B1C260(void *);

extern struct Oef2Hdr *D_01B00960;
extern u8 D_01B009C0[];
extern s32 D_01B00B78[];
extern s32 D_01B00B84;
extern u8 D_01B00B90;
extern u8 D_01B00CA0[];
extern u8 D_01B00CC0[];
extern u8 D_01B00CD0[];
extern Rot30 D_01B00D00[];
extern u8 D_01B00D30[];
extern u8 D_01B00F6C;
extern P6Node D_01B00F70;
extern u8 D_01B00FB0[];
extern Obj42B0 D_01B042B0;
extern u8 D_01B044F0[];
extern SceneCharacterTransform D_01B04810;
extern ModelLight D_01B04970;
extern ColorTransition D_01B04A30;
extern Obj4B90 D_01B04AF0;
extern Obj4B90 D_01B04B90;
extern SceneTranslation D_01B04C80[4];
/* Node records are 0x30 bytes apart. State 12 takes its origin at element 9
 * and accesses three neighbours at offsets -0x1B0, -0x180 and +0x30. */
extern Node30 D_01B04DC0[];
extern Rot30 D_01B05120[];
extern Rot30 D_01B05150;
extern Rot30 D_01B051B0;
/* Matrix-bearing effect records, indexed in 0x150-byte strides. */
extern ComponentTransformNode D_01B05210[];
/* DEBT(ORDER): Keep a separate relocation for node 3 in the first state 12 transform. */
extern ComponentTransformNode D_01B05600[];
extern AnimationNode D_01B061D0[9];
extern DirectionalSpriteEmitter D_01B06AD0;
extern SceneControllerState D_01B0ACA8; /* Updated by func_01B0B6F8. */
extern u8 D_01B1D5C0[];
extern AnimationPrograms *D_01B1D5EC;

typedef struct {
    Node30 *object;
    void *parent;
} VectorNodeInit;

typedef struct {
    Rot30 *object;
    void *parent;
} RotationNodeInit;

typedef struct {
    Obj4B90 *object;
    float *output;
} CharacterVectorQuery;

typedef struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
} Msg_p;
typedef struct {
        void *p0;
        s32 w4;
        void *p8;
} Msg_w1;
typedef struct {
        void *p0;
        void *p4;
        float f8;
        float fC;
} Msg_f1;

typedef struct {
    u32 header[4];
    u32 dataAddress;
    u32 index;
} AnimationWords;

typedef struct {
    void *object;
    u32 parentAddress;
} VectorWords;

typedef union {
    LightFadeSetup light;
    ModelLightInit lightInit;
    LightFadeWithThreshold lightThreshold;
    SceneTranslationInit translation;
    VectorNodeInit vectorNode;
    VectorWords vectorWords;
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
    } p;
    EffectInitMessage init;
    TransformLinkMessage link;
    AnimationNodeInit particle;
    AnimationWords animationWords;
    ResourceCountdown countdown;
    ResourceNodeInit a9;
    EffectFlagMessage flagMessage;
    struct {
        void *p0;
        s32 w4;
        void *p8;
    } w1;
    struct {
        void *p0;
        s32 w4;
    } w;
    struct {
        void *p0;
        u8 b4;
    } b;
    RotationNodeInit rotationNode;
    CharacterVectorQuery characterVector;
    CharacterNodeInit characterInit;
    EffectFlagMessage flag;
    struct {
        void *p0;
        u8 b4;
        u8 b5;
    } b1;
    struct {
        void *p0;
        void *p4;
        float f8;
        float fC;
    } f1;
    ColorTransitionMessage color;
    DirectionalSpriteEmitterInit emitter;
} MsgU;

/* The shared message area: records start at its head or 0x10 bytes in. */
typedef union {
    MsgU h;
    struct {
        u8 pad00[0x10];
        MsgU r;
    } at10;
} Msg60;

static inline void setEffectResource(ResourceNodeInit *message, ResourceNode *object,
                                     void *parent, void *source, void *position,
                                     struct Oef2Hdr *resource, s32 index)
{
    message->object = object;
    message->parent = parent;
    message->source = source;
    message->target = position;
    message->resource = resource;
    message->index = index;
}

static inline void setParticleStart(AnimationNodeInit *message, AnimationNode *object,
                                    void *parent, ComponentTransformNode *transform, AnimationPrograms *definitions,
                                    void *particleData, s32 index)
{
    message->object = object;
    message->parent = parent;
    message->transform = transform;
    message->resource = definitions;
    message->data = particleData;
    message->index = index;
}

static inline void setGrayscaleTransition(ColorTransition *transition, float current,
                                          float target, float alpha)
{
    transition->current.b = current;
    transition->current.g = current;
    transition->current.r = current;
    transition->current.a = alpha;
    transition->target.b = target;
    transition->target.g = target;
    transition->target.r = target;
    transition->target.a = alpha;
}

void ovl_09614_d248(EffectControllerArg *arg)
{
    float mat00[4][4];
    float vec40[4];
    u8 pad50[0x10];
    Msg60 m60;
    void *m90;
    void *m94;
    void *m98;
    void *m9C;
    void *mA0;
    void *mA4;
    void *mA8;
    void *mAC;
    void *mB0;
    void *mB4;
    void *mB8;
    void *mBC;
    void *mC0;
    void *mC4;
    void *mC8;
    void *mCC;
    void *mD0;
    void *mD4;
    void *mD8;
    AnimationNode *p62d0 = &D_01B061D0[1];
    EffectController *s = arg->obj;
    u8 *p44f0 = D_01B044F0;
    AnimationNode *p68d0 = &D_01B061D0[7];
    Obj4B90 *p4b90 = &D_01B04B90;
    SceneTranslation *p4cd0 = &D_01B04C80[1];
    ColorTransition *p4a30 = &D_01B04A30;
    Obj4B90 *p4af0 = &D_01B04AF0;
    Node30 *p4f70 = &D_01B04DC0[9];
    ComponentTransformNode *p5600 = &D_01B05210[3];

/* Immediate transitions dispatch again before either timer advances. */
retry:
    switch (s->state) {
    case 0:
        func_0014D3F0(7, 0, (s32)op_oef2_a_get(D_01B00960, 5, 0));
        {
            SceneTranslationInit *init;
            SceneTranslationInit *message = &m60.h.translation;
            ((SceneTranslationInit *)&m60.h)->source = p5600;
            message->parent = &D_01B00F70;
            /* DEBT(ORDER): Keep the translation object address live at the parent store. */
            asm("" : "+m"(m60.h.translation.parent) : "r"(&D_01B04C80[0]));
            /* DEBT(ORDER): Prepare the translation argument before the object store
             * so the store fills the call delay slot. */
            init = message;
            asm("" : "+r"(init) : "m"(m60.h));
            m60.h.translation.object = &D_01B04C80[0];
            func_01B16EE0(init);
        }
        D_01B04C80[0].translation[1] = -50.0f;
        D_01B04C80[0].translation[0] = 0.0f;
        D_01B04C80[0].translation[2] = 70.0f;
        setEffectResource(&m60.at10.r.a9, &D_01B0AB50[0], &D_01B00F70, D_01B00D30, D_01B00CA0,
                          D_01B00960, 0);
        func_01B1A998(&m60.at10.r.a9);
        D_01B0AB50[0].flags |= 6;
        m60.h.countdown.object = &D_01B0AB50[0];
        m60.h.countdown.frames = 0;
        func_01B1A960(&m60.h.countdown);
        {
            ModelLightInit *message = &m60.h.lightInit;
            ((ModelLightInit *)&m60.h)->object = &D_01B04970;
            message->parent = (struct P6Node *)D_01B00FB0;
            func_01B15D58(message);
        }
        s->state = 10;
    case 10:
        {
            LightFadeSetup *message = &m60.h.light;
            D_01B04970.factors[3] = 0.5f;
            D_01B04970.factors[2] = 0.5f;
            D_01B04970.factors[1] = 0.5f;
            D_01B04970.factors[0] = 0.5f;
            D_01B04970.color[2] = 0.5f;
            D_01B04970.color[1] = 0.5f;
            D_01B04970.color[0] = 0.5f;
            ((LightFadeSetup *)&m60.h)->object = &D_01B04970;
            message->rate = 0.02f;
            ((LightFadeSetup *)&m60.h)->mode = 0;
            func_01B15E88(message);
        }
        s->state++;
        break;

    case 11:
        s->timer = 0;
        s->state = 12;
        break;

    case 12:
        if (s->timer >= 10) {
            /* DEBT(REG): The original gives this vector s2 ahead of the rotation; here local
             * allocation ties the rotation's high half into it and lets it win s2. */
            register Node30 *base __asm__("$18") = &D_01B04DC0[9];
            Node30 *p4fa0 = base + 1;
            Node30 *p4dc0 = base - 9;
            /* DEBT(REG): Keep the scale in s7 across the rotation call, leaving s4 for p4dc0. */
            register Node30 *nextScale asm("$23");
            Node30 *p4df0 = base - 8;
            /* DEBT(REG): Keep the upper half of the rotation address in a1 until s3 is ready. */
            register u32 rotationHi asm("$5");
            Rot30 *rot;
            ComponentTransformNode *x4;
            SceneTranslation *t0;
            MsgU *c;

            /* DEBT(FAKE): Split the rotation address because GCC otherwise uses s3 for both halves. */
            MIPS_LUI_HI(rotationHi, D_01B051B0);
            /* DEBT(FAKE): Complete the address in s3 after the other two high halves load. */
            MIPS_ADDIU_LO(rot, rotationHi, D_01B051B0);
            x4 = &D_01B05210[4];
            t0 = &D_01B04C80[0];
            c = &m60.h;
            /* The record area starts 0x10 bytes into the shared message buffer. */
            c = (MsgU *)((u8 *)c + 0x10);
            /* DEBT(ORDER): Store the object before the parent so the next vector
             * address is computed before loading the 45.0f Z offset. */
            ((volatile VectorNodeInit *)c)->object = base;
            ((VectorNodeInit *)c)->parent = &D_01B00F70;
            func_01B16A10(c);
            nextScale = p4fa0;
            base->vector[0] = t0->translation[0];
            base->vector[1] = t0->translation[1] + 5.0f;
            base->vector[2] = t0->translation[2] + 45.0f;
            base->vector[3] = 1.0f;
            ((RotationNodeInit *)&m60.at10.r)->object = rot;
            ((RotationNodeInit *)c)->parent = &D_01B00F70;
            func_01B17578(c);
            /* DEBT(ORDER): Set the first angle before clearing the third. */
            ((volatile Rot30 *)rot)->w20 = -0x1800;
            rot->w24 = 0;
            ((volatile Rot30 *)rot)->w28 = 0;
            ((VectorNodeInit *)&m60.at10.r)->object = nextScale;
            ((VectorNodeInit *)c)->parent = &D_01B00F70;
            func_01B16A10(c);
            m60.at10.r.link.rotation = rot;
            m60.at10.r.link.scale = nextScale;
            m60.at10.r.link.object = x4;
            c->link.parent = &D_01B00F70;
            m60.at10.r.link.position = base;
            m60.at10.r.link.source = D_01B05600;
            func_01B18230(&c->link);
            c->characterInit.parent = &D_01B00F70;
            m60.at10.r.characterInit.object = p4b90;
            m60.at10.r.characterInit.characterId = D_01B00B84;
            m60.at10.r.characterInit.flags = 0;
            func_01B12FB8(&c->characterInit);
            m60.at10.r.p.p0 = p4b90;
            m60.at10.r.p.p4 = x4;
            func_01B128B8(c);
            m60.at10.r.w.p0 = p4b90;
            c->w.w4 = 0xB0;
            func_01B12B58(c);
            m60.at10.r.b.p0 = p4b90;
            m60.at10.r.b.b4 = 0xFF;
            func_01B127D8(c);
            m60.at10.r.flag.object = p4b90;
            m60.at10.r.flag.flag = 0;
            func_01B12730(&c->flag);
            m60.at10.r.characterVector.object = p4b90;
            m60.at10.r.characterVector.output = base[1].vector;
            func_01B126C0(&c->characterVector);
            {
                AnimationNode *slot = &D_01B061D0[0];
                MsgU *d = (MsgU *)((u8 *)c - 0x10);
                m60.h.p.p0 = p4dc0;
                d->p.p4 = &D_01B00F70;
                func_01B16A10(d);
                m60.h.p.p0 = p4af0;
                m60.h.p.p4 = p4dc0->vector;
                func_01B12CA8(d);
                p4dc0->vector[1] -= 5.0f;
                p4dc0->vector[3] = 1.0f;
                vec40[0] = 0.0f;
                vec40[1] = 0.0f;
                vec40[2] = 0.0f;
                vec40[3] = 1.0f;
                func_002DD0C0(mat00, p5600->matrix);
                func_002DD0B0(mat00[3], D_01B00CC0);
                func_002DCE08(vec40, mat00, vec40);
                p4dc0->vector[0] += vec40[0];
                p4dc0->vector[2] += vec40[2];
                m60.h.vectorNode.object = p4df0;
                ((VectorNodeInit *)d)->parent = &D_01B00F70;
                func_01B16A10(d);
                /* DEBT(ORDER): Store the object before the scale vector and source. */
                ((volatile TransformLinkMessage *)d)->object = &D_01B05210[0];
                p4df0->vector[0] = 1.0f;
                p4df0->vector[1] = 1.0f;
                p4df0->vector[2] = 1.0f;
                p4df0->vector[3] = 0.175f;
                ((TransformLinkMessage *)d)->parent = &D_01B00F70;
                /* DEBT(ORDER): Keep the rotation address load ahead of the Z store. */
                ((volatile TransformLinkMessage *)d)->source = D_01B00D30;
                m60.h.link.position = p4dc0;
                {
                    /* DEBT(REG): Use a1 for the rotation address before the transform call. */
                    register Rot30 *rotation asm("$5") = D_01B05120;
                    m60.h.link.rotation = rotation;
                }
                m60.h.link.scale = p4df0;
                func_01B18230(&d->link);
                D_01B05210[0].state = 1;
                m60.h.particle.object = slot;
                m60.h.particle.index = 0;
                d->particle.parent = D_01B00FB0;
                m60.h.particle.transform = &D_01B05210[0];
                m60.h.particle.resource = D_01B1D5EC;
                d->particle.data = D_01B1D5C0;
                func_01B1B208(&d->particle);
            }
            s->timer = 0;
            s->state = 30;
        }
        break;

    case 30:
        if (s->timer >= 80) {
            /* DEBT(REG): Keep the shared callback argument in s0 across calls. */
            register MsgU *command __asm__("$16");
            /* DEBT(REG): Keep the position in s1 while the scale address is updated in s2. */
            register Node30 *p4e20 asm("$17");
            Node30 *p4e50;
            ComponentTransformNode *component;
            AnimationNode *slot;
            int animationIndex;

            P6Node *parent;

            /* DEBT(REG): Keep the first vector message in a0 across the state store. */
            register MsgU *initial asm("$4");

            parent = &D_01B00F70;
            command = &m60.h;
            p4e20 = &D_01B04DC0[2];
            /* DEBT(ORDER): Form the command address after the position address. */
            asm("" : "+r"(command) : "r"(p4e20));
            /* DEBT(ORDER): Finish the parent address before storing the position. */
            asm("" : "+r"(command) : "r"(parent));
            ((Msg_p *)&m60.h)->p0 = p4e20;
            /* DEBT(ORDER): Keep the position store ahead of the state update. */
            asm("" : : : "memory");
            *(volatile u32 *)&D_01B0ACA8.state = 160;
            initial = command;
            component = &D_01B05210[1];
            /* DEBT(ORDER): Reserve v0 while forming the component address and first argument. */
            asm("" : "+m"(D_01B0ACA8.state) : "r"(initial), "r"(component) : "$2");
            /* DEBT(TYPE): Write the EE parent address as a word after the state update. */
            ((VectorWords *)command)->parentAddress = (u32)parent;
            /* DEBT(ORDER): Leave the next position calculation in the call delay slot. */
            asm("" : : "m"(((VectorWords *)command)->parentAddress));
            p4e50 = p4e20 + 1;
            func_01B16A10(initial);
            /* DEBT(ORDER): Keep the position live so the unit scale loads after initialization. */
            asm("" : : "r"(p4e20));
            /* DEBT(ORDER): Load the unit scale before the position query. */
            asm("" : : "f"(1.0f));
            m60.h.p.p0 = p4af0;
            m60.h.p.p4 = p4e20->vector;
            func_01B12C00(command);
            animationIndex = 1;
            slot = &D_01B061D0[1];
            /* DEBT(ORDER): Keep the slot index live from the position query through resource setup. */
            asm("" : "+r"(animationIndex));
            p4e20->vector[1] -= 3.0f;
            /* DEBT(ORDER): Finish the position vector before storing the scale node's parent. */
            *(volatile float *)&p4e20->vector[3] = 1.0f;
            m60.h.p.p0 = p4e50;
            ((volatile Msg_p *)command)->p4 = parent;
            func_01B16A10(command);
            {
                /* DEBT(REG): Load the width into f0 while f20 holds the unit scale. */
                register float width asm("$f0");
                /* DEBT(REG): Hold the rotation address in a1 while a0 carries command. */
                register Rot30 *rotation asm("$5");

                m60.h.link.object = component;
                rotation = D_01B05120;
                p4e50->vector[0] = 1.0f;
                width = 0.35f;
                p4e50->vector[3] = width;
                ((TransformLinkMessage *)command)->source = D_01B00D30;
                m60.h.link.rotation = rotation;
                m60.h.link.position = p4e20;
                /* DEBT(ORDER): Store position and rotation before publishing the scale pointer. */
                asm("" : "+r"(p4e50) : "m"(m60.h.link.position), "m"(m60.h.link.rotation));
            }
            m60.h.link.scale = p4e50;
            p4e50->vector[1] = 1.0f;
            p4e50->vector[2] = 1.0f;
            command->link.parent = parent;
            func_01B18230(&command->link);
            {
                /* DEBT(REG): Keep the program table in a2 while v0 is reused for activation. */
                /* DEBT(ORDER): Load the table before the component state changes. */
                register AnimationPrograms *programs asm("$6") = *(AnimationPrograms *volatile *)&D_01B1D5EC;
                /* DEBT(REG): Use a1 for the data address while v0 holds the activation byte. */
                register u8 *data asm("$5") = D_01B1D5C0;
                /* DEBT(REG): Reuse v0 for the activation byte after loading the program table. */
                register int active asm("$2");
                void *root = D_01B00FB0;

                m60.h.particle.object = slot;
                active = 1;
                /* DEBT(ORDER): Activate the component before writing the animation parent. */
                ((volatile ComponentTransformNode *)component)->state = active;
                command->particle.parent = root;
                m60.h.particle.resource = programs;
                command->particle.data = data;
                m60.h.particle.transform = component;
                command->particle.index = animationIndex;
            }
            func_01B1B208(&command->particle);
            /* DEBT(ORDER): Keep the controller's saved slot live across animation setup. */
            asm("" : : "r"(p62d0));
            {
                struct Oef2Hdr *resource = D_01B00960;
                command->a9.parent = parent;
                m60.h.a9.source = component;
                command->a9.target = D_01B00CA0;
                m60.h.a9.resource = resource;
                command->a9.index = animationIndex;
                m60.h.a9.object = &D_01B0AB50[1];
            }
            func_01B1A998(&command->a9);
            m60.h.countdown.object = &D_01B0AB50[1];
            m60.h.countdown.frames = 0;
            func_01B1A960(&command->countdown);
            s->timer = 0;
            s->state++;
        }
        break;

    case 31:
        if (s->timer >= 80) {
            s->state = 32;
        }
        break;

    case 32:
        if (s->timer >= 90) {
            /* DEBT(REG): Keep the parent in v0 until the offset 4 store. */
            register u8 *parent asm("$2") = D_01B00FB0;
            /* DEBT(REG): Hold the data address in a1 through the offset 12 store. */
            register u8 *data asm("$5") = D_01B00D30;
            Node30 *pos = &D_01B04DC0[0];
            MsgU *command = &m60.h;
            MsgU *init;
            m60.h.p.p8 = pos;
            command->p.p4 = parent;
            command->p.pC = data;
            /* DEBT(ORDER): Prepare the argument after the data store so the object
             * pointer can be written in the call delay slot. */
            init = command;
            asm("" : "+r"(init) : "r"(&D_01B042B0), "m"(m60.h));
            m60.h.p.p0 = &D_01B042B0;
            func_01B111D8(init);
            D_01B042B0.f28 = 64.0f;
            D_01B042B0.f24 = 64.0f;
            D_01B042B0.f20 = 64.0f;
            D_01B042B0.f2C = 0.0f;
            D_01B042B0.f38 = 128.0f;
            D_01B042B0.f34 = 128.0f;
            D_01B042B0.f30 = 128.0f;
            D_01B042B0.f3C = 64.0f;
            D_01B042B0.f60 = 1.0f;
            D_01B042B0.f64 = 0.9f;
            ((Msg_f1 *)&m60.h)->p0 = &D_01B042B0;
            ((Msg_f1 *)&m60.h)->p4 = NULL;
            ((Msg_f1 *)command)->f8 = 0.05f;
            ((Msg_f1 *)command)->fC = 0.05f;
            func_01B11898(&m60.h);
            s->state = 60;
        }
        break;

    case 60:
        if (s->timer >= 117) {
            MsgU *command = &m60.h;

            m60.h.p.p0 = p4a30;
            command->p.p4 = D_01B00FB0;
            func_01B11920(&m60.h);
            {
                float black = 0.0f;
                ColorTransitionMessage *fade = &m60.h.color;
                setGrayscaleTransition(p4a30, black, 255.0f, 128.0f);
                fade->transition = p4a30;
                fade->step = 0.125f;
                fade->repetitions = 1;
                func_01B11B28(fade);
            }
            s->timer = 0;
            s->state++;
        }
        break;

    case 61:
        if (s->timer >= 7) {
            MsgU *command = &m60.h;
            struct Chr *character;
            command->p.p0 = &D_01B04810;
            command->p.p4 = &D_01B00F70;
            command->p.p8 = D_01B00CA0;
            command->p.pC = D_01B00D00;
            command->p.p10 = D_01B00CD0;
            func_01B19AE8(command);
            {
                /* DEBT(FAKE): Use a local name for the same actor so its address
                 * is formed here independently of the shared p4b90 pointer. */
                extern Obj4B90 trailActor asm("D_01B04B90");
                /* DEBT(REG): Use v0 for the actor address before reusing it for the joint. */
                register Obj4B90 *actor asm("$2") = &trailActor;
                /* DEBT(ORDER): Materialize the actor pointer before accessing the character. */
                asm("" : "+r"(actor));
                character = actor->chr;
            }
            {
                /* DEBT(REG): Reuse v0 for the joint number after the character load. */
                register int joint asm("$2") = 0x72;
                /* DEBT(ORDER): Write the joint and character before the translation links. */
                ((volatile SceneCharacterTransform *)&D_01B04810)->joint = joint;
                ((volatile SceneCharacterTransform *)&D_01B04810)->character = character;
            }
            ((volatile SceneTranslationInit *)&m60.h)->source = &D_01B04810.node;
            ((volatile SceneTranslationInit *)&m60.h)->object = p4cd0;
            command->translation.parent = &D_01B00F70;
            func_01B16EE0(&command->translation);
            p4cd0->translation[1] = 5.0f;
            /* DEBT(ORDER): Clear Z and set X before publishing the effect object. */
            *(volatile float *)&p4cd0->translation[2] = 0.0f;
            *(volatile float *)&p4cd0->translation[0] = 0.5f;
            /* DEBT(ORDER): Keep Y live while reloading the parent in v1.
             * Exclude a1 to match the register used by the parent store in the delay slot. */
            asm("" : "+m"(p4cd0->translation[1]) : "r"(D_01B00FB0) : "$5");
            ((volatile EffectInitMessage *)command)->object = p44f0;
            ((EffectInitMessage *)command)->value = 0xFF;
            ((EffectInitMessage *)command)->parent = D_01B00FB0;
            func_01B0F038(&command->init);
            {
                Node30 *pos = &D_01B04DC0[6];
                AnimationNode *trail = &D_01B061D0[3];
                AnimationNode *last = &D_01B061D0[8];
                Rot30 *rot = &D_01B05150;
                ComponentTransformNode *xf = &D_01B05210[5];
                Node30 *p4f10 = pos + 1;
                ComponentTransformNode *p5360 = xf - 4;
                ((VectorNodeInit *)command)->object = pos;
                ((VectorNodeInit *)command)->parent = &D_01B00F70;
                func_01B16A10(command);
                /* DEBT(ORDER): Write Z, X, Y and W before publishing the rotation node. */
                *(volatile float *)&pos->vector[2] = 5.0f;
                *(volatile float *)&pos->vector[0] = 0.0f;
                *(volatile float *)&pos->vector[1] = 0.0f;
                *(volatile float *)&pos->vector[3] = 1.0f;
                ((volatile Msg_p *)&m60.h)->p0 = rot;
                command->p.p4 = &D_01B00F70;
                func_01B17578(command);
                rot->w20 = 0x4000;
                rot->w24 = 0;
                rot->w28 = 0;
                {
                    VectorNodeInit *message = &command->vectorNode;
                    message->object = p4f10;
                    message->parent = &D_01B00F70;
                    func_01B16A10(message);
                }
                p4f10->vector[0] = 1.0f;
                p4f10->vector[1] = 1.0f;
                p4f10->vector[2] = 1.0f;
                /* DEBT(ORDER): Finish the trail scale before storing the transform parent. */
                *(volatile float *)&p4f10->vector[3] = 1.08f;
                ((volatile TransformLinkMessage *)command)->parent = &D_01B00F70;
                m60.h.link.object = xf;
                m60.h.link.source = p5360;
                m60.h.link.position = pos;
                m60.h.link.rotation = rot;
                m60.h.link.scale = p4f10;
                func_01B18230(&command->link);
                {
                    /* DEBT(REG): Hold the trail program table in a1 through the resource store. */
                    register AnimationPrograms *programs asm("$5") = D_01B1D5EC;
                    int active = 1;
                    int index = 7;

                    xf->state = active;
                    /* DEBT(ORDER): Keep the activation byte live through the state store. */
                    asm("" : : "r"(active));
                    m60.h.particle.resource = programs;
                    /* DEBT(ORDER): Form the data pointer before storing the transform. */
                    asm("" : : "r"(D_01B1D5C0));
                    {
                        /* DEBT(FAKE): Name this parent separately so GCC forms its address
                         * here and reloads the next animation table address in a1. */
                        extern u8 trailRoot[] asm("D_01B00FB0");
                        /* DEBT(REG): Reuse a1 for the parent after storing the program table. */
                        register u8 *root asm("$5") = trailRoot;
                        m60.h.particle.transform = xf;
                        command->particle.index = index;
                        m60.h.particle.object = trail;
                        command->particle.parent = root;
                    }
                    command->particle.data = D_01B1D5C0;
                }
                func_01B1B208(&command->particle);
                trail->pE0 = D_01B009C0;
                ((Msg_w1 *)command)->w4 = 0x21;
                command->w1.p0 = trail;
                func_01B1B128(command);
                {
                    /* DEBT(REG): Use a0 for rotation before passing the message in it. */
                    register Rot30 *rotation asm("$4");
                    /* DEBT(REG): Keep the scale pointer in v1 until the width store. */
                    register P6Node30 *scale asm("$3");
                    void *position;

                    position = &D_01B04C80[0].node;
                    scale = (P6Node30 *)p5360->scale;
                    /* DEBT(FAKE): Split the rotation address after preparing the scale and width. */
                    MIPS_LUI_HI_AFTER_RF(rotation, D_01B05120, scale, 0.126f);
                    /* DEBT(ORDER): Delay the flag address in a1 until the rotation store. */
                    asm("" : "+r"(position) : : "$5");
                    /* DEBT(FAKE): Finish the address in a0 after forming the position pointer. */
                    MIPS_ADDIU_LO(rotation, rotation, D_01B05120);
                    ((volatile ComponentTransformNode *)p5360)->rotation = rotation;
                    /* DEBT(ORDER): Keep the width store between the rotation and position stores. */
                    asm("" : "+m"(scale->v.w));
                    *(volatile float *)&scale->v.w = 0.126f;
                    m60.h.b1.p0 = p5360;
                    ((volatile ComponentTransformNode *)p5360)->position = position;
                    {
                        /* DEBT(REG): Reuse v1 for the flag byte in the call delay slot. */
                        register u8 flag asm("$3") = *(volatile u8 *)&D_01B00F6C;
                        m60.h.b1.b5 = flag;
                    }
                }
                func_01B182B8(command);
                {
                    /* DEBT(ORDER): Read the program table before publishing the animation slot. */
                    AnimationPrograms *programs = *(AnimationPrograms *volatile *)&D_01B1D5EC;
                    int index = 4;

                    ((volatile AnimationNodeInit *)&m60.h)->object = last;
                    command->particle.parent = D_01B00FB0;
                    m60.h.particle.transform = p5360;
                    m60.h.particle.resource = programs;
                    command->particle.data = D_01B1D5C0;
                    command->particle.index = index;
                }
                func_01B1B208(&command->particle);
            }
            D_01B0ACA8.state = 700;
            s->state++;
        }
        break;

    case 62:
        if (s->timer >= 8) {
            {
                float white = 255.0f;
                float black = 0.0f;
                ColorTransitionMessage *fade = &m60.h.color;
                setGrayscaleTransition(p4a30, white, black, 128.0f);
                fade->transition = p4a30;
                fade->step = 0.05f;
                fade->repetitions = 1;
                func_01B11B28(fade);
            }
            m90 = &D_01B042B0;
            func_01B111B8(&m90);
            {
                MsgU *command = &m60.h;
                /* DEBT(REG): Hold the header in a3 across the parent and source stores. */
                register struct Oef2Hdr *resource asm("$7") = D_01B00960;
                u8 *source = D_01B00D30;
                /* DEBT(REG): Reuse v0 for the parent after loading the header. */
                register P6Node *parent asm("$2") = &D_01B00F70;
                /* DEBT(REG): Keep the translation address in a1 through the target store. */
                register SceneTranslation *target asm("$5") = &D_01B04C80[0];
                /* DEBT(REG): Reserve a2 for the resource index while filling the message. */
                register int index asm("$6") = 2;
                command->a9.parent = parent;
                command->a9.source = source;
                ((ResourceNodeInit *)&m60.h)->target = target;
                ((ResourceNodeInit *)&m60.h)->resource = resource;
                ((ResourceNodeInit *)command)->index = index;
                ((ResourceNodeInit *)&m60.h)->object = &D_01B0AB50[2];
                func_01B1A998(&command->a9);
                m60.h.countdown.object = &D_01B0AB50[2];
                m60.h.countdown.frames = 0;
                func_01B1A960(&command->countdown);
            }
            m94 = &D_01B061D0[0];
            func_01B1B360(&m94);
            s->timer = 0;
            s->state = 50;
            goto retry;
        }
        break;

    case 50:
        s->state++;
    case 51:
        s->timer = 0;
        s->state++;
    case 52:
        s->state = 40;
        goto retry;

    case 40:
        if (func_002D0570(2) == 0) {
            s->state++;
            goto retry;
        }
        break;

    case 41:
        s->timer = 0;
        s->state = 70;
        goto retry;

    case 70:
        if (s->timer >= 34) {
            op_et_bindeff(p4b90->chr);
            s->state++;
        }
        break;

    case 71:
        {
            MsgU *first = &m60.h;
            /* DEBT(ORDER): Pass this argument directly in a0 before forming the flag message. */
            asm("" : "+r"(first));
            m60.h.p.p4 = NULL;
            m60.h.p.p0 = p4b90;
            func_01B12810(first);
        }
        {
            EffectFlagMessage *msg = &m60.h.flagMessage;
            int flag = 1;
            m60.h.flagMessage.object = p4b90;
            msg->flag = flag;
            func_01B12730(msg);
        }
        s->zStep = 1.0f;
        s->yStep = 0.01f;
        s->state++;
        break;

    case 72:
        s->state++;
    case 73: {
        Node30 *n = &D_01B04DC0[9];
        s->zStep *= 0.95f;
        n->vector[2] -= s->zStep;
        if (s->timer >= 116) {
            s->timer = 0;
            s->state = 100;
        }
        break;
    }

    case 20: {
        MsgU *command = &m60.h;
        command->w1.p0 = p4af0;
        command->w1.w4 = 0xDE;
        func_01B12B58(command);
        D_01B0ACA8.state = 170;
        s->timer = 0;
        s->state++;
        break;
    }

    case 21:
        if (s->timer >= 2) {
            {
                MsgU *first = &m60.h;
                /* DEBT(ORDER): Form the first call argument directly in a0. */
                asm("" : "+r"(first));
                m60.h.p.p0 = p62d0;
                /* DEBT(ORDER): Store slot 1 before forming the call argument. */
                asm("" : "+m"(m60.h.p.p0));
                m60.h.p.p4 = NULL;
                func_01B1B160(first);
            }
            {
                MsgU *second = &m60.h;
                /* DEBT(ORDER): Form the slot 3 address alongside the second argument pointer. */
                asm("" : "+r"(second) : "r"(&D_01B061D0[3]));
                m60.h.p.p0 = &D_01B061D0[3];
                m60.h.p.p4 = NULL;
                func_01B1B160(second);
            }
            s->state++;
        }
        break;

    case 22:
        if (s->timer >= 89) {
            D_01B0ACA8.state = 1000;
            s->state = 100;
        }
        break;

    case 100:
        D_01B0ACA8.state = 1000;
        s->timer = 0;
        s->state++;
        break;

    case 101:
        if (s->timer >= 1) {
            /* DEBT(REG): Use the EE stack pointer for the first message address. */
            register u8 *stack asm("$29");
            MsgU *command;
            void *matrix;
            /* DEBT(REG): Keep the output in a0 before a2 takes the same vector as input. */
            register float *out asm("$4");
            float z = -50.0f;
            float w = 1.0f;

            /* DEBT(ORDER): Prepare both addresses before the Z store, leaving v1 for the matrix base. */
            asm("" : : "r"(vec40), "r"(p5600) : "$2");
            vec40[2] = z;
            matrix = p5600->matrix;
            out = vec40;
            /* DEBT(ORDER): Set up the matrix and output arguments before storing W and X.
             * Direct dispatch into state 101 leaves Y untouched. */
            asm("" : : "r"(matrix), "r"(out));
            vec40[3] = w;
            vec40[0] = 0.0f;
            func_002DCE08(out, matrix, vec40);
            vec40[1] -= 50.0f;
            m60.h.p.p0 = p4af0;
            m60.h.p.p4 = NULL;
            /* DEBT(FAKE): This frame places m60 at sp+0x60. Address it directly
             * so the compiler only saves &m60.h in s0 after this call. */
            func_01B12768(stack + 0x60);
            command = &m60.h;
            command->p.p0 = p4af0;
            command->p.p4 = vec40;
            func_01B12AE8(command);
            command->w1.p0 = p62d0;
            command->w1.w4 = 1;
            func_01B1B160(command);
            {
                /* DEBT(REG): Use v1 for slot 3 while a0 receives the restart message. */
                register AnimationNode *slot asm("$3") = &D_01B061D0[3];
                command->w1.p0 = slot;
            }
            command->w1.w4 = 1;
            func_01B1B160(command);
            func_001CE050(D_01B00B84, 0xB1);
            s->state++;
        }
        break;

    case 102:
        if (s->timer >= 12) {
            SceneTranslation *base = &D_01B04C80[0];
            /* DEBT(FAKE): Alias the matrix table so GCC builds its address here instead of reloading p5600. */
            extern ComponentTransformNode rows[] asm("D_01B05210");
            P6Node *root = (P6Node *)D_01B00FB0;
            ComponentTransformNode *matrix = &rows[3];
            DirectionalSpriteEmitterInit *emitter = &m60.h.emitter;
            /* DEBT(REG): Keep the origin address in v1 after the parent store frees v0. */
            register float *origin asm("$3");
            /* DEBT(REG): Compute the velocity row in a1 before a0 becomes the call argument. */
            register float *velocity asm("$5");
            /* DEBT(ORDER): Form the stack address before completing the matrix and parent addresses. */
            asm("" : "=m"(m60.h.emitter.parent) : "r"(emitter));
            /* DEBT(ORDER): Reserve v1 and a1 for the origin and velocity calculations. */
            asm("" : : "r"(matrix), "r"(root) : "$3", "$5");
            origin = &base->node.v.x;
            velocity = matrix->matrix[2];
            emitter->parent = root;
            m60.h.emitter.storage = NULL;
            m60.h.emitter.capacity = 0;
            m60.h.emitter.stride = 0;
            /* DEBT(ORDER): Prepare the emitter address before publishing the origin.
             * The volatile origin store keeps it between the object and velocity stores. */
            asm("" : "=m"(m60.h.emitter.origin) : "r"(&D_01B06AD0));
            m60.h.emitter.object = &D_01B06AD0;
            ((volatile DirectionalSpriteEmitterInit *)&m60.h.emitter)->origin = origin;
            m60.h.emitter.velocity = velocity;
            func_01B0F720(&m60.h.emitter);
            D_01B06AD0.anims[0] = op_oef2_a_get(D_01B00960, 9, 0);
            D_01B06AD0.anims[1] = op_oef2_a_get(D_01B00960, 9, 0);
            {
                float gray = 180.0f;
                float black = 0.0f;
                ColorTransitionMessage *fade = &m60.h.color;
                setGrayscaleTransition(p4a30, gray, black, 128.0f);
                fade->transition = p4a30;
                fade->step = 1.0f / 30.0f;
                fade->repetitions = 1;
                func_01B11B78(fade);
            }
            {
                /* DEBT(REG): Keep the header in a2 so a1 holds the resource index. */
                register struct Oef2Hdr *resource asm("$6");
                ResourceNodeInit *msg = &m60.h.a9;
                msg->parent = &D_01B00F70;
                msg->source = D_01B00D30;
                m60.h.a9.target = base;
                resource = D_01B00960;
                m60.h.a9.resource = resource;
                msg->index = 3;
                m60.h.a9.object = &D_01B0AB50[3];
            }
            func_01B1A998(&m60.h.a9);
            m60.h.countdown.object = &D_01B0AB50[3];
            m60.h.countdown.frames = 0;
            func_01B1A960(&m60.h.countdown);
            s->state++;
        }
        break;

    case 103:
        if (s->timer >= 12) {
            s->zStep = 2.0f;
            s->yStep = -0.5f;
            s->timer = 0;
            s->state = 104;
        }
        break;

    case 104: {
        Node30 *n = &D_01B04DC0[9];
        n->vector[1] += s->yStep;
        n->vector[2] -= s->zStep;
        if (s->timer >= 30) {
            s->state = 90;
            goto retry;
        }
        break;
    }

    case 80: {
        MsgU *msg = &m60.h;
        float *vec = p4f70->vector;
        /* DEBT(FAKE): Alias the actor so its address is independent of the earlier matrix reload. */
        extern Obj4B90 localActor asm("D_01B04AF0");
        /* DEBT(REG): Build the actor address in a1 while v0 holds the vector. */
        register Obj4B90 *obj asm("$5") = &localActor;
        m60.h.p.p4 = vec;
        m60.h.p.p0 = obj;
        func_01B12E30(msg);
        {
            /* DEBT(REG): Reuse v0 for the rotation address after storing state 800. */
            register Rot30 *rot asm("$2");
            /* DEBT(REG): Keep the controller state in v0 during the rotation reset. */
            register int next asm("$2") = 800;
            /* DEBT(REG): Keep the reset timer in a0 for the shared frame increment. */
            register int timer asm("$4") = 0;
            D_01B0ACA8.state = next;
            rot = &D_01B051B0;
            /* DEBT(ORDER): Prepare the timer and load Y and Z before clearing the first rotation angle. */
            asm("" : : "r"(timer), "f"(p4f70->vector[1]), "f"(p4f70->vector[2]));
            rot->w20 = 0;
            p4f70->vector[1] -= 60.0f;
            p4f70->vector[2] += 160.0f;
            s->timer = timer;
            s->state++;
        }
        break;
    }

    case 81:
        p4f70->vector[2] -= 6.0f;
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            s->state = 90;
        }
        break;

    case 90:
        func_0014D3F0(7, 1, (s32)op_oef2_a_get(D_01B00960, 5, 0));
        D_01B0ACA8.state = 900;
        s->state++;
        break;

    case 91:
        m98 = p62d0;
        func_01B1B360(&m98);
        m9C = p62d0;
        func_01B1B258(&m9C);
        {
            /* DEBT(REG): Use v1 for slot 7 before a0 holds the next copy of its address. */
            register AnimationNode *slot asm("$3") = &D_01B061D0[7];
            mA0 = slot;
        }
        func_01B1B360(&mA0);
        /* DEBT(ORDER): Keep both slot addresses live across the message handoff.
         * Exclude v1 so slot 7 is reloaded in a0 before the next call. */
        asm("" : "+m"(mA0) : "r"(p68d0), "r"(p62d0) : "$3");
        mA4 = p68d0;
        func_01B1B258(&mA4);
        mA8 = &D_01B061D0[4];
        func_01B1B360(&mA8);
        mAC = &D_01B061D0[4];
        func_01B1B258(&mAC);
        vec40[0] = 0.0f;
        vec40[1] = 0.0f;
        vec40[2] = 30.0f;
        vec40[3] = 1.0f;
        func_002DCE08(vec40, p5600->matrix, vec40);
        {
            MsgU *msg = &m60.h;
            m60.h.p.p0 = p4af0;
            msg->p.p4 = vec40;
            func_01B12AE8(&m60.h);
        }
        Ch_MotionSetHokan(p4af0->chr, 0);
        {
            int actor;
            Rot30 *rotation;
            /* DEBT(REG): Keep the position node in v0 through the four vector stores. */
            register Node30 *n asm("$2");
            float z;
            /* DEBT(REG): Keep X in f1 while f0 holds Z. */
            register float x asm("$f1") = -10.0f;
            actor = D_01B00B84;
            /* DEBT(ORDER): Start the character ID load before materializing X. */
            asm("" : "+r"(actor));
            /* DEBT(ORDER): Reserve v0 for the position after X so v1 loads the ID. */
            asm("" : "+f"(x) : : "$2");
            z = -60.0f;
            n = &D_01B04DC0[9];
            /* DEBT(ORDER): Prepare the position and Z before using the actor ID. */
            asm("" : "+r"(actor) : "r"(n), "f"(z));
            rotation = &D_01B051B0;
            /* DEBT(ORDER): Reuse v1 for the rotation after the ID load and before the vector stores. */
            asm("" : "+r"(rotation) : "r"(actor) : "memory");
            n->vector[0] = x;
            n->vector[1] = 0.0f;
            n->vector[2] = z;
            n->vector[3] = 1.0f;
            rotation->w20 = 0;
            func_001CE050(actor, 0xB3);
        }
        {
            /* DEBT(REG): Use a1 for the character node before clearing the second argument. */
            register Obj4B90 *ch asm("$5") = p4b90;
            /* DEBT(ORDER): Materialize the node address before loading its character pointer. */
            asm("" : "+r"(ch));
            Ch_MotionSetHokan(ch->chr, 0);
        }
        s->timer = 0;
        s->state++;
        break;

    case 92:
        if (s->timer >= 32) {
            Rot30 *rotation;
            u8 *animationData;
            u8 *animationParent;
            u8 *source;
            s32 i;
            s32 *jointIds;
            Node30 *scale = &D_01B04DC0[8];
            MsgU *initial = &m60.h;
            m60.h.vectorNode.object = scale;
            initial->vectorNode.parent = &D_01B00F70;
            func_01B16A10(initial);
            scale->vector[2] = 1.0f;
            jointIds = D_01B00B78;
            rotation = D_01B00D00;
            animationData = D_01B1D5C0;
            animationParent = D_01B00FB0;
            source = D_01B00D30;
            scale->vector[3] = 0.05f;
            scale->vector[1] = 1.0f;
            scale->vector[0] = 1.0f;
            for (i = 0; i < 2; i++) {
                MsgU *command = &m60.h;
                Node30 *position = &D_01B04DC0[12 + i];
                ComponentTransformNode *transform = &D_01B05210[8 + i];
                m60.h.vectorNode.object = position;
                command->vectorNode.parent = &D_01B00F70;
                func_01B16A10(command);
                m60.h.w1.p8 = position->vector;
                m60.h.w1.w4 = *jointIds;
                m60.h.w1.p0 = p4b90;
                func_01B12AB0(command);
                position->vector[3] = 1.0f;
                m60.h.link.object = transform;
                m60.h.link.position = position;
                command->link.parent = &D_01B00F70;
                command->link.source = source;
                command->link.rotation = rotation;
                m60.h.link.scale = scale;
                func_01B18230(&command->link);
                {
                    /* DEBT(REG): Use v0 for activation before loading the animation data address. */
                    register int flag asm("$2") = 1;
                    transform->state = flag;
                }
                m60.h.particle.resource = D_01B1D5EC;
                m60.h.particle.object = &D_01B061D0[5 + i];
                m60.h.particle.transform = transform;
                command->particle.parent = animationParent;
                command->particle.data = animationData;
                command->particle.index = 5;
                func_01B1B208(&command->particle);
                jointIds++;
            }
            s->timer = 0;
            s->state++;
        }
        break;

    case 93:
        if (s->timer >= 53) {
            MsgU *command;
            ResourceNode *node;
            struct Oef2Hdr *resource;
            /* DEBT(REG): Keep the source component in a1 while preparing the target. */
            register ComponentTransformNode *component asm("$5");
            /* DEBT(REG): Keep the resource index in a2 while a3 holds the header. */
            register int index asm("$6");
            void *target;
            command = &m60.h;
            node = &D_01B0AB50[5];
            resource = D_01B00960;
            /* DEBT(ORDER): Complete the header load before setting up the links. */
            asm("" : "+r"(resource));
            /* DEBT(ORDER): Keep the command address live across the header load. */
            asm("" : "+r"(command) : "r"(resource));
            component = &D_01B05210[0];
            target = D_01B00CA0;
            /* DEBT(ORDER): Form the target address across the parent store. */
            asm("" : "+r"(target));
            command->a9.parent = &D_01B00F70;
            /* DEBT(ORDER): Keep the source in a1 through the parent store. */
            asm("" : "+r"(component));
            index = 5;
            m60.h.a9.source = component;
            ((ResourceNodeInit *)command)->target = target;
            ((ResourceNodeInit *)&m60.h)->resource = resource;
            ((ResourceNodeInit *)command)->index = index;
            ((ResourceNodeInit *)&m60.h)->object = node;
            func_01B1A998(&command->a9);
            m60.h.countdown.object = node;
            m60.h.countdown.frames = 0;
            func_01B1A960(&command->countdown);
            s->state++;
        }
        break;

    case 94:
        if (s->timer >= 60) {
            MsgU *command = &m60.h;
            ComponentTransformNode *component = &D_01B05210[0];
            Node30 *scale = &D_01B04DC0[1];
            ResourceNode *node;
            /* DEBT(REG): Keep the header in a2 while v0 supplies the parent. */
            register struct Oef2Hdr *resource asm("$6");
            component->position = &p4cd0->node;
            scale->vector[0] = 1.0f;
            scale->vector[1] = 1.0f;
            scale->vector[2] = 1.0f;
            ((AnimationNodeInit *)&m60.h)->object = &D_01B061D0[0];
            ((AnimationNodeInit *)&m60.h)->transform = component;
            p4cd0->translation[1] = 2.5f;
            scale->vector[3] = 0.122499995f;
            ((AnimationNodeInit *)command)->parent = D_01B00FB0;
            ((AnimationNodeInit *)&m60.h)->resource = D_01B1D5EC;
            /* DEBT(TYPE): Store the EE data address as a word so GCC can schedule
             * the component position independently of this message field. */
            ((AnimationWords *)command)->dataAddress = (u32)D_01B1D5C0;
            ((AnimationNodeInit *)command)->index = 8;
            func_01B1B208(&command->particle);
            node = &D_01B0AB50[4];
            {
                /* DEBT(REG): Hold index 4 in a1 through the header store. */
                register int index asm("$5") = 4;
                /* DEBT(REG): Reuse v1 for the target after loading the header. */
                register void *target asm("$3") = D_01B00CA0;
                resource = D_01B00960;
                command->a9.parent = &D_01B00F70;
                m60.h.a9.source = component;
                ((ResourceNodeInit *)command)->target = target;
                ((ResourceNodeInit *)&m60.h)->resource = resource;
                ((ResourceNodeInit *)command)->index = index;
                ((ResourceNodeInit *)&m60.h)->object = node;
            }
            func_01B1A998(&command->a9);
            m60.h.countdown.object = node;
            m60.h.countdown.frames = 0;
            func_01B1A960(&command->countdown);
            s->state++;
        }
        break;

    case 95:
        if (s->timer >= 100) {
            D_01B04970.factors[3] = 1.0f;
            D_01B04970.factors[2] = 1.0f;
            D_01B04970.factors[1] = 1.0f;
            D_01B04970.factors[0] = 1.0f;
            D_01B04970.color[2] = 1.0f;
            D_01B04970.color[1] = 1.0f;
            D_01B04970.color[0] = 1.0f;
            {
                LightFadeWithThreshold *fade = &m60.h.lightThreshold;
                /* DEBT(ORDER): Address the mode from the stack in the call delay slot. */
                ((LightFadeSetup *)&m60.h)->mode = 0;
                fade->fade.object = &D_01B04970;
                fade->fade.rate = 0.05f;
                fade->endThreshold = 1.0f;
                func_01B15F68(fade);
            }
            s->state++;
        }
        break;

    case 96:
        if (s->timer >= 125) {
            s->state = 10000;
            goto retry;
        }
        break;

    case 10000:
        s->timer = 0;
        s->state = 10001;
    case 10001:
        D_01B0ACA8.state = 10000;
        s->state++;
        break;

    case 10002: {
        float *position;
        mB0 = &D_01B061D0[0];
        func_01B1B360(&mB0);
        mB4 = &D_01B061D0[0];
        func_01B1B258(&mB4);
        mB8 = p44f0;
        func_01B0F188(&mB8);
        mBC = p44f0;
        func_01B0F0A0(&mBC);
        mC0 = &D_01B042B0;
        func_01B11830(&mC0);
        mC4 = &D_01B042B0;
        func_01B11260(&mC4);
        {
            Msg_p *msg = (Msg_p *)&m60.h;
            position = vec40;
            m60.h.p.p0 = p4af0;
            msg->p4 = position;
            func_01B12D88(msg);
            m60.h.p.p0 = p4af0;
            msg->p4 = position;
            func_01B12AE8(msg);
            mC8 = p4af0;
            func_01B13160(&mC8);
            mCC = p4af0;
            func_01B13058(&mCC);
            m60.h.p.p0 = p4b90;
            msg->p4 = position;
            func_01B12D88(msg);
            msg->p4 = position;
            m60.h.p.p0 = p4b90;
            func_01B12AE8(msg);
        }
        p4b90->w6C = 0;
        mD0 = p4b90;
        func_01B13160(&mD0);
        mD4 = p4b90;
        func_01B13058(&mD4);
        mD8 = arg->p0;
        func_01B1C260(&mD8);
        break;
    }
    }

    /* Retail advances the signed frame timer with a wrapping word add. */
    s->timer = (s32)((u32)s->timer + 1U);
    s->updateCount++;
}
