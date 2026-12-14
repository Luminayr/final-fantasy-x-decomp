#include "p8_types.h"
/* 09215 main update (148 B). */

typedef struct {
    u8 pad00[0x28];
    int w28;
} OvlState;

extern OvlState g_ovl_6108;
extern u8 g_ovl_mgr[];
extern void *g_ovl_ptr_938c;

extern void fn_ovl_09e0(P8Task *);
extern int fn_ovl_30c8(void *);
extern int fn_ovl_4028(void *, void *);

void ovl_09215_0fa0(P8Task *task)
{
    int r = fn_ovl_30c8(&g_ovl_6108);

    if (fn_ovl_4028(g_ovl_mgr, g_ovl_ptr_938c) == 1 && r == 1 && g_ovl_6108.w28 == 1) {
        task->arg.value = 3;
        task->top->fn = fn_ovl_09e0;
    }
}
