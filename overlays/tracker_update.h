#ifndef FFX_TRACKER_UPDATE_H
#define FFX_TRACKER_UPDATE_H

#include "particle_tracker.h"

typedef void (*TrackerChildVisit)(P6Iter *);
extern void SAMPLE_PARTICLE_POSITION(ParticlePositionQuery *);

static inline void UpdateParticleTracker(P6Iter *visit)
{
    P6Node *node = visit->cur;

    if (node->mark == visit->mark) {
        visit->done = 0;
    } else {
        P6Node *child = node->last;
        while (child != node) {
            TrackerChildVisit update;
            visit->cur = child;
            child = child->prev;
            update = visit->cur->vt->fn[7];
            update(visit);
        }
        visit->cur = node;
        node->mark = visit->mark;
        visit->done = 1;
    }

    if (visit->done & 1) {
        ParticleTracker *tracker = (ParticleTracker *)visit->cur;
        if (tracker->particle != 0) {
            ParticlePositionQuery m;
            m.particle = tracker->particle;
            m.position = tracker->position;
            m.sampleTime = tracker->sampleTime;
            SAMPLE_PARTICLE_POSITION(&m);
            if (m.atEnd != 0) {
                tracker->flags |= 1;
            } else {
                tracker->flags &= ~1;
            }
        }
    }
}

#endif
