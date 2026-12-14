#include "p6_overlay.h"

/* F2 TU rank 18: particle (ppp) effect element. Compiled with -O0.
 * The TU's third function (func_01B0AE50) uses VU0 macro instructions (lqc2/vitof0/vdiv/
 * vmulq/vftoi12/sqc2, inline asm in the original) and is not part of this unit. */

extern struct HeapMgr *D_006A3924;

struct PppMngFull;
void _pppStartPart(struct PppMngFull *mng, s32 a1, u32 *pdt, s32 a3);
void _pppAllFreePObject(void *part);
void func_01B0B230(P6Obj150 *a);
void func_01B0B258(P6PartArg *a);

void func_01B0ACD8(register P6PartArg *a)
{
    P6PartObj *obj = a->obj;
    P6Vec *pos;

    func_01B0B258(a);
    func_01B0B230(a->transform);
    obj->transform = a->transform;
    obj->heap = a->heap;
    obj->flags = 0;
    obj->wait = 0;
    D_006A3924 = obj->heap;
    _pppStartPart((struct PppMngFull *)obj->part, 4096, (u32 *)a->res->parts[a->idx], 1);
    pos = &a->res->pos[a->idx];
    func_002DD0B0(&a->obj->pos, pos);
    obj->wF4 = 0;
    obj->wE0 = 0;
}

void func_01B0ADE0(register P6PartArg *a)
{
    int ret;

    if (!(a->obj->flags & 4)) {
        D_006A3924 = a->obj->heap;
        _pppAllFreePObject(a->obj->part);
    }
    ret = 0;
}
