#include "common.h"

typedef struct {
    u8 pad00[0x26];
    u16 h26;
} TrailObj9360;

typedef struct {
    u8 pad00[0x920];
    u8 *p920;         /* 0x920 */
    TrailObj9360 *p924; /* 0x924 */
    u8 *p928;         /* 0x928 */
    u8 pad92C[8];
    float f934;       /* 0x934 */
    u8 pad938[0x0C];
    s32 w944;         /* 0x944 */
} Node9360;

typedef struct {
    void *p0;
    u16 cnt[2];
    float (*ptr[2])[4];
} MsgB508;

typedef struct {
    u32 w00;
    u32 w04;
    u32 w08;
    u32 w0C;
    u16 h10;
    u16 h12;
    u16 h14;
    u8 b16;
    u8 b17;
    u32 w18;
    u32 w1C;
} PktHdr9360;

typedef struct {
    u8 b00;
    u8 b01;
    u16 h02;
    u32 w04;
    unsigned long d08;
} PrimHdr9360;

typedef struct {
    u32 col0;
    u32 col1;
    u32 col2;
    u32 col3;
    u16 h10;
    u16 h12;
    u16 h14;
    u16 h16;
} Strip9360;

typedef struct {
    u32 w00;      /* 0x00 */
    u32 w04;      /* 0x04 */
    u8 b08;       /* 0x08 */
    u8 pad09[3];
    u32 w0C;      /* 0x0C */
    unsigned long d10;      /* 0x10 */
    u32 w18;      /* 0x18 */
    u32 w1C;      /* 0x1C */
    void *p20;    /* 0x20 */
    void *p24;    /* 0x24 */
    void *p28;    /* 0x28 */
    void *p2C;    /* 0x2C */
    void *p30;    /* 0x30 */
    s32 w34;      /* 0x34 */
    void *p38;    /* 0x38 */
    u32 w3C;      /* 0x3C */
    u32 w40;      /* 0x40 */
    void *p44;    /* 0x44 */
    u8 pad48[0x28];
} DrawParam9360;

extern u32 D_00303550;
extern s32 D_01B00048;
extern u8 D_01B00980[];
extern u8 D_01B00A00[];
extern u8 D_01B17B90[];

