#include "common.h"

typedef struct Node4178 {
    void *vt;
    struct Node4178 *prev;
    struct Node4178 *next;
    struct Node4178 *tail;
    struct Node4178 *head;
    struct Node4178 *parent;
    u16 count;
    u8 flag1A;
    u8 flag1B;
    u8 pad1C[0xF4];
    int f110;
    int f114;
    int f118;
    float f11C;
    u8 pad120[0x20];
    int f140;
    int f144;
    int f148;
    int f14C;
    u8 sub150[0x10];
    u8 sub160[0x10];
    u8 sub170[0x10];
    u8 sub180[0x50];
    u8 sub1D0[0x18];
    float f1E8;
    int f1EC;
    int f1F0;
    int f1F4;
    int f1F8;
    int f1FC;
} Node4178;

typedef struct Arg4178 {
    Node4178 *node;
    Node4178 *parent;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
} Arg4178;

extern u8 D_01B020E0[];
extern void func_001072F8(int, int, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DD0B0(void *, void *);

static inline float load_1e6(void)
{
    float f = 1000000.0f;
    __asm__("" : "+f"(f));
    return f;
}

void func_01B04178(Arg4178 *a0)
{
    register Arg4178 *arg __asm__("$8") = a0;
    Node4178 *n = arg->node;
    Node4178 *p = arg->parent;

    n->vt = D_01B020E0;
    n->flag1A = 0xFF;
    n->head = n;
    n->tail = n;
    n->parent = p;
    n->flag1B = 0;
    if (p != 0) {
        n->prev = p;
        n->next = p->head;
        if (p->head == p) {
            p->tail = n;
        } else {
            p->head->prev = n;
        }
        p->head = n;
        p->count += 1;
    }

    {
        register int x __asm__("$4") = arg->f14;
        void *s0 = n->sub150;
        int f8 = arg->f8;
        register void *a2 __asm__("$6") = s0;
        register int y __asm__("$5");
        n->f1EC = x;
        n->f140 = f8;
        y = arg->f18;
        n->f1FC = 0;
        n->f1F0 = y;
        n->f1F4 = 0;
        __asm__ volatile("" : "+r"(a2));
        {
            register float one __asm__("$f20") = 1.0f;
            register int z __asm__("$7");
            register int fC __asm__("$2");
            register int f10 __asm__("$3");
            __asm__("" : "+f"(one));
            z = arg->f1C;
            fC = arg->fC;
            __asm__("" : "+r"(z), "+r"(fC));
            f10 = arg->f10;
            n->f1E8 = one;
            n->f148 = fC;
            n->f144 = f10;
            n->f1F8 = z;
            func_001072F8(x, y, a2);
            func_002DD068(s0, s0, load_1e6());
            func_002DD068(n->sub160, n->sub160, load_1e6());
            func_002DD068(n->sub170, n->sub170, load_1e6());
            func_002DD0B0(n->sub1D0, n->sub180);
            n->f11C = one;
        }
    }
    n->f114 = 0;
    n->f110 = 0;
    n->f118 = 0;
}
