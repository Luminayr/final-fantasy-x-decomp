#include "common.h"

typedef struct Node5FA0 Node5FA0;

typedef struct {
    u8 pad00[0x1C];
    void (*fn1C)(void *);
} Vtbl5FA0;

struct Node5FA0 {
    Vtbl5FA0 *vtbl;
    Node5FA0 *prev;
    Node5FA0 *next;
    Node5FA0 *tail;
    Node5FA0 *head;
    Node5FA0 *parent;
    u16 nchild;
    u8 b1A;
    u8 b1B;
    u8 pad1C[0x4C];
    u8 *p68;
    u8 *p6C;
    u8 *p70;
    s32 w74;
    void *p78;
    u32 w7C;
    u8 b80;
    u8 b81;
    u8 pad82[0x22];
    u16 hA4;
    u16 hA6;
    u16 hA8;
    s16 hAA;
};

typedef struct {
    Node5FA0 *node;
    u8 flag4;
    u8 stamp5;
    u8 pad6[10];
} Ctx5FA0;

typedef struct {
    s32 w00;
    void *p04;
    u16 h08;
    u16 pad0A;
    s32 w0C;
    s32 w10;
    s32 w14;
    u32 w18;
    s32 w1C;
    float *p20;
    float *p24;
    float *p28;
    float *p2C;
    u32 pad30;
    u32 p34;
    void *p38;
    void *p3C;
    s32 w40;
    s32 w44;
    u32 pad48;
    u8 b4C;
    u8 b4D;
    u8 pad4E[0x22];
} Pkt5FA0;

extern void *D_00303550;
extern u32 D_01B00048;
extern u8 D_01B00B40[];

extern void func_0010D4A0(void *, s32);
extern void func_0010D4D8(void *, s32);
extern void func_002DD0B0(void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern u32 func_002B7BE8(void *, void *, void *, s32, s32);
extern void func_01B06250(void *);
extern void func_01B05F48(void *);

void func_01B05FA0(Ctx5FA0 *s1) {
    float mat0[16];
    float mat40[4][4];
    float vec80[20];
    Pkt5FA0 pkt;
    Ctx5FA0 ctx140;
    Ctx5FA0 ctx150;
    void *m160[1];
    void *m164[1];
    Node5FA0 *s2 = s1->node;

    if (s2->b1A == s1->stamp5) {
        s1->flag4 = 0;
    } else {
        Node5FA0 *s0 = s2->head;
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
        s2 = s1->node;
        if (s2->hAA-- <= 0) {
            if (*((u8 *)&s2->w7C + 3) != 0) {
                ctx140.node = (Node5FA0 *)s2->p6C;
                ctx140.stamp5 = s1->stamp5;
                ctx140.node->vtbl->fn1C(&ctx140);

                ctx150.node = (Node5FA0 *)s2->p70;
                ctx150.stamp5 = s1->stamp5;
                ctx150.node->vtbl->fn1C(&ctx150);

                func_0010D4A0(*(void **)(s2->p68 + 0x58), -1);
                {
                    register u8 *sp_p __asm__("$29") = (u8 *)mat0;
                    __asm__("" : "+r"(sp_p));
                    func_0010D4D8(*(void **)(s2->p68 + 0x58), -1);

                    mat40[0][0] = 255.0f;
                    mat40[0][1] = 192.0f;
                    mat40[0][2] = 128.0f;
                    mat40[0][3] = 1.0f;
                    func_002DD0B0(sp_p + 0x80, s2->p70 + 0x20);
                }

                pkt.w1C = 0;
                pkt.w00 = 0x5C;
                pkt.w0C = 0;
                pkt.w10 = 0;
                pkt.w14 = 0;
                pkt.h08 = 0x44;
                vec80[3] = 0.035f;
                pkt.p04 = D_00303550;
                pkt.w18 = s2->w7C;
                mat40[1][3] = 0.0f;
                mat40[1][2] = 0.0f;
                mat40[1][1] = 0.0f;
                mat40[1][0] = 0.0f;
                mat40[2][3] = 0.0f;
                mat40[2][2] = 0.0f;
                mat40[2][1] = 0.0f;
                mat40[2][0] = 0.0f;
                mat40[3][3] = 0.0f;
                mat40[3][2] = 0.0f;
                mat40[3][1] = 0.0f;
                mat40[3][0] = 0.0f;
                pkt.p38 = 0;
                pkt.p3C = 0;
                pkt.w40 = 0;
                func_002DCE38(mat0, D_01B00B40, s2->p6C + 0xA0);

                pkt.p24 = &mat40[0][0];
                pkt.p28 = vec80;
                pkt.p20 = mat0;
                pkt.w44 = 0;
                pkt.p2C = mat0;
                {
                    u32 p34 = *(volatile u32 *)&D_01B00048;
                    pkt.b4C = *(volatile u8 *)&s2->b80;
                    pkt.b4D = s2->b81;
                    pkt.p34 = p34;
                }
                D_01B00048 = func_002B7BE8(s2->p78, &pkt, s2->p6C + 0xA0, 0, 0);
            }
            if (s2->hA4 & 0x10) {
                m160[0] = s2;
                func_01B06250(m160);
                m164[0] = s2;
                func_01B05F48(m164);
            }
        }
    }
}
