#include "script.h"

typedef struct {
    P6Node *node;
    u8 dirty;
    u8 mark;
} WalkArg8030;

extern void func_01B07E80(void *);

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
        OrbitFollower *o = (OrbitFollower *)arg->node;
        union {
            WalkArg8030 w;
            OrbitCommand s;
        } tmp;
        tmp.w.node = &o->basis->node;
        tmp.w.mark = arg->mark;
        func_01B07E80(&tmp);
        o->progress += o->step;
        o->step *= o->multiplier;
        if (o->progress * o->progress >= 1.0f) {
            o->progress = 1.0f;
        }
        {
            float f = o->progress;
            OrbitNode *basis = o->basis;
            tmp.s.point = o->point;
            tmp.s.basis = basis;
            tmp.s.angle = f;
        }
        func_01B07CE0(&tmp.s);
    }
}
