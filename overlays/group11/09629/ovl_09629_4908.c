#include "common.h"

#include "../../types/Obj4908.h"

#include "../../types/Src4908.h"

#include "../../types/Arg4908.h"

#include "../../types/Arg4938.h"

void func_01B04908(Arg4908 *a)
{
    Src4908 *s = a->src;
    Obj4908 *d = a->dst;
    d->hA0 = s->h00;
    d->w94 = s->w04;
    d->hA2 = s->h02;
    d->bAC = s->b08;
}
