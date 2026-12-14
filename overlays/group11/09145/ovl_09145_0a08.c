#include "p8_types.h"
/* 09145 task completion check (104 B). */

extern char g_ovl_mgr[];
extern void *g_ovl_ptr_4834;
extern unsigned short g_ovl_cfade_flags;

extern int fn_ovl_3830(void *, void *);
extern void fn_ovl_0808(P8Task *);

void ovl_09145_0a08(P8Task *t)
{
    if (fn_ovl_3830(g_ovl_mgr, g_ovl_ptr_4834) == 1 && (g_ovl_cfade_flags & 0x8000)) {
        t->arg.value = 3;
        t->top->fn = fn_ovl_0808;
    }
}
