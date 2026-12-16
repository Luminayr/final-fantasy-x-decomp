#include "transform_node_init.h"
#include "effect_character.h"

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
    u8 b120[0x20];      /* 0x120 = 288 */
    float f140;         /* 0x140 = 320 */
    float f144;         /* 0x144 = 324 */
    float f148;         /* 0x148 = 328 */
    float f14C;         /* 0x14C = 332 */
    u8 b150[0x20];      /* 0x150 = 336 */
    float f170;         /* 0x170 = 368 */
    float f174;         /* 0x174 = 372 */
    float f178;         /* 0x178 = 376 */
    float f17C;         /* 0x17C = 380 */
    u8 b180[0x150];     /* 0x180 = 384 */
    int w2D0;           /* 0x2D0 = 720 */
    float f2D4;         /* 0x2D4 = 724 */
    int w2D8;           /* 0x2D8 = 728 */
    int w2DC;           /* 0x2DC = 732 */
    void *w2E0;         /* 0x2E0 = 736 */
    u8 b2E4[0x40];      /* 0x2E4 = 740 */
} Ovl9458Eff;

void ovl_09485_2ab8(Ovl9458Eff *eff, P5Chr *tgt, float scale)
{
    ComponentCommandBuffer message;
    ComponentTransformInit *command;
    u8 *p120 = eff->b120;
    u8 *p180 = eff->b180;
    u8 *p150 = eff->b150;
    u8 *p8f8 = g_ovl_dat_8f8;
    u8 *p2e4;

    message.words[0] = eff;
    message.words[1] = (void *)fn_ovl_28c8;
    message.words[2] = eff;
    fn_ovl_c790(message.words);

    message.words[0] = g_ovl_dat_8e0;
    message.words[1] = eff;
    fn_ovl_cb98(message.words);

    message.words[0] = p120;
    message.words[1] = p8f8;
    fn_ovl_84f8(message.words);

    message.words[0] = p150;
    message.words[1] = p8f8;
    fn_ovl_84f8(message.words);

    {
        float f0 = 1.0f;
        void *p6a0 = g_ovl_dat_6a0;
        /* DEBT(REG): Keep v0 in $2 to match the original register allocation. */
        register ComponentTransformInit *v0 __asm__("$2");
        /* DEBT(ORDER): Keep f0 live at this point to preserve instruction scheduling. */
        __asm__("" : "+f"(f0));
        message.setup.transform.object = (ComponentTransformNode *)p180;
        v0 = &message.setup.transform;
        {
            void *p6d0 = g_ovl_dat_6d0;
            /* DEBT(ORDER): Keep p6a0 live through the access to message.setup.transform.object. */
            __asm__("" : "+r"(p6a0), "+r"(p6d0), "+f"(f0), "+f"(scale) : "r"(v0), "m"(message.setup.transform.object));
            eff->f17C = scale;
            /* DEBT(ORDER): Keep v0 live through the access to eff->f17C. */
            __asm__("" : "+r"(v0) : "m"(eff->f17C));
            /* DEBT(REG): Keep a0 in $4 to match the original register allocation. */
            { register ComponentTransformInit *a0 __asm__("$4") = v0;
              /* DEBT(ORDER): Keep f0, a0 live at this point to preserve instruction scheduling. */
              __asm__("" : "+f"(f0) : "r"(a0));
              *(volatile float *)&eff->f178 = f0;
              command = a0; }
            v0->parent = p8f8;
            v0->componentData = p6d0;
            v0->rotation = p6a0;
        }
        *(void *volatile *)&message.setup.transform.scale = p150;
        *(volatile float *)&eff->f170 = f0;
        *(volatile float *)&eff->f174 = f0;
        message.setup.transform.position = p120;
    }
    fn_ovl_9680(command);

    if (fn_ovl_2578(tgt->id) != 0) {
        message.words[0] = tgt;
        message.words[1] = &eff->f140;
        message.words[2] = 0;
        fn_ovl_4800(message.words);

        message.words[0] = eff->b20;
        message.words[1] = g_ovl_dat_918;
        message.words[2] = p180;
        message.words[3] = g_ovl_ptr_dbac;
        message.words[4] = g_ovl_dat_db80;
        message.words[5] = (void *)1;
        fn_ovl_b7e0(message.words);
    } else {
        message.words[0] = tgt;
        message.words[1] = &eff->f140;
        message.words[2] = (void *)1;
        fn_ovl_4800(message.words);

        eff->f144 -= 0.2f;

        message.words[0] = eff->b20;
        message.words[1] = g_ovl_dat_918;
        message.words[2] = p180;
        message.words[3] = g_ovl_ptr_dbac;
        message.words[4] = g_ovl_dat_db80;
        message.words[5] = 0;
        fn_ovl_b7e0(message.words);
    }

    p2e4 = eff->b2E4;
    message.words[0] = p2e4;
    message.words[1] = g_ovl_dat_8f8;
    message.words[2] = g_ovl_dat_6d0;
    message.words[3] = p120;
    message.words[4] = g_ovl_ptr_500;
    message.words[5] = 0;
    fn_ovl_af70(message.words);

    message.words[0] = p2e4;
    message.words[1] = 0;
    fn_ovl_af38(message.words);

    eff->f140 += (func_001ACED8() - 0.99f) * 10.0f + -5.0f;
    eff->f148 += (func_001ACED8() - 0.99f) * 10.0f + -5.0f;
    eff->f2D4 = scale;
    eff->w2E0 = tgt;
    eff->w2D0 = 0;
    eff->w2D8 = 0;
    eff->w2DC = 0;
}
