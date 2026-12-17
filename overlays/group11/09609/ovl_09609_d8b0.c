#include "p8_types.h"

#include "../../types/PoolSlot.h"

extern PoolSlot *g_pool;
extern int g_pool_idx;
extern int g_pool_max;
extern int g_pool_cnt;

extern P8Task *ovl_9bb8(P8TaskFn);
extern void ovl_9d80(P8Task *);
extern void ovl_d9f8(P8Task *);

void *ovl_09609_d8b0(PoolSlot *buf, int count)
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
    task = ovl_9bb8(ovl_d9f8);
    ovl_9d80(task);
    return task;
}
