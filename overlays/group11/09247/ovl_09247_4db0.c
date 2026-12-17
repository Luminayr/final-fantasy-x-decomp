#include "p6_overlay.h"

#include "../../types/Obj4DB0.h"

typedef struct {
    Obj4DB0 *obj;
} Arg4DB0;

void func_01B04DB0(Arg4DB0 *a)
{
    a->obj->flags |= 1;
}
