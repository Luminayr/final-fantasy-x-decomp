#include "common.h"

typedef struct Node20968 {
    void *p00;              /* 0x00 */
    struct Node20968 *p04;  /* 0x04 */
    struct Node20968 *p08;  /* 0x08 */
    struct Node20968 *p0C;  /* 0x0C */
    struct Node20968 *p10;  /* 0x10 */
    struct Node20968 *p14;  /* 0x14 */
    u16 u18;                /* 0x18 */
    u8 b1A;                 /* 0x1A */
    u8 b1B;                 /* 0x1B */
    u32 w1C;                /* 0x1C */
    u32 w20;                /* 0x20 */
    u32 w24;                /* 0x24 */
} Node20968;

typedef struct {
    Node20968 *node;
    Node20968 *parent;
    u32 w08;
    u32 w0C;
} Arg20968;

extern u8 D_01B19A40[];

void func_01B20968(Arg20968 *arg)
{
    Node20968 *node = arg->node;
    Node20968 *parent = arg->parent;

    node->b1A = 0xFF;
    node->p10 = node;
    node->p0C = node;
    node->p14 = parent;
    node->b1B = 0;
    if (parent != 0) {
        node->p04 = parent;
        node->p08 = parent->p10;
        if (parent->p10 == parent) {
            parent->p0C = node;
        } else {
            parent->p10->p04 = node;
        }
        parent->p10 = node;
        parent->u18++;
    }
    {
        Node20968 *n = arg->node;
        u32 col = 0x80800000;
        u32 w08;
        u8 *vt;
        u32 w0C;
        col = 0x80800000;
        __asm__("" : "+r"(col) : "r"(n)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        w08 = arg->w08;
        __asm__("" : "+r"(arg) : "r"(w08), "r"(col)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        vt = (u8 *)0x01B20000;
        w0C = arg->w0C;
        __asm__("" : "+r"(vt) : "r"(w0C)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        vt -= 0x65C0;
        __asm__("" : "+r"(col) : "r"(vt)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        col |= 0x8080;
        __asm__("" : "+r"(vt) : "r"(col)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(void * volatile *)&n->p00 = vt;
        *(volatile u32 *)&node->w24 = col;
        *(volatile u32 *)&node->w1C = w08;
        __asm__("" : "+r"(w0C) : "m"(node->w1C)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        node->w20 = w0C;
    }
}
