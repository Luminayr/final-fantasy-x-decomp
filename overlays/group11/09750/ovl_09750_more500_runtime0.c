#include "ffx/particle_step.h"
#include "particle_bindings.h"
#include "v6_runtime.h"

extern u8 D_01B00000[];
extern PartPointers D_01B00650;
extern char D_01B0A538[];
extern char D_01B0A568[];
extern HeapCfg *D_01B0A580[64];
extern HeapCfg *D_01B0A680[64];
extern int D_01B0A780[64];
extern Slot80 D_01B0A880[64];
extern HeapMgr D_01B0C880;

void func_01B00E80(int a);

#define SHARED_FN func_01B00828
#define SHARED_S1 D_01B0A880
#define SHARED_S2 D_01B0A780
#define SHARED_S3 D_01B0A580
#define SHARED_S4 D_01B0C880
#include "shared/func_01B00878_09065.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

void func_01B00950(void)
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

void func_01B009A0(void)
{
}

#define SHARED_FN func_01B009A8
#define SHARED_S1 func_00120108
#define SHARED_S2 D_01B0A538
#include "shared/func_01B005A8_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN func_01B00A58
#include "shared/func_01B00AA8_09065.inc.c"
#undef SHARED_FN

void func_01B00B58(void)
{
}

void func_01B00B60(void)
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

#define SHARED_FN func_01B00BC8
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

#define SHARED_FN func_01B00D60
#define SHARED_S1 D_01B0C880
#define SHARED_S2 D_01B0A780
#include "shared/func_01B00958_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

void func_01B00E00(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01B0A680[i] = D_01B0A580[i];
    }
    func_01B00E80(0);
}

void func_01B00E40(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01B0A580[i] = D_01B0A680[i];
    }
}

void func_01B00E80(int a)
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

int func_01B00F40(V6HeapOwner *o)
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

void func_01B00FB8(Oef2Hdr *res)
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

void func_01B01060(OvlR6Obj *o)
{
    HeapMgr *m = &D_01B0C880;

    if (m->res == 0) {
        pppInitEnv(m, 0, o->heapBuffer, o->heapSize);
        if (D_007649A0 != 0) {
            func_00293D48((int)m, 0x8003);
        }
    }
}

void func_01B010C8(ScriptWork *work, void *context)
{
    bindPartData(&D_01B00650, work, context);
}

void func_01B011E0(void)
{
}

int func_01B011E8(void *target)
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
