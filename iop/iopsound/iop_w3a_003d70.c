#include "iopsound.h"

#include "types/Track.h"

extern u32 D_0193A0;

void func_003D70(void *seq, void *q, Track *trk) {
    s32 val;

    val = (s8)*trk->ptr++;
    trk->pan = (val + 64) << 12;
    trk->pan_step = 0;
    trk->pan_cnt = 0;
    if (trk->lfo2_wave == 0) {
        trk->lfo2_unkBC = 0;
    }
    D_0193A0 |= 2;
}
