#ifndef FFX_09224_FLIGHT_H
#define FFX_09224_FLIGHT_H

#include "animated_trail.h"
#include "p8_types.h"

typedef struct Flight Flight;
struct Flight {
    ShapePlayer animation;
    P9Vec pos;
    ShapeColor color;
    float scale;
    AnimatedTrail trail;    /* 0x30 */
    P9Vec target, vel;      /* 0x260 */
    void (*cbMove)(Flight *);
    void (*cbHit)(Flight *);
    float speed, trailScale;
    int delay, unk294;
    u16 flags;
};

typedef struct {
    ShapePlayer animation;
    P9Vec pos;
    float velocity[3], rotZ;
    float scale, zOffset;
    int life, colorDuration, colorFrame;
    ShapeColor startColor, endColor;
    int active;
    u16 flags;
    u8 pad52[0xE];
} FlightParticle;

extern P8PppMgr D_01B06078;
extern P8PObj D_01B060C0[];
void func_01B03B80(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
ShapeAnimation **func_01B04110(P8PppMgr *, int);
void func_01B04F48(ShapePlayer *, ShapeAnimation *);
void func_01B05A10(Flight *, float);
P8Task *func_01B03820(P8TaskFn);
void func_01B039E8(P8Task *);

#endif
