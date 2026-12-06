/* tu_149 0x193c80-0x1944c0: medium; rcbgLoad (config/tu_map.tsv) */
#define rcbgPreLoad _hdr_rcbgPreLoad
#include "common.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/t2.h"
#include "ffx/v2.h"
#include "ffx/r2.h"
#include "ffx/g2.h"
#undef rcbgPreLoad

u8 *func_00193C80(W3Voice *v) {
    if (v->subB0.img != 0) {
        return func_0019A408(v->subB0.img, 0);
    }
    return 0;
}

int func_00193CB0(int n) {
    int r = n % 16;

    if (r != 0) {
        return 16 - r;
    }
    return 0;
}

s32 _m2c_rcbgPreLoad__rcAlloc(s32, s32 *, s32) __asm__("_rcAlloc");
void _m2c_rcbgPreLoad_func_0019DE78() __asm__("func_0019DE78");
void _m2c_rcbgPreLoad_rcbgSceneInit(s32) __asm__("rcbgSceneInit");
extern s32 _m2c_rcbgPreLoad_D_0056D810 __asm__("D_0056D810");
extern void **_m2c_rcbgPreLoad_g_pMainWork __asm__("g_pMainWork");
/* DEBT(CAST) */ /* DEBT(FAKE) */
void rcbgPreLoad(s32 arg0) {
    s32 temp_2;
    s32 var_16;
    s32 var_17;
    register void *var_18 __asm__("$18");

    var_18 = 0;
    if (_m2c_rcbgPreLoad_g_pMainWork != 0) {
        var_18 = *_m2c_rcbgPreLoad_g_pMainWork;
    }
    _m2c_rcbgPreLoad_func_0019DE78(arg0, var_18, 4);
    var_17 = 0;
    temp_2 = _m2c_rcbgPreLoad__rcAlloc((*(s32 *)((u8 *)(var_18) + (0))) * 0x120, &_m2c_rcbgPreLoad_D_0056D810, 0x29);
    (*(s32 *)((u8 *)(var_18) + (4))) = temp_2;
    (*(s32 *)((u8 *)(var_18) + (8))) = temp_2;
    if ((*(s32 *)((u8 *)(var_18) + (0))) > 0) {
        var_16 = 0;
        do {
            var_17 += 1;
            _m2c_rcbgPreLoad_rcbgSceneInit((*(s32 *)((u8 *)(var_18) + (4))) + var_16);
            var_16 += 0x120;
        } while (var_17 < (*(s32 *)((u8 *)(var_18) + (0))));
    }
}

void rcbgSceneLoad(W3Pool *p, W3Reader *r) {
    int i;

    func_0019DE78(r, &p->count, 4);
    func_0019D878(r, 0xC);
    if (p->count > 0) {
        p->voices = _rcAlloc(p->count * sizeof(W3Voice), D_0056D810, 0x42);
        for (i = 0; i < p->count; i++) {
            rcbgLayerLoad(&p->voices[i], r);
        }
    }
    func_0019DE78(r, p->blk70, 0x10);
    func_0019DE78(r, p->blk80, 0x10);
    func_0019DE78(r, p->blk90, 0x10);
    func_0019DE78(r, &p->iB0, 4);
    func_0019DE78(r, &p->i64, 4);
    rcbgSceneChkLayer((S2Table *)p); /* DEBT(TYPE): S2Table and W3Pool describe the same object */
    rcbgSceneSetMatrix(p);
}

void rcbgSceneChkLayer(S2Table *t) {
    int i;
    S2TableEnt *e = t->ent;

    for (i = 0; i < t->count; i++, e++) {
        if (e->w8 >= 0x1C0) {
            t->w100 = 1;
        }
        if (e->w0 & 0x10) {
            t->w104 = 1;
        }
    }
    rcbgSceneChkSortLayer(t);
    if (t->w100) {
        func_0018F5E8(D_0056D820);
    }
}

void rcCalcTex0Prm(int w, int h, int a, int b, u32 *out);

