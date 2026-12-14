#include "p8_motion.h"
#include "blur_track.h"
#include "particle_shake.h"
#include "p8_types.h"
#include "common.h"

extern P8Motion D_01B06358;
extern P8Motion D_01B06378;
extern u8 D_01B08300[];
extern u8 *D_01B08804;
extern BlurTrack D_01B08250;
extern ParticleShake D_01B08270;
extern void D_01B00A30(P8Task *);

extern int func_01B03268(P8Motion *);
extern s32 func_01B041C8(void *, void *);

void ovl_09424_0d10(P8Task *a0)
{
    s32 s0 = func_01B03268(&D_01B06358);
    s32 s1 = func_01B03268(&D_01B06378);

    if (func_01B041C8(D_01B08300, D_01B08804) == 1 && s0 == 1 && s1 == 1) {
        BlurTrack *o1 = &D_01B08250;
        ParticleShake *o2 = &D_01B08270;
        s32 c3 = 3;
        P8Task *p08;
        /* DEBT(REG): Pass the replacement task callback through a0. */
        register P8TaskFn p0a30 __asm__("$4");
        u16 t1 = o1->flags;
        /* DEBT(REG): Retain the shake flags in v0 until the timer is released. */
        register u16 t2 __asm__("$2") = o2->flags;
        p0a30 = D_01B00A30;
        p08 = a0->top;
        *(volatile u16 *)&o1->flags = t1 & ~1;
        *(volatile u16 *)&o2->flags = t2 & ~4;
        *(volatile s32 *)&a0->arg.value = c3;
        *(volatile P8TaskFn *)&p08->fn = p0a30;
    }
}
