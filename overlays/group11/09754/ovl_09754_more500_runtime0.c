#include "ffx/particle_step.h"
#include "particle_bindings.h"
#include "particle_slot.h"

extern T6_PrOps *D_01B00620[];
extern PartPointers D_01B00670;
extern char D_01B0A538[];
extern char D_01B0A568[];
extern HeapCfg *D_01B0A580[64];
extern HeapCfg *D_01B0A680[64];
extern int D_01B0A780[64];
extern Slot80 D_01B0A880[64];
extern HeapMgr D_01B0C880;
extern Oef2Hdr D_01B0CF30;
extern u8 D_01B54D10[];

OvlR6Obj *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);

void func_01B00E90(int a);

void func_01B00848(OvlR6Obj *o);

void func_01B00960(void)
{
    V6MirrorState *d = &D_00764990;

    D_0054D5E8[1] = 0;
    d->b11 = 0;
    if (d->mirror != 0) {
        func_206C3B8(1);
        func_206C3B8(2);
        func_206C3B8(0x8003);
    }
}

void func_01B009B0(void)
{
}

#define SHARED_FN func_01B009B8
#define SHARED_S1 func_00120108
#define SHARED_S2 D_01B0A538
#include "shared/func_01B005A8_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN func_01B00A68
#include "shared/func_01B00AA8_09065.inc.c"
#undef SHARED_FN

void func_01B00B68(void)
{
}

void func_01B00B70(void)
{
    OvlR6Obj *o = D_0054D5E8[1];

    (void)*(volatile u32 *)0x10000000;
    if (o != 0) {
        if (o->w58 == 0) {
            o->w54 = D_003F3944;
        }
        func_00294CD8(1, 2);
        if (o->w58 == 0) {
            D_003F3944 = o->w54;
        }
    }
}

#define SHARED_FN func_01B00BD8
#define SHARED_S1 D_01B0C880
#define SHARED_S2 D_01B0A780
#define SHARED_S3 func_00120108
#define SHARED_S4 D_01B0A568
#define SHARED_S5 D_01B0A880
#include "shared/func_01B007C0_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

#define SHARED_FN func_01B00D70
#define SHARED_S1 D_01B0C880
#define SHARED_S2 D_01B0A780
#include "shared/func_01B00958_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

void func_01B00E10(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01B0A680[i] = D_01B0A580[i];
    }
    func_01B00E90(0);
}

void func_01B00E50(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01B0A580[i] = D_01B0A680[i];
    }
}

void func_01B00E90(int a)
{
    int i;
    int j;

    D_006A3924 = &D_01B0C880;
    for (i = 63; i >= 0; i--) {
        D_01B0A580[i] = 0;
    }
    for (j = 0; j < 64; j++) {
        if (D_01B0A780[j] != 0) {
            D_01B0A780[j] = 0;
            D_006A3924 = &D_01B0C880;
            _pppAllFreePObject(&D_01B0A880[j]);
        }
    }
}

int func_01B00F50(V6HeapOwner *o)
{
    Slot80 *s;

    if (o->state == 3) {
        s = o->slot;
        if (s != 0) {
            HeapMgr *m = &D_01B0C880;

            D_006A3924 = m;
            _pppAllFreePObject(s);
            D_01B0A780[s->slotIndex] = 0;
            o->slot = 0;
            o->state = 0;
        }
    }
}

void func_01B00FC8(Oef2Hdr *res)
{
    int i;
    int j;
    void *p;

    for (i = 0; i < res->cnt[8]; i++) {
        p = op_oef2_a_get(res, 8, i);
        if (p != 0) {
            for (j = 0; j < 64; j++) {
                if (D_01B0A580[j] == p) {
                    D_01B0A580[j] = 0;
                }
            }
        }
    }
}

void func_01B01070(OvlR6Obj *o)
{
    HeapMgr *m = &D_01B0C880;

    if (m->res == 0) {
        pppInitEnv(m, 0, o->heapBuffer, o->heapSize);
        if (D_007649A0 != 0) {
            func_00293D48((int)m, 0x8003);
        }
    }
}

void func_01B010D8(ScriptWork *work, void *context)
{
    bindPartData(&D_01B00670, work, context);
}

void func_01B011F0(void)
{
}

int func_01B011F8(void *target)
{
    Oef2Hdr *res = D_00703E20.ovl;
    int i;

    if (res != 0) {
        for (i = 0; i < res->cnt[8]; i++) {
            if (op_oef2_a_get(res, 8, i) == target) {
                return i;
            }
        }
    }
    return -1;
}

#define SHARED_FN func_01B01278
#define SHARED_S1 D_01B54D10
#define SHARED_S2 D_01B0CF30
#define SHARED_S3 func_01B00848
#include "shared/func_01B012B8_09065.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

void func_01B01340(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0C880, func_01B011F8, D_01B0A580, D_01B00620);
}
