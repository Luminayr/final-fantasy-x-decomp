#include "vu0.h"
#include "../../directional_sprite_emitter.h"
#include "../../scene_controller_state.h"
#include "../../blur_node.h"
#include "../../model_light_fade.h"
#include "../../color_transition.h"
#include "../../character_node_init.h"
#include "../../effect_character.h"
#include "../../effect_resource_nodes.h"
#include "../../scene_translation.h"

struct Chr;
struct Oef2Hdr;

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    u8 pad1C[4];
    float zStep;      /* 0x20 */
    float yStep;      /* 0x24 */
    u8 pad28[4];
    u32 totalFrames;        /* 0x2C */
    s32 stateFrames;        /* 0x30 */
} ObjD258;

typedef struct {
    void *node;
    ObjD258 *obj;
} ArgD258;

typedef struct {
    SceneCharacterTransform transform;
    u8 pad158[8];
} JointAttachment;

typedef struct {
        u8 pad00[0x10];
        ComponentTransformInit message;
} Msg_component70;
typedef struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
        void *p18;
} Msg_p;
typedef struct {
        void *p0;
        void *p4;
        void *p8;
        s32 wC;
        void *p10;
        s32 w14;
} Msg_pwp;
typedef struct {
        void *p0;
        s32 w4;
        s32 w8;
} Msg_w;
typedef struct {
        void *p0;
        s32 w4;
        void *p8;
} Msg_wp;
typedef struct {
        void *p0;
        u8 b4;
        u8 b5;
} Msg_b;
typedef struct {
        u8 pad00[0x10];
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
} Msg_m70;
typedef struct {
        u8 pad00[0x10];
        ResourceNodeInit message;
} Msg_resource70;
typedef struct {
        u8 pad00[0x10];
        CharacterNodeInit characterInit;
} Msg_m70c;
typedef struct {
        u8 pad00[0x10];
        void *p0;
        s32 w4;
} Msg_m70w1;
typedef struct {
        u8 pad00[0x10];
        void *p0;
        u8 b4;
} Msg_m70b;

typedef union {
    TransformNodeInit joint;
    SceneTranslationInit translation;
    ComponentTransformInit component;
    struct {
        u8 pad00[0x10];
        ComponentTransformInit message;
    } component70;
    P5Args character;
    CharacterNodeInit characterInit;
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
        void *p18;
    } p;
    AnimationNodeInit particle;
    ResourceNodeInit resource;
    ResourceCountdown countdown;
    struct {
        void *p0;
        void *p4;
        void *p8;
        s32 wC;
        void *p10;
        s32 w14;
    } pwp;
    DirectionalSpriteEmitterInit emitter;
    struct {
        void *p0;
        s32 w4;
        s32 w8;
    } w;
    struct {
        void *p0;
        s32 w4;
        void *p8;
    } wp;
    ColorTransitionMessage color;
    LightFadeWithThreshold lightThreshold;
    LightFadeSetup light;
    ModelLightInit lightInit;
    ColorAndScalarFade colorFade;
    BlurNodeInit blur;
    struct {
        void *p0;
        u8 b4;
        u8 b5;
    } b;
    struct {
        u8 pad00[0x10];
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
    } m70;
    struct {
        u8 pad00[0x10];
        ResourceNodeInit message;
    } resource70;
    struct {
        u8 pad00[0x10];
        CharacterNodeInit characterInit;
    } m70c;
    struct {
        u8 pad00[0x10];
        void *p0;
        s32 w4;
    } m70w1;
    struct {
        u8 pad00[0x10];
        void *p0;
        u8 b4;
    } m70b;
} Msg60;

extern s32 D_01B00044;
extern struct Oef2Hdr *D_01B00960;
extern u8 D_01B00964;
extern u8 D_01B00970[];
extern u8 D_01B009C0[];
extern s32 D_01B00B78[];
extern s32 D_01B00B84;
extern u8 D_01B00B90;
extern u8 D_01B00CA0[];
extern u8 D_01B00CC0[];
extern u8 D_01B00CD0[];
extern u8 D_01B00D00[];
extern ComponentTransformNode D_01B00D30;
extern P6Node D_01B00F70;
extern P6Node D_01B00FB0;
extern P6Node30 D_01B00FF0;
extern u8 D_01B011D0[];
extern BlurNode D_01B042B0;
extern u8 D_01B044F0[];
extern u8 D_01B04510[];
typedef struct {
    u8 pad00[0x30];
    float values[4];
    SceneTranslation *source;
    u8 pad44[0x0C];
} PositionLink;

extern PositionLink D_01B04570[2];
extern u8 D_01B04610[];
extern u8 D_01B04630[];
typedef struct {
    u8 pad00[0x30];
    float position[4];
    u8 pad40[4];
    float progress;
    float step;
} PositionTransition;

extern PositionTransition D_01B04650;
extern JointAttachment D_01B046B0[2];
extern ModelLight D_01B04970;
extern ColorTransition D_01B04A30;
extern P5Chr D_01B04AF0;
extern P5Chr D_01B04B90;
extern SceneTranslation D_01B04C30;
extern SceneTranslation D_01B04C80[4];
extern P6Node30 D_01B04DC0[18];
/* DEBT(ORDER): State 73 reloads the address of D_01B04DC0[9] independently. */
extern P6Node30 D_01B04F70;
extern P6RotNode30 D_01B05120[];
extern P6RotNode30 D_01B05150;
extern P6RotNode30 D_01B05180;
extern P6RotNode30 D_01B051B0;
extern ComponentTransformNode D_01B05210[12];
extern AnimationNode D_01B065D0;
extern AnimationNode D_01B069D0;
extern ComponentTransformNode D_01B058A0;
extern ComponentTransformNode D_01B059F0;
extern AnimationNode D_01B061D0[9];
extern DirectionalSpriteEmitter D_01B06AD0;
extern ResourceNode D_01B0AB50[6];

extern SceneControllerState D_01B0ACA8; /* Updated by func_01B0B778. */
extern u8 D_01B1EB50[];
extern AnimationPrograms *D_01B1EB7C;

extern void Ch_MotionSetHokan(struct Chr *, int);
extern void func_0014D3F0(int, int, int);
extern int MsGetWeaponHandle(int, int);
extern s32 func_001CE050(s32, s32);
extern s32 MsEffectCheckMotion(s32);
extern void func_00282060(void *, s32, s32);
extern void op_et_bindeff(struct Chr *);
extern void *op_oef2_a_get(struct Oef2Hdr *, int, int);
extern int func_002D02E8(struct Oef2Hdr *, u16, u16, int);
extern s32 func_002D0570(s32);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_002DD0C0(void *, void *);

extern void func_01B0F810(void *);
extern void func_01B0F878(void *);
extern void func_01B0F960(void *);
extern void func_01B0FEF8(DirectionalSpriteEmitterInit *);
extern void func_01B119D8(void *);
extern void func_01B11A98(void *);
extern void func_01B11C78(void *);
extern void func_01B11CE0(void *);
extern void func_01B11F30(void *);
extern void func_01B121B0(void *);
extern void func_01B121D0(BlurNodeInit *);
extern void func_01B12258(void *);
extern void func_01B12828(void *);
extern void func_01B12890(ColorAndScalarFade *);
extern void func_01B12918(void *);
extern void func_01B12B20(ColorTransitionMessage *);
extern void func_01B12B70(ColorTransitionMessage *);
extern void func_01B13648(void *);
extern void func_01B136B8(void *);
extern void func_01B13728(void *);
extern void func_01B137D0(void *);
extern void func_01B13808(void *);
extern void func_01B138B0(void *);
extern void func_01B13AA8(void *);
extern void func_01B13AE0(P5Args *);
extern void func_01B13B50(void *);
extern void func_01B13BF8(void *);
extern void func_01B13CA0(void *);
extern void func_01B13D80(P5Args *);
extern void func_01B13E28(void *);
extern void func_01B13FB0(CharacterNodeInit *);
extern void func_01B14050(void *);
extern void func_01B14158(void *);
extern void func_01B16D50(ModelLightInit *);
extern void func_01B16E80(LightFadeSetup *);
extern void func_01B16F60(LightFadeWithThreshold *);
extern void func_01B17A08(void *);
extern void func_01B17ED8(void *);
extern void func_01B18468(SceneTranslationInit *);
extern void func_01B18B00(void *);
extern void func_01B197B8(ComponentTransformInit *);
extern void func_01B19840(void *);
extern void func_01B1B070(TransformNodeInit *);
extern void func_01B1BEE8(ResourceCountdown *);
extern void func_01B1BF20(ResourceNodeInit *);
extern void func_01B1C6B0(void *);
extern void func_01B1C6E8(void *);
extern void func_01B1C790(AnimationNodeInit *);
extern void func_01B1C7E0(void *);
extern void func_01B1C8E8(void *);
extern void func_01B1D7E8(void *);

