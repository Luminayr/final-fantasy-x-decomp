#include "p6_overlay.h"
#include "p6_attach.h"

extern P6NodeVt g_vt_7960;

typedef struct {
    P6Node node;
    void *p1C;
    u16 h20;
    u16 h22;
    u16 h24;
    u16 h26;
    u16 h28;
} Obj7960;

typedef struct {
    Obj7960 *obj;
    P6Node *parent;
    void *p08;
    u16 h0C;
    u16 h0E;
} Arg7960;

void func_01B07960(Arg7960 *a)
{
    u16 h0E;
    P6AttachNode(&a->obj->node, a->parent, &g_vt_7960);
    a->obj->h20 = a->h0C;
    a->obj->p1C = a->p08;
    h0E = a->h0E;
    a->obj->h24 = 0;
    a->obj->h22 = h0E;
    a->obj->h28 = 0;
    /* DEBT(ORDER): Complete the read index store before clearing the count. */
    __asm__("" : : "m"(a->obj->h28));
    a->obj->h26 = 0;
}
