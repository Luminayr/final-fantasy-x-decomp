#ifndef FFX_RCEF_OBJ_H
#define FFX_RCEF_OBJ_H

#include "ffx/types.h"

typedef struct RcefPart {
    u8 pad00[0x4C];
    float f4C;
    u8 pad50[0xC];
    int w5C;
    float len[3];
    u8 pad6C[4];
    s16 col[4];
    u8 pad78[8];
} RcefPart; /* DEBT(NAME) */

typedef struct RcefPar {
    u32 flags;
    Ent50Tbl *tbl;
    s32 idx;
    Ent50 *entry;
    RcefPart part;
    void *mtx;
    float *scale;
    float *rgba;
    u8 pad9C[4];
    float sx, sy, sz;
    int wAC;
} RcefPar; /* DEBT(NAME) */

/* Draw request filled here and handed to op1_md_draw by func_001A1AB0.
   DEBT(NAME): guesses. DEBT(TYPE): the field types are chosen by what is stored in them, and they matter for the
   bytes: each pointer type is its own alias class, and the order of the stores follows from those classes. With
   p04 as an int (D_00303550 is declared s32), or with the object's pointers as void *, the order changes. */
typedef struct RcefDrawReq {
    int w00;
    void *p04; /* buffer address (D_00303550) */
    u8 b08;
    u8 pad09[0x17];
    void *p20;
    void *p24;
    void *p28;
    void *p2C;
    u8 pad30[0x40];
} RcefDrawReq;

/* The 0xD0-byte block cleared by func_001A19F0. DEBT(NAME): guesses. */
typedef struct RcefDrawObj {
    u32 flags;
    int *p04;   /* model, as op_oef2_a_get returns it */
    u8 pad08[8];
    RcefDrawReq req;
    float *p80; /* matrix */
    float *p84; /* four colour factors */
    u8 pad88[8];
    float m90[16];
} RcefDrawObj;

/* rcefObjNew allocates one 0x490-byte scene node per scheduled effect. */
typedef struct RcefObj {
    W3Task task;
    u32 flagsBC;
    struct RcefObj *parent;
    struct RcefObj *firstChild;
    struct RcefObj *prevSibling;
    struct RcefObj *nextSibling;
    float pos[4];               /* 0x0D0 */
    float vel[4];
    float acc[4];
    float rot[4];               /* 0x100 */
    float rot_vel[4];
    float rot_acc[4];
    float scale[4];             /* 0x130 */
    float scale_vel[4];
    float scale_acc[4];
    float particleScale[4];     /* 0x160 */
    float rgba[4];
    float rgba_vel[4];
    float rgba_acc[4];
    u8 pad1A0[0x10];
    float localMatrix[16];      /* 0x1B0 */
    float worldMatrix[16];      /* 0x1F0 */
    float parentMatrix[16];     /* 0x230 */
    int character;
    int optPos;
    u8 pad278[8];
    RcefPar particle;           /* 0x280 */
    RcefAnimation animation;    /* 0x330 */
    RcefDrawObj draw;           /* 0x3C0 */
} RcefObj;

typedef struct RcefShake {
    s32 mode;
    float phaseStep;
    s32 duration;
    s32 elapsed;
    s32 amplitude;
    s32 randomRange;
    float phase;
    s32 active;
} RcefShake;

typedef struct RcefBlur {
    s32 mode;
    s32 intensity;
    s32 duration;
    s32 elapsed;
    s32 active;
} RcefBlur;

/* Resident rcef effect-runtime context at 0x00313CB0 (0x240 bytes, see func_0019FC00). */
typedef struct RcefMainCtx {
    s32 state;              /* 0x000 */
    s32 eff_id;             /* 0x004 (D_00313CB4) */
    struct Oef2Hdr *res;              /* 0x008 (D_00313CB8): embedded resource payload + 0x10 */
    u8 *drawBuffer;              /* 0x00C */
    HeapMgr *heap;          /* 0x010 */
    s32 par_count;          /* 0x014 */
    Ent50Tbl **par_tbl;         /* 0x018 */
    W3Sched sched;          /* 0x01C (D_00313CCC, 0x17C bytes) */
    s32 caster;             /* 0x198 (D_00313E48): MsGetEff2Chr(eff_id) */
    s32 target_count;       /* 0x19C (D_00313E4C) */
    s32 targets[22];        /* 0x1A0 (D_00313E50): target character IDs */
    u8 unk1F8;
    u8 pad1F9[7];
    s32 unk200;
    RcefShake shake;        /* 0x204 */
    RcefBlur blur;          /* 0x224 */
    s32 frame;              /* 0x238 */
    s32 unk23C;
} RcefMainCtx;

#endif
