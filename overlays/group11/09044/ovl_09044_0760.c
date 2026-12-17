#include "ffx/particle_step.h"
#include "v6_runtime.h"

extern char D_01B09B98[];
extern int D_01B09DB0[64];
extern Slot80 D_01B09EB0[64];
extern HeapMgr D_01B0BEB0;

extern int func_002EF240(char *fmt, ...);

void func_01B00760(void)
{
    OvlR6Obj *o = D_0054D5E8[1];

    (void)*(volatile u32 *)0x10000000;
    if (o->w58 == 0) {
        o->w54 = D_003F3944;
    }
    func_00294CD8(1, 2);
    if (o->w58 == 0) {
        D_003F3944 = o->w54;
    }
}

void func_01B007C0(V6HeapOwner *o)
{
    HeapCfg *c;
    s16 i;
    int key;

    c = o->u.cfg;
    BindParticleResources(&D_01B0BEB0, c);
    D_006A3924 = &D_01B0BEB0;
    key = (o->keyHigh << 16) + o->keyLow;
    for (i = 0; i < 64; i++) {
        if (D_01B09DB0[i] == key) {
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    for (i = 0; i < 64; i++) {
        if (D_01B09DB0[i] == 0) {
            goto alloc; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    func_002EF240(D_01B09B98);
    func_002EA328(1);
found:
    D_006A3924 = &D_01B0BEB0;
    _pppAllFreePObject(&D_01B09EB0[i]);
alloc:
    D_006A3924 = &D_01B0BEB0;
    D_01B09DB0[i] = key;
    o->slot = &D_01B09EB0[i];
    _pppStartPart(&D_01B09EB0[i], 0x1000, o->u.cfg->parts[o->partIndex], 1);
}

int func_01B00958(V6HeapOwner *o)
{
    Slot80 *s = o->slot;
    HeapCfg *c = o->u.cfg;
    HeapMgr *m = &D_01B0BEB0;
    int r;

    D_006A3924 = m;
    BindParticleResources(m, c);
    r = _pppRunPart(s, PARTICLE_STEP_CALLBACKS);
    if (r != 0) {
        D_006A3924 = m;
        D_01B09DB0[s->slotIndex] = 0;
        _pppAllFreePObject(s);
    }
    return r;
}
