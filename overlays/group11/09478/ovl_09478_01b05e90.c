#include "vu0.h"

extern u8 *g_state_ptr;
extern s32 g_flag_2c4;
extern s32 g_flag_2e4;

extern void g_fn_8d70(s32, void *, s32);
extern float g_fn_8c48(s32);
extern void g_fn_9fe0(s32, void *);
extern void g_fn_a560(s32, void *, void *);
extern void g_fn_9b78(s32);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

void ovl_09478_01b05e90(void)
{
    float v0[4];
    float v1[4];
    u8 *base = g_state_ptr;
    u8 *p_be0;
    u8 *p_c70;
    register float *p_v1 __asm__("$18");

    g_fn_8d70(-1, v0, 0);
    copy_vec(base + 0xCA0, v0);

    v1[0] = 0.0f;
    v1[1] = g_fn_8c48(-1);
    {
        u8 *p_c60 = base + 0xC60;
        v1[2] = 0.0f;
        p_v1 = v1;
        v1[3] = 0.0f;
        copy_vec(p_c60, p_v1);
    }
    p_c70 = base + 0xC70;
    copy_vec(p_c70, v0);

    p_be0 = base + 0xBE0;
    g_fn_9fe0(-1, p_be0);
    g_fn_a560(-1, p_be0, p_v1);

    copy_vec(base + 0xC10, p_c70);
    *(float *)(base + 0x1B08) = v1[1];

    g_fn_9b78(0);

    *(s32 *)(base + 0x1B2C) = 0;
    *(s32 *)(base + 0x1B28) = 0;
    {
        register s32 one __asm__("$4") = 1;
        g_flag_2c4 = one;
        *(float *)(base + 0x1B04) = 0.0f;
        *(float *)(base + 0x1B00) = 0.0f;
        g_flag_2e4 = one;
    }
}
