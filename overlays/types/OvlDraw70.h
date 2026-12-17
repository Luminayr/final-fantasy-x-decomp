#ifndef OVERLAYS_TYPES_OVLDRAW70_H
#define OVERLAYS_TYPES_OVLDRAW70_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    int w00;
    void *p04;
    u8 b08;
    u8 b09;
    u8 pad0A[6];
    int w10;
    int w14;
    u8 b18;
    u8 b19;
    u8 b1A;
    u8 b1B;
    u8 b1C;
    u8 b1D;
    u8 b1E;
    u8 b1F;
    u8 pad20[4];
    void *p24;
    void *p28;
    u8 pad2C[0x20];
    u8 b4C;
    u8 b4D;
    u8 pad4E[0x22];
} OvlDraw70;

#endif
