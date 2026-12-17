#include "ffx/particle_step.h"
#include "particle_bindings.h"
#include "particle_slot.h"

extern u8 D_01B00000[];
extern T6_PrOps *D_01B006E8[];
extern PartPointers D_01B00740;
extern char D_01B0A648[];
extern char D_01B0A678[];
extern HeapCfg *D_01B0A690[64];
extern HeapCfg *D_01B0A790[64];
extern int D_01B0A890[64];
extern Slot80 D_01B0A990[64];
extern HeapMgr D_01B0C990;
extern Oef2Hdr D_01B0D040;
extern u8 D_01C09430[];

OvlR6Obj *opu_init(int a, void *b, Oef2Hdr *c, void *d, int e, int f, int g);

void func_01B00F20(int a);

#define SHARED_FN func_01B00918
#define SHARED_S1 D_01B0A990
#define SHARED_S2 D_01B0A890
#define SHARED_S3 D_01B0A690
#define SHARED_S4 D_01B0C990
#include "shared/func_01B00878_09065.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

void func_01B00A40(void)
{
}

#define SHARED_FN func_01B00A48
#define SHARED_S1 func_00120108
#define SHARED_S2 D_01B0A648
#include "shared/func_01B005A8_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN func_01B00AF8
#include "shared/func_01B00AA8_09065.inc.c"
#undef SHARED_FN

void func_01B00BF8(void)
{
}

void func_01B00C00(void)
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

#define SHARED_FN func_01B00C68
#define SHARED_S1 D_01B0C990
#define SHARED_S2 D_01B0A890
#define SHARED_S3 func_00120108
#define SHARED_S4 D_01B0A678
#define SHARED_S5 D_01B0A990
#include "shared/func_01B007C0_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

#define SHARED_FN func_01B00E00
#define SHARED_S1 D_01B0C990
#define SHARED_S2 D_01B0A890
#include "shared/func_01B00958_09044.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

void func_01B00EA0(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01B0A790[i] = D_01B0A690[i];
    }
    func_01B00F20(0);
}

void func_01B00EE0(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01B0A690[i] = D_01B0A790[i];
    }
}

void func_01B00F20(int a)
{
    int i;
    int j;

    D_006A3924 = &D_01B0C990;
    for (i = 63; i >= 0; i--) {
        D_01B0A690[i] = 0;
    }
    for (j = 0; j < 64; j++) {
        if (D_01B0A890[j] != 0) {
            D_01B0A890[j] = 0;
            D_006A3924 = &D_01B0C990;
            _pppAllFreePObject(&D_01B0A990[j]);
        }
    }
}

int func_01B00FE0(V6HeapOwner *o)
{
    Slot80 *s;

    if (o->state == 3) {
        s = o->slot;
        if (s != 0) {
            HeapMgr *m = &D_01B0C990;

            D_006A3924 = m;
            _pppAllFreePObject(s);
            D_01B0A890[s->slotIndex] = 0;
            o->slot = 0;
            o->state = 0;
        }
    }
}

void func_01B01058(Oef2Hdr *res)
{
    int i;
    int j;
    void *p;

    for (i = 0; i < res->cnt[8]; i++) {
        p = op_oef2_a_get(res, 8, i);
        if (p != 0) {
            for (j = 0; j < 64; j++) {
                if (D_01B0A690[j] == p) {
                    D_01B0A690[j] = 0;
                }
            }
        }
    }
}

void func_01B01100(OvlR6Obj *o)
{
    HeapMgr *m = &D_01B0C990;

    if (m->res == 0) {
        pppInitEnv(m, 0, o->heapBuffer, o->heapSize);
        if (D_007649A0 != 0) {
            func_00293D48((int)m, 0x8003);
        }
    }
}

void func_01B01168(ScriptWork *work, void *context)
{
    bindPartData(&D_01B00740, work, context);
}

void func_01B01280(void)
{
}

int func_01B01288(void *target)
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

#define SHARED_FN func_01B01308
#define SHARED_S1 D_01C09430
#define SHARED_S2 D_01B0D040
#define SHARED_S3 func_01B00918
#include "shared/func_01B012B8_09065.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

void func_01B013D0(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0C990, func_01B01288, D_01B0A690, D_01B006E8);
}
