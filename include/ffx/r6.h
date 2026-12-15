#ifndef FFX_R6_H
#define FFX_R6_H

#include "common.h"
#include "ffx/types.h"

extern char D_005737F0[];   /* "%s" */
extern char D_005737F8[];   /* build date string */

/* Source/destination pair copied by the 0x27BC40 family. DEBT(NAME): guessed */
typedef struct R6Src {
    u32 triggerTime;
    u32 resIdx;
    float f8;
    float fC;
    float f10;
    float f14;
    float f18;
    float f1C;
    union {
        u16 drawId;
        u8 drawIdByte;
    } u20;
    u8 flags22;
    u8 b23;
    u8 b24;
    u8 b25;
    u8 b26;
    u8 pad27;
} R6Src;

typedef struct R6Dst {
    R6Src *src;
    float f4;
    float f8;
    float fC;
    float f10;
    float f14;
    float f18;
} R6Dst;

extern char D_00574D48[];
extern char D_00574D68[];
extern char D_00574CA8[];
extern char D_005753B0[];
extern u8 D_00704012;
extern OpusPool *D_0054D5E8[];
ScriptSub *opus_no_get(void *obj300, ScriptSub *sub, s16 id);

/* DEBT(CAST): direct indexing swaps the EE address registers in the removal loops. */
static inline ScriptSub *opusSlotAt(OpusPool *pool, int index)
{
    return (ScriptSub *)((u8 *)pool->slots.subs + (index << 8));
}


/* The slot retains the key whose delta is subtracted at teardown. */
typedef struct T6_VKeyF { int key; u8 pad4[0xC]; float d[3]; } T6_VKeyF;
typedef struct T6_VKeyI { int key; u8 pad4[0xC]; int d[3]; } T6_VKeyI;

typedef struct R6Fvec {
    float x, y, z;
    u8 padC[4];
    T6_VKeyF *key;
} R6Fvec;

typedef struct R6Wvec {
    int x, y, z;
    u8 padC[4];
    T6_VKeyI *key;
} R6Wvec;

typedef struct ConeForce {
    float direction[4];
    float radius;
    u8 pad14[4];
    float minDot;
    float strength;
} ConeForce;

/* Unbound script references share one address. Channel updates write
 * here for dst == -1, while other callbacks compare the address itself.
 * Only the views used by these callbacks are described. */
typedef union ParticleScratch {
    ConeForce cone;
    float vector[4];
    int signedVector[4];
    u32 words[4];
    u16 halves[4];
    u8 bytes[4];
    char raw[4];
} ParticleScratch;

extern ParticleScratch D_006EA450;

void func_00297210(OpusPool *obj, struct Oef2Hdr *a);
void func_002973B8(OpusPool *obj, int a);
void func_0027F2E8(ParticleFrameCursor *dst, ShapeAnimation **p);

typedef struct R6Wkw0w1C {
    int w0;
    u8 pad4[0x18];
    int w1C;
} R6Wkw0w1C;




extern char D_005735F8[];   /* "rect_iscroll" */
extern char D_00573670[];   /* "rect_abscroll" */
extern s16 D_0069BEE0[4];
extern s16 D_0069BEE8[4];

/* Script messages (DEBT(NAME): guessed from field use) */
typedef struct R6FMsg {
    int id;
    float f4;
} R6FMsg;

typedef struct R6FMsg2 {
    int id;
    float f4;
    float f8;
} R6FMsg2;



typedef struct R6TypedObj {
    u8 type;
} R6TypedObj;

typedef struct R6HeapRef1 {
    u8 pad0[0xC];
    void *pC;
} R6HeapRef1;

typedef struct R6HeapRef2 {
    u8 pad0[4];
    void *p4;
} R6HeapRef2;

typedef struct R6Dump {     /* record printed by func_00256EB8. DEBT(NAME): guessed */
    u16 h0;
    u8 pad2[2];
    u16 h4;
    u8 pad6[2];
    u16 h8;
    u8 padA[2];
    u16 hC;
    u8 padE[2];
    u16 h10;
    u16 h12;
    u8 b14;
    u8 b15;
    u8 b16;
} R6Dump;
extern char D_00573900[];

typedef struct R6Ptr0 { void *p0; } R6Ptr0;


void func_002607D8(int a, int b);

typedef struct R6Ent8 { int w0; int w4; } R6Ent8;
extern R6Ent8 D_006EA550[32];

typedef struct Oef2SoundCue { u8 pad0[8]; SepHeader *sep; SqsBankHdr *bank; } Oef2SoundCue;

extern u8 D_006A3A70[];



extern char D_00574D08[];
extern char D_00573F98[];
extern char D_00573FA8[];
extern char D_005741D0[];
void op_mdc_mem_transfer_cue_free_all(void);

typedef struct R6Link { struct R6Link *next; } R6Link;

typedef struct R6Blk {      /* DEBT(NAME): heap block header printed by pppDumpHeap */
    struct R6Blk *next;
    int w4;
    int w8;
} R6Blk;
typedef struct R6BlkHead { u8 pad0[4]; R6Blk *first; } R6BlkHead;

typedef struct R6Mtx40 {    /* work area with a matrix at +0x10 and a vector at +0x40 */
    u8 pad0[0x10];
    u8 m[0x30];
    float f40;
    float f44;
    float f48;
} R6Mtx40;

void func_206C440(int a, int b);

typedef struct R6Vec3 { float x; float y; float z; } R6Vec3;


extern R6Vec3 D_0054B7C0;
void func_0029D9C0(ScriptThread *th, ScriptSub *sub, u16 *target);

#endif
