#ifndef FFX_TRAIL_EFFECT_H
#define FFX_TRAIL_EFFECT_H

#include "trail_ring.h"
#include "ffx/op_timed.h"

/* Only the world matrix is used here. The tip is its translation row. */
typedef struct {
    u8 pad00[0xA0];
    float world[4][4];
} TrailTransform;

typedef struct TrailEffect {
    void *vtbl;
    struct TrailEffect *prev, *next, *tail, *head, *parent;
    u16 child_count;
    u8 flag_1a, flag_1b;
    u8 pad1C[0x904];
    void *root;
    TrailRing *trail;
    TrailTransform *tip;
    void *f92C, *f930;
    float stripOpacity;
    float gapOpacity;
    u8 f93C, f93D;
    u16 pad93E;
    s32 gradedCallbackId;
    s32 stripCallbackId;
    u32 projected;
    u32 center, edge;
} TrailEffect;

static inline void *trailWorldMatrix(TrailEffect *effect)
{
    TrailTransform *root = effect->root;
    return root->world;
}

/* Binary prefix of OmdH, through vna. An OMD's pa, va and na fields
 * are byte offsets from the beginning of its backing storage. */
typedef struct {
    s32 flag, pa, va, na;
    s16 pc, vc, nc;
    union {
        struct {
            u8 alpha, alphafix;
        } b;
        u16 material;
    } blend;
    s16 reserved[2];
    s32 vna;
} TrailHeader;
/* OmdPrimH and OmdG4 layouts used by the resident model renderer. */
typedef struct {
    s8 flag, ptype;
    s16 pc;
    u8 tno, timposx, res[2];
    unsigned long tex0;
} TrailPrim;
typedef struct {
    u32 colors[4];
    u16 indices[4];
} TrailQuad;
typedef struct {
    u32 flags, context;
    u8 material;
    u8 reserved9[3];
    u32 zeroC;
    unsigned long offset;
    u32 color, zero1C;
    void *projection[4], *light;
    void *packet;
    void *vertices;
    void *normals;
    u32 zero40;
    void *override;
    u8 reserved48[0x28];
} TrailDraw;

#endif
