#include "../../trail_effect.h"

typedef struct {
    TrailEffect *obj;
    P6Node *parent;
    TrailTransform *root;
    void *trail;
    TrailTransform *tip;
    TrailAnimation *sprite;
    void *model;
    u32 projected;
} ArgA078;

extern P6NodeVt g_vtbl_a078;
extern void fn_01b09900(void *arg0, void *arg1);
extern void fn_01b09360(void *arg0, void *arg1);

void ovl_09194_01b0a078(ArgA078 *a0) {
    TrailEffect *n = a0->obj;
    P6Node *p = a0->parent;
    P6Node *node = &n->node;

    node->mark = 0xFF;
    node->last = node;
    node->first = node;
    node->parent = p;
    node->b1B = 0;
    if (p != 0) {
        node->next = p;
        node->prev = p->last;
        if (p->last == p) {
            p->first = node;
        } else {
            p->last->next = node;
        }
        p->last = node;
        p->count++;
    }

    {
        TrailTransform *root = a0->root;
        OpTimedHandler fn0 = fn_01b09900;
        TrailAttachment *ring = a0->trail;
        register void *a1 __asm__("$5"); /* DEBT(REG): Keep the node in a1 while loading the setup fields. */
        TrailAnimation *t0;
        register void *a2 __asm__("$6"); /* DEBT(REG): Prepare the null second argument in a2 before the last field loads. */
        TrailTransform *tip;
        register s32 a3 __asm__("$7"); /* DEBT(REG): Keep the repeat count in a3 across initialization. */
        n->root = root;
        a1 = n;
        __asm__ volatile("" : : "r"(a1)); /* DEBT(ORDER): Establish the node argument before loading the animation. */
        t0 = a0->sprite;
        a2 = 0;
        tip = a0->tip;
        a3 = 0;
        n->cursor = 0;
        n->cooldown = 0;
        {
            float f0 = 1.0f;
            TrailModel *model;
            model = a0->model;
            n->trail = ring;
            n->tip = tip;
            n->sprite = t0;
            n->gapOpacity = f0;
            __asm__ volatile("" : : "f"(f0), "r"(model) : "memory"); /* DEBT(ORDER): Separate the two opacity stores. */
            n->model = model;
            n->stripOpacity = f0;
        }
        n->gradedCallbackId = func_002B2E10(fn0, a1, a2, a3);
    }
    n->stripCallbackId = func_002B2E10(fn_01b09360, n, 0, 0);
    if ((n->projected = a0->projected) != 0) {
        n->center = 0x008080F0;
        n->edge = 0x00202020;
    } else {
        n->center = 0x28;
        n->edge = 0x32;
    }
    a0->obj->node.vt = &g_vtbl_a078;
}