void rcbgSceneChkSortLayer(S2Table *t) {
    register int overflow __asm__("$7") = 0;
    int addr = 0;
    S2TableEnt *e = t->ent;
    int n = t->count;
    S2TableEnt *e0 = e;
    int i;

    for (i = 0; i < n; i++, e++) {
        if (e->w0 & 0x10) {
            register int w0 __asm__("$4");
            register int neg1 __asm__("$6");
            int w;
            register int h __asm__("$2");
            int sz;
            int tmp;
            register int cond __asm__("$5");
            __asm__ volatile("");
            w0 = *(int *)((u8 *)e + 4);
            __asm__ volatile("" : "+r"(w0));
            neg1 = -1;
            __asm__("" : "+r"(neg1));
            h = *(volatile int *)&e->w8;
            __asm__ volatile("" : "+r"(h));
            tmp = addr + 63;
            __asm__("" : "+r"(neg1) : "r"(tmp));
            cond = (addr > neg1);
            __asm__("" : "+r"(w0) : "r"(cond));
            w0 += 0x7F;
            __asm__("" : "+r"(h) : "r"(w0));
            h += 0x3F;
            __asm__("" : "+r"(cond) : "r"(h));
            if (cond) {
                tmp = addr;
            }
            __asm__("" : "+r"(w0) : "r"(tmp));
            w = w0 & ~0x7F;
            __asm__("" : "+r"(h) : "r"(w));
            h &= ~0x3F;
            __asm__("" : "+r"(tmp) : "r"(h));
            tmp >>= 6;
            __asm__("" : "+r"(w) : "r"(tmp));
            sz = w * h;
            __asm__("" : "+r"(tmp) : "r"(sz));
            *(s16 *)((u8 *)e + 0x34) = tmp;
            if (overflow != 0) {
                __asm__("");
                sz >>= 2;
            }
            addr += sz;
            if (overflow == 0 && addr > 0x67FFF) {
                addr = 0xBC000;
                *(s16 *)((u8 *)e + 0x34) = 0x2F00;
                overflow = 1;
            }
        }
    }
    if (overflow == 0) {
        addr = 0xBC000;
    }
    for (i = 0, e = e0; i < n; i++, e++) {
        if (e->w0 & 0x10) {
            s32 prm;
            W3Img *pA0 = *(W3Img **)((u8 *)e + 0xA0);
            W3Img *pBC = *(W3Img **)((u8 *)e + 0xBC);
            *(s16 *)((u8 *)e + 0x36) = addr / 64;
            rcCalcTex0Prm(*(int *)((u8 *)e + 4), e->w8, 0, 0, (u32 *)&prm);
            addr += 0x100;
            *(u64 *)((u8 *)pA0 + 0x18) = ((u64)*(u16 *)((u8 *)e + 0x34) << 32) | ((u64)(s64)prm << 48) | 0x1B00000000000000ULL;
            *(u64 *)((u8 *)pBC + 0x18) = ((u64)*(u16 *)((u8 *)e + 0x36) << 32) | 0x0001000000000000ULL;
            func_0019A1A0(pA0, 0);
            func_00198CA8((W3Blk *)((u8 *)e + 0xB0), 0);
            rcbgTrxDraw(pA0);
            rcbgTrxDraw(pBC);
        }
    }
}

void rcbgSceneModelLoad(void *owner, W3Reader *r) {
    void *o = rcbgModelNew();

    rcbgModelLoad(o, r);
    func_001991D8(owner, o);
}

void func_001941A0(void *owner, W3Reader *r) {
    W3Img *o = func_00199ED8();

    func_00194420(o, r);
    func_001991D8(owner, o);
}

void rcbgLayerLoad(W3Voice *v, W3Reader *r) {
    R2Anim *anim = (R2Anim *)&v->sub90; /* DEBT(TYPE): W3Voice.sub90 is really this 0x20-byte block */
    W3Blk *tex = &v->subB0;
    int n;

    func_00192990(v);
    func_0019DE78(r, v, 0x90);
    func_0019DE78(r, &n, 4);
    func_0019D878(r, 0xC);
    if (n > 0) {
        rcbgAnimeSetDataCnt(anim, n);
        func_0019DE78(r, anim->frames, anim->n * 4);
        if ((anim->n * 4) & 0xF) {
            func_0019D878(r, 0x10 - ((anim->n * 4) & 0xF));
        }
        anim->img = func_00199ED8();
        func_00194420(anim->img, r);
    }
    func_0019DE78(r, &tex->b0A, 1);
    func_0019DE78(r, &tex->b0B, 1);
    func_0019D878(r, 0xE);
    tex->img = func_00199ED8();
    func_00194420(tex->img, r);
    func_00194318(v);
}

void func_00194318(W3Voice *v) {
    float hw = v->i04 * 0.5f;
    float hh = v->i08 * 0.5f;

    v->f68 = hw;
    v->f64 = hw;
    v->f70 = hh;
    v->f6C = hh;
    v->f4C = hw;
    v->f50 = hh;
}

void rcbgModelLoad(S2Vt *o, W3Reader *r) {
    int n;

    func_0019DE78(r, &o->w10, 4);
    func_0019DE78(r, &n, 4);
    o->w14 = _rcAlloc(n, D_0056D810, 0x12B);
    func_0019DE78(r, o->w14, n);
    func_0019DE78(r, o->body20, 0x70);
    func_0019DE78(r, &o->v90, 0x20);
    func_0019DE78(r, &o->fB0, 0x10);
    func_0019DE78(r, o->matC0, 0x40);
    func_0019DE78(r, o->mat100, 0x40);
}

void func_00194420(W3Img *o, W3Reader *r) {
    func_0019DE78(r, &o->reg18, 8);
    func_0019DE78(r, &o->reg20, 8);
    func_0019DE78(r, &o->reg28, 8);
    func_0019DE78(r, &o->i30, 4);
    func_0019DE78(r, &o->stride, 4);
    o->buf = r->cur;
    func_0019D878(r, o->i30 * o->stride);
    func_0019A420(o);
}