extern void func_002B2F18(s32);
extern s32 func_002B7B20(void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_01B0B508(void *);

void func_01B09360(Node9360 *s2)
{
    float c0[4];
    float dc0[4];
    float c1[4];
    float dc1[4];
    float v40[4];
    float v50[4];
    float mat60[16];
    float matA0[16];
    MsgB508 mE0;
    DrawParam9360 pF0;
    float alpha;
    s32 n;
    float fn;
    float *vtx;
    float *vtx_base;
    PrimHdr9360 *prim;
    Strip9360 *strip;
    u32 prev1;
    u32 prev0;
    s32 i;
    s32 cnt;
    float (*src)[4];
    s32 idx;

    alpha = s2->f934;
    if (alpha <= 0.0f) {
        func_002B2F18(s2->w944);
        return;
    }

    {
        TrailObj9360 *s0 = s2->p924;
        mE0.p0 = s0;
        func_01B0B508(&mE0);
        n = s0->h26;
        if (n >= 16) {
            n = 16;
        } else if (n < 2) {
            return;
        }
        fn = (float)n;
        n--;
    }
    func_002DD0B0(v50, s2->p928 + 0xD0);
    func_002DCE38(mat60, D_01B00A00, s2->p920 + 0xA0);
    func_002DCE38(matA0, D_01B00980, s2->p920 + 0xA0);

    {
        PktHdr9360 *hdr = (PktHdr9360 *)D_01B17B90;
        vtx = (float *)(((u32)D_01B17B90 + 0x2F) & 0xFFFFFFF0U);
        vtx_base = vtx;
        prim = (PrimHdr9360 *)((u8 *)vtx + 0x110);

        hdr->b16 = 0x48;
        hdr->h12 = 17;
        hdr->h10 = 1;
        hdr->w00 = 0;
        hdr->b17 = 0;
        hdr->h14 = 0;
        hdr->w04 = (u32)prim - (u32)D_01B17B90;
        hdr->w08 = (u32)vtx - (u32)D_01B17B90;
        hdr->w0C = 0;
        hdr->w1C = 0;
    }

    prim->b00 = 0;
    prim->b01 = 4;
    prim->h02 = n;
    prim->d08 = 0;

    strip = (Strip9360 *)((u8 *)prim + 0x10);

    c0[0] = 0.0f;
    c0[1] = 0.0f;
    c0[2] = 255.0f;
    c0[3] = 0.0f;
    dc0[0] = 0.0f;
    dc0[1] = 0.0f;
    dc0[2] = 0.0f;
    dc0[3] = 0.0f;
    c1[0] = 0.0f;
    c1[1] = 0.0f;
    c1[2] = 255.0f;
    c1[3] = 0.0f;
    dc1[0] = 0.0f;
    dc1[1] = 0.0f;
    dc1[2] = 0.0f;
    dc1[3] = 64.0f / fn;
    v40[3] = 1.0f;

    func_002DD0B0(vtx_base, v50);

    {
        s32 next_idx;
        u16 *cnts = mE0.cnt;
        float (**ptrs)[4] = mE0.ptr;
        float (**ptr_p)[4] = &mE0.ptr[1];
        u16 *cnt_p = &mE0.cnt[1];
        for (i = 1; i >= 0; i--, ptr_p--, cnt_p--) {
            cnt = *cnt_p;
            if (cnt > 0) {
                u32 t0, t1;
                t0 = (u32)(s32)(c0[0] + dc0[0] * fn);
                t0 |= (u32)(s32)(c0[3] + dc0[3] * fn * alpha) << 24;
                t1 = (u32)(s32)(c0[2] + dc0[2] * fn) << 16;
                t1 |= (u32)(s32)(c0[1] + dc0[1] * fn) << 8;
                prev0 = t0 | t1;
                t0 = (u32)(s32)(c1[0] + dc1[0] * fn);
                t0 |= (u32)(s32)(c1[3] + dc1[3] * fn * alpha) << 24;
                t1 = (u32)(s32)(c1[2] + dc1[2] * fn) << 16;
                t1 |= (u32)(s32)(c1[1] + dc1[1] * fn) << 8;
                prev1 = t0 | t1;
                src = (*ptr_p) + cnt - 1;
                i--;
                next_idx = 1;
                goto first_copy;
            }
        }
        goto finish;

        while (i >= 0) {
            cnt = cnts[i];
            src = ptrs[i] + cnt - 1;
            if (cnt > 0) {
                i--;
                while (n > 0) {
                    u32 t0, t1;
                    n--;
                    strip->col0 = prev0;
                    strip->col1 = prev1;
                    t0 = (u32)(s32)(c0[0] + dc0[0] * fn);
                    t0 |= (u32)(s32)(c0[3] + dc0[3] * fn * alpha) << 24;
                    t1 = (u32)(s32)(c0[2] + dc0[2] * fn) << 16;
                    t1 |= (u32)(s32)(c0[1] + dc0[1] * fn) << 8;
                    prev0 = t0 | t1;
                    t0 = (u32)(s32)(c1[0] + dc1[0] * fn);
                    t0 |= (u32)(s32)(c1[3] + dc1[3] * fn * alpha) << 24;
                    t1 = (u32)(s32)(c1[2] + dc1[2] * fn) << 16;
                    t1 |= (u32)(s32)(c1[1] + dc1[1] * fn) << 8;
                    prev1 = t0 | t1;
                    strip->col2 = prev0;
                    strip->col3 = prev1;
                    strip->h14 = 0;
                    strip->h10 = 0;
                    strip->h12 = idx;
                    next_idx = idx + 1;
                    strip->h16 = next_idx;
                    strip++;
first_copy:
                    vtx += 4;
                    idx = next_idx;
                    func_002DD0B0(vtx, src);
                    src--;
                    vtx[3] = 1.0f;
                    fn -= 1.0f;
                    if (--cnt <= 0) {
                        break;
                    }
                }
            } else {
                i--;
            }
        }
    }

finish:
    ((s8 *)strip)[1] = -1;

    pF0.w00 = 0x2404;
    pF0.w04 = D_00303550;
    pF0.b08 = 0x48;
    pF0.w0C = 0;
    pF0.d10 = 0;
    pF0.w18 = 0x80808080U;
    pF0.w1C = 0;
    pF0.p20 = mat60;
    pF0.p24 = mat60;
    pF0.p28 = mat60;
    pF0.p2C = mat60;
    pF0.p30 = matA0;
    pF0.w34 = D_01B00048;
    pF0.p38 = vtx_base;
    pF0.w3C = 0;
    pF0.w40 = 0;
    pF0.p44 = mat60;

    D_01B00048 = func_002B7B20(D_01B17B90, &pF0);
}
