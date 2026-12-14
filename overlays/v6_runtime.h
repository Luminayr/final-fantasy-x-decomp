#ifndef FFX_V6_RUNTIME_H
#define FFX_V6_RUNTIME_H

#include "ffx/types.h"

/* A controller looks up its particle slot by a 24-bit key and selects
 * a part from the active configuration at start time. */
typedef struct V6HeapOwner {
    u8 pad00[0x1A];
    u16 keyLow;
    u8 pad1C[2];
    u8 keyHigh;
    u8 pad1F[0x9C];
    u8 state;
    Slot80 *slot;
    u8 padC0[0x10];
    /* DEBT(ORDER): The union keeps the configuration reload after heap setup. */
    union {
        HeapCfg *cfg;
    } u;
    u8 partIndex;
} V6HeapOwner;

typedef struct OvlR6Obj {
    u8 pad00[0x0C];
    void *p0C;
    u8 pad10[0x40];
    void *vt50;
    int w54;
    int w58;
    u8 pad5C[0x44];
    void *heapBuffer;
    int heapSize;
    u8 *pA8;
    int wAC;
    int wB0;
} OvlR6Obj;

typedef struct Oef2Res {
    u8 pad00[0x50];
    u16 h50;
} Oef2Res;

typedef struct V6MirrorState {
    u8 pad0[0x10];
    s8 mirror;
    s8 b11;
} V6MirrorState;

typedef struct V6HandlePool {
    int cur;
    Oef2Res *ovl;
} V6HandlePool;

typedef struct V6DebugState {
    u8 pad00[0x40];
    u16 h40;
    u8 pad42[0x66];
    Oef2Res *wA8;
} V6DebugState;

/* Switching a particle set preserves both allocation lists. */
static inline void V6BindResources(HeapMgr *heap, HeapCfg *config)
{
    heap->res = config->res;
    heap->tbl = config->tbl;
    heap->grp = config->grp;
}

extern HeapMgr *D_006A3924;
void pppInitEnv(HeapMgr *m, HeapCfg *cfg, void *buf, int size);
void _pppAllFreePObject(Slot80 *s);
void _pppStartPart(Slot80 *s, int a, PppPdt *part, int c);
void _pppInitData(HeapCfg *cfg, T6_PrOps *ops);
int _pppRunPart(void *slot, int flags);

extern int D_003F3944;
extern OvlR6Obj *D_0054D5E8[];
extern u16 D_00551C98;
extern u16 D_00551CA0;
extern u8 D_004F3FD0[];
extern u8 D_004F4010[];
extern V6HandlePool D_00703E20;
extern V6MirrorState D_00764990;
extern s8 D_007649A0;
extern V6DebugState D_2008250;

void func_00120108(char *fmt, ...);
void func_001A9EE0(void *a);
void func_001AACA0(void *a);
int func_00293CD8(u8 *p);
void func_00293D48(int a, int b);
void func_00294CD8(int a, int b);
void opu_test_data_read(int a);
void func_002AC750(unsigned short a);
void func_002B22F8(int a, int b);
void op_oef2_set2(Oef2Res *a);
void *op_oef2_a_get(Oef2Res *a, int b, int c);
void func_002EA328(int a) __attribute__((noreturn));
void *func_002EF0D0(void *dst, int val, int size);
void func_206C3B8(int a);
void func_206C3F8(int a, int b, int c);

#endif
