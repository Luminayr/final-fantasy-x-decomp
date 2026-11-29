#include "common.h"

typedef struct Node4EB8 {
    void **vtable;
    u32 unk04;
    struct Node4EB8 *next;
    u32 unk0C;
    struct Node4EB8 *head;
    u32 unk14;
    u16 unk18;
    u8 b1A;
    u8 b1B;
    float f1C;
    float f20;
    s16 h24;
    s16 h26;
    s16 h28;
    u8 b2A;
    u8 b2B;
    float f2C;
} Node4EB8;

typedef struct Ctx4EB8 {
    Node4EB8 *cur;
    u8 b04;
    u8 b05;
} Ctx4EB8;

typedef struct {
    float x;
    float y;
} BlurVec2;

typedef struct BlurPktParams {
    u32 col[4];          /* 0x00 */
    BlurVec2 pos;        /* 0x10 */
    float pad18[2];      /* 0x18 */
    unsigned long frame; /* 0x20 */
    unsigned long alpha; /* 0x28 */
    unsigned long xyoff; /* 0x30 */
    float zoom;          /* 0x38 */
    u32 pad3C;           /* 0x3C */
    u32 pkt;             /* 0x40 */
    u8 pad44[28];        /* 0x44 */
    u8 ctx;              /* 0x60 */
    u8 pad61[15];        /* 0x61 */
} BlurPktParams;

extern u8 *D_01B00048;

extern void *func_0011A538(s32 *p);
extern void func_002B2AD8(void *pkt, u32 qwc, s32 pri, s32 flag);
extern void func_01B04EB0(void *p);
extern void func_01B05368(void *p);

static inline void copy_xy(float *d, float *s) {
    d[0] = s[0];
    d[1] = s[1];
}

typedef union {
    unsigned long ul;
    u32 w[2];
    float f[2];
} GsDword;

static inline void build_blur_pkt(BlurPktParams *p) {
    GsDword *t2 = (GsDword *)p->pkt;
    GsDword *t1 = t2 + 12;
    unsigned long f;
    u16 ox = p->xyoff & 0xFFFF;
    u16 oy = (p->xyoff >> 32) & 0xFFFF;
    u32 x1 = ox + 8192;
    u32 y1;
    float tmp[2];
    float s0, t0, s1, t0_b;

    t2[0].ul = 0x5000000000000001UL;
    t2[1].ul = 0x000EEEEEUL;

    f = p->frame;
    {
        unsigned long a = ((f & 0x1FF) << 5) | (0xA000UL << 18);
        unsigned long b = (((f >> 15) & 0x1F) << 20) | ((f & 0x7E00) << 5);
        t2[2].ul = (a | b) | 0x28000000UL;
    }
    t2[3].ul = p->ctx + 6;
    t2[4].ul = 0x3001;
    t2[5].ul = p->ctx + 71;
    t2[6].ul = p->alpha;
    t2[7].ul = p->ctx + 66;
    t2[8].ul = 97;
    t2[9].ul = p->ctx + 20;
    t2[10].ul = 0x067C007FC00AUL;
    t2[11].ul = p->ctx + 8;

    copy_xy(tmp, &p->pos.x);

    t1[0].ul = (((((unsigned long)p->ctx << 9) | 92UL)) << 47) | 0x9000400000008001UL;
    t1[1].ul = 0x000424242412UL;

    s0 = (tmp[0] - tmp[0] * p->zoom) * (1.0f / 1024.0f);
    t1[2].f[0] = s0;
    t0 = (tmp[1] - tmp[1] * p->zoom) * (1.0f / 1024.0f);
    t1[3].f[0] = 1.0f;
    t1[2].f[1] = t0;

    *(u_long128 *)&t1[4] = *(u_long128 *)p->col;
    t1[6].w[0] = ox;
    t1[6].w[1] = oy;
    t1[7].ul = 0;

    s1 = (tmp[0] + (512.0f - tmp[0]) * p->zoom) * (1.0f / 1024.0f);
    t1[8].f[0] = s1;
    t1[8].f[1] = t0;
    t1[12].f[0] = s0;
    t1[10].w[0] = x1;
    t1[10].w[1] = oy;
    t1[11].ul = 0;

    t0_b = (tmp[1] + (416.0f - tmp[1]) * p->zoom) * (1.0f / 1024.0f);
    t1[12].f[1] = t0_b;
    y1 = oy + 6656;
    t1[14].w[0] = ox;
    t1[14].w[1] = y1;
    t1[15].ul = 0;

    t1[16].f[0] = s1;
    t1[16].f[1] = t0_b;
    t1[18].w[0] = x1;
    t1[18].w[1] = y1;
    t1[19].ul = 0;

    p->pkt += 256;
}

void func_01B04EB8(Ctx4EB8 *arg0) {
    BlurPktParams p;
    void *arg80;
    void *arg84;
    s32 dbIdx;
    Node4EB8 *s2;
    Node4EB8 *cur;
    float weight;
    float alpha;
    u8 *dbuf;
    u8 *base;

    s2 = arg0->cur;
    if (s2->b1A == arg0->b05) {
        arg0->b04 = 0;
    } else {
        Node4EB8 *s0 = s2->head;
        while (s0 != s2) {
            arg0->cur = s0;
            s0 = s0->next;
            ((void (*)(Ctx4EB8 *))arg0->cur->vtable[7])(arg0);
        }
        arg0->cur = s2;
        s2->b1A = arg0->b05;
        arg0->b04 = 1;
    }

    if (!(arg0->b04 & 1)) {
        return;
    }

    cur = arg0->cur;
    if (!(cur->b2B & 1)) {
        return;
    }

    if (cur->h26 != 0) {
        weight = (cur->f1C - (float)cur->h26) / cur->f1C;
        cur->h26--;
    } else if (cur->h24 != 0) {
        cur->h24--;
        weight = 1.0f;
    } else if (cur->h28 != 0) {
        weight = 1.0f - (cur->f20 - (float)cur->h28) / cur->f20;
        cur->h28--;
    } else {
        cur->b2B &= 0xFE;
        if (cur->b2B & 2) {
            arg80 = cur;
            func_01B05368(&arg80);
            arg84 = cur;
            func_01B04EB0(&arg84);
        }
        return;
    }

    alpha = (float)cur->b2A * weight;
    if (alpha > 0.0f) {
        dbuf = (u8 *)func_0011A538(&dbIdx);
        base = D_01B00048;
        p.frame = *(unsigned long *)(dbuf + (dbIdx & 1) * 40 + 16);
        p.pkt = (u32)(base + 16);
        p.xyoff = *(unsigned long *)(dbuf + 128);
        p.ctx = 0;
        p.alpha = 68;
        p.pos.x = 255.5f;
        p.pos.y = 111.5f;
        p.col[0] = 128;
        p.col[1] = 128;
        p.col[2] = 128;
        p.col[3] = (u8)(s32)alpha;
        p.zoom = cur->f2C;
        build_blur_pkt(&p);
        func_002B2AD8(base, (p.pkt - (u32)base) >> 4, 4096, 0);
        D_01B00048 = (u8 *)p.pkt;
    }
}
