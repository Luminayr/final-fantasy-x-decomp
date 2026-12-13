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

void func_001A4AA0(void *p) {
    RcfxSpring *o = p;

    o->w08 = 0;
    o->id = 0x30005;
    o->dtor = func_001A4A78;
    o->fn10 = func_001A4BD0;
    o->fn14 = func_001A4BD8;
    o->w0C = 0;
    o->w18 = 0;
    o->count = 0;
    o->k = 0.8f;
    o->pairs = 0;
    o->rest = 0;
    o->damp = 0.4f;
}

void func_001A4B10(RcfxSpring *o) {
    if (o->pairs != 0) {
        func_0018FC10(o->pairs);
        o->pairs = 0;
    }
    if (o->rest != 0) {
        func_0018FC10(o->rest);
        o->rest = 0;
    }
}

void func_001A4B60(RcfxSpring *o, s32 n) {
    o->count = n;
    o->pairs = _rcRealloc(o->pairs, n * 8, D_0056DE30, 0x37);
    o->rest = _rcRealloc(o->rest, n * 4, D_0056DE30, 0x38);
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
