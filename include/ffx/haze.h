#ifndef FFX_HAZE_H
#define FFX_HAZE_H

#include "ffx/types.h"

/* Shared by the script and particle haze renderers. The setup pass loads
 * the vector into VU0 after its fourth lane has been reused for flags. */
typedef struct KeHazeArg {
    float pos[4];
    float color[4];
    void *tbl;
    u8 *out;
    void *mtx;
    s32 depth;
    float offset[3];
    s32 flags;
    u64 tex0;
    u64 scissor;
    u64 xyoffset;
    float width;
    float height;
} KeHazeArg;

void func_002830A0(KeHazeArg *a);
int func_002832F0(KeHazeArg *arg);

#endif
