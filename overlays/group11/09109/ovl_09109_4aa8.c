#include "p8_types.h"

typedef struct {
    u8 pad00[0x40];
    float f40;
    u8 pad44[0x4];
    int w48;
    u8 pad4c[0x8];
    int w54;
    int w58;
    u8 pad5c[0x4];
    int w60;
    u32 w64;
    u32 w68;
    int active;
    short h70;
    u8 pad72[0xE];
} PoolSlot_09109_4aa8;

extern PoolSlot_09109_4aa8 *g_pool;
extern int g_pool_idx;
extern int g_pool_max;
extern int g_pool_cnt;

extern P8Task *ovl_3860(P8TaskFn);
extern void ovl_3a28(P8Task *);
extern void ovl_73b8(P8Task *);

void *ovl_09732_7270(PoolSlot_09109_4aa8 *buf, int count)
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
