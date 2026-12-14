#ifndef FFX_09440_PATHS_H
#define FFX_09440_PATHS_H

#include "vu0.h"
#include "p8_types.h"

typedef float Vec[4];
typedef struct {
    Vec control[5];
    Vec endCopy[2];
    u8 pad70[0x20];
    int delay, frames, mode, center;
} PathSpline;

typedef struct {
    P8PObj moving, impact;
    u8 sprite[0x210];
    u8 color[4];
    u8 pad474[12];
    float scale;
    u8 pad484[4];
    int intensity, pad48c;
    Vec startCopy;
    PathSpline spline;
} CurvedPath;

typedef struct {
    P8PObj objects[10];
    Vec origin;
    u8 padBF0[0x10];
    u8 effect[0x220];
    P8EffectTrack tracks[3];
    u8 padEE0[0x60];
    u8 attachment[0x40];
    CurvedPath paths[4];
    float angle;
    int characterKey;
    int ready;
} EffectWork;

typedef union { Vec f; u32 w[4]; } ScratchVector;

typedef struct { ScratchVector point, offset, rotation; } PathFrame;

typedef struct {
    u8 pad00[0x14];
    CurvedPath *work;
} PathTask;

extern EffectWork *D_01B0A2C0;
extern P8PppMgr D_01B0A1F8;
void func_01B061B0(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
void func_01B09A18(P8EffectTrack *, float, float, int, int);
void func_01B01FF0(PathTask *);

#endif
