#ifndef FFX_PARTICLE_RUNTIME_H
#define FFX_PARTICLE_RUNTIME_H

#include "ffx/types.h"

/* Switching a particle set preserves both allocation lists. */
static inline void BindParticleResources(HeapMgr *heap, HeapCfg *config)
{
    heap->res = config->res;
    heap->tbl = config->tbl;
    heap->grp = config->grp;
}

extern HeapMgr *D_006A3924;

static inline void SelectParticleHeap(HeapMgr *heap)
{
    HeapMgr **active = &D_006A3924;
    *active = heap;
}

/* The colour channels use 4.12 fixed point. Fades test the signed
 * result so that a step past zero also ends the effect. */
static inline s16 FadeParticleAlpha(Slot80 *slot, int step)
{
    *(s16 *)&slot->scale[3] -= step;
    return (s16)slot->scale[3];
}

void pppInitEnv(HeapMgr *m, HeapCfg *cfg, void *buf, int size);
void _pppAllFreePObject(Slot80 *s);
void _pppStartPart(Slot80 *s, int a, PppPdt *part, int c);
void _pppInitData(HeapCfg *cfg, T6_PrOps *ops);
int _pppRunPart(void *slot, int flags);

void pppSetMatrix(void *part);

/* Some overlay symbol tables still use the address names for
 * _pppStartPart, _pppInitData and pppInitEnv respectively. */
void func_00267658(Slot80 *slot, int mode, PppPdt *part, int flags);
void func_002678E0(HeapCfg *cfg, T6_PrOps *ops);
void func_00267A68(HeapMgr *heap, HeapCfg *cfg, void *base, int size);

#endif
