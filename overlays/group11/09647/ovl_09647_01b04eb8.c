#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad0[0x20];
    float vec20[4];
} VecNode5008;

typedef struct {
    u8 pad0[0x150];
} MtxNode5008;

typedef struct {
    u8 pad0[0x100];
} DrawNode5008;

typedef struct {
    u8 pad0[0x460];
    float f460[10][4];          /* 0x460 */
    u8 pad500[0x978];
    float fE78;                 /* 0xE78 */
    u8 padE7C[0x24];
    VecNode5008 fEA0[10];       /* 0xEA0 (stride 0x30) */
    MtxNode5008 f1080[10];      /* 0x1080 (stride 0x150) */
    DrawNode5008 f1DA0[10];     /* 0x1DA0 (stride 0x100) */
    VecNode5008 f27A0[10];      /* 0x27A0 (stride 0x30) */
    u8 pad2980[0x1BC];
    s32 f2C8C;                  /* 0x2C8C */
    s32 f2C90;                  /* 0x2C90 */
    s32 f2C94;                  /* 0x2C94 */
    float f2C98;                /* 0x2C98 */
    float f2C9C;                /* 0x2C9C */
} Obj5008;

typedef struct {
    void *task;
    Obj5008 *obj;
} TaskCtx5008;

extern s32 g_sym_0040;
extern void *g_sym_0668;
extern void *g_sym_0680;
extern u8 g_sym_0800[];
extern u8 g_sym_0830[];
extern u8 g_sym_0a78[];
extern u8 g_sym_0ab8[];
extern u8 g_sym_0cb0[];
extern s32 g_sym_11e0;
extern u8 g_sym_14c8[];
extern u8 g_sym_7b58[];
extern void *g_sym_7b84;

extern void fn_01b10348(void *);
extern void fn_01b12740(void *);
extern void fn_01b15718(void *);
extern void fn_01b14ea8(void *);
extern void fn_01b14e70(void *);
extern void fn_01b16770(void *);

#define BASE30(s, i)  ((Obj5008 *)((u32)((i) * 0x30) + (u32)(s)))
#define BASE150(s, i) ((Obj5008 *)((u32)((i) * 0x150) + (u32)(s)))
#define BASE100(s, i) ((Obj5008 *)((u32)((i) << 8) + (u32)(s)))

typedef union {
    u8 b[4];
    void *p;
} AliasP5008;

#define SHARED_FN ovl_09647_01b04eb8
#include "shared/ovl_09194_01b05008_09194.inc.c"
#undef SHARED_FN
