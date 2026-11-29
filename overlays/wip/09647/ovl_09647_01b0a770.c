/* WIP for PAL overlay 09647 at 0x01B0A770. */
#include "common.h"

typedef struct NodeA770 NodeA770;

typedef struct {
    u8 pad00[0x1C];
    void (*fn1C)(void *);
} VtblA770;

typedef struct {
    u8 pad00[0x58];
    void *p58;
} ChrA770;

struct NodeA770 {
    VtblA770 *vtbl;
    NodeA770 *prev;
    NodeA770 *next;
    NodeA770 *tail;
    NodeA770 *head;
    NodeA770 *parent;
    u16 nchild;
    u8 b1A;
    u8 b1B;
    u8 pad1C[0x14];
    float f30[10][4]; /* 0x30..0xCF */
    float fD0[4];     /* 0xD0 */
    u8 *pE0;          /* 0xE0 */
    u8 *pE4;          /* 0xE4 */
    float fE8;        /* 0xE8 */
    float fEC;        /* 0xEC */
    u16 hF0;          /* 0xF0 */
    u16 hF2;          /* 0xF2 */
    ChrA770 *pF4;     /* 0xF4 */
    u32 wF8;          /* 0xF8 */
    s32 wFC;          /* 0xFC */
    void *p100;       /* 0x100 */
};

typedef struct {
    NodeA770 *node;
    u8 flag4;
    u8 stamp5;
} CtxA770;

typedef union {
    struct {
        void *p0;
        u8 b4;
        u8 b5;
    } a;
    struct {
        void *p0;
        void *p4;
    } b;
    struct {
        void *p0;
        u16 cnt[2];
        float (*ptr[2])[4];
    } c;
} Msg120;

typedef struct {
    void *p0;
    u16 h4;
    u16 pad6;
    void *p8;
    void *pC;
} Msg130;

extern s32 D_01B00040;
extern float D_01B00684;

