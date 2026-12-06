#include "common.h"
#include "vu0.h"

typedef struct {
    u32 w00;
    int w04;
} Ovl9478Global;

typedef struct {
    float m0[4][4]; /* 0x00 */
    float m1[4][4]; /* 0x40 */
    float rot[3];   /* 0x80 */
    float f8C;      /* 0x8C */
    float drot[3];  /* 0x90 */
    float f9C;      /* 0x9C */
    void *pA0;      /* 0xA0 */
    void *pA4;      /* 0xA4 */
    int wA8;        /* 0xA8 */
    float fAC;      /* 0xAC */
    float fB0;      /* 0xB0 */
    int wB4;        /* 0xB4 */
    int wB8;        /* 0xB8 */
    int wBC;        /* 0xBC */
    int wC0;        /* 0xC0 */
    int wC4;        /* 0xC4 */
    u32 padC8[2];   /* 0xC8 */
} Ovl9478Item; /* 0xD0 */

typedef struct {
    u8 pad00[0xCD0];
    Ovl9478Item items[17];
    u8 pad1AA0[0x64];
    int w1B04;
} Ovl9478Work;

extern Ovl9478Global D_01B00EE8;
extern Ovl9478Work *D_01B102F0;

extern void func_01B03970(int arg0);
extern void func_01B03A60(void);
extern void func_01B03AF0(void *p, float m[4][4], int a2, int a3);
extern void func_01B07A08(int idx, int a1, float f);
extern void *func_01B08B20(int idx);
extern void *func_01B08BB8(int idx);
extern void func_01B09798(int idx, int a1);
extern void func_01B0A0D0(void *p, int a1);
extern void func_01B0B3B0(int arg0);
extern void func_01B0C5E8(float m[4][4], float *rot);

extern void Ch_TextureSetImageBase(void *tex, int a1, int a2);
extern void Ch_TextureSetClutBase(void *tex, int a1, int a2);
extern void Ch_TextureLoadImage(void *tex, int a1);
extern void func_0010D4D8(void *tex, int a1);
extern void func_002DD128(float m[4][4]);
extern void func_002DCE38(float dst[4][4], float m0[4][4], float m1[4][4]);
extern void func_002DCE08(float *dst, float m[4][4], float *v);
extern void func_002DD0C0(float dst[4][4], float src[4][4]);

static inline void wrap_add(float *p, float d) {
    float v = *p + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

static inline void vu0_add_xyz(float *dst, float *src) {
    VU0_LQC2(1, 0x0, dst);
    VU0_LQC2(2, 0x0, src);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0x0, dst);
}

void func_01B07CD8(int arg0) {
    float m0[4][4];
    float m1[4][4];
    float v80[4];
    register Ovl9478Work *work __asm__("$23");
    Ovl9478Item *item;
    int i;
    void *tex;

    func_01B03970(arg0);
    work = D_01B102F0;
    item = work->items;

    for (i = 1; i < D_01B00EE8.w04; i++, item++) {
        if (item->wC4 == 0) {
            if (item->wB8 > 0) {
                item->wB8--;
                if (item->wB8 == 0) {
                    func_01B09798(i, -1);
                    func_01B0A0D0(func_01B08B20(i), 0);
                }
            }
            continue;
        }

        if (item->wB8 > 0) {
            item->wB8--;
            if (item->wB8 == 0) {
                func_01B0A0D0(func_01B08B20(i), 0);
            }
        } else {
            wrap_add(&item->rot[0], item->drot[0]);
            wrap_add(&item->rot[1], item->drot[1]);
            wrap_add(&item->rot[2], item->drot[2]);

            if (item->wBC > 0) {
                item->wBC--;
            } else {
                if (item->wC0 > 0) {
                    item->wC0--;
                    if (item->wC0 == 0) {
                        for (i = 1; i < D_01B00EE8.w04; i++) {
                            func_01B09798(i, -1);
                        }
                        work->w1B04 = 0;
                        func_01B0B3B0(arg0);
                        return;
                    }
                }
                {
                    int denom = 30;
                    __asm__("" : "+r"(denom) : "f"(3.1415927f), "f"(6.2831855f), "f"(-3.1415927f));
                    item->wB4 = (item->wC0 * 128) / denom;
                }
            }

            item->m0[3][1] -= item->f9C;
            item->f9C -= item->f8C;
            func_01B07A08(i, item->wB4, item->fB0);
        }

        tex = func_01B08BB8(i);
        Ch_TextureSetImageBase(tex, -1, 0x3C00);
        Ch_TextureSetClutBase(tex, -1, 0x2EE0);
        Ch_TextureLoadImage(tex, -1);
        func_0010D4D8(tex, -1);

        func_002DD128(m1);
        func_01B0C5E8(m1, item->rot);
        func_002DD128(m0);
        m0[3][1] = item->fAC;
        func_002DCE38(m1, m0, m1);
        func_002DCE08(m1[3], m1, m0[3]);
        func_002DD0C0(m0, item->m0);
        func_002DCE38(m1, m0, m1);

        v80[0] = 0.0f;
        v80[1] = item->fAC * -2.0f;
        v80[2] = 0.0f;
        v80[3] = 1.0f;
        m0[3][0] = 0.0f;
        m0[3][1] = 0.0f;
        m0[3][2] = 0.0f;
        func_002DCE08(v80, m0, v80);
        vu0_add_xyz(m1[3], v80);

        func_01B03AF0(item->pA0, m1, item->wA8, item->wB4);
        func_002DD0C0(m0, item->m1);
        func_01B03AF0(item->pA4, m0, item->wA8, item->wB4);

        Ch_TextureSetImageBase(tex, -1, -1);
        Ch_TextureSetClutBase(tex, -1, -1);
    }

    func_01B03A60();
}
