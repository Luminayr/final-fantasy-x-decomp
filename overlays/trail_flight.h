#ifndef FFX_TRAIL_FLIGHT_H
#define FFX_TRAIL_FLIGHT_H

#include "p8_types.h"
#include "seeded_trail.h"

typedef struct {
    P8PObj moving, impact;
    float start[4], end[4];   /* 0x260 */
    float angles[4];
    u8 pad290[0x30];
    SeededTrail trail;        /* 0x2C0 */
    int remaining, duration;
    int target, unk51C;
} TrailFlight;

typedef struct {
    float lastPosition[4];
    TrailFlight items[8];
    SeededTrail trail;        /* 0x2910 */
    P8PObj *source;
    int remaining, mode;
    int count, completed, finished;
} TrailGroup;

typedef struct {
    P8PObj objects[40];
    P8Vec origin;             /* 0x2F80 */
    u8 pad2F90[0x120];
    TrailGroup group;         /* 0x30B0 */
    u8 pad5C30[0xEC00 - 0x5C30];
    float yaw;
} TrailScene;

#endif
