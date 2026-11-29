#include "common.h"

typedef struct Node5998 {
    void *p00;            /* 0x00 */
    struct Node5998 *p04; /* 0x04 */
    struct Node5998 *p08; /* 0x08 */
    struct Node5998 *p0C; /* 0x0C */
    struct Node5998 *p10; /* 0x10 */
    struct Node5998 *p14; /* 0x14 */
    u16 u18;              /* 0x18 */
    u8 b1A;               /* 0x1A */
    u8 b1B;               /* 0x1B */
    u32 w1C;              /* 0x1C */
    u32 w20;              /* 0x20 */
    u32 w24;              /* 0x24 */
} Node5998;

typedef struct {
    Node5998 *node;
    Node5998 *parent;
    u32 w08;
    u32 w0C;
} Arg5998;

void func_01B05998(Arg5998 *arg)
{
    Node5998 *node = arg->node;
    Node5998 *parent = arg->parent;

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
        register Node5998 *n __asm__("$5") = arg->node;
        register u32 col __asm__("$3");
        register u32 w08 __asm__("$6");
        register u8 *vt __asm__("$2");
        u32 w0C;
        __asm__("" : "+r"(arg) : "r"(n));
        col = 0x80800000;
        __asm__("" : "+r"(col) : "r"(n));
        w08 = arg->w08;
        __asm__("" : "+r"(arg) : "r"(w08), "r"(col));
        vt = (u8 *)0x01B00000;
        __asm__("" : "+r"(vt) : "r"(w08));
        w0C = arg->w0C;
        __asm__("" : "+r"(vt) : "r"(w0C));
        vt += 0x3650;
        __asm__("" : "+r"(col) : "r"(vt));
        col |= 0x8080;
        __asm__("" : "+r"(vt) : "r"(col));
        *(void * volatile *)&n->p00 = vt;
        *(volatile u32 *)&node->w24 = col;
        __asm__("" : "+r"(w08) : "m"(node->w24));
        *(volatile u32 *)&node->w1C = w08;
        __asm__("" : "+r"(w0C) : "m"(node->w1C));
        node->w20 = w0C;
    }
}
