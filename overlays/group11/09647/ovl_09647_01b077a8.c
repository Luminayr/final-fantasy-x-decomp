#include "p6_overlay.h"
#include "p6_attach.h"

extern P6NodeVt g_vt_77a8;

typedef struct {
    P6Node node;
    void *p1C;
    u16 h20;
    u16 h22;
} Obj77A8;

typedef struct {
    Obj77A8 *obj;
    P6Node *parent;
    void *p08;
    u16 h0C;
    u16 h0E;
} Arg77A8;

void func_01B077A8(Arg77A8 *a)
{
    P6AttachNode(&a->obj->node, a->parent, &g_vt_77a8);
    a->obj->h20 = a->h0C;
    a->obj->p1C = a->p08;
    a->obj->h22 = a->h0E;
}
