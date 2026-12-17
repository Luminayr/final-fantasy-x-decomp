#include "../../types/OvlPoolItem.h"

extern OvlPoolItem *g_ovl_pool;
extern int g_ovl_pool_idx;
extern int g_ovl_pool_max;

void ovl_09382_4530(OvlPoolItem *pool, int count) {
    int i;

    g_ovl_pool = pool;
    for (i = 0; i < count; i++, pool++) {
        pool->used = 0;
    }
    g_ovl_pool_idx = 0;
    g_ovl_pool_max = count;
}
