#include "particle_slot.h"

extern T6_PrOps *D_01B00620[];
extern char *D_01B00670[];
extern char D_01B0A538[];
extern char D_01B0A568[];
extern HeapCfg *D_01B0A580[64];
extern HeapCfg *D_01B0A680[64];
extern int D_01B0A780[64];
extern Slot80 D_01B0A880[64];
extern HeapMgr D_01B0C880;
extern Oef2Res D_01B0CF30;
extern u8 D_01B54D10[];

OvlR6Obj *opu_init(int a, void *b, Oef2Res *c, void *d, int e, int f, int g);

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

void func_01B009B8(void)
{
    OvlR6Obj *o = D_0054D5E8[1];
    u16 t0 = *(volatile u32 *)0x10000000;

    if (o->w58 != 0) {
        o->w54 = o->w58;
    } else {
        o->w54 = D_003F3944;
    }
    func_00294CD8(1, 0);
    if (o->w58 == 0) {
        D_003F3944 = o->w54;
    } else if (o->w58 != o->w54) {
        func_00120108(D_01B0A538);
        func_002EA328(1);
    }
    D_00551C98 = *(volatile u32 *)0x10000000 - t0;
}

void func_01B00A68(void)
{
    OvlR6Obj *o = D_0054D5E8[1];
    u16 t0 = *(volatile u32 *)0x10000000;

    if (o->w58 != 0) {
        o->w54 = o->w58;
    } else {
        o->w54 = D_003F3944;
    }
    func_001A9EE0(D_004F3FD0);
    func_001AACA0(D_004F4010);
    func_00294CD8(1, 1);
    func_002AC750(1);
    if (o->w58 == 0) {
        D_003F3944 = o->w54;
    }
    if (D_007649A0 != 0) {
        D_00551CA0 = *(volatile u32 *)0x10000000 - t0;
        if (o->heapBuffer != 0) {
            func_206C3F8(o->w54 - o->w58, o->wB0, 1);
            func_206C3F8(func_00293CD8(o->pA8), o->wAC, 2);
        }
    }
}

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

void func_01B00BD8(V6HeapOwner *o)
{
    HeapCfg *c;
    s16 i;
    int key;

    c = o->u.cfg;
    BindParticleResources(&D_01B0C880, c);
    D_006A3924 = &D_01B0C880;
    key = (o->keyHigh << 16) + o->keyLow;
    for (i = 0; i < 64; i++) {
        if (D_01B0A780[i] == key) {
            goto found;
        }
    }
    for (i = 0; i < 64; i++) {
        if (D_01B0A780[i] == 0) {
            goto alloc;
        }
    }
    func_00120108(D_01B0A568);
    func_002EA328(1);
found:
    D_006A3924 = &D_01B0C880;
    _pppAllFreePObject(&D_01B0A880[i]);
alloc:
    D_006A3924 = &D_01B0C880;
    D_01B0A780[i] = key;
    o->slot = &D_01B0A880[i];
    _pppStartPart(&D_01B0A880[i], 0x1000, o->u.cfg->parts[o->partIndex], 1);
}

int func_01B00D70(V6HeapOwner *o)
{
    Slot80 *s = o->slot;
    HeapCfg *c = o->u.cfg;
    HeapMgr *m = &D_01B0C880;
    int r;

    D_006A3924 = m;
    BindParticleResources(m, c);
    r = _pppRunPart(s, 0x30);
    if (r != 0) {
        D_006A3924 = m;
        D_01B0A780[s->slotIndex] = 0;
        _pppAllFreePObject(s);
    }
    return r;
}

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

void func_01B00FC8(Oef2Res *res)
{
    int i;
    int j;
    void *p;

    for (i = 0; i < res->h50; i++) {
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

void func_01B010D8(char *base, u16 *offs)
{
    char **dst = D_01B00670;

    if (offs[2] != 0) {
        dst[2] = base + (offs[2] + 0xA0);
    }
    if (offs[3] != 0) {
        dst[3] = base + (offs[3] + 0xA0);
    }
    if (offs[4] != 0) {
        dst[4] = base + (offs[4] + 0xA0);
    }
    if (offs[5] != 0) {
        dst[5] = base + (offs[5] + 0xA0);
    }
    if (offs[6] != 0) {
        dst[6] = base + (offs[6] + 0xA0);
    }
    if (offs[7] != 0) {
        dst[7] = base + (offs[7] + 0xA0);
    }
    if (offs[8] != 0) {
        dst[8] = base + (offs[8] + 0xA0);
    }
    if (offs[9] != 0) {
        dst[9] = base + (offs[9] + 0xA0);
    }
    if (offs[10] != 0) {
        dst[10] = base + (offs[10] + 0xA0);
    }
    if (offs[11] != 0) {
        dst[11] = base + (offs[11] + 0xA0);
    }
    if (offs[12] != 0) {
        dst[12] = base + (offs[12] + 0xA0);
    }
    if (offs[13] != 0) {
        dst[13] = base + (offs[13] + 0xA0);
    }
    if (offs[14] != 0) {
        dst[14] = base + (offs[14] + 0xA0);
    }
}

void func_01B011F0(void)
{
}

int func_01B011F8(void *target)
{
    Oef2Res *res = D_00703E20.ovl;
    int i;

    if (res != 0) {
        for (i = 0; i < res->h50; i++) {
            if (op_oef2_a_get(res, 8, i) == target) {
                return i;
            }
        }
    }
    return -1;
}

void func_01B01278(int a)
{
    V6DebugState *hw = &D_2008250;
    void *end = D_01B54D10;
    Oef2Res *h;

    if (D_007649A0 == 0) {
        (&D_00703E20)->ovl = &D_01B0CF30;
    } else if (hw->h40 & 0x10) {
        (&D_00703E20)->ovl = hw->wA8;
    } else {
        (&D_00703E20)->ovl = &D_01B0CF30;
    }
    h = (&D_00703E20)->ovl;
    op_oef2_set2(h);
    func_01B00848(opu_init(1, op_oef2_a_get(h, 1, 0), h, end, 0x200, 0, a));
}

void func_01B01340(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0C880, func_01B011F8, D_01B0A580, D_01B00620);
}
