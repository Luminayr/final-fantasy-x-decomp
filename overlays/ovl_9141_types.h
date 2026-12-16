#ifndef OVL_9141_TYPES_H
#define OVL_9141_TYPES_H

#include "common.h"

typedef struct {
    u8 pad00[0x2D0];
    float f2D0;         /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9141Eff1668;

typedef struct {
    void *p00;          /* 0x00 */
    Ovl9141Eff1668 *eff; /* 0x04 */
} Ovl9141Msg1668;

typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} Ovl9141ObjC30;

typedef struct {
    void *p0;
    void *p1;
    float f2;
    float f3;
} Ovl9141Msg60E8;

#endif /* OVL_9141_TYPES_H */
