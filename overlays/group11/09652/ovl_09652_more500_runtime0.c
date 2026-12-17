#include "ffx/particle_step.h"
#include "particle_bindings.h"
#include "v6_runtime.h"

extern u8 D_01B00000[];
extern PartPointers D_01B00880;
extern char D_01B0A770[];
extern char D_01B0A7A0[];
extern HeapCfg *D_01B0A7B0[64];
extern HeapCfg *D_01B0A8B0[64];
extern int D_01B0A9B0[64];
extern Slot80 D_01B0AAB0[64];
extern HeapMgr D_01B0CAB0;

void func_01B010B0(int a);

#define SHARED_FN func_01B00A58
#define SHARED_S1 D_01B0AAB0
#define SHARED_S2 D_01B0A9B0
#define SHARED_S3 D_01B0A7B0
#define SHARED_S4 D_01B0CAB0
#include "shared/func_01B00878_09065.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

void func_01B00B80(void)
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

void func_01B00BD0(void)
{
}

#define SHARED_FN func_01B00BD8
#define SHARED_S1 func_00120108
#define SHARED_S2 D_01B0A770
#include "shared/func_01B005A8_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN func_01B00C88
#include "shared/func_01B00AA8_09065.inc.c"
#undef SHARED_FN

void func_01B00D88(void)
{
}

void func_01B00D90(void)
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

#define SHARED_FN func_01B00DF8
#define SHARED_S1 D_01B0CAB0
#define SHARED_S2 D_01B0A9B0
#define SHARED_S3 func_00120108
#define SHARED_S4 D_01B0A7A0
#define SHARED_S5 D_01B0AAB0
#include "shared/func_01B007C0_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

#define SHARED_FN func_01B00F90
#define SHARED_S1 D_01B0CAB0
#define SHARED_S2 D_01B0A9B0
#include "shared/func_01B00958_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

void func_01B01030(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01B0A8B0[i] = D_01B0A7B0[i];
    }
    func_01B010B0(0);
}

void func_01B01070(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01B0A7B0[i] = D_01B0A8B0[i];
    }
}

void func_01B010B0(int a)
{
    int i;
    int j;

    D_006A3924 = &D_01B0CAB0;
    for (i = 63; i >= 0; i--) {
        D_01B0A7B0[i] = 0;
    }
    for (j = 0; j < 64; j++) {
        if (D_01B0A9B0[j] != 0) {
            D_01B0A9B0[j] = 0;
            D_006A3924 = &D_01B0CAB0;
            _pppAllFreePObject(&D_01B0AAB0[j]);
        }
    }
}

int func_01B01170(V6HeapOwner *o)
{
    Slot80 *s;

    if (o->state == 3) {
        s = o->slot;
        if (s != 0) {
            HeapMgr *m = &D_01B0CAB0;

            D_006A3924 = m;
            _pppAllFreePObject(s);
            D_01B0A9B0[s->slotIndex] = 0;
            o->slot = 0;
            o->state = 0;
        }
    }
}

void func_01B011E8(Oef2Hdr *res)
{
    int i;
    int j;
    void *p;

    for (i = 0; i < res->cnt[8]; i++) {
        p = op_oef2_a_get(res, 8, i);
        if (p != 0) {
            for (j = 0; j < 64; j++) {
                if (D_01B0A7B0[j] == p) {
                    D_01B0A7B0[j] = 0;
                }
            }
        }
    }
}

void func_01B01290(OvlR6Obj *o)
{
    HeapMgr *m = &D_01B0CAB0;

    if (m->res == 0) {
        pppInitEnv(m, 0, o->heapBuffer, o->heapSize);
        if (D_007649A0 != 0) {
            func_00293D48((int)m, 0x8003);
        }
    }
}

void func_01B012F8(ScriptWork *work, void *context)
{
    bindPartData(&D_01B00880, work, context);
}

void func_01B01410(void)
{
}

int func_01B01418(void *target)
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
