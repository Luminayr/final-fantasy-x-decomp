#include "p8_types.h"
/* 09288 dual-manager task completion check (148 B). */

typedef struct { char pad[0x40]; } OvlMgr_09288_0e18;

extern OvlMgr_09288_0e18 g_ovl_mgr[];
extern void *g_ovl_ptr_4978[];
extern int fn_ovl_3c70(void *, void *);
extern void fn_ovl_0c40(P8Task *);

void ovl_09288_0e18(P8Task *t)
{
    int r0 = fn_ovl_3c70(&g_ovl_mgr[0], g_ovl_ptr_4978[0]);
    int r1 = fn_ovl_3c70(&g_ovl_mgr[1], g_ovl_ptr_4978[1]);

    if (r0 == 1 && r1 == 1) {
        t->arg.value = 3;
        t->top->fn = fn_ovl_0c40;
    }
}
