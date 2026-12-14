#ifndef FFX_R1_H
#define FFX_R1_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* ---- worker r1: chunks c_141FF0 .. c_17A110 ---- */

/* thread context slot of the c_170BC4 scheduler, size 0x1310 */
typedef struct Ctx171 {
    u8 pad0[0xB0];
    u_long128 entry; /* 0 = slot free */
} Ctx171;

void func_00105320(Chr *c);
void func_00104FC0(int v);
void ChN_ReadSystemMGRP(int a, int b);
int func_00104F88(int v);

/* DEBT(TYPE): the originals pass the full int to these narrow-parameter setters (no sign/zero extension at the call),
   so the callers see them unprototyped. */
void func_00118A50();
void func_00118A60();
void func_00118A70();
void func_001163B8();
void Sg_SetMovieGomiAvoid();
void func_0011BD80();
void Sg_SetMapAlphaFast();

extern s32 D_0058E3F8;
extern u8 D_0058F918;
extern u8 D_0058F919;
void func_0010A220(Chr *c);
int func_001AC128(int v);
int Ch_CheckHandle(Chr *chr);
void Ch_Dispose(int v);

#ifdef FFX_Q2_H
/* table indices clamped to the table size */
static inline int Ent1CIdx(int i)
{
    if (i >= 0) {
        if (i >= 0x80) {
            return 0x7F;
        }
        return i;
    }
    return 0;
}

static inline int Ent24Idx(int i)
{
    if (i >= 0) {
        if (i >= 8) {
            return 7;
        }
        return i;
    }
    return 0;
}

#define ENT1C(i) (&IsAtelTextureLoaded[Ent1CIdx(i)])
#define ENT24(i) (&D_0058F7F8[Ent24Idx(i)])
void func_0014D078(Rec14CE48 *r, u8 *p);
#endif /* FFX_Q2_H */

extern AtelOperation D_0030B9C0[];

/* DEBT(CAST)/DEBT(NAME): bit view of the flag word at +0 of the block behind D_0058E3D8 (Sys3D8.flags is a plain u32) */
typedef union SysFlagsR1 {
    u32 w;
    s32 i; /* signed view: masks like ~0x40 are then a single addiu */
    struct {
        unsigned b0 : 1; unsigned b1 : 1; unsigned b2 : 1; unsigned b3 : 1;
        unsigned b4 : 1; unsigned b5 : 1; unsigned b6 : 1; unsigned rest : 25;
    } b;
} SysFlagsR1;

struct SysR1;
typedef struct SysR1 {
    SysFlagsR1 flags;
    u8 pad4[4];
    u8 b8;
    u8 pad9;
    u16 hA;
    u8 padC[2];
    u16 hE;
    u16 h10;
    u8 pad12[2];
    u16 h14;
    u16 h16;
    u16 h18;
    u8 pad1A[0x4C - 0x1A];
    void (*f4C)(struct SysR1 *);
    void (*f50)(struct SysR1 *);
    u8 pad54[0x1F4 - 0x54];
    int w1F4;
} SysR1;
#define SYS() ((SysR1 *)D_0058E3D8) /* DEBT(CAST): see SysR1 */

void pppFpSetStickChr(int v, Chr *c, int b);
void pppFpSetStickPos(int v, float *vec);
void func_00102288(Chr *dst, Chr *src);
void func_00138C08(void);
void *func_00265F18(void);
extern char D_0056AD50[];
extern s32 D_0058E42C;

extern int D_0058E3E0;
void func_0013A940();
void AtelUpdateWindowStatus(void);
void func_0014E800(void);
void func_0013AC00(void);

int func_00171680(int a, int b, int c, int d);

extern s32 D_0058F924;
extern s32 D_0058F928;
extern s32 D_0058F92C;

/* DEBT(NAME): script I/O work fields inferred from func_0015FC20. */
typedef struct ScriptIoWork {
    u8 pad0[0xF7120];
    int source;
    u8 pad24[0x14];
    int handle;
    u8 pad3C[0x24];
    int buffer;
} ScriptIoWork;

/* Word view of SaTaskGroup. The first three words hold the slot callbacks. */
typedef struct SlotTaskContext {
    s32 enter;
    s32 leave;
    s32 call;
    s32 stack;
    s32 work;
    s32 work2;
    s32 n;
    s32 count;
    s32 group;
    s32 owned;
} SlotTaskContext;

extern SlotTaskContext *D_00597E38[8];

#endif