#define p5210 (&D_01B05210[0])
#define p4c80 (&D_01B04C80[0])
void ovl_09114_d258(ArgD258 *update)
{
    float mat00[16];
    float vec40[4];
    float vec50[4];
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
    void *mDC;
    void *mE0;
    void *mE4;
    void *mE8;
    void *mEC;
    void *mF0;
    P6Node30 *p4f70;
    P6Node30 *p5090;
    /* DEBT(REG): Keep the seventh node after the base in s2 across calls. */
    register P6Node30 *p50c0 __asm__("$18");
    /* DEBT(REG): Keep the eighth node after the base in s3 across calls. */
    register P6Node30 *p50f0 __asm__("$19");
    /* DEBT(REG): Carry the color transition in s4 across dispatch. */
    register ColorTransition *p4a30 __asm__("$20");
    /* DEBT(REG): Retain the animation node in s5 for the release calls. */
    register AnimationNode *p62d0 __asm__("$21");
    ComponentTransformNode *p5f30;
    AnimationNode *slot7;
    ObjD258 *s8;
    ComponentTransformNode *p5600;
    u8 *p44f0;
    P5Chr *p4af0;
    P5Chr *p4b90;
    SceneTranslation *p4cd0;
    P6RotNode30 *p5120;
    P6RotNode30 *p51b0;
    ComponentTransformNode *p5360;

    if (D_01B00044 < 4) {
        return;
    }

    {
        /* DEBT(REG): Reuse v0 for the color address after computing the position node. */
        register u32 colorHi asm("$2");

        /* DEBT(FAKE): GCC otherwise loads both halves of the color address in s4. */
        MIPS_LUI_HI(colorHi, D_01B04A30);
        /* DEBT(FAKE): Complete the color address in s4 across dispatch. */
        MIPS_ADDIU_LO(p4a30, colorHi, D_01B04A30);
    }
    p4f70 = &D_01B04DC0[9];
    p5090 = p4f70 + 6;
    p50c0 = p4f70 + 7;
    p5600 = &D_01B05210[3];
    p5f30 = p5600 + 7;
    s8 = update->obj;
    p62d0 = &D_01B061D0[1];
    p50f0 = p4f70 + 8;
    p44f0 = D_01B044F0;
    slot7 = &D_01B061D0[7];
    p4af0 = &D_01B04AF0;
    p4b90 = &D_01B04B90;
    p4cd0 = &D_01B04C80[1];
    p5120 = &D_01B05120[0];
    p51b0 = &D_01B051B0;
    p5360 = &D_01B05210[1];

retry:
    switch (s8->state) {
    case 0: {
        Msg60 *m;
        SceneTranslation *t;
        ResourceNode *e;
        func_0014D3F0(7, 0, (int)op_oef2_a_get(D_01B00960, 5, 0));
        m = &m60;
        ((SceneTranslationInit *)m)->parent = &D_01B00F70;
        ((SceneTranslationInit *)&m60)->source = p5600;
        ((SceneTranslationInit *)&m60)->object = t = &D_01B04C80[0];
        func_01B18468(&m->translation);
        {
            float y = -50.0f;
            t->translation[2] = 70.0f;
            t->translation[1] = y;
        }
        {
            ResourceNodeInit *r = &((Msg_resource70 *)&m60)->message;
            ((Msg_resource70 *)&m60)->message.object = e = &D_01B0AB50[0];
            r->parent = &D_01B00F70;
            r->source = &D_01B00D30;
            r->target = D_01B00CA0;
            ((Msg_resource70 *)&m60)->message.resource = D_01B00960;
            t->translation[0] = 0.0f;
            ((Msg_resource70 *)&m60)->message.index = 0;
            func_01B1BF20(r);
        }
        ((ResourceCountdown *)&m60)->object = e;
        ((ResourceCountdown *)&m60)->frames = 0;
        e->flags |= 6;
        func_01B1BEE8(&m->countdown);
        ((ModelLightInit *)&m60)->object = &D_01B04970;
        ((ModelLightInit *)m)->parent = &D_01B00FB0;
        func_01B16D50(&m->lightInit);
        s8->state = 10;
    }
    case 10: {
        Msg60 *m = &m60;
        D_01B04970.factors[3] = 0.5f;
        D_01B04970.factors[2] = 0.5f;
        D_01B04970.factors[1] = 0.5f;
        D_01B04970.factors[0] = 0.5f;
        D_01B04970.color[2] = 0.5f;
        D_01B04970.color[1] = 0.5f;
        D_01B04970.color[0] = 0.5f;
        ((LightFadeSetup *)&m60)->object = &D_01B04970;
        ((LightFadeSetup *)m)->rate = 0.02f;
        ((LightFadeSetup *)&m60)->mode = 0;
        func_01B16E80(&m->light);
        s8->state++;
        break;
    }

    case 11:
        s8->state = 12;
        break;

    case 12:
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            P6Node30 *pos = &D_01B04DC0[9];
            Msg60 *m;
            P6Node *f70;
            /* DEBT(REG): Keep the first component in s6 across node initialization and character setup. */
            register ComponentTransformNode *xf4 __asm__("$22");
            SceneTranslation *c80;
            /* DEBT(REG): The original rematerializes the rotation into s3; here it shares
             * the function-wide high half and would otherwise take a later register. */
            register P6RotNode30 *rot __asm__("$19");
            P6Node30 *t23;
            P6Node30 *t20;
            P6Node30 *t17;
            AnimationNode *particle;
            ComponentTransformNode *xf;
            func_001CE050(D_01B00B90, 0xD9);
            f70 = &D_01B00F70;
            m = (Msg60 *)&((Msg_m70 *)&m60)->p0;
            ((Msg_m70 *)&m60)->p0 = pos;
            xf4 = &D_01B05210[4];
            c80 = &D_01B04C80[0];
            ((Msg_p *)m)->p4 = f70;
            func_01B17A08(m);
            rot = p51b0;
            /* DEBT(ORDER): Keep the rotation pointer live while scheduling the translation loads. */
            asm("" : "+r"(rot));
            pos->v.w = 1.0f;
            t23 = pos + 1;
            t20 = pos - 9;
            pos->v.z = c80->translation[2] + 45.0f;
            pos->v.y = c80->translation[1] + 5.0f;
            pos->v.x = c80->translation[0];
            t17 = pos - 8;
            ((Msg_m70 *)&m60)->p0 = rot;
            ((Msg_p *)m)->p4 = f70;
            func_01B18B00(m);
            rot->v.y = 0;
            rot->v.x = -0x1800;
            rot->v.z = 0;
            ((Msg_m70 *)&m60)->p0 = t23;
            m->p.p4 = f70;
            func_01B17A08(m);
            {
                /* DEBT(REG): Keep the scale in a1 while preparing the component message. */
                register P6Node30 *scale asm("$5") = t23;

                /* DEBT(ORDER): Store the transform between the scale and rotation pointers. */
                ((volatile Msg_component70 *)&m60)->message.scale = scale;
                ((volatile Msg_component70 *)&m60)->message.object = xf4;
                ((volatile Msg_component70 *)&m60)->message.rotation = rot;
                ((ComponentTransformInit *)m)->parent = f70;
                ((Msg_component70 *)&m60)->message.componentData = p5600;
                ((Msg_component70 *)&m60)->message.position = pos;
            }
            func_01B197B8(&m->component);
            ((CharacterNodeInit *)m)->parent = f70;
            ((Msg_m70c *)&m60)->characterInit.object = p4b90;
            ((Msg_m70c *)&m60)->characterInit.characterId = D_01B00B84;
            ((Msg_m70c *)&m60)->characterInit.flags = 0;
            func_01B13FB0(&m->characterInit);
            ((Msg_m70 *)&m60)->p0 = p4b90;
            ((Msg_m70 *)&m60)->p4 = xf4;
            func_01B138B0(m);
            ((Msg_m70b *)&m60)->p0 = p4b90;
            ((Msg_m70b *)&m60)->b4 = 0xFF;
            func_01B137D0(m);
            ((Msg_m70 *)&m60)->p0 = p4b90;
            ((Msg_m70 *)&m60)->p4 = 0;
            func_01B13728(m);
            ((Msg_m70w1 *)&m60)->p0 = p4b90;
            ((Msg_w *)m)->w4 = 0xB0;
            func_01B13B50(m);
            ((Msg_m70 *)&m60)->p0 = p4b90;
            ((Msg_m70 *)&m60)->p4 = &pos[1].v;
            func_01B136B8(m);
            m = &m60;
            ((Msg_p *)&m60)->p0 = t20;
            particle = &D_01B061D0[0];
            ((Msg_p *)m)->p4 = f70;
            func_01B17A08(m);
            ((Msg_p *)&m60)->p4 = &t20->v;
            ((Msg_p *)&m60)->p0 = p4af0;
            func_01B13CA0(m);
            t20->v.w = 1.0f;
            vec40[0] = -0.5f;
            vec40[1] = 0.0f;
            t20->v.y -= 5.0f;
            vec40[2] = 0.0f;
            vec40[3] = 1.0f;
            func_002DD0C0(mat00, p5600->matrix);
            func_002DD0B0(&mat00[12], D_01B00CC0);
            func_002DCE08(vec40, mat00, vec40);
            ((Msg_p *)&m60)->p0 = t17;
            ((Msg_p *)m)->p4 = f70;
            t20->v.x += vec40[0];
            t20->v.z += vec40[2];
            func_01B17A08(m);
            xf = &D_01B05210[0];
            /* DEBT(ORDER): Set the object before writing Z and the uniform scale. */
            ((volatile ComponentTransformInit *)&m60)->object = xf;
            *(volatile float *)&t17->v.z = 1.0f;
            *(volatile float *)&t17->v.w = 0.175f;
            m->component.parent = f70;
            ((ComponentTransformInit *)m)->componentData = &D_01B00D30;
            /* DEBT(ORDER): Publish the three transform pointers before finishing X. */
            ((volatile ComponentTransformInit *)&m60)->position = t20;
            ((volatile ComponentTransformInit *)&m60)->rotation = p5120;
            ((volatile ComponentTransformInit *)&m60)->scale = t17;
            t17->v.y = 1.0f;
            *(volatile float *)&t17->v.x = 1.0f;
            func_01B197B8(&m->component);
            ((AnimationNodeInit *)&m60)->object = particle;
            xf->state = 1;
            ((AnimationNodeInit *)m)->parent = &D_01B00FB0;
            ((AnimationNodeInit *)&m60)->transform = xf;
            ((AnimationNodeInit *)&m60)->resource = D_01B1EB7C;
            ((AnimationNodeInit *)m)->data = D_01B1EB50;
            ((AnimationNodeInit *)&m60)->index = 0;
            func_01B1C790(&m->particle);
            s8->stateFrames = 0;
            s8->state = 30;
        }
        break;

    case 30:
        if (s8->stateFrames >= 80) {
            Msg60 *m = &m60;
            P6Node30 *pos = &D_01B04DC0[2];
            ComponentTransformNode *xf = &D_01B05210[1];
            AnimationNode *particle = &D_01B061D0[1];
            P6Node30 *scale;
            ResourceNode *effect;
            ((Msg_p *)&m60)->p0 = pos;
            D_01B0ACA8.state = 160;
            ((Msg_p *)m)->p4 = &D_01B00F70;
            func_01B17A08(m);
            ((Msg_p *)&m60)->p4 = &pos->v;
            ((Msg_p *)&m60)->p0 = p4af0;
            func_01B13BF8(m);
            scale = pos + 1;
            pos->v.w = 1.0f;
            ((Msg_p *)m)->p4 = &D_01B00F70;
            ((Msg_p *)&m60)->p0 = scale;
            pos->v.y -= 3.0f;
            func_01B17A08(m);
            {
                ComponentTransformNode *data = &D_01B00D30;
                /* DEBT(REG): Use a1 for the rotation while v0 holds the component data. */
                register P6RotNode30 *angles asm("$5") = p5120;
                m60.component.object = xf;
                scale->v.x = 1.0f;
                /* DEBT(ORDER): Set the uniform scale before the three node pointers,
                 * then write the remaining axes in Z, Y order. */
                *(volatile float *)&scale->v.w = 0.35f;
                m->component.componentData = data;
                ((volatile ComponentTransformInit *)&m60)->position = pos;
                ((volatile ComponentTransformInit *)&m60)->rotation = angles;
                m60.component.scale = scale;
                *(volatile float *)&scale->v.z = 1.0f;
                *(volatile float *)&scale->v.y = 1.0f;
                m->component.parent = &D_01B00F70;
            }
            func_01B197B8(&m->component);
            ((AnimationNodeInit *)&m60)->object = particle;
            xf->state = 1;
            ((AnimationNodeInit *)m)->parent = &D_01B00FB0;
            ((AnimationNodeInit *)&m60)->resource = D_01B1EB7C;
            ((AnimationNodeInit *)m)->data = D_01B1EB50;
            ((AnimationNodeInit *)&m60)->transform = xf;
            ((AnimationNodeInit *)m)->index = 1;
            func_01B1C790(&m->particle);
            effect = &D_01B0AB50[1];
            ((ResourceNodeInit *)&m60)->source = xf;
            ((ResourceNodeInit *)m)->target = D_01B00CA0;
            ((ResourceNodeInit *)m)->parent = &D_01B00F70;
            ((ResourceNodeInit *)&m60)->resource = D_01B00960;
            ((ResourceNodeInit *)m)->index = 1;
            ((ResourceNodeInit *)&m60)->object = effect;
            func_01B1BF20(&m->resource);
            ((ResourceCountdown *)&m60)->object = effect;
            ((ResourceCountdown *)&m60)->frames = 0;
            func_01B1BEE8(&m->countdown);
            s8->stateFrames = 0;
            s8->state++;
        }
        break;

    case 31:
        if (s8->stateFrames >= 80) {
            func_001CE050(D_01B00B90, 0xDA);
            s8->state++;
        }
        break;

    case 32:
        if (s8->stateFrames >= 90) {
            Msg60 *command = &m60;
            /* DEBT(REG): Build the blur parent in v0 alongside the position in v1. */
            register void *parent asm("$2") = &D_01B00FB0;
            /* DEBT(REG): Hold the transform in a1 while a0 takes the message pointer. */
            register ComponentTransformNode *data asm("$5") = &D_01B00D30;
            m60.blur.position = D_01B04DC0;
            command->blur.parent = parent;
            command->blur.transform = data;
            /* DEBT(ORDER): Keep the fade pointer live while the object store fills the call delay slot. */
            asm("" : "+r"(command));
            m60.blur.object = &D_01B042B0;
            func_01B121D0(&m60.blur);
            START_BLUR_FADE(m60, command, colorFade, &D_01B042B0, func_01B12890, 0.05f);
            s8->state = 60;
        }
        break;

    case 60:
        if (s8->stateFrames >= 117) {
            Msg60 *command = &m60;
            ((Msg_p *)command)->p0 = p4a30;
            ((Msg_p *)command)->p4 = &D_01B00FB0;
            func_01B12918(command);
            {
                float black = 0.0f;
                /* DEBT(REG): Keep the fade step in f2 while f3 holds alpha. */
                register float step asm("$f2") = 0.125f;
                p4a30->current.r = black;
                p4a30->target.r = 255.0f;
                p4a30->target.a = 128.0f;
                command->color.transition = p4a30;
                ((ColorTransitionMessage *)command)->step = step;
                command->color.repetitions = 1;
                p4a30->current.a = 128.0f;
                p4a30->target.g = 255.0f;
                p4a30->target.b = 255.0f;
                /* DEBT(ORDER): Store blue before green for the initial black color. */
                *(volatile float *)&p4a30->current.b = black;
                *(volatile float *)&p4a30->current.g = black;
            }
            func_01B12B20(&command->color);
            s8->stateFrames = 0;
            s8->state++;
        }
    case 61:
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            func_001CE050(D_01B00B90, 0xDB);
            s8->state++;
        }
        break;

    case 62:
        if (s8->stateFrames >= 8) {
            Msg60 *m = &m60;
            /* DEBT(REG): Preserve zero in f21 across the fade and vector setup calls. */
            register float black asm("$f21");
            p4a30->current.r = 255.0f;
            p4a30->target.a = 128.0f;
            ((ColorTransitionMessage *)&m60)->transition = p4a30;
            m->color.step = 1.0f / 18.0f;
            black = 0.0f;
            /* DEBT(ORDER): Load black between the transition pointer and rate stores. */
            asm("" : "+f"(black));
            /* DEBT(ORDER): Keep both values live until the controller signal. */
            asm("" : "+m"(m60.color.transition) : "f"(black));
            D_01B0ACA8.state = 180;
            /* DEBT(ORDER): Finish the current channels before setting the black target. */
            *(volatile float *)&p4a30->current.b = 255.0f;
            *(volatile float *)&p4a30->current.g = 255.0f;
            *(volatile float *)&p4a30->current.a = 128.0f;
            *(volatile float *)&p4a30->target.b = black;
            *(volatile float *)&p4a30->target.g = black;
            *(volatile float *)&p4a30->target.r = black;
            ((ColorTransitionMessage *)m)->repetitions = 1;
            func_01B12B20(&m->color);
            m90 = &D_01B042B0;
            func_01B121B0(&m90);
            ((Msg_p *)&m60)->p0 = p50c0;
            ((Msg_p *)m)->p4 = &D_01B00F70;
            func_01B17A08(m);
            /* DEBT(ORDER): Write Z, X and W before passing the scale node. */
            *(volatile float *)&p50c0->v.z = -5.0f;
            *(volatile float *)&p50c0->v.x = black;
            *(volatile float *)&p50c0->v.w = 1.0f;
            p50c0->v.y = black;
            *(void *volatile *)&m60.p.p0 = p50f0;
            ((Msg_p *)m)->p4 = &D_01B00F70;
            func_01B17A08(m);
            p50f0->v.z = 1.0f;
            p50f0->v.w = 0.05f;
            m60.component.position = p50c0;
            m60.component.componentData = p5600;
            m->component.rotation = D_01B00D00;
            m60.component.scale = p50f0;
            p50f0->v.y = 1.0f;
            p50f0->v.x = 1.0f;
            m60.component.object = p5600 + 8;
            m->component.parent = &D_01B00F70;
            func_01B197B8(&m->component);
            {
                /* DEBT(REG): Reload transform 11 in a1 for activation and particle setup. */
                register ComponentTransformNode *node asm("$5") = &D_01B05210[11];
                /* DEBT(REG): Keep particle slot 8 in a2 while a1 holds its transform. */
                register AnimationNode *particle asm("$6") = &D_01B069D0;
                node->state = 1;
                m60.particle.object = particle;
                /* DEBT(ORDER): Store the transform before the animation program table. */
                ((volatile AnimationNodeInit *)&m60)->transform = node;
                ((volatile AnimationNodeInit *)&m60)->resource = D_01B1EB7C;
            }
            m->particle.index = 10;
            m->particle.parent = &D_01B00FB0;
            m->particle.data = D_01B1EB50;
            func_01B1C790(&m->particle);
            {
                AnimationNode *particle = &D_01B061D0[0];
                ComponentTransformNode *transform = p5210;
                P6Node30 *target = (P6Node30 *)D_01B04610;
                P6Node30 *scale = &D_01B04DC0[1];
                ((Msg_pwp *)&m60)->p8 = (struct Chr *)MsGetWeaponHandle(D_01B00B90, 0);
                ((Msg_pwp *)m)->p4 = &D_01B00F70;
                ((Msg_pwp *)m)->wC = 14;
                ((Msg_pwp *)&m60)->p0 = target;
                func_01B17ED8(m);
                m94 = particle;
                func_01B1C8E8(&m94);
                m98 = particle;
                func_01B1C7E0(&m98);
                transform->position = target;
                scale->v.w = 0.025f;
                ((AnimationNodeInit *)&m60)->object = particle;
                ((AnimationNodeInit *)m)->parent = &D_01B00FB0;
                ((AnimationNodeInit *)&m60)->transform = transform;
                ((AnimationNodeInit *)&m60)->resource = D_01B1EB7C;
                ((AnimationNodeInit *)m)->data = D_01B1EB50;
                ((AnimationNodeInit *)m)->index = 2;
                func_01B1C790(&m->particle);
            }
            s8->stateFrames = 0;
            s8->state = 50;
        }
        break;

    case 50:
        if (s8->stateFrames >= 20) {
            D_01B0ACA8.state = 410;
            s8->state++;
        }
        break;

    case 51:
        if (s8->stateFrames >= 30) {
            func_002D02E8(D_01B00960, 10, 11, 2);
            func_001CE050(D_01B00B90, 0xDC);
            s8->stateFrames = 0;
            s8->state++;
        }
        break;

    case 52:
        if (s8->stateFrames >= 33) {
            Msg60 *m;
            u8 *pos4610 = D_01B04610;
            /* DEBT(REG): Retain the node array in s2 while s3 holds the first scale. */
            register P6Node30 *base asm("$18") = &D_01B04DC0[0];
            /* DEBT(REG): Hold the first transform in s4 across the node setup calls. */
            register ComponentTransformNode *xf __asm__("$20") = &D_01B05210[2];
            /* DEBT(REG): The original gives the rotation s1 and the first scale s3; local
             * allocation here ranks the short-lived scale above the rotation. */
            register P6RotNode30 *rot __asm__("$17") = &D_01B05180;
            AnimationNode *particle = &D_01B061D0[2];
            /* DEBT(REG): Keep the common parent in s6 while building the three transforms. */
            register P6Node *f70 __asm__("$22");
            /* DEBT(REG): Keep the first scale in s3 until its transform is attached. */
            register P6Node30 *scale __asm__("$19");
            /* DEBT(REG): Retain the second scale in s7 through the first transform setup. */
            register P6Node30 *scale2 asm("$23");
            ComponentTransformNode *d30;
            /* DEBT(REG): Reuse s3 after the scale store to retain slot 3 through trail setup. */
            register AnimationNode *trail asm("$19");
            u8 *eb50;
            ComponentTransformNode *xf6 = &D_01B059F0;
            /* DEBT(REG): Keep the transition in s5 through the position copy and link setup. */
            register PositionTransition *p4650 asm("$21");
            P6Node30 *position = &D_01B04DC0[6];
            P6RotNode30 *rot2 = &D_01B05150;
            P6Node30 *scale3 = &D_01B04DC0[7];
            ComponentTransformNode *transform = &D_01B058A0;
            m = &m60;
            func_002DD0B0(&base->v, pos4610 + 0x20);
            scale = base + 4;
            scale2 = base + 11;
            f70 = &D_01B00F70;
            ((Msg_p *)&m60)->p0 = scale;
            /* DEBT(ORDER): Keep the parent store paired with this node initialization. */
            ((volatile Msg_p *)m)->p4 = f70;
            func_01B17A08(m);
            /* DEBT(ORDER): Prepare both scale pointers before writing X through s3. */
            asm("" : "+r"(scale), "+r"(scale2));
            *(volatile float *)&scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 0.06f;
            /* DEBT(ORDER): Write the rotation object before the parent in the call delay slot. */
            ((volatile Msg_p *)&m60)->p0 = rot;
            ((Msg_p *)m)->p4 = f70;
            func_01B18B00(m);
            {
                /* DEBT(REG): Use v1 for the Y source before adding the half-turn. */
                register P6RotNode30 *srcY asm("$3") = p5120;
                /* DEBT(REG): Address Z through a0 before reusing a0 for X. */
                register P6RotNode30 *srcZ asm("$4") = p5120;
                /* DEBT(REG): Address X through a2 while a0 still holds the Z source. */
                register P6RotNode30 *srcX asm("$6") = p5120;

                /* DEBT(ORDER): Keep separate bases for the Z and X loads. */
                asm("" : "+r"(srcZ), "+r"(srcX));
                {
                    s32 y = srcY->v.y;
                    /* DEBT(REG): Hold Z in a1 through the half-turn calculation. */
                    register s32 z asm("$5") = srcZ->v.z;
                    /* DEBT(REG): Reuse a0 for X after loading Z. */
                    register s32 x asm("$4") = srcX->v.x;
                    /* DEBT(REG): Reuse v1 for the half-turn once Y has been loaded. */
                    register u32 halfTurn asm("$3") = 0x8000u;

                    /* DEBT(ORDER): Keep the object store ahead of the unsigned angle addition. */
                    asm("" : "+r"(halfTurn));
                    m60.component.object = xf;
                    /* DEBT(ORDER): Finish X, Y and Z before publishing the scale. */
                    *(volatile s32 *)&rot->v.x = x;
                    *(volatile s32 *)&rot->v.y = (s32)((u32)y + halfTurn);
                    *(volatile s32 *)&rot->v.z = z;
                }
            }
            d30 = &D_01B00D30;
            /* DEBT(ORDER): Delay the argument move until after the rotation and scale stores. */
            asm("" : "+r"(d30));
            ((volatile ComponentTransformInit *)&m60)->scale = scale;
            ((ComponentTransformInit *)m)->componentData = d30;
            trail = particle + 1;
            ((ComponentTransformInit *)m)->parent = f70;
            ((ComponentTransformInit *)&m60)->position = base;
            ((ComponentTransformInit *)&m60)->rotation = rot;
            func_01B197B8(&m->component);
            {
                /* DEBT(REG): Keep program 6 in v0 while loading the table into v1. */
                register int index asm("$2") = 6;
                AnimationPrograms *programs = D_01B1EB7C;
                eb50 = D_01B1EB50;
                m60.particle.resource = programs;
                m->particle.index = index;
                xf->state = 1;
                m60.particle.object = particle;
                m->particle.parent = &D_01B00FB0;
                m60.particle.transform = xf;
                m->particle.data = eb50;
            }
            func_01B1C790(&m->particle);
            ((Msg_p *)&m60)->p0 = scale2;
            ((Msg_p *)m)->p4 = f70;
            func_01B17A08(m);
            /* DEBT(ORDER): Set the object and uniform scale before the three axis stores. */
            ((volatile ComponentTransformInit *)&m60)->object = xf6;
            *(volatile float *)&scale2->v.w = 0.06f;
            ((ComponentTransformInit *)m)->componentData = d30;
            ((ComponentTransformInit *)&m60)->scale = scale2;
            *(volatile float *)&scale2->v.x = 1.0f;
            *(volatile float *)&scale2->v.y = 1.0f;
            *(volatile float *)&scale2->v.z = 1.0f;
            ((ComponentTransformInit *)m)->parent = f70;
            ((ComponentTransformInit *)&m60)->position = pos4610;
            ((ComponentTransformInit *)m)->rotation = D_01B00D00;
            func_01B197B8(&m->component);
            {
                /* DEBT(REG): Keep transform 6 in a1 through the activation store. */
                register ComponentTransformNode *slotTransform asm("$5") = xf6;
                /* DEBT(REG): Reuse a0 for slot 4 before passing the message address. */
                register AnimationNode *node asm("$4") = &D_01B065D0;
                /* DEBT(REG): Load the program table into v0 before reusing it for the parent. */
                register AnimationPrograms *programs asm("$2") = D_01B1EB7C;
                /* DEBT(ORDER): Prepare the transform address before finishing the slot address. */
                asm("" : "+r"(programs) : "r"(slotTransform));
                /* DEBT(ORDER): Write the object before the transform and program index. */
                ((volatile AnimationNodeInit *)&m60)->object = node;
                ((AnimationNodeInit *)&m60)->resource = programs;
                ((volatile AnimationNodeInit *)&m60)->transform = slotTransform;
                ((volatile AnimationNodeInit *)m)->index = 3;
                slotTransform->state = 1;
                m->particle.data = eb50;
                m->particle.parent = &D_01B00FB0;
            }
            func_01B1C790(&m->particle);
            ((Msg_p *)&m60)->p8 = &D_01B04C80[0];
            p4650 = &D_01B04650;
            ((Msg_p *)&m60)->p0 = p4650;
            ((Msg_p *)m)->p4 = f70;
            func_01B11F30(m);
            func_002DD0B0(p4650->position, p5210->matrix[3]);
            {
                ComponentTransformNode *baseNode = p5210;
                /* DEBT(REG): Prepare the fade object in a1 before setting the opacity. */
                register u8 *fade asm("$5") = p44f0;
                /* DEBT(REG): Keep the parent in a2 until the call delay slot. */
                register P6Node *parent asm("$6") = &D_01B00FB0;

                baseNode->position = p4650;
                /* DEBT(ORDER): Store the transition step before setting the fade object. */
                *(volatile float *)&p4650->step = 0.35f;
                ((volatile Msg_w *)&m60)->p0 = fade;
                m->w.w8 = 0xFF;
                ((Msg_p *)m)->p4 = parent;
            }
            func_01B0F810(m);
            ((Msg_p *)&m60)->p0 = position;
            ((Msg_p *)m)->p4 = f70;
            func_01B17A08(m);
            {
                /* DEBT(REG): Keep the rotation node in a1 through the position stores. */
                register P6RotNode30 *angle asm("$5") = rot2;
                /* DEBT(REG): Use v1 for the position while a1 holds the rotation. */
                register P6Node30 *pos asm("$3") = position;
                /* DEBT(ORDER): Materialize the position again after node initialization. */
                asm("" : "+r"(pos));
                pos->v.x = 0.0f;
                /* DEBT(ORDER): Write Z, Y and W before passing the rotation node. */
                *(volatile float *)&pos->v.z = 5.0f;
                *(volatile float *)&pos->v.y = 0.0f;
                *(volatile float *)&pos->v.w = 1.0f;
                *(void *volatile *)&m60.p.p0 = angle;
                ((Msg_p *)m)->p4 = f70;
            }
            func_01B18B00(m);
            {
                /* DEBT(REG): Reuse a2 for all three rotation stores. */
                register P6RotNode30 *angle asm("$6") = rot2;
                /* DEBT(REG): Load the quarter turn into v0 for the X rotation store. */
                register int turn asm("$2") = 0x4000;
                /* DEBT(REG): Reuse v0 for the scale address after storing the turn. */
                register P6Node30 *size asm("$2");

                /* DEBT(ORDER): Materialize the rotation address once before writing the angles. */
                asm("" : "+r"(angle));
                angle->v.x = turn;
                angle->v.y = 0;
                /* DEBT(ORDER): Finish Z before publishing the scale pointer. */
                *(volatile s32 *)&angle->v.z = 0;
                size = scale3;
                /* DEBT(ORDER): Keep the scale address in v0 until the message store. */
                asm("" : "+r"(size));
                *(void *volatile *)&m60.p.p0 = size;
                ((Msg_p *)m)->p4 = f70;
            }
            func_01B17A08(m);
            {
                /* DEBT(REG): Use v1 for the source before loading the trail transform. */
                register ComponentTransformNode *source asm("$3");
                /* DEBT(REG): Keep the scale argument in a1 through the link setup. */
                register P6Node30 *trailScale asm("$5");

                source = p5360;
                trailScale = scale3;
                /* DEBT(ORDER): Write the source and trail width before the scale pointer. */
                ((volatile ComponentTransformInit *)&m60)->componentData = source;
                *(volatile float *)&trailScale->v.w = 1.08f;
                ((ComponentTransformInit *)&m60)->position = position;
                ((ComponentTransformInit *)&m60)->rotation = rot2;
                ((volatile ComponentTransformInit *)&m60)->scale = trailScale;
                trailScale->v.y = 1.0f;
                trailScale->v.z = 1.0f;
                ((ComponentTransformInit *)&m60)->object = transform;
                trailScale->v.x = 1.0f;
                ((ComponentTransformInit *)m)->parent = f70;
            }
            func_01B197B8(&m->component);
            {
                /* DEBT(ORDER): Keep the trail activation before the program table
                 * and data stores while allowing the index to move independently. */
                volatile AnimationNodeInit *msg = &m60.particle;
                msg->object = trail;
                msg->transform = transform;
                *(volatile u8 *)&transform->state = 1;
                m->particle.index = 7;
                msg->resource = D_01B1EB7C;
                msg->data = eb50;
                msg->parent = &D_01B00FB0;
            }
            func_01B1C790(&m->particle);
            trail->pE0 = D_01B009C0;
            m60.w.p0 = trail;
            m->w.w4 = 0x21;
            func_01B1C6B0(m);
            {
                JointAttachment *joint = &D_01B046B0[0];
                PositionLink *link = D_01B04570;
                u8 *p4510 = D_01B04510;
                u8 *pool = D_01B011D0;
                u8 *p970 = D_01B00970;
                ((TransformNodeInit *)m)->position = D_01B00CA0;
                /* DEBT(ORDER): Keep the position store ahead of the joint address calculation. */
                asm("" : "+m"(((TransformNodeInit *)m)->position));
                ((TransformNodeInit *)m)->scale = D_01B00CD0;
                ((TransformNodeInit *)&m60)->object = &joint->transform.node;
                ((TransformNodeInit *)m)->rotation = D_01B00D00;
                ((TransformNodeInit *)m)->parent = f70;
                func_01B1B070(&m->joint);
                /* DEBT(ORDER): Store the weapon handle before clearing its joint index. */
                ((volatile JointAttachment *)joint)->transform.character = (struct Chr *)MsGetWeaponHandle(D_01B00B90, 0);
                ((Msg_p *)m)->p4 = f70;
                ((Msg_p *)&m60)->p8 = p4650;
                ((volatile JointAttachment *)joint)->transform.joint = 0;
                ((Msg_p *)&m60)->p0 = link;
                ((Msg_p *)&m60)->pC = 0;
                func_01B11CE0(m);
                link->values[0] = 30.0f;
                link->values[1] = 1.0f;
                link->values[2] = 2.0f;
                func_00282060(pool, 2, 0x80);
                ((Msg_p *)m)->p4 = &D_01B00FB0;
                ((Msg_p *)&m60)->p8 = link;
                ((Msg_p *)&m60)->pC = pos4610;
                ((Msg_p *)&m60)->p10 = pool;
                ((Msg_p *)&m60)->p14 = p970;
                ((Msg_p *)&m60)->p18 = joint;
                ((Msg_p *)&m60)->p0 = p4510;
                func_01B119D8(m);
                D_01B0ACA8.state = 400;
                p4510[0x34] |= 0x18;
                p4510[0x54] |= 1;
            }
            s8->state = 40;
        }
        break;

    case 40:
        if (func_002D0570(2) == 0 && D_01B04650.progress >= 1.0f) {
            Msg60 *command;
            /* DEBT(REG): Retain transform 1 in s7 through the joint and translation calls. */
            register ComponentTransformNode *xf asm("$23") = p5360;
            AnimationNode *particle = &D_01B061D0[0];
            JointAttachment *attachment;
            P6Node *f70;
            SceneTranslation *c30;
            /* DEBT(REG): Keep the first link in s4 until its source is assigned. */
            register PositionLink *link asm("$20");
            /* DEBT(REG): Keep the second link in s3 while setting the vector and attachment. */
            register PositionLink *secondLink asm("$19");
            attachment = &D_01B046B0[1];
            m9C = particle;
            func_01B1C8E8(&m9C);
            mA0 = particle;
            func_01B1C7E0(&mA0);
            f70 = &D_01B00F70;
            command = &m60;
            ((TransformNodeInit *)&m60)->object = &attachment->transform.node;
            ((TransformNodeInit *)command)->position = D_01B00CA0;
            ((TransformNodeInit *)command)->rotation = D_01B00D00;
            ((TransformNodeInit *)command)->scale = D_01B00CD0;
            particle = &D_01B061D0[1];
            ((TransformNodeInit *)command)->parent = f70;
            func_01B1B070(&command->joint);
            attachment->transform.joint = 0x72;
            attachment->transform.character = p4b90->chr;
            ((SceneTranslationInit *)&m60)->object = p4cd0;
            ((SceneTranslationInit *)command)->parent = f70;
            ((SceneTranslationInit *)&m60)->source = &attachment->transform.node;
            func_01B18468(&command->translation);
            /* DEBT(ORDER): Write Y, X and Z before publishing the next translation object. */
            *(volatile float *)&p4cd0->translation[1] = 5.0f;
            /* DEBT(ORDER): Keep the joint pointer in s2 until the first translation call. */
            asm("" : "+r"(attachment));
            attachment--;
            *(volatile float *)&p4cd0->translation[0] = 0.5f;
            c30 = &D_01B04C30;
            ((SceneTranslationInit *)&m60)->source = &attachment->transform.node;
            *(volatile float *)&p4cd0->translation[2] = 0.0f;
            link = D_01B04570;
            ((volatile SceneTranslationInit *)&m60)->object = c30;
            ((SceneTranslationInit *)command)->parent = f70;
            secondLink = &D_01B04570[1];
            /* DEBT(ORDER): Keep the link in s3 across the translation call so its
             * vector stores use the same address as the link message. */
            asm("" : "+r"(secondLink));
            func_01B18468(&command->translation);
            c30->translation[1] = 0.0f;
            c30->translation[0] = 50.0f;
            c30->translation[2] = 0.0f;
            ((Msg_p *)command)->p4 = f70;
            ((Msg_p *)&m60)->p8 = c30;
            ((Msg_p *)&m60)->p0 = secondLink;
            ((Msg_p *)&m60)->pC = link;
            func_01B11CE0(command);
            {
                /* DEBT(REG): Keep the rotation in a1 while preparing the link values. */
                register P6RotNode30 *rotation asm("$5") = p5120;
                /* DEBT(REG): Reuse v0 for the attachment flag after storing the scale. */
                register int flag asm("$2");

                secondLink->values[0] = 120.0f;
                secondLink->values[1] = 0.5f;
                secondLink->values[2] = 60.0f;
                ((P6Node30 *)xf->scale)->v.w = 0.126f;
                /* DEBT(ORDER): Publish the second link before storing rotation. */
                *(void *volatile *)(D_01B04510 + 0x4C) = secondLink;
                xf->position = c30 + 1;
                ((volatile ComponentTransformNode *)xf)->rotation = rotation;
                flag = D_01B00964;
                link->source = p4cd0;
                /* DEBT(ORDER): Store the flag after the rotation and before the call. */
                ((volatile Msg_b *)&m60)->b5 = flag;
                ((Msg_b *)&m60)->p0 = xf;
            }
            func_01B19840(command);
            ((AnimationNodeInit *)&m60)->object = particle;
            ((AnimationNodeInit *)command)->parent = &D_01B00FB0;
            ((AnimationNodeInit *)&m60)->transform = xf;
            ((AnimationNodeInit *)&m60)->resource = D_01B1EB7C;
            ((AnimationNodeInit *)command)->data = D_01B1EB50;
            ((AnimationNodeInit *)command)->index = 4;
            func_01B1C790(&command->particle);
            s8->state++;
        }
        break;

    case 41:
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            func_001CE050(D_01B00B90, 0xDD);
            s8->stateFrames = 0;
            s8->state = 70;
        }
        break;

    case 70:
        if (s8->stateFrames >= 40) {
            /* DEBT(REG): Carry the effect in s1 across both message calls. */
            register ResourceNode *effect asm("$17");
            /* DEBT(REG): Load the header into a3 before preparing the message. */
            register struct Oef2Hdr *header asm("$7");
            D_01B0ACA8.state = 700;
            op_et_bindeff(p4b90->chr);
            func_0014D3F0(7, 1, (int)op_oef2_a_get(D_01B00960, 5, 0));
            /* DEBT(ORDER): End any s1 lifetime here so the header base stays in s0. */
            asm("" ::: "$17");
            header = D_01B00960;
            {
                ResourceNodeInit *message = &m60.resource;
                /* DEBT(REG): Keep index 2 in a2 through the header store. */
                register int index asm("$6") = 2;
                /* DEBT(REG): Prepare the translation in a1 before the resource message. */
                register SceneTranslation *target asm("$5") = &D_01B04C80[0];
                effect = &D_01B0AB50[2];
                message->parent = &D_01B00F70;
                message->source = &D_01B00D30;
                /* DEBT(ORDER): Delay the target store until after preparing the source. */
                ((volatile ResourceNodeInit *)&m60)->target = target;
                /* DEBT(ORDER): Use the message base so the header store stays before the index. */
                ((ResourceNodeInit *)&m60)->resource = header;
                message->index = index;
                message->object = effect;
                func_01B1BF20(message);
            }
            ((ResourceCountdown *)&m60)->object = effect;
            ((ResourceCountdown *)&m60)->frames = 0;
            func_01B1BEE8(&m60.countdown);
            s8->state++;
        }
        break;

    case 71:
        if (s8->stateFrames >= 54) {
            Msg60 *initial = &m60;
            ((Msg_p *)&m60)->p4 = 0;
            ((Msg_p *)&m60)->p0 = p4b90;
            /* DEBT(ORDER): Pass this message in a0 before saving the next address in s1. */
            asm("" : "+r"(initial));
            /* DEBT(ORDER): Keep the zero store next to the character address setup. */
            asm("" : "+m"(((Msg_p *)&m60)->p4) : "r"(p4b90));
            func_01B13808(initial);
            {
                Msg60 *m = &m60;
                ((Msg_w *)&m60)->p0 = p4b90;
                ((Msg_w *)m)->w4 = 1;
                func_01B13728(m);
                ((Msg_p *)&m60)->p0 = p5090;
                ((Msg_p *)m)->p4 = &D_01B00F70;
                func_01B17A08(m);
                ((ComponentTransformInit *)m)->parent = &D_01B00F70;
                p5090->v.w = 0.060000002f;
                ((ComponentTransformInit *)m)->componentData = &D_01B00D30;
                ((ComponentTransformInit *)&m60)->position = p4cd0;
                ((ComponentTransformInit *)&m60)->rotation = p5120;
                p5090->v.x = 1.0f;
                p5090->v.y = 1.0f;
                p5090->v.z = 1.0f;
                ((ComponentTransformInit *)&m60)->scale = p5090;
                ((ComponentTransformInit *)&m60)->object = p5f30;
                func_01B197B8(&m->component);
                {
                    /* DEBT(REG): Keep the slot 7 program index in v0 for the delay-slot store. */
                    register int index asm("$2");
                    AnimationPrograms *programs = D_01B1EB7C;
                    AnimationNode *node = &D_01B061D0[7];
                    /* DEBT(FAKE): Reserve v0 until the slot address is allocated to a0. */
                    asm("" : : "r"(p5f30) : "$2");
                    p5f30->state = 1;
                    m60.particle.object = node;
                    ((AnimationNodeInit *)m)->parent = &D_01B00FB0;
                    ((AnimationNodeInit *)&m60)->transform = p5f30;
                    ((AnimationNodeInit *)&m60)->resource = programs;
                    index = 9;
                    ((AnimationNodeInit *)m)->data = D_01B1EB50;
                    ((AnimationNodeInit *)m)->index = index;
                }
                func_01B1C790(&m->particle);
            }
            s8->zStep = 1.0f;
            s8->yStep = 0.01f;
            s8->state++;
        }
        break;

    case 72:
        if (s8->stateFrames >= 112) {
            s8->state++;
        }
    case 73:
        s8->zStep *= 0.95f;
        D_01B04F70.v.z -= s8->zStep;
        if (s8->stateFrames >= 116) {
            /* DEBT(REG): Use v1 to share the reset with state 41 and align states 70-72.
             * Retail instead shares this reset with state 100 via v0. */
            register int next asm("$3") = 20;
            s8->stateFrames = 0;
            s8->state = next;
        }
        break;

    case 20:
        ((Msg_w *)&m60)->p0 = p4af0;
        ((Msg_w *)&m60)->w4 = 0xDE;
        func_01B13B50(&m60);
        D_01B0ACA8.state = 170;
        s8->stateFrames = 0;
        s8->state++;
        break;

    case 21:
        if (s8->stateFrames >= 2) {
            /* DEBT(REG): Prepare the first command in a0 before clearing its flag. */
            register Msg60 *command asm("$4");

            ((Msg_p *)&m60)->p0 = p62d0;
            ((Msg_p *)&m60)->p4 = 0;
            command = &m60;
            func_01B1C6E8(command);
            ((Msg_p *)&m60)->p4 = 0;
            ((Msg_p *)&m60)->p0 = &D_01B061D0[3];
            func_01B1C6E8(&m60);
            s8->state++;
        }
        break;

    case 22:
        if (s8->stateFrames >= 89) {
            D_01B0ACA8.state = 1000;
            s8->state = 100;
        }
        break;

    case 100:
        s8->stateFrames = 0;
        s8->state = 101;
        break;

    case 101:
        if (s8->stateFrames > 0) {
            D_01B00FF0.v.x = 0.0f;
            D_01B00FF0.v.y = -50.0f;
            D_01B00FF0.v.z = -50.0f;
            func_001CE050(D_01B00B90, 0xDF);
            {
                Msg60 *command = &m60;
                /* DEBT(REG): Use v1 for slot 3 while preparing the second particle command. */
                register AnimationNode *slot asm("$3");

                ((Msg_w *)&m60)->p0 = p62d0;
                ((Msg_w *)command)->w4 = 1;
                func_01B1C6E8(command);
                slot = &D_01B061D0[3];
                ((Msg_w *)&m60)->p0 = slot;
                /* DEBT(ORDER): Keep the slot store before the flag in the call delay slot. */
                asm("" : "+m"(m60.w.p0));
                ((Msg_w *)command)->w4 = 1;
                func_01B1C6E8(command);
            }
            func_001CE050(D_01B00B84, 0xB1);
            s8->state++;
        }
        break;

    case 102:
        if (s8->stateFrames >= 12) {
            SceneTranslation *c80 = &D_01B04C80[0];
            Msg60 *command = &m60;
            DirectionalSpriteEmitter *emitter;
            /* DEBT(REG): Calculate the velocity address in a1 before the origin. */
            register void *velocity asm("$5");
            /* DEBT(REG): Keep the origin address in v1 until the message store. */
            register void *origin asm("$3");
            ResourceNode *effect;
            /* DEBT(REG): Hold the parent in v0 while preparing the two vectors. */
            register P6Node *owner asm("$2") = &D_01B00FB0;
            /* DEBT(ORDER): Materialize the transform and message before storing the emitter. */
            asm("" : : "r"(p5600), "r"(command));
            /* DEBT(ORDER): Start a new lifetime for the parent slot before the emitter address load. */
            asm("" : "=m"(command->emitter.parent));
            /* DEBT(ORDER): Publish the parent before the vector pointers. */
            ((volatile Msg60 *)command)->emitter.parent = owner;
            velocity = p5600->matrix[2];
            origin = &c80->node.v;
            emitter = &D_01B06AD0;
            m60.emitter.object = emitter;
            m60.emitter.origin = origin;
            m60.emitter.velocity = velocity;
            m60.emitter.storage = 0;
            m60.emitter.capacity = 0;
            m60.emitter.stride = 0;
            func_01B0FEF8(&command->emitter);
            emitter->anims[0] = op_oef2_a_get(D_01B00960, 9, 0);
            /* DEBT(ORDER): Store the second animation before the first color channel. */
            *(SpriteAnimation *volatile *)&emitter->anims[1] = op_oef2_a_get(D_01B00960, 9, 0);
            {
                /* DEBT(REG): Load the starting intensity into f0 before the fade step. */
                register float intensity asm("$f0") = 180.0f;
                /* DEBT(REG): Keep the target black level in f1 for all three channels. */
                register float black asm("$f1") = 0.0f;
                *(volatile float *)&p4a30->current.r = intensity;
                p4a30->target.r = black;
                p4a30->target.a = 128.0f;
                m60.color.transition = p4a30;
                command->color.step = 1.0f / 30.0f;
                command->color.repetitions = 1;
                p4a30->current.b = intensity;
                p4a30->current.g = intensity;
                p4a30->current.a = 128.0f;
                p4a30->target.g = black;
                p4a30->target.b = black;
                /* DEBT(ORDER): Schedule the current blue store before the target blue store. */
                asm("" : "+m"(p4a30->current.b) : "r"(command));
            }
            func_01B12B70(&command->color);
            {
                /* DEBT(REG): Hold index 3 in a1 while a2 supplies the header. */
                register int index asm("$5") = 3;
                command->resource.parent = &D_01B00F70;
                command->resource.source = &D_01B00D30;
                m60.resource.target = c80;
                m60.resource.resource = D_01B00960;
                command->resource.index = index;
                effect = &D_01B0AB50[3];
                m60.resource.object = effect;
            }
            func_01B1BF20(&command->resource);
            m60.countdown.object = effect;
            m60.countdown.frames = 0;
            func_01B1BEE8(&command->countdown);
            s8->state++;
        }
        break;

    case 103:
        if (s8->stateFrames >= 12) {
            s8->zStep = 2.0f;
            s8->yStep = -0.5f;
            s8->state = 104;
            s8->stateFrames = 0;
        }
        break;

    case 104:
        /* DEBT(ORDER): Load the Y step before reading the current coordinates. */
        p4f70->v.y += *(volatile float *)&s8->yStep;
        p4f70->v.z -= s8->zStep;
        if (s8->stateFrames >= 30) {
            s8->state = 90;
            goto retry;
        }
        break;

    case 80: {
        /* DEBT(REG): Use a1 for the rotation reset while v1 addresses the scene signal. */
        register P6RotNode30 *rotation asm("$5");

        ((Msg_p *)&m60)->p4 = &p4f70->v;
        ((Msg_p *)&m60)->p0 = p4af0;
        func_01B13E28(&m60);
        D_01B0ACA8.state = 800;
        rotation = &D_01B05120[3];
        rotation->v.x = 0;
        s8->stateFrames = 0;
        p4f70->v.y -= 60.0f;
        p4f70->v.z += 160.0f;
        s8->state++;
        break;
    }

    case 81:
        p4f70->v.z -= 6.0f;
        if (MsEffectCheckMotion(D_01B00B90) != 0) {
            s8->state = 90;
        }
        break;

    case 90:
        D_01B0ACA8.state = 900;
        func_0014D3F0(7, 2, (int)op_oef2_a_get(D_01B00960, 5, 0));
        s8->state++;
        break;

    case 91:
        mA4 = p62d0;
        func_01B1C8E8(&mA4);
        mA8 = p62d0;
        func_01B1C7E0(&mA8);
        mAC = slot7;
        func_01B1C8E8(&mAC);
        mB0 = slot7;
        func_01B1C7E0(&mB0);
        mB4 = &D_01B061D0[4];
        func_01B1C8E8(&mB4);
        mB8 = &D_01B061D0[4];
        func_01B1C7E0(&mB8);
        mBC = D_01B04510;
        func_01B11C78(&mBC);
        mC0 = D_01B04510;
        func_01B11A98(&mC0);
        D_01B00FF0.v.x = 0.0f;
        D_01B00FF0.v.y = 0.0f;
        D_01B00FF0.v.z = 30.0f;
        func_001CE050(D_01B00B90, 0xDF);
        Ch_MotionSetHokan(p4af0->chr, 0);
        mC4 = p4af0;
        func_01B13648(&mC4);
        {
            P6Node30 *position = &D_01B04DC0[9];
            position->v.x = -10.0f;
            position->v.z = -60.0f;
            p51b0->v.x = 0;
            position->v.y = 0.0f;
            position->v.w = 1.0f;
        }
        func_001CE050(D_01B00B84, 0xB3);
        Ch_MotionSetHokan(p4b90->chr, 0);
        s8->stateFrames = 0;
        s8->state++;
        break;

    case 92:
        if (s8->stateFrames >= 32) {
            s32 i;
            s32 *jointIds;
            ComponentTransformNode *transform;
            P6Node30 *scale = &D_01B04DC0[8];
            Msg60 *initial = &m60;
            m60.p.p0 = scale;
            initial->p.p4 = &D_01B00F70;
            func_01B17A08(initial);
            scale->v.z = 1.0f;
            jointIds = D_01B00B78;
            scale->v.w = 0.05f;
            scale->v.y = 1.0f;
            scale->v.x = 1.0f;
            transform = &D_01B05210[8];
            for (i = 0; i < 2; i++) {
                Msg60 *command = &m60;
                P6Node30 *position = &D_01B04DC0[12 + i];
                m60.p.p0 = position;
                command->p.p4 = &D_01B00F70;
                func_01B17A08(command);
                ((Msg_wp *)&m60)->p8 = &position->v;
                ((Msg_wp *)&m60)->w4 = *jointIds;
                ((Msg_wp *)&m60)->p0 = p4b90;
                func_01B13AA8(command);
                position->v.w = 1.0f;
                m60.component.object = transform;
                m60.component.position = position;
                command->component.parent = &D_01B00F70;
                command->component.componentData = &D_01B00D30;
                command->component.rotation = D_01B00D00;
                m60.component.scale = scale;
                func_01B197B8(&command->component);
                {
                    /* DEBT(REG): Use a1 for the parent while a0 carries the message. */
                    register void *owner asm("$5") = &D_01B00FB0;
                    /* DEBT(REG): Keep the animation data in a2 until the offset 16 store. */
                    register u8 *data asm("$6") = D_01B1EB50;
                    {
                        /* DEBT(REG): Use v0 for activation before loading the animation data address. */
                        register int flag asm("$2") = 1;
                        /* DEBT(ORDER): Activate the transform before filling the animation message. */
                        *(volatile u8 *)&transform->state = flag;
                    }
                    /* DEBT(ORDER): Prepare both pointers before filling the animation message. */
                    asm("" : "+r"(data) : "r"(owner));
                    /* DEBT(ORDER): Store the particle, transform and program table pointers in order. */
                    *(AnimationNode *volatile *)&m60.particle.object = &D_01B061D0[5 + i];
                    *(ComponentTransformNode *volatile *)&m60.particle.transform = transform;
                    *(AnimationPrograms *volatile *)&m60.particle.resource = D_01B1EB7C;
                    command->particle.parent = owner;
                    command->particle.data = data;
                    /* DEBT(ORDER): Write the index after the program table pointer. */
                    ((volatile AnimationNodeInit *)command)->index = 5;
                }
                func_01B1C790(&command->particle);
                jointIds++;
                transform++;
            }
            s8->stateFrames = 0;
            s8->state++;
        }
        break;

    case 93:
        if (s8->stateFrames >= 53) {
            /* DEBT(REG): Keep the message in s0 across resource creation and countdown setup. */
            register Msg60 *command asm("$16") = &m60;
            {
                ResourceNodeInit *message = &command->resource;
                /* DEBT(REG): Keep the source in a1 while v0 forms the parent address. */
                register ComponentTransformNode *source asm("$5") = p5210;
                /* DEBT(REG): Reuse v0 for the parent after loading the resource table. */
                register void *parent asm("$2") = &D_01B00F70;
                /* DEBT(REG): Hold index 5 in a2 until the final field store. */
                register int index asm("$6") = 5;
                /* DEBT(REG): Keep the resource table in a3 across parent address setup. */
                register struct Oef2Hdr *resource asm("$7") = D_01B00960;

                /* DEBT(ORDER): Prepare the message base before consuming the table pointer. */
                asm("" : "+r"(resource) : "r"(message));
                /* DEBT(ORDER): Prepare parent and source together after the resource load. */
                asm("" : "+r"(parent), "+r"(source) : "r"(resource));
                message->parent = parent;
                m60.resource.source = source;
                message->target = D_01B00CA0;
                /* DEBT(ORDER): Use the message base so the header store stays before the index. */
                ((ResourceNodeInit *)&m60)->resource = resource;
                message->object = &D_01B0AB50[5];
                message->index = index;
                func_01B1BF20(message);
            }
            ((ResourceCountdown *)command)->object = &D_01B0AB50[5];
            m60.countdown.frames = 0;
            func_01B1BEE8(&command->countdown);
            s8->state++;
        }
        break;

    case 94:
        if (s8->stateFrames >= 60) {
            /* DEBT(REG): Keep the Y offset in f2 so f0 remains available for unit scale. */
            register float height asm("$f2") = 2.5f;
            /* DEBT(REG): Keep the effect in s1 from resource creation through countdown setup. */
            register ResourceNode *effect asm("$17");
            /* DEBT(REG): Keep program 8 in a3 while a1 reloads the position. */
            register int program asm("$7") = 8;
            AnimationNodeInit *message = &m60.particle;
            /* DEBT(REG): Use v0 for the four scale stores before the animation call. */
            register P6Node30 *scale __asm__("$2") = &D_01B04DC0[1];
            /* DEBT(REG): Keep the transform in s2 across animation and resource setup. */
            register ComponentTransformNode *sourceNode asm("$18") = p5210;
            /* DEBT(REG): Hold the animation table in t0 through the object and parent stores. */
            register AnimationPrograms *programs asm("$8") = *(AnimationPrograms *volatile *)&D_01B1EB7C;
            /* DEBT(REG): Form the animation data address in a1. */
            register u8 *data asm("$5") = D_01B1EB50;
            /* DEBT(REG): Pass slot zero through a2 before preparing the animation message. */
            register AnimationNode *particle asm("$6") = &D_01B061D0[0];
            /* DEBT(REG): Keep width in f1 while f0 supplies the unit scale. */
            register float width asm("$f1") = 0.122499995f;

            /* DEBT(ORDER): Load the table before writing translation Y and scale W. */
            *(volatile float *)&p4cd0->translation[1] = height;
            *(volatile float *)&scale->v.w = width;
            scale->v.z = 1.0f;
            m60.particle.object = particle;
            message->parent = &D_01B00FB0;
            m60.particle.resource = programs;
            message->data = data;
            message->index = program;
            /* DEBT(ORDER): Commit the program index before attaching the translated position. */
            asm("" : "+m"(message->index));
            /* DEBT(ORDER): Store the position before the X scale in the animation setup. */
            ((volatile ComponentTransformNode *)sourceNode)->position = p4cd0;
            scale->v.y = 1.0f;
            *(volatile float *)&scale->v.x = 1.0f;
            m60.particle.transform = sourceNode;
            func_01B1C790(message);
            {
                ResourceNodeInit *message = &m60.resource;
                /* DEBT(REG): Keep the resource header in a2 while setting up the source. */
                /* DEBT(ORDER): Load the header before writing the parent pointer. */
                register struct Oef2Hdr *header asm("$6") = *(struct Oef2Hdr *volatile *)&D_01B00960;
                /* DEBT(REG): Hold resource index 4 in a1 until the index store. */
                register int index asm("$5") = 4;
                effect = &D_01B0AB50[4];
                *(void *volatile *)&message->parent = &D_01B00F70;
                m60.resource.source = sourceNode;
                message->target = D_01B00CA0;
                m60.resource.resource = header;
                /* DEBT(ORDER): Finish the header store before preparing the resource call. */
                asm("" : "+m"(m60.resource.resource));
                message->index = index;
                m60.resource.object = effect;
                func_01B1BF20(message);
            }
            ((ResourceCountdown *)&m60)->object = effect;
            ((ResourceCountdown *)&m60)->frames = 0;
            func_01B1BEE8(&m60.countdown);
            s8->state++;
        }
        break;

    case 95:
        if (s8->stateFrames >= 100) {
            D_01B04970.factors[3] = 1.0f;
            D_01B04970.factors[2] = 1.0f;
            D_01B04970.factors[1] = 1.0f;
            D_01B04970.factors[0] = 1.0f;
            D_01B04970.color[2] = 1.0f;
            D_01B04970.color[1] = 1.0f;
            D_01B04970.color[0] = 1.0f;
            {
                LightFadeWithThreshold *fade = &m60.lightThreshold;
                /* DEBT(ORDER): Address the mode from the stack in the call delay slot. */
                ((LightFadeSetup *)&m60)->mode = 0;
                fade->fade.object = &D_01B04970;
                fade->fade.rate = 0.05f;
                fade->endThreshold = 1.0f;
                func_01B16F60(fade);
            }
            s8->state++;
        }
        break;

    case 96:
        if (s8->stateFrames >= 125) {
            s8->state = 10000;
            goto retry;
        }
        break;

    case 10000:
        s8->stateFrames = 0;
        s8->state = 10001;
    case 10001:
        D_01B0ACA8.state = 10000;
        s8->state++;
        break;

    case 10002: {
        /* The two character commands read the battle position and then restore it. */
        float *position;
        mC8 = &D_01B061D0[0];
        func_01B1C8E8(&mC8);
        mCC = &D_01B061D0[0];
        func_01B1C7E0(&mCC);
        mD0 = p44f0;
        func_01B0F960(&mD0);
        mD4 = p44f0;
        func_01B0F878(&mD4);
        mD8 = &D_01B042B0;
        func_01B12828(&mD8);
        mDC = &D_01B042B0;
        func_01B12258(&mDC);
        position = vec40;
        {
            P5Args *message = &m60.character;
            message->c = p4af0;
            message->a[0].fp = position;
            func_01B13D80(message);
        }
        {
            P5Args *message = &m60.character;
            message->c = p4af0;
            message->a[0].fp = position;
            func_01B13AE0(message);
        }
        mE0 = p4af0;
        func_01B14158(&mE0);
        mE4 = p4af0;
        func_01B14050(&mE4);
        {
            P5Args *message = &m60.character;
            ((P5Args *)&m60)->c = p4b90;
            message->a[0].fp = position;
            func_01B13D80(&m60.character);
            message->a[0].fp = position;
            ((P5Args *)&m60)->c = p4b90;
            func_01B13AE0(&m60.character);
        }
        p4b90->i6C = 0;
        mE8 = p4b90;
        func_01B14158(&mE8);
        mEC = p4b90;
        func_01B14050(&mEC);
        mF0 = update->node;
        func_01B1D7E8(&mF0);
        s8->state = 20000;
        break;
    }
    }

    s8->stateFrames = (s32)((u32)s8->stateFrames + 1U);
    s8->totalFrames++;
}
