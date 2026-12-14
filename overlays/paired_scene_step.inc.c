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
        {
            u_long128 *dst = &st->scene.transforms[0].r[3].q;
            u_long128 *src = &st->scene.poses[0].position.q;
            /* DEBT(REG): Carry the quadword between the vector load and store in a3. */
            register u_long128 q __asm__("$7");
            /* DEBT(ORDER): Form both vector addresses before the quadword load. */
            __asm__("" : "+r"(dst), "+r"(src));
            q = *src;
            *dst = q;
        }
        /* DEBT(ORDER): Finish this vector copy before the next memory access. */
        __asm__ volatile("");
        {
            /* DEBT(REG): Keep the vector source in a0 through the quadword copy. */
            register u_long128 *src __asm__("$4") = &st->scene.poses[1].position.q;
            u_long128 *dst = &st->scene.transforms[1].r[3].q;
            /* DEBT(REG): Carry the quadword between the vector load and store in a3. */
            register u_long128 q __asm__("$7");
            /* DEBT(ORDER): Materialize the source address before the vector load. */
            __asm__("" : "+r"(src));
            /* DEBT(ORDER): Materialize the destination address before the vector load. */
            __asm__("" : "+r"(dst));
            q = *src;
            *dst = q;
        }
        /* DEBT(ORDER): Finish this vector copy before the next memory access. */
        __asm__ volatile("");
        g_fn_8040(g_sym_dae0);
        g_fn_8040(g_sym_db00);
        g_fn_afd0();
    } else {
        st->finished = 1;
        g_fn_42c0();
        g_fn_8be0(a0);
    }
}
