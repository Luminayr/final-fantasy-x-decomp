#ifndef FFX_P6_RING_H
#define FFX_P6_RING_H

#include "p6_attach.h"

/* A reservation can split at the end of storage. */
typedef struct {
    P6RingNode *ring;
    u16 count;
    u16 lengths[2];
    u16 pad0A;
    u8 *segments[2];
} P6Reservation;

typedef struct {
    P6RingNode ring;
    P6Node *source;
} P6SourceRing;

#endif
