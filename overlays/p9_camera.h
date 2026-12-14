#ifndef FFX_P9_CAMERA_H
#define FFX_P9_CAMERA_H

#include "common.h"
#include "p9_motion_types.h"

/* F9 interpolator object (file09206 0x01B09D00.. family). */
typedef struct P9Track {
    P9Vec from;     /* 0x00 */
    P9Vec to;       /* 0x10 */
    float *src;     /* 0x20 key table */
    struct P9Vec *ref; /* 0x24 */
    float *arg;     /* 0x28 five Bernstein weights */
    float pos;      /* 0x2C */
    float step;     /* 0x30 */
    int total;      /* 0x34 */
    int count;      /* 0x38 */
    int type;       /* 0x3C */
} P9Track;

typedef struct P9Ramp {
    float *table;   /* 0x00 key table (type 2) */
    float a;        /* 0x04 start value / table position */
    float b;        /* 0x08 end value / position step */
    float end;      /* 0x0C final value */
    int left;       /* 0x10 ticks left */
    int len;        /* 0x14 ticks total / table length */
    int type;       /* 0x18 */
} P9Ramp;

typedef struct {
    float amplitude1, amplitude0;
    int samples1, samples0;
} P9CameraShake;

/* Each of the three slots holds both MsCameraSetRect vectors (1 then 0).
 * The two vector tracks are followed by the roll and screen depth ramps. */
typedef struct P9Camera {
    union {
        float m[4][4];
        P9Vec row[4];
        u_long128 q[4];
    } transform;
    float unk40, unk44, roll;
    u32 pad4C;
    P9Vec ref1, ref0;         /* 0x50, 0x60 */
    P9Track track[2];         /* 0x70 */
    P9Ramp ramp[2];           /* 0xF0 */
    P9CameraShake shake;      /* 0x128 */
    u32 pad138;
    float screenDepth;        /* 0x13C */
    int active;
    u8 shakeMode, unk145;
    s8 useTransform;
    u8 pad147[9];
} P9Camera;

#endif
