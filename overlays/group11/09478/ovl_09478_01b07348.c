#include "vu0.h"
#include "paired_scene.h"

extern Scene9478 *D_01B102F0;

extern void func_01B0A560(int, void *);
extern void func_01B0B3B0(void *);

void func_01B07348(void)
{
    Scene9478 *s0 = D_01B102F0;
    P8Task *p;

    {
        /* DEBT(REG): Keep the vector destination in a2 through the quadword copy. */
        register u_long128 *dst __asm__("$6") = &s0->scene.poses[1].rotation.q;
        u_long128 *src = &s0->scene.poses[0].rotation.q;
        /* DEBT(REG): Carry the quadword between the vector load and store in a3. */
        /* DEBT(ORDER): Form both vector addresses before the quadword load. */
        MMI_COPY_LQ_A3(dst, src);
        MMI_COPY_SQ_A3(dst);
    }
    /* DEBT(ORDER): Finish this vector copy before the next memory access. */
    {
        u_long128 *dst = &s0->scene.poses[1].position.q;
        u_long128 *src = &s0->scene.poses[0].position.q;
        /* DEBT(REG): Carry the quadword between the vector load and store in a3. */
        /* DEBT(ORDER): Form both vector addresses before the quadword load. */
        MMI_COPY_LQ_A3(dst, src);
        MMI_COPY_SQ_A3(dst);
    }
    /* DEBT(ORDER): Finish this vector copy before the next memory access. */
    func_01B0A560(0, s0->scene.transforms[1].r);
    p = s0->scene.poseTask;
    if (p != 0) {
        func_01B0B3B0(p);
        s0->scene.poseTask = 0;
    }
}
