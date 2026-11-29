#include "p6_overlay.h"

typedef struct {
    P6Node node;
    u8 pad1C[4];
    int v20;
    int v24;
    int v28;
    int pad2C;
    int v30;
    int v34;
    int v38;
    int v3C;
    int v40;
    int v44;
} Obj3610;

typedef struct {
    P6Node *node;
    u8 dirty;
    u8 mark;
} WalkArg3610;

void func_01B03610(WalkArg3610 *arg)
{
    P6Node *n = arg->node;
    if (n->mark == arg->mark) {
        arg->dirty = 0;
    } else {
        P6Node *c = n->last;
        while (c != n) {
            arg->node = c;
            c = c->prev;
            arg->node->vt->fn[7](arg);
        }
        arg->node = n;
        n->mark = arg->mark;
        arg->dirty = 1;
    }
    if (arg->dirty & 1) {
        Obj3610 *o = (Obj3610 *)arg->node;
        o->v30 += o->v3C;
        o->v34 += o->v40;
        o->v38 += o->v44;
        o->v20 += o->v30;
        o->v24 += o->v34;
        o->v28 += o->v38;
    }
}
