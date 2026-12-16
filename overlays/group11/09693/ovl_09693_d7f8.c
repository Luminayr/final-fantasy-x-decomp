#include "common.h"

typedef struct NodeD7F8 NodeD7F8;

typedef struct {
    u8 pad00[0x1C];
    void (*fn1C)(void *);
} VtblD7F8;

struct NodeD7F8 {
    VtblD7F8 *vtbl;
    NodeD7F8 *prev;
    NodeD7F8 *next;
    NodeD7F8 *tail;
    NodeD7F8 *head;
    NodeD7F8 *parent;
    u16 nchild;
    u8 b1A;
    u8 b1B;
    u8 pad1C[4];
    u8 f20[0x10];
    u8 f30[0x10];
    void *p40;
    u8 *p44;
    u8 *p48;
    u8 *p4C;
    void *p50;
    u8 b54;
};

typedef struct {
    NodeD7F8 *node;
    u8 flag4;
    u8 stamp5;
} CtxD7F8;

extern s32 D_01B00040;
extern u8 D_01B00048[];
extern u8 D_01B00920[];

extern void func_002DD068(void *, void *, float);
extern void func_002DCEC8(void *, void *);
extern void func_01B0D670(void *);
extern void func_00282218(void *);
extern void func_00282358(void *, void *, void *, void *, void *, unsigned long, unsigned long, void *);

typedef union {
    float f[4];
    unsigned long d[2];
} Vec4D7F8;

void func_01B0D7F8(CtxD7F8 *s1) {
    u8 pad00[0x40];
    Vec4D7F8 vec40 = {{ 0.0f, 0.0f, -1.0f, 1.0f }};
    void *p50[6];
    float sp70[2] = { 1.0f, 13.0f / 12.0f };
    void *m80[3];
    NodeD7F8 *s2 = s1->node;
    (void)pad00;

    if (s2->b1A == s1->stamp5) {
        s1->flag4 = 0;
    } else {
        NodeD7F8 *s0 = s2->head;
        while (s0 != s2) {
            s1->node = s0;
            s0 = s0->next;
            s1->node->vtbl->fn1C(s1);
        }
        s1->node = s2;
        s2->b1A = s1->stamp5;
        s1->flag4 = 1;
    }

    {
        register u8 *sp_p1 __asm__("$29") = (u8 *)pad00; /* DEBT(REG): pin to match ee-gcc register allocation */
        if (s1->flag4 & 1) {
            NodeD7F8 *s0 = s1->node;
            func_002DD068(sp_p1 + 0x40, s0->p48 + 0xC0, -1.0f);
            {
                register u8 *sp_p2 __asm__("$29") = (u8 *)pad00; /* DEBT(REG): pin to match ee-gcc register allocation */
                __asm__("" : "+r"(sp_p2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                func_002DCEC8(sp_p2 + 0x40, sp_p2 + 0x40);
            }
            vec40.f[3] = 1.0f;

            if (s0->b54 & 1) {
                void **p = m80;
                m80[0] = s0;
                m80[1] = s0->p44 + 0x20;
                *(volatile void **)&p[2] = vec40.f;
                func_01B0D670(p);
                s0->b54 &= ~1;
            }

            {
                register void *f30 __asm__("$17") = s0->f30; /* DEBT(REG): pin to match ee-gcc register allocation */
                void *a1 = s0->p4C + 0x20;
                void *a4 = s0->p44 + 0x20;
                void *a3 = s0->p50;
                void *a2 = s0->p40;
                p50[1] = a1;
                p50[3] = a3;
                p50[2] = a2;
                p50[4] = a4;
                p50[5] = vec40.f;
                p50[0] = f30;
                if (D_01B00040 == 0) {
                    func_00282218(p50);
                }
                func_00282358(f30, D_01B00920, sp70, s0->p40, D_01B00048, 0x48, 0x51801UL, s0->f20);
            }
        }
    }
}
