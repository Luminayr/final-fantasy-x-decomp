#include "particle_slot.h"
#include "part_bindings.h"

extern u8 D_01B00000[];
extern T6_PrOps *D_01B003F0[];
extern char D_01B0A4A0[];
extern char D_01B0A4D0[];
extern HeapCfg *D_01B0A4E0[64];
extern HeapCfg *D_01B0A5E0[64];
extern int D_01B0A6E0[64];
extern Slot80 D_01B0A7E0[64];
extern HeapMgr D_01B0C7E0;
extern Oef2Res D_01B0D720;
extern u8 D_01B7DD30[];

OvlR6Obj *opu_init(int a, void *b, Oef2Res *c, void *d, int e, int f, int g);

void func_01B00D50(int a);

void func_01B006F8(OvlR6Obj *o)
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
    s = D_01B0A7E0;
    for (i = 0; i < 64; i++) {
        func_002EF0D0(s, 0, sizeof(Slot80));
        s->slotIndex = i;
        s++;
        D_01B0A6E0[i] = 0;
    }
    for (i = 63; i >= 0; i--) {
        D_01B0A4E0[i] = 0;
    }
    func_002EF0D0(&D_01B0C7E0, 0, sizeof(HeapMgr));
    o->p0C = (char *)o + 0x21200;
}

void func_01B00820(void)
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

void func_01B00870(void)
{
}

void func_01B00878(void)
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
        func_00120108(D_01B0A4A0);
        func_002EA328(1);
    }
    D_00551C98 = *(volatile u32 *)0x10000000 - t0;
}

void func_01B00928(void)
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

void func_01B00A28(void)
{
}

void func_01B00A30(void)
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

void func_01B00A98(V6HeapOwner *o)
{
    HeapCfg *c;
    s16 i;
    int key;

    c = o->u.cfg;
    BindParticleResources(&D_01B0C7E0, c);
    D_006A3924 = &D_01B0C7E0;
    key = (o->keyHigh << 16) + o->keyLow;
    for (i = 0; i < 64; i++) {
        if (D_01B0A6E0[i] == key) {
            goto found;
        }
    }
    for (i = 0; i < 64; i++) {
        if (D_01B0A6E0[i] == 0) {
            goto alloc;
        }
    }
    func_00120108(D_01B0A4D0);
    func_002EA328(1);
found:
    D_006A3924 = &D_01B0C7E0;
    _pppAllFreePObject(&D_01B0A7E0[i]);
alloc:
    D_006A3924 = &D_01B0C7E0;
    D_01B0A6E0[i] = key;
    o->slot = &D_01B0A7E0[i];
    _pppStartPart(&D_01B0A7E0[i], 0x1000, o->u.cfg->parts[o->partIndex], 1);
}

int func_01B00C30(V6HeapOwner *o)
{
    Slot80 *s = o->slot;
    HeapCfg *c = o->u.cfg;
    HeapMgr *m = &D_01B0C7E0;
    int r;

    D_006A3924 = m;
    BindParticleResources(m, c);
    r = _pppRunPart(s, 0x30);
    if (r != 0) {
        D_006A3924 = m;
        D_01B0A6E0[s->slotIndex] = 0;
        _pppAllFreePObject(s);
    }
    return r;
}

void func_01B00CD0(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01B0A5E0[i] = D_01B0A4E0[i];
    }
    func_01B00D50(0);
}

void func_01B00D10(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01B0A4E0[i] = D_01B0A5E0[i];
    }
}

void func_01B00D50(int a)
{
    int i;
    int j;

    D_006A3924 = &D_01B0C7E0;
    for (i = 63; i >= 0; i--) {
        D_01B0A4E0[i] = 0;
    }
    for (j = 0; j < 64; j++) {
        if (D_01B0A6E0[j] != 0) {
            D_01B0A6E0[j] = 0;
            D_006A3924 = &D_01B0C7E0;
            _pppAllFreePObject(&D_01B0A7E0[j]);
        }
    }
}

int func_01B00E10(V6HeapOwner *o)
{
    Slot80 *s;

    if (o->state == 3) {
        s = o->slot;
        if (s != 0) {
            HeapMgr *m = &D_01B0C7E0;

            D_006A3924 = m;
            _pppAllFreePObject(s);
            D_01B0A6E0[s->slotIndex] = 0;
            o->slot = 0;
            o->state = 0;
        }
    }
}

void func_01B00E88(Oef2Res *res)
{
    int i;
    int j;
    void *p;

    for (i = 0; i < res->h50; i++) {
        p = op_oef2_a_get(res, 8, i);
        if (p != 0) {
            for (j = 0; j < 64; j++) {
                if (D_01B0A4E0[j] == p) {
                    D_01B0A4E0[j] = 0;
                }
            }
        }
    }
}

void func_01B00F30(OvlR6Obj *o)
{
    HeapMgr *m = &D_01B0C7E0;

    if (m->res == 0) {
        pppInitEnv(m, 0, o->heapBuffer, o->heapSize);
        if (D_007649A0 != 0) {
            func_00293D48((int)m, 0x8003);
        }
    }
}

void func_01B00F98(struct ScriptWork *work, void *context)
{
    PartBinding *binding = context;
    PartPointers *dst = &D_01B00520;

    if (binding->offsets[0] != 0) {
        dst->data[0] = work->data + binding->offsets[0];
    }
    if (binding->offsets[1] != 0) {
        dst->data[1] = work->data + binding->offsets[1];
    }
    if (binding->offsets[2] != 0) {
        dst->data[2] = work->data + binding->offsets[2];
    }
    if (binding->offsets[3] != 0) {
        dst->data[3] = work->data + binding->offsets[3];
    }
    if (binding->offsets[4] != 0) {
        dst->data[4] = work->data + binding->offsets[4];
    }
    if (binding->offsets[5] != 0) {
        dst->data[5] = work->data + binding->offsets[5];
    }
    if (binding->offsets[6] != 0) {
        dst->data[6] = work->data + binding->offsets[6];
    }
    if (binding->offsets[7] != 0) {
        dst->data[7] = work->data + binding->offsets[7];
    }
    if (binding->offsets[8] != 0) {
        dst->data[8] = work->data + binding->offsets[8];
    }
    if (binding->offsets[9] != 0) {
        dst->data[9] = work->data + binding->offsets[9];
    }
    if (binding->offsets[10] != 0) {
        dst->data[10] = work->data + binding->offsets[10];
    }
    if (binding->offsets[11] != 0) {
        dst->data[11] = work->data + binding->offsets[11];
    }
    if (binding->offsets[12] != 0) {
        dst->data[12] = work->data + binding->offsets[12];
    }
}

void func_01B010B0(void)
{
}

int func_01B010B8(void *target)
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

void func_01B01138(int a)
{
    V6DebugState *hw = &D_2008250;
    void *end = D_01B7DD30;
    Oef2Res *h;

    if (D_007649A0 == 0) {
        (&D_00703E20)->ovl = &D_01B0D720;
    } else if (hw->h40 & 0x10) {
        (&D_00703E20)->ovl = hw->wA8;
    } else {
        (&D_00703E20)->ovl = &D_01B0D720;
    }
    h = (&D_00703E20)->ovl;
    op_oef2_set2(h);
    func_01B006F8(opu_init(1, op_oef2_a_get(h, 1, 0), h, end, 0x200, 0, a));
}

void func_01B01200(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0C7E0, func_01B010B8, D_01B0A4E0, D_01B003F0);
}
