#include "p8_types.h"

#include "../../types/PoolSlot.h"

extern PoolSlot *g_pool;
extern int g_pool_idx;
extern int g_pool_max;
extern int g_pool_cnt;

extern P8Task *ovl_3860(P8TaskFn);
extern void ovl_3a28(P8Task *);
extern void ovl_73b8(P8Task *);

void *ovl_09732_7270(PoolSlot *buf, int count)
{
    int i;
    P8Task *task;

    g_pool = buf;
    for (i = 0; i < count; i++, buf++) {
        buf->active = 0;
    }
    g_pool_idx = 0;
    g_pool_max = count;
    g_pool_cnt = 0;
    task = ovl_3860(ovl_73b8);
    ovl_3a28(task);
    return task;
}