extern float func_001107C0(void *);
extern float func_00110AF0(void *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCEC8(void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD038(void *, void *, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DD0B0(void *, void *);
extern s32 func_01B0A288(void *, void *, void *, void *, s32);
extern void func_01B0AD20(void *);
extern void func_01B0ADF8(void *);
extern void func_01B0C020(void *);
extern void func_01B120B8(void *);

typedef struct {
    u8 pad00[0x40];
    float mat40[16];
    float mat80[16];
    float vecC0[4];
    float vecD0[4];
    float vecE0[4];
    float vecF0[4];
    float vec100[4];
    u8 pad110[0x10];
    Msg120 m120;
    Msg130 m130;
    u8 pad140[0x10];
} TrailFrame;
static __inline__ TrailFrame *trail_frame(TrailFrame *frame)
{
    register TrailFrame *ptr __asm__("$29") = frame;
    __asm__("" : "+r"(ptr));
    return ptr;
}

void func_01B0A770(CtxA770 *s1)
{
    TrailFrame frame;
    NodeA770 *s2 = s1->node;

    if (s2->b1A == s1->stamp5) {
        s1->flag4 = 0;
    } else {
        NodeA770 *s0 = s2->head;
        while (s0 != s2) {
            s1->node = s0;
            s0 = s0->next;
            s1->node->vtbl->fn1C(s1);
        }
        s1->node = s2;
        s2->b1A = s1->stamp5;
        s1->flag4 = 1;
    }

    if (s1->flag4 & 1) {
        register NodeA770 *s0 __asm__("$16") = s1->node;
        register s32 hitFlag __asm__("$18");
        {
            register void *node __asm__("$2") = s0->pE0;
            register u8 stamp __asm__("$3") = s1->stamp5;
            Msg120 *msg = &trail_frame(&frame)->m120;
            frame.m120.a.b5 = stamp;
            frame.m120.a.p0 = node;
            func_01B120B8(msg);
        }

        {
            register void *node __asm__("$2") = s0->pE4;
            register u8 stamp __asm__("$3") = s1->stamp5;
            Msg120 *msg = &trail_frame(&frame)->m120;
            frame.m120.a.b5 = stamp;
            frame.m120.a.p0 = node;
            func_01B120B8(msg);
        }

        __asm__("" : : : "$31");
        if (D_01B00040 == 0) {
            if (s0->hF2 != 0) {
                frame.m130.p0 = s0;
                frame.m130.h4 = 1;
                hitFlag = 0;
                s0->wFC = 0;

                {
                    register float height __asm__("$f0");
                    register float *dst __asm__("$4");
                    dst = frame.vecC0;
                    switch (s0->wF8) {
                    case 0x1089:
                        hitFlag = 1;
                    case 0x1071:
                    case 0x1088:
                    case 0x108C: {
                        float f;
                        register float *mat __asm__("$17");
                        height = s0->fE8;
                        frame.vec100[1] = height * 30.0f;
                        frame.vec100[0] = 10.0f;
                        frame.vec100[2] = 0.0f;
                        frame.vec100[3] = 1.0f;
                        func_002DCE08(dst, s0->pE0 + 0xA0, trail_frame(&frame)->vec100);

                        {
                            Msg120 *msg = &frame.m120;
                            mat = frame.mat80;
                            frame.m120.b.p0 = s0->pF4;
                            msg->b.p4 = mat;
                            func_01B0C020(msg);
                        }
                        frame.vec100[0] = 1.0f / func_00110AF0(s0->pF4->p58);
                        {
                            float *dest;
                            f = func_001107C0(s0->pF4->p58) * 100.0f;
                            dest = frame.mat40;
                            frame.vec100[0] *= f;
                            func_002DCF48(dest, mat);
                        }
                        func_002DCE08(trail_frame(&frame)->vecD0, trail_frame(&frame)->mat40,
                                      trail_frame(&frame)->vecC0);
                        {
                            float *dst = frame.vecD0;
                            register float scale __asm__("$f12") = frame.vec100[0];
                            func_002DD068(dst, dst, scale);
                        }
                        frame.vecD0[3] = 1.0f;

                        {
                            u8 *dest = (u8 *)(trail_frame(&frame)->vecE0);
                            u8 *matr = (u8 *)(trail_frame(&frame)->mat40);
                            u8 *pos = (u8 *)(s0->pE4);
                            __asm__("" : "+r"(dest), "+r"(matr), "+r"(pos));
                            func_002DCE08(dest, matr, pos + 0xd0);
                        }
                        {
                            float *dst = frame.vecE0;
                            register float scale __asm__("$f12") = frame.vec100[0];
                            func_002DD068(dst, dst, scale);
                        }
                        frame.vecD0[3] = 1.0f;

                        func_002DD038(trail_frame(&frame)->vecF0, trail_frame(&frame)->vecD0,
                                      trail_frame(&frame)->vecE0);
                        {
                            float *dst = frame.vecF0;
                            register float scale __asm__("$f12") = 2.0f;
                            func_002DD068(dst, dst, scale);
                        }
                        func_002DD020(trail_frame(&frame)->vecD0, trail_frame(&frame)->vecE0,
                                      trail_frame(&frame)->vecF0);

                        __asm__("" : "+r"(hitFlag));
                        s0->wFC = func_01B0A288(s0->p100, trail_frame(&frame)->vecF0,
                                                trail_frame(&frame)->vecE0, trail_frame(&frame)->vecD0,
                                                hitFlag);
                        if (s0->wFC != 0) {
                            frame.vecD0[3] = 1.0f;
                            func_002DCE08(trail_frame(&frame)->vecC0, mat, trail_frame(&frame)->vecD0);
                            frame.vecC0[3] = 0.98f;
                        } else {
                            frame.vecD0[3] = 1.0f;
                            func_002DCE08(trail_frame(&frame)->vecC0, mat, trail_frame(&frame)->vecD0);
                            {
                                u8 *dest = (u8 *)(trail_frame(&frame)->vec100);
                                u8 *matr = (u8 *)(trail_frame(&frame)->vecC0);
                                u8 *pos = (u8 *)(s0->pE4);
                                __asm__("" : "+r"(dest), "+r"(matr), "+r"(pos));
                                func_002DD038(dest, matr, pos + 0xd0);
                            }
                            {
                                u8 *dest = (u8 *)(trail_frame(&frame)->vecC0);
                                u8 *matr = (u8 *)(s0->pE4);
                                u8 *pos = (u8 *)(trail_frame(&frame)->vec100);
                                __asm__("" : "+r"(dest), "+r"(matr), "+r"(pos));
                                func_002DD020(dest, matr + 0xd0, pos);
                            }
                            frame.vecC0[3] = 1.0f;
                        }
                        break;
                    }
                    default:
                        height = s0->fE8;
                        frame.vecC0[0] = 10.0f;
                        frame.vecC0[1] = height * 30.0f;
                        frame.vecC0[3] = 1.0f;
                        frame.vecC0[2] = 0.0f;
                        func_002DCE08(dst, s0->pE0 + 0xA0, dst);
                        frame.vecC0[1] = D_01B00684;
                        frame.vecC0[3] = 0.98f;
                        s0->wFC = 1;
                        break;
                    }
                }
                func_01B0AD20(&trail_frame(&frame)->m130);
                func_002DD0B0(frame.m130.pC, trail_frame(&frame)->vecC0);
                {
                    u8 *dest = (u8 *)(trail_frame(&frame)->vec100);
                    u8 *matr = (u8 *)(trail_frame(&frame)->vecC0);
                    u8 *pos = (u8 *)(s0->pE4);
                    __asm__("" : "+r"(dest), "+r"(matr), "+r"(pos));
                    func_002DD038(dest, matr, pos + 0xd0);
                }
                func_002DCEC8(s0->fD0, trail_frame(&frame)->vec100);
                s0->fD0[3] = 1.0f;

                if (s0->hF0 < 10) {
                    if ((float)s0->hF0 * 0.1f <= s0->fE8) {
                        if (s0->wFC != 0) {
                            frame.vecC0[3] = 1.0f;
                        } else {
                            frame.vecC0[3] = 0.0f;
                        }
                        func_002DD0B0(s0->f30[s0->hF0], trail_frame(&frame)->vecC0);
                        s0->hF0++;
                    }
                }
            }

            if (D_01B00040 == 0) {
                frame.m120.c.p0 = s0;
                func_01B0ADF8(&trail_frame(&frame)->m120);
                {
                    s32 i, j;
                    for (i = 0; i < 2; i++) {
                        for (j = 0; j < frame.m120.c.cnt[i]; j++) {
                            float *v = (float *)((j << 4) + (u32)frame.m120.c.ptr[i]);
                            if (v[3] <= 0.98f) {
                                float t = v[3] - 0.03f;
                                v[3] = t;
                                if (t < 0.0f) {
                                    v[3] = 0.0f;
                                }
                            }
                        }
                    }
                }

                if (D_01B00040 == 0) {
                    s0->fEC += 1.0f / 30.0f;
                    s0->fE8 = s0->fEC * s0->fEC;
                }
            }
        }
    }
}
