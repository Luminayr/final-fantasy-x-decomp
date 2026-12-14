#include "particle_slot.h"

extern u8 D_01B00000[];
extern T6_PrOps *D_01B006E8[];
extern char *D_01B00740[];
extern char D_01B0A648[];
extern char D_01B0A678[];
extern HeapCfg *D_01B0A690[64];
extern HeapCfg *D_01B0A790[64];
extern int D_01B0A890[64];
extern Slot80 D_01B0A990[64];
extern HeapMgr D_01B0C990;
extern Oef2Res D_01B0D040;
extern u8 D_01C09430[];

OvlR6Obj *opu_init(int a, void *b, Oef2Res *c, void *d, int e, int f, int g);

void func_01B00F20(int a);

void func_01B00918(OvlR6Obj *o)
{
    Slot80 *s;
    int i;

    func_002B22F8(0x3400, 0x800);
    if (D_007649A0 != 0) {
        V6DebugState *hw = &D_2008250;

        if (hw->h40 & 0x10) {
            s16 saved = hw->h40;

            hw->h40 = 0x10;
            opu_test_data_read(1);
            hw->h40 = saved;
        }
    }
    o->vt50 = D_01B00000;
    s = D_01B0A990;
    for (i = 0; i < 64; i++) {
        func_002EF0D0(s, 0, sizeof(Slot80));
        s->slotIndex = i;
        s++;
        D_01B0A890[i] = 0;
    }
    for (i = 63; i >= 0; i--) {
        D_01B0A690[i] = 0;
    }
    func_002EF0D0(&D_01B0C990, 0, sizeof(HeapMgr));
    o->p0C = (char *)o + 0x21200;
}

void func_01B00A40(void)
{
}

void func_01B00A48(void)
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
        func_00120108(D_01B0A648);
        func_002EA328(1);
    }
    D_00551C98 = *(volatile u32 *)0x10000000 - t0;
}

void func_01B00AF8(void)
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

void func_01B00C68(V6HeapOwner *o)
{
    HeapCfg *c;
    s16 i;
    int key;

    c = o->u.cfg;
    BindParticleResources(&D_01B0C990, c);
    D_006A3924 = &D_01B0C990;
    key = (o->keyHigh << 16) + o->keyLow;
    for (i = 0; i < 64; i++) {
        if (D_01B0A890[i] == key) {
            goto found;
        }
    }
    for (i = 0; i < 64; i++) {
        if (D_01B0A890[i] == 0) {
            goto alloc;
        }
    }
    func_00120108(D_01B0A678);
    func_002EA328(1);
found:
    D_006A3924 = &D_01B0C990;
    _pppAllFreePObject(&D_01B0A990[i]);
alloc:
    D_006A3924 = &D_01B0C990;
    D_01B0A890[i] = key;
    o->slot = &D_01B0A990[i];
    _pppStartPart(&D_01B0A990[i], 0x1000, o->u.cfg->parts[o->partIndex], 1);
}

int func_01B00E00(V6HeapOwner *o)
{
    Slot80 *s = o->slot;
    HeapCfg *c = o->u.cfg;
    HeapMgr *m = &D_01B0C990;
    int r;

    D_006A3924 = m;
    BindParticleResources(m, c);
    r = _pppRunPart(s, 0x30);
    if (r != 0) {
        D_006A3924 = m;
        D_01B0A890[s->slotIndex] = 0;
        _pppAllFreePObject(s);
    }
    return r;
}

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

void func_01B01058(Oef2Res *res)
{
    int i;
    int j;
    void *p;

    for (i = 0; i < res->h50; i++) {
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

void func_01B01168(char *base, u16 *offs)
{
    char **dst = D_01B00740;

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

void func_01B01280(void)
{
}

int func_01B01288(void *target)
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

void func_01B01308(int a)
{
    V6DebugState *hw = &D_2008250;
    void *end = D_01C09430;
    Oef2Res *h;

    if (D_007649A0 == 0) {
        (&D_00703E20)->ovl = &D_01B0D040;
    } else if (hw->h40 & 0x10) {
        (&D_00703E20)->ovl = hw->wA8;
    } else {
        (&D_00703E20)->ovl = &D_01B0D040;
    }
    h = (&D_00703E20)->ovl;
    op_oef2_set2(h);
    func_01B00918(opu_init(1, op_oef2_a_get(h, 1, 0), h, end, 0x200, 0, a));
}

void func_01B013D0(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0C990, func_01B01288, D_01B0A690, D_01B006E8);
}
