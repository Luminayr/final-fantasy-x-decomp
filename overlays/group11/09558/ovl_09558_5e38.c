#include "common.h"

typedef struct Node5E38 {
    void *vtbl;
    struct Node5E38 *prev;
    struct Node5E38 *next;
    struct Node5E38 *head;
    struct Node5E38 *tail;
    struct Node5E38 *parent;
    u16 count;
    u8 b1A;
    u8 b1B;
    u8 pad1C[4];
    u8 m20[0x48];
    u8 *p68;
    s32 w6C;
    s32 w70;
    s32 w74;
    s32 w78;
    u32 w7C;
    u8 b80;
    u8 b81;
    u8 pad82[2];
    float f84;
    s32 w88;
    u8 pad8C[0x18];
    u16 hA4;
    u16 hA6;
    u16 hA8;
    u16 hAA;
} Node5E38;

typedef struct {
    Node5E38 *node;
    Node5E38 *parent;
    u8 *p08;
    s32 w0C;
    s32 w10;
    s32 w14;
} Args5E38;

extern u8 D_01B03670[];
extern void func_002DD128(void *);
extern void func_01B06FE0(void *);
extern void func_00107BE8(void *, s32);

void func_01B05E38(Args5E38 *s1) {
    void *sp[2];
    Node5E38 *s0 = s1->node;
    Node5E38 *a0 = s1->parent;

    s0->vtbl = D_01B03670;
    s0->b1A = 0xFF;
    s0->tail = s0;
    s0->head = s0;
    s0->parent = a0;
    s0->b1B = 0;
    if (a0 != 0) {
        s0->prev = a0;
        s0->next = a0->tail;
        if (a0->tail == a0) {
            a0->head = s0;
        } else {
            a0->tail->prev = s0;
        }
        a0->tail = s0;
        a0->count++;
    }

    func_002DD128(s0->m20);
    {
        s32 w10 = s1->w10;
        register u32 col __asm__("$2");
        register s32 w14 __asm__("$7");
        register s32 w0C __asm__("$8");
        register u8 b80 __asm__("$3");
        float f84;
        register u16 hA4 __asm__("$5");
        register u8 *p08 __asm__("$9");
        register u16 hAA __asm__("$6");
        void **p_sp;
        __asm__("" : "+r"(w10));
        col = 0x80808080;
        w14 = s1->w14;
        __asm__("" : "+r"(col) : "r"(w10), "r"(w14));
        w0C = s1->w0C;
        __asm__("" : "+r"(w0C) : "r"(col));
        b80 = 0x80;
        __asm__("" : "+r"(b80) : "r"(w10), "r"(w14), "r"(w0C), "r"(col));
        f84 = 20000.0f;
        __asm__("" : "+f"(f84) : "r"(b80));
        hA4 = 2;
        __asm__("" : "+r"(hA4) : "f"(f84));
        p08 = s1->p08;
        __asm__("" : "+r"(p08) : "r"(hA4));
        hAA = 1;
        __asm__("" : "+r"(b80) : "f"(f84), "r"(hA4), "r"(p08), "r"(hAA));
        *(volatile u8 *)&s0->b80 = b80;
        __asm__ volatile("" : : "r"(b80));
        p_sp = sp;
        __asm__ volatile("" : "+r"(p_sp));
        *(volatile u32 *)&s0->w7C = col;
        *(volatile u8 *)&s0->b81 = 0;
        *(volatile s32 *)&s0->w78 = 0;
        *(volatile s32 *)&s0->w88 = 0;
        *(volatile u16 *)&s0->hA6 = 0;
        *(volatile s32 *)&s0->w74 = w14;
        *(volatile u16 *)&s0->hA4 = hA4;
        *(volatile s32 *)&s0->w6C = w0C;
        *(volatile s32 *)&s0->w70 = w10;
        *(volatile u16 *)&s0->hAA = hAA;
        *(volatile float *)&s0->f84 = f84;
        *(void *volatile *)&sp[0] = p08;
        *(u8 *volatile *)&s0->p68 = p08;
        sp[1] = 0;
        func_01B06FE0(p_sp);
    }
    func_00107BE8(*(void **)(s0->p68 + 0x58), 1);
}
