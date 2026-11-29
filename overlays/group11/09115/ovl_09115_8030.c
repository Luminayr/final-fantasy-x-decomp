#include "p6_overlay.h"

typedef struct {
    P6Node node;
    u8 pad1C[4];
    float v20[4];
    P6Node *p30;
    float f34;
    float f38;
    float f3C;
} Obj8030;

typedef struct {
    P6Node *node;
    u8 dirty;
    u8 mark;
} WalkArg8030;

typedef struct {
    P6Node *node;
    void *p04;
    float f08;
} SubArg8030;

extern void func_01B07E80(void *);
extern void func_01B07CE0(void *);

void func_01B08030(WalkArg8030 *arg)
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
        Obj8030 *o = (Obj8030 *)arg->node;
        union {
            WalkArg8030 w;
            SubArg8030 s;
        } tmp;
        tmp.w.node = o->p30;
        tmp.w.mark = arg->mark;
        func_01B07E80(&tmp);
        o->f34 += o->f38;
        o->f38 *= o->f3C;
        if (o->f34 * o->f34 >= 1.0f) {
            o->f34 = 1.0f;
        }
        {
            float f = o->f34;
            P6Node *p30 = o->p30;
            tmp.s.p04 = o->v20;
            tmp.s.node = p30;
            tmp.s.f08 = f;
        }
        func_01B07CE0(&tmp);
    }
}
