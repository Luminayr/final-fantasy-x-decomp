#include "particle_runtime.h"

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern float D_01B00950;
extern float D_01B00968;
extern float D_01B0096C;
extern void *D_01B009CC;
extern HeapCfg *D_01B009D0;
extern HeapMgr D_01B009D8;
extern float D_01B00F70[4];

extern void func_00294B70(void *, s32, s32);
extern void func_002DD0B0(void *, void *);
extern void func_002DD128(void *);
extern void func_01B038B8(void *, float);
extern void func_002DD080(void *, void *, void *);
extern void func_002DCE38(void *, void *, void *);

s32 func_01B02B18(Slot80 *s0) {
    float f;
    /* DEBT(REG): keep the config in a2 until the part table is loaded. */
    register HeapCfg *cfg __asm__("$6") = D_01B009D0;
    /* DEBT(REG): stage the heap address in v1 alongside the config load. */
    register HeapMgr *heap __asm__("$3") = &D_01B009D8;
    PppPdt **parts = cfg->parts;

    D_006A3924 = heap;
    func_00267658(s0, 0x1000, parts[0], 1);
    s0->pose.angles[0] = 0;
    f = D_01B00968;
    s0->pose.angles[1] = 0;
    s0->pose.angles[2] = 0;
    s0->pose.angles[3] = 1;
    s0->pose.scale[0] = f;
    s0->pose.scale[1] = f;
    s0->pose.scale[2] = f;
    s0->pose.scale[3] = 1.0f;
    func_00294B70(D_01B009CC, 0x40, 0x100);
    return 1;
}
