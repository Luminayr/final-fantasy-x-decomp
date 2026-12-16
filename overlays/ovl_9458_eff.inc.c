#include "effect_character.h"
#include "transform_node_init.h"

extern void fn_ovl_28c8(void);
extern void fn_ovl_c790(void *msg);
extern void fn_ovl_cb98(void *msg);
extern void fn_ovl_84f8(void *msg);
extern void fn_ovl_9680(ComponentTransformInit *msg);
extern int fn_ovl_2578(int);
extern void fn_ovl_4800(void *msg);
extern void fn_ovl_b7e0(void *msg);
extern void fn_ovl_af70(void *msg);
extern void fn_ovl_af38(void *msg);
extern float func_001ACED8(void);

extern u8 g_ovl_dat_8e0[];
extern u8 g_ovl_dat_8f8[];
extern u8 g_ovl_dat_6a0[];
extern u8 g_ovl_dat_6d0[];
extern u8 g_ovl_dat_918[];
extern void *g_ovl_ptr_dbac;
extern u8 g_ovl_dat_db80[];
extern void *g_ovl_ptr_500;

typedef struct {
    u8 pad00[0x20];
    u8 b20[0x100];      /* 0x20 */
    SceneVectorNode position;          /* 0x120 */
    SceneVectorNode scale;             /* 0x150 */
    ComponentTransformNode transform;  /* 0x180 */
    int w2D0;           /* 0x2D0 = 720 */
    float f2D4;         /* 0x2D4 = 724 */
    int w2D8;           /* 0x2D8 = 728 */
    int w2DC;           /* 0x2DC = 732 */
    void *w2E0;         /* 0x2E0 = 736 */
    u8 b2E4[0x40];      /* 0x2E4 = 740 */
} Ovl9458Eff;

