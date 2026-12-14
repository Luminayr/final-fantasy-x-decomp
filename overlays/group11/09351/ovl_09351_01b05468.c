#include "common.h"

typedef unsigned long u64;

typedef struct {
    u8 pad00[0x14];
    u16 h14;
    u16 h16;
} Task5468;

typedef struct {
    u8 pad00[0x10];
    s32 w[20];
} Node5468; /* 0x60 */

typedef struct {
    Node5468 arr[18];   /* 0x000..0x6C0 */
    u8 pad6C0[0xB0];
    float f770;         /* 0x770 */
    float f774;         /* 0x774 */
    float f778;         /* 0x778 */
    float f77C;         /* 0x77C */
    float f780;         /* 0x780 */
    float f784;         /* 0x784 */
    float f788;         /* 0x788 */
    float f78C;         /* 0x78C */
    u8 pad790[0x10];
    s32 w7A0;           /* 0x7A0 */
    s32 w7A4;           /* 0x7A4 */
} Sub1730;

typedef struct {
    u8 pad00[0xC24];
    float fC24;         /* 0x0C24 */
    u8 padC28[0x98];
    float vCC0[4];      /* 0x0CC0 */
    float vCD0[4];      /* 0x0CD0 */
    u8 padCE0[0xA50];
    Sub1730 sub;        /* 0x1730 */
    u8 pad1ED8[0xA5C];
    Task5468 *p2934;    /* 0x2934 */
} Global5468;

extern Global5468 *D_01B0E828;
extern s32 D_01B0E82C;
extern u8 D_01B053E8[];
extern u8 D_01B04738[];

extern int func_00173CD8(void *mesh, float *min, float *max, int height, unsigned long frame, unsigned long scissor, float scale);
extern Task5468 *func_01B087B8(void *);
extern void func_01B08980(Task5468 *);

void ovl_09351_01b05468(void)
{
    Global5468 *g = D_01B0E828;
    Sub1730 *sub;
    float a;
    s32 i;
    Task5468 *t;

    func_00173CD8((void *)D_01B0E82C, g->vCC0, g->vCD0, 128, 0x201C8UL, 0x007F0000007F0000UL, 1.0f);

    sub = &g->sub;
    sub->f770 = 0.0f;
    a = g->fC24 - 1.2217306f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    sub->f774 = a;
    sub->f778 = 0.0f;
    sub->f77C = 0.0f;
    sub->f780 = 0.0f;
    sub->f784 = 0.0f;
    sub->f788 = 0.0f;
    sub->f78C = 0.0f;
    sub->w7A0 = 91;

    {
        Node5468 *p = sub->arr;
        for (i = 0; i < 18; i++, p++) {
            p->w[0] = 0;
            p->w[1] = 0;
            p->w[2] = 0;
            p->w[3] = 0;
            p->w[4] = 0;
            p->w[5] = 0;
            p->w[6] = 0;
            p->w[7] = 0;
            p->w[8] = 0;
            p->w[9] = 0;
            p->w[10] = 0;
            p->w[11] = 0;
            p->w[12] = 0;
            p->w[13] = 0;
            p->w[14] = 0;
            p->w[15] = 0;
            p->w[16] = 0;
            p->w[17] = 0;
            p->w[18] = 0;
            p->w[19] = 0;
        }
    }
    sub->w7A4 = 0;

    t = func_01B087B8(D_01B053E8);
    func_01B08980(t);
    g->p2934 = t;

    t = func_01B087B8(D_01B04738);
    t->h14 = 0;
    t->h16 = 0;
    func_01B08980(t);
}
