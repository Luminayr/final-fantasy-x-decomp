#include "iopsound.h"

#include "types/Track.h"

extern void func_0051DC(Track *, s32);

void func_005314(void *seq, void *q, Track *trk) {
    s32 v;

    trk->unk133 = *trk->ptr++;
    v = trk->unk128 * trk->unk133;
    v >>= 5;
    trk->unk126 = v;
    func_0051DC(trk, trk->unk126);
}
