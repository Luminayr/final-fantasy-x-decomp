/* tu_172 0x1a4a38-0x1a4dd8: medium; rcfxSpring (config/tu_map.tsv) */
#define func_001A4B60 _hdr_func_001A4B60
#define func_001A4BD0 _hdr_func_001A4BD0
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/v2.h"
#include "ffx/g2.h"
#include "vu0.h"
#undef func_001A4B60
#undef func_001A4BD0

void *func_001A4A38(void) {
    void *p = _rcAlloc(0x30, D_0056DE30, 0x13);

    func_001A4AA0(p);
    return p;
}

void func_001A4A78(void *p) {
    func_001A4B10(p);
    func_0018FC10(p);
}

void func_001A4BD0(void);
void func_001A4BD8();

/* DEBT(CAST) */
void func_001A4AA0(void *p) {
    (*(s32 *)((u8 *)(p) + (8))) = 0;
    (*(s32 *)((u8 *)(p) + (0))) = 0x30005;
    (*(void (**)(void *))((u8 *)(p) + (4))) = func_001A4A78;
    (*(void (**)(void))((u8 *)(p) + (0x10))) = func_001A4BD0;
    (*(void (**)(void))((u8 *)(p) + (0x14))) = func_001A4BD8;
    (*(s32 *)((u8 *)(p) + (0xC))) = 0;
    (*(s32 *)((u8 *)(p) + (0x18))) = 0;
    (*(s32 *)((u8 *)(p) + (0x1C))) = 0;
    (*(float *)((u8 *)(p) + (0x28))) = 0.8f;
    (*(s32 *)((u8 *)(p) + (0x20))) = 0;
    (*(s32 *)((u8 *)(p) + (0x24))) = 0;
    (*(float *)((u8 *)(p) + (0x2C))) = 0.4f;
}

void func_001A4B10(R2Ptr20 *o) {
    if (o->p20 != 0) {
        func_0018FC10(o->p20);
        o->p20 = 0;
    }
    if (o->p24 != 0) {
        func_0018FC10(o->p24);
        o->p24 = 0;
    }
}

s32 _m2c_func_001A4B60__rcRealloc(s32, s32, s8 *, s32) __asm__("_rcRealloc");
/* DEBT(CAST) */
void func_001A4B60(void *arg0, s32 arg1) {
    (*(s32 *)((u8 *)(arg0) + (0x1C))) = arg1;
    (*(s32 *)((u8 *)(arg0) + (0x20))) = _m2c_func_001A4B60__rcRealloc((*(s32 *)((u8 *)(arg0) + (0x20))), arg1 * 8, D_0056DE30, 0x37);
    (*(s32 *)((u8 *)(arg0) + (0x24))) = _m2c_func_001A4B60__rcRealloc((*(s32 *)((u8 *)(arg0) + (0x24))), arg1 * 4, D_0056DE30, 0x38);
}

void func_001A4BD0(void)
{
}

typedef struct {
    float x, y, z, w;
} SpringVec;

void func_001A4BD8(void *arg0, void *arg1)
{
    u8 *a = (u8 *)arg0;
    u8 *b = (u8 *)arg1;
    SpringVec t0;
    SpringVec t1;
    SpringVec t2;
    s32 *pairs;
    float damp;
    float *rest;
    s32 cnt;
    float k;
    u32 pos;
    u32 force;
    u32 vel;
    s32 guard = 0x100;
    s32 i;

    cnt = *(s32 *)(a + 0x1C);
    pairs = *(s32 **)(a + 0x20);
    rest = *(float **)(a + 0x24);
    k = *(float *)(a + 0x28);
    damp = *(float *)(a + 0x2C);
    force = *(u32 *)(b + 0x24);
    pos = *(u32 *)(b + 0x18);
    vel = *(u32 *)(b + 0x20);

    for (i = 0; i < cnt; i++) {
        s32 i0 = pairs[i * 2] << 4;
        s32 i1 = pairs[i * 2 + 1] << 4;
        float len;
        float min;

        RC_VEC3_SUB(&t0, i1 + pos, i0 + pos);
        len = rcVec3fLength((void *)&t0);
        min = (*(float **)(a + 0x24))[i] / 1000.0f;
        if (len < min) {
            len = min;
        }
        RC_VEC3_SCALE(&t0, &t0, 1.0f / len);
        RC_VEC3_SCALE(&t1, &t0, k * (len - rest[i]));
        RC_VEC3_SUB(&t0, i1 + vel, i0 + vel);
        RC_VEC3_SCALE(&t2, &t0, damp);
        RC_VEC3_ADD(&t1, &t1, &t2);
        RC_VEC3_ADD(i0 + force, i0 + force, &t1);
        RC_VEC3_SUB(i1 + force, i1 + force, &t1);
        if (--guard <= 0) {
            break;
        }
    }
}
