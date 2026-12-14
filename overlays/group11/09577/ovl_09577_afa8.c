#include "p6_overlay.h"
#include "p6_attach.h"

extern P6NodeVt D_01B05AE0;

typedef struct {
    P6Node node;
    void *p1C;
} ObjAFA8;

typedef struct {
    ObjAFA8 *obj;
    P6Node *parent;
    void *p08;
} ArgAFA8;

void func_01B0AFA8(ArgAFA8 *a)
{
    P6AttachNode(&a->obj->node, a->parent, &D_01B05AE0);
    a->obj->p1C = a->p08;
}
