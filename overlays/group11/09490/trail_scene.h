#ifndef FFX_09490_SCENE_H
#define FFX_09490_SCENE_H

#include "trail_flight.h"

/* DEBT(ORDER): keep the source address live until the paired store. */
#define TRAIL_SQ_A3(dst, src) __asm__ volatile("sq $7, 0(%0)" : : "r"(dst), "r"(src) : "memory")

typedef struct {
    u8 pad00[0x2C];
    int mode;
    u8 pad30[0x26];
    u8 finished;
} TrailCommand;

extern TrailScene *D_01B0B398;
extern P8PppMgr D_01B0B2D0;

P8Task *func_01B07000(P8TaskFn);
void func_01B07080(P8Task *);
void func_01B071C8(P8Task *);
P8PObj *func_01B07360(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
int func_01B07828(P8PppMgr *, P8PObj *);

#endif
