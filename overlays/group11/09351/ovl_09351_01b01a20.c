#include "common.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

typedef struct Global1A20 {
    u8 pad00[0xBE0];
    u8 subBE0[0x30];          /* 0x0BE0 */
    float vC10[4];            /* 0x0C10 */
    float vC20[4];            /* 0x0C20 */
    float vC30[4];            /* 0x0C30 */
    float vC40[4];            /* 0x0C40 */
    float vC50[4];            /* 0x0C50 */
    float vC60[4];            /* 0x0C60 */
    float vC70[4];            /* 0x0C70 */
    u8 padC80[0x10];          /* 0x0C80 */
    float vC90[4];            /* 0x0C90 */
    u8 padCA0[0x1C90];        /* 0x0CA0..0x2930 */
    s32 w2930;                /* 0x2930 */
    s32 w2934;                /* 0x2934 */
    float f2938;              /* 0x2938 */
    s32 w293C;                /* 0x293C */
    s32 w2940;                /* 0x2940 */
} Global1A20;

extern Global1A20 *D_01B0E828;
extern s32 D_01B0E81C;

extern void func_01B061F8(s32 a0, float *a1, s32 a2);
extern void func_01B075B8(float *a0);
extern void func_01B09848(float *dst, float *a, float *b);
extern void func_01B07468(s32 a0, void *a1);
extern void func_01B079E8(s32 a0, void *a1, float *a2);
extern void func_01B09950(float *a0, float *a1, float *a2);
extern float func_01B06648(s32 a0);
extern void func_01B01C18(void);
extern void func_01B01E68(void);

void ovl_09351_01b01a20(void)
{
    float v00[4];             /* sp+0x00 */
    float v10[4];             /* sp+0x10 */
    float v20[4];             /* sp+0x20 */
    float v30[4];             /* sp+0x30 */
    Global1A20 *g = D_01B0E828;

    func_01B061F8(-1, v00, 0);
    func_01B075B8(v10);
    func_01B09848(v30, v00, v10);
    v30[0] = 0.0f;
    func_01B07468(-1, g->subBE0);
    COPY_VEC(g->vC20, v30);
    func_01B079E8(-1, g->subBE0, v30);

    v20[0] = 0.0f;
    v20[2] = 47.645859f;
    v20[1] = 0.0f;
    v20[3] = 1.0f;
    COPY_VEC(g->vC30, v10);
    func_01B09950(v30, g->vC30, v20);
    COPY_VEC(g->vC10, g->vC30);
    g->f2938 = v30[1];

    v20[2] = -30.0f;
    v20[3] = 1.0f;
    v20[0] = 0.0f;
    v20[1] = 0.0f;
    COPY_VEC(g->vC50, v10);
    func_01B09950(v30, g->vC50, v20);
    g->vC50[1] = func_01B06648(-1);
    COPY_VEC(g->vC40, g->vC50);
    COPY_VEC(g->vC60, g->vC50);
    g->vC60[1] -= 130.0f;

    COPY_VEC(g->vC70, v10);
    v20[2] = 10.0f;
    func_01B09950(v30, g->vC70, v20);
    g->vC70[1] -= 50.0f;

    COPY_VEC(g->vC90, v10);
    v20[2] = -20.0f;
    func_01B09950(v30, g->vC90, v20);

    g->w293C = 0;
    g->w2930 = 0;
    g->w2934 = 0;
    g->w2940 = 0;
    D_01B0E81C = 1;
    func_01B01C18();
    func_01B01E68();
}
