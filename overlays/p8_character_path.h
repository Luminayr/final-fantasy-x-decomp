#ifndef FFX_P8_CHARACTER_PATH_H
#define FFX_P8_CHARACTER_PATH_H

#include "p8_types.h"

typedef __typeof__(((P8Vec *)0)->v) P8Point;
typedef struct P8CharacterPath P8CharacterPath;

/* Control points are offsets from the starting position. The final
 * frame uses the absolute destination and fires onArrival once. */
struct P8CharacterPath {
    u8 pad00[0x14];
    s32 mode;
    u8 pad18[8];
    P8Point origin, destination;
    P8Point control[5];
    void (*onStep)(P8CharacterPath *);
    void (*onArrival)(P8CharacterPath *);
    float progress, increment;
    int characterId;
    s32 remaining, delay;
    u8 padAC[4];
    u16 flags;
    u8 padB2[0xE];
};

#endif
