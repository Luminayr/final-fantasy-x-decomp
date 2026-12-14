#ifndef FFX_09440_PATHS_H
#define FFX_09440_PATHS_H

#include "vu0.h"

typedef float Vec[4];
typedef struct {
    Vec control[5];
    Vec endCopy[2];
    u8 pad70[0x20];
    int delay, frames, mode, center;
} PathSpline;

typedef struct PathObject PathObject;
typedef void (*PathUpdate)(PathObject *);

struct PathObject {
    u8 pad00[0x70];
    s16 channels[4];
    u8 pad78[8];
    float matrix[4][4];
    Vec rotation, position, offset;
    u8 padF0[0x14];
    PathUpdate update;
    u8 pad108[8];
    void *attachment;
    u8 pad114[12];
    int countdown;
    u8 pad124[2];
    u8 mode;
    u8 pad127[9];
};

typedef struct {
    PathObject moving, impact;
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
    float value;
    u8 pad04[0xC];
    float value10;
    u8 pad14[0x2C];
} EffectTrack;

typedef struct {
    PathObject objects[10];
    Vec origin;
    u8 padBF0[0x10];
    u8 effect[0x220];
    EffectTrack tracks[3];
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
void func_01B061B0(void *, PathObject *, int, int, int, PathUpdate, float);
void func_01B09A18(EffectTrack *, float, float, int, int);
void func_01B01FF0(PathTask *);

#endif
