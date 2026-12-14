#include "p6_pair.h"

extern u8 D_01B00960[];
extern void func_01B0B0C8(P6PairTask9693 *);
extern void func_01B16C58(void *);
extern void func_01B17060(void *);

void func_01B0B430(P6Pair9693 *w, P6PairActor *actor, int side, P6Node30 *origin, P6Obj150 *parent)
{
    void *m[3];
    m[0] = w;
    m[1] = (void *)func_01B0B0C8;
    m[2] = w;
    func_01B16C58(m);
    m[0] = D_01B00960;
    m[1] = w;
    func_01B17060(m);
    w->parent = parent;
    w->common.secondOrigin = origin;
    w->common.side = side;
    w->common.actor = actor;
    w->common.state = 0;
}