void OVL_9458_FUNC(Ovl9458Eff *eff, P5Chr *tgt, float scale)
{
    ComponentCommandBuffer message;
    ComponentTransformInit *command;
    SceneVectorNode *position = &eff->position;
    ComponentTransformNode *transform = &eff->transform;
    SceneVectorNode *scaleNode = &eff->scale;
    u8 *parent = g_ovl_dat_8f8;
    u8 *p2e4;

    message.words[0] = eff;
    message.words[1] = (void *)fn_ovl_28c8;
    message.words[2] = eff;
    fn_ovl_c790(message.words);

    message.words[0] = g_ovl_dat_8e0;
    message.words[1] = eff;
    fn_ovl_cb98(message.words);

    message.words[0] = position;
    message.words[1] = parent;
    fn_ovl_84f8(message.words);

    message.words[0] = scaleNode;
    message.words[1] = parent;
    fn_ovl_84f8(message.words);

#ifdef OVL_9458_UNSCALED
    {
        float unitScale = 1.0f;
        void *rotation = g_ovl_dat_6a0;
        ComponentTransformInit *init;
        /* DEBT(ORDER): Keep unitScale live at this point to preserve instruction scheduling. */
        __asm__("" : "+f"(unitScale));
        message.setup.transform.object = transform;
        init = &message.setup.transform;
        {
            void *componentData = g_ovl_dat_6d0;
            /* DEBT(ORDER): Keep rotation live through the access to message.setup.transform.object. */
            __asm__("" : "+r"(rotation), "+r"(componentData), "+f"(unitScale), "+f"(scale) : "r"(init), "m"(message.setup.transform.object));
            eff->scale.vector[3] = scale;
            /* DEBT(ORDER): Keep init live through the access to eff->scale.vector[3]. */
            __asm__("" : "+r"(init) : "m"(eff->scale.vector[3]));
            {
                ComponentTransformInit *argument = init;
                /* DEBT(ORDER): Keep unitScale, argument, init live at this point to preserve instruction scheduling. */
                __asm__("" : "+f"(unitScale), "+r"(argument), "+r"(init));
                *(volatile float *)&eff->scale.vector[2] = unitScale;
                command = argument;
            }
            init->componentData = componentData;
            init->rotation = rotation;
            init->parent = parent;
        }
        *(void *volatile *)&message.setup.transform.scale = scaleNode;
        *(volatile float *)&eff->scale.vector[0] = unitScale;
        *(volatile float *)&eff->scale.vector[1] = unitScale;
        message.setup.transform.position = position;
    }
#else
    {
        float adjustedScale = 1.1f;
        void *rotation = g_ovl_dat_6a0;
        /* DEBT(REG): Keep unitScale in $f1 to match the original register allocation. */
        register float unitScale __asm__("$f1") = 1.0f;
        /* DEBT(REG): Keep init in $2 to match the original register allocation. */
        register ComponentTransformInit *init __asm__("$2");
        adjustedScale = scale * adjustedScale;
        /* DEBT(ORDER): Keep unitScale, adjustedScale live at this point to preserve instruction scheduling. */
        __asm__("" : "+f"(unitScale) : "f"(adjustedScale));
        init = &message.setup.transform;
        message.setup.transform.object = transform;
        {
            void *componentData = g_ovl_dat_6d0;
            /* DEBT(ORDER): Keep rotation live through the access to message.setup.transform.object. */
            __asm__("" : "+r"(rotation), "+r"(componentData), "+f"(unitScale) : "r"(init), "m"(message.setup.transform.object));
            eff->scale.vector[2] = unitScale;
            /* DEBT(ORDER): Keep init live through the access to eff->scale.vector[2]. */
            __asm__("" : "+r"(init) : "m"(eff->scale.vector[2]));
            {
                /* DEBT(REG): Keep the call argument in $4 while init remains the store base. */
                register ComponentTransformInit *argument __asm__("$4") = init;
                /* DEBT(ORDER): Keep adjustedScale, argument live at this point to preserve instruction scheduling. */
                __asm__("" : "+f"(adjustedScale) : "r"(argument));
                *(volatile float *)&eff->scale.vector[3] = adjustedScale;
                command = argument;
            }
            init->parent = parent;
            init->componentData = componentData;
            init->rotation = rotation;
        }
        *(void *volatile *)&message.setup.transform.scale = scaleNode;
        *(volatile float *)&eff->scale.vector[0] = unitScale;
        *(volatile float *)&eff->scale.vector[1] = unitScale;
        message.setup.transform.position = position;
    }
#endif
    fn_ovl_9680(command);

    if (fn_ovl_2578(tgt->id) != 0) {
        message.words[0] = tgt;
        message.words[1] = &eff->position.vector[0];
        message.words[2] = 0;
        fn_ovl_4800(message.words);

        message.words[0] = eff->b20;
        message.words[1] = g_ovl_dat_918;
        message.words[2] = transform;
        message.words[3] = g_ovl_ptr_dbac;
        message.words[4] = g_ovl_dat_db80;
        message.words[5] = OVL_9458_M5;
        fn_ovl_b7e0(message.words);
    } else {
        message.words[0] = tgt;
        message.words[1] = &eff->position.vector[0];
        message.words[2] = (void *)1;
        fn_ovl_4800(message.words);

        eff->position.vector[1] -= 0.2f;

        message.words[0] = eff->b20;
        message.words[1] = g_ovl_dat_918;
        message.words[2] = transform;
        message.words[3] = g_ovl_ptr_dbac;
        message.words[4] = g_ovl_dat_db80;
        message.words[5] = 0;
        fn_ovl_b7e0(message.words);
    }

    p2e4 = eff->b2E4;
    message.words[0] = p2e4;
    message.words[1] = g_ovl_dat_8f8;
    message.words[2] = g_ovl_dat_6d0;
    message.words[3] = position;
    message.words[4] = g_ovl_ptr_500;
    message.words[5] = 0;
    fn_ovl_af70(message.words);

    message.words[0] = p2e4;
    message.words[1] = 0;
    fn_ovl_af38(message.words);

    eff->position.vector[0] += (func_001ACED8() - 0.99f) * 10.0f + -5.0f;
    eff->position.vector[2] += (func_001ACED8() - 0.99f) * 10.0f + -5.0f;
    eff->f2D4 = scale;
    eff->w2E0 = tgt;
    eff->w2D0 = 0;
    eff->w2D8 = 0;
    eff->w2DC = 0;
}
