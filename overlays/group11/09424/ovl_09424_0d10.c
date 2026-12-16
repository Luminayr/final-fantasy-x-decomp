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
        D_01B08250.flags &= ~1;
        D_01B08270.flags &= ~4;
        a0->arg.value = 3;
        a0->top->fn = D_01B00A30;
    }
}
