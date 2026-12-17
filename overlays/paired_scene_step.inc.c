#include "p9_vm.h"

extern SceneWork *g_state_db20;
extern void *g_sym_db2c;
extern void *g_sym_0cb4;
extern P9Vm g_sym_da20;
extern P9Vm g_sym_da80;
extern u8 g_sym_dae0[];
extern u8 g_sym_db00[];

extern void g_fn_a7a8(void);
extern int g_fn_c9d0(P9Vm *);
extern void g_fn_8040(void *);
extern void g_fn_afd0(void);
extern void g_fn_42c0(void);
extern void g_fn_8be0(void *);

void PAIRED_STEP(void *a0)
{
    SceneWork *st = g_state_db20;
    int r;

    g_fn_a7a8();
    g_sym_0cb4 = g_sym_db2c;
    r = g_fn_c9d0(&g_sym_da20);
    g_fn_c9d0(&g_sym_da80);
    if (r == 0) {
        register u_long128 c_7_0 __asm__("$7"); /* DEBT(REG): pin to match ee-gcc allocation */
        {
            u_long128 *dst = &st->scene.transforms[0].r[3].q;
            u_long128 *src = &st->scene.poses[0].position.q;
            __asm__("" : "+r"(dst), "+r"(src)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            c_7_0 = *src;
            *dst = c_7_0;
        }
        __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            u_long128 *dst = &st->scene.transforms[1].r[3].q;
            register u_long128 *src __asm__("$4") = &st->scene.poses[1].position.q; /* DEBT(REG): pin to match ee-gcc allocation */
            __asm__("" : "+r"(dst), "+r"(src)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            c_7_0 = *src;
            *dst = c_7_0;
        }
        __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        g_fn_8040(g_sym_dae0);
        g_fn_8040(g_sym_db00);
        g_fn_afd0();
    } else {
        st->finished = 1;
        g_fn_42c0();
        g_fn_8be0(a0);
    }
}
