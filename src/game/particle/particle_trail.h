#ifndef PARTICLE_TRAIL_H
#define PARTICLE_TRAIL_H

#include "common.h"
#include "ffx/w9.h"
#include "ffx/t6.h"

static inline void particleTrailReset(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleTrail *w = SLOT_WORK(ParticleTrail, base, ctx, 0);

    w->count = 31;
    w->frame = 0;
    w->cur = 0;
    w->time = 0;
}

static inline void particleTrailRecord(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleTrail *w;
    Vec4 *p;
    int n;
    Vec4 v;

    if (D_006A3BC4 == 0) {
        w = SLOT_WORK(ParticleTrail, base, ctx, 0);
        if (base->frameTime == 0) {
            p = w->points;
            func_002DD0B0(&v, &base->position.vector);
            v.w = 1.0f;
            for (n = w->count; n > 0; n--) {
                func_002DD0B0(p, &v);
                p++;
            }
        }
        if (w->cur == 0) {
            w->cur = w->count;
        }
        w->cur--;
        func_00282798(&w->points[w->cur], &base->position.vector);
    }
}

#endif
