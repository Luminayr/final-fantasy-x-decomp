#ifndef FFX_P6_NODE_H
#define FFX_P6_NODE_H

#include "common.h"

/* F2/F7: an -O0 compiled scene-node library (frame pointer s8, every local in the frame).
 * Children of a node form a circular doubly linked list whose sentinel is the parent itself. */
struct P6Node;

typedef struct P6NodeVt {
    void (*fn[16])();
} P6NodeVt;

typedef struct P6Node {
    P6NodeVt *vt;           /* 0x00 */
    struct P6Node *next;    /* 0x04 sibling (parent = end) */
    struct P6Node *prev;    /* 0x08 */
    struct P6Node *first;   /* 0x0C first child (self when empty) */
    struct P6Node *last;    /* 0x10 last child (self when empty) */
    struct P6Node *parent;  /* 0x14 */
    u16 count;              /* 0x18 number of children */
    u8 mark;                /* 0x1A visit mark */
    u8 b1B;                 /* 0x1B */
} P6Node;

typedef struct P6AttachArg {
    P6Node *node;
    P6Node *parent;
} P6AttachArg;

/* message sent down the node tree through vt->fn[7] */
typedef struct P6Iter {
    P6Node *cur;            /* 0x00 */
    u8 done;                /* 0x04 */
    u8 mark;                /* 0x05 */
    u8 pad06[10];
} P6Iter;

typedef struct P6Vec {
    float x, y, z, w;
} __attribute__((aligned(16))) P6Vec;

#endif
