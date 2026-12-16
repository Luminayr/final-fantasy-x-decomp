#include "transform_node_init.h"

typedef struct {
    u8 pad00[0x18];
    unsigned int w18;
    u8 pad1C[0x0C];
    int w28;
    int w2C;
} Ovl9354State;

typedef struct {
    void *p00;
    Ovl9354State *state;
} Ovl9354Ctx;

extern u8 g_ovl_dat_04f0[];
extern u8 g_ovl_dat_0550[];
extern u8 g_ovl_dat_0580[];
extern u8 g_ovl_dat_07a8[];
extern u8 g_ovl_dat_07c8[];
extern u8 g_ovl_dat_08b0[];
extern u8 g_ovl_dat_0950[];
extern u8 g_ovl_dat_0a70[];
extern u8 g_ovl_dat_0e60[];
extern u8 g_ovl_dat_1160[];
extern void *g_ovl_ptr_03c0;
extern void *g_ovl_ptr_03c8;
extern int g_ovl_flags_0f48;
extern u8 g_ovl_mgr[];
extern void *g_ovl_res;

extern void func_00299170(int);
extern void fn_ovl_2c38(void *);
extern void fn_ovl_2ca8(void *);
extern void fn_ovl_31b0(void *);
extern void fn_ovl_3250(void *);
extern void fn_ovl_3358(void *);
extern void fn_ovl_5f50(void *);
extern void fn_ovl_70d8(ComponentTransformInit *msg);
extern void fn_ovl_8990(void *);
extern void fn_ovl_89c8(void *);
extern void fn_ovl_9238(void *);
extern void fn_ovl_a290(void *);

void ovl_09354_1828(Ovl9354Ctx *ctx) {
    union {
        void *words[12];
        ComponentCommandBuffer scene;
    } message;
    void *m48[1];
    void *m52[1];
    void *m56[1];
    Ovl9354State *st = ctx->state;

    switch (st->w18) {
    case 0:
        message.words[0] = g_ovl_dat_08b0;
        message.words[1] = g_ovl_dat_07a8;
        message.words[2] = g_ovl_ptr_03c8;
        ((u8 *)message.words)[12] = 0;
        fn_ovl_31b0(message.words);
        st->w18 = 10;
        /* fallthrough */
    case 10:
        {
            u8 *p950 = g_ovl_dat_0950;
            u8 *p7a8 = g_ovl_dat_07a8;
            u8 *pa70 = g_ovl_dat_0a70;
            u8 *pe60 = g_ovl_dat_0e60;
            u8 *p8b0 = g_ovl_dat_08b0;
            u8 *p980;
            u8 *p1160;

            message.words[0] = p950;
            message.words[1] = p7a8;
            fn_ovl_5f50(message.words);

            message.words[0] = p8b0;
            message.words[1] = 0;
            message.words[2] = p950 + 32;
            fn_ovl_2ca8(message.words);

            *(float *)(p950 + 44) = 1.0f;
            p980 = p950 + 48;
            message.words[0] = p980;
            message.words[1] = p7a8;
            fn_ovl_5f50(message.words);

            {
                /* DEBT(ORDER): The barriers keep the vector values live while interleaving node and command stores. */
                ComponentTransformInit *init;
                float f0 = 0.09900001f;
                __asm__("" : "+f"(f0));
                {
                    void *v1 = g_ovl_dat_0580;
                    *(ComponentTransformNode *volatile *)&message.scene.setup.transform.object = (ComponentTransformNode *)pa70;
                    init = &message.scene.setup.transform;
                    __asm__("" : "+r"(v1), "+f"(f0) : "r"(init));
                    *(volatile float *)(p980 + 40) = 1.0f;
                    *(volatile float *)(p980 + 44) = f0;
                    init->componentData = v1;
                    *(void *volatile *)&message.scene.setup.transform.position = p950;
                    {
                        ComponentTransformInit *argument;
                        __asm__("" : "+r"(init) : "m"(message.scene.setup.transform.position));
                        argument = init;
                        __asm__("" : "+r"(init) : "r"(argument));
                        init->rotation = g_ovl_dat_0550;
                        *(void *volatile *)&message.scene.setup.transform.scale = p980;
                        *(volatile float *)(p980 + 32) = 1.0f;
                        *(volatile float *)(p980 + 36) = 1.0f;
                        init->parent = p7a8;
                        fn_ovl_70d8(argument);
                    }
                }
            }

            pa70[332] = 1;
            message.words[0] = pe60;
            message.words[1] = g_ovl_dat_07c8;
            message.words[2] = pa70;
            message.words[3] = g_ovl_res;
            message.words[4] = g_ovl_mgr;
            message.words[5] = 0;
            fn_ovl_9238(message.words);

            p1160 = g_ovl_dat_1160;
            message.words[0] = p1160;
            message.words[1] = p7a8;
            message.words[2] = pa70;
            message.words[3] = g_ovl_dat_04f0;
            message.words[4] = g_ovl_ptr_03c0;
            message.words[5] = 0;
            fn_ovl_89c8(message.words);

            message.words[0] = p1160;
            message.words[1] = 0;
            fn_ovl_8990(message.words);

            message.words[0] = p8b0;
            message.words[1] = 0;
            message.words[2] = (void *)30;
            fn_ovl_2c38(message.words);

            st->w2C = 0;
            st->w18 = 10000;
        }
        break;
    case 10000:
        if ((g_ovl_flags_0f48 & 4) != 0) {
            u8 *p8b0 = g_ovl_dat_08b0;
            func_00299170(*(int *)(p8b0 + 88));
            *(int *)(p8b0 + 112) = 2;
            m48[0] = p8b0;
            fn_ovl_3358(m48);
            m52[0] = p8b0;
            fn_ovl_3250(m52);
            m56[0] = ctx->p00;
            fn_ovl_a290(m56);
        }
        break;
    }

    st->w28++;
    st->w2C++;
}
