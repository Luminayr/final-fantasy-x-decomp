#include "attached_particle.h"
extern AttachedParticle *g_b5fc;
extern int g_b600;
extern int g_b604;
extern int g_b608;
extern void fn_6290(P8Task *);

extern P8Task *func_01B03E10(P8TaskFn);
extern void func_01B03FD8(P8Task *);

P8Task *ovl_09429_6148(AttachedParticle *pool, int count)
{
    int i;
    P8Task *t;

    g_b5fc = pool;
    for (i = 0; i < count; i++, pool++) {
        pool->active = 0;
    }
    g_b600 = 0;
    g_b604 = count;
    g_b608 = 0;
    t = func_01B03E10(fn_6290);
    func_01B03FD8(t);
    return t;
}
