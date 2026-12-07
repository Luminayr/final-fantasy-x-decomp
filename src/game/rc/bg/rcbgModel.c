/* tu_151 0x194f80-0x195378: high; rcbgModel (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/v2.h"
#include "ffx/t2.h"
#include "ffx/g2.h"

void *rcbgModelNew(void) {
    void *p = _rcAlloc(0x140, D_0056D938, 0x1C);

    rcbgModelInit(p);
    return p;
}

void rcbgModelDelete(void *p) {
    func_00195078(p);
    func_0018FC10(p);
}

void rcbgModelInit(void *p) {
    S2Vt *o = p;

    o->w0 = 0x20001;
    o->p4 = rcbgModelDelete;
    o->p8 = (char *)func_001956B0 + 0xA0; /* DEBT(CAST): points into the middle of func_001956B0 */
    o->pC = rcbgModelDraw;
    o->w10 = 0;
    o->w14 = 0;
    func_002EF0D0(o->body20, 0, 0x70);
    func_0018F310(&o->v90);
    o->fB0 = o->fB4 = o->fB8 = o->fBC = 0.0f;
    func_002DD128(o->matC0);
    func_002DD128(o->mat100);
}

void func_00195078(void *p) {
    Obj195078 *o = p;

    if (o->buf != 0) {
        func_0018FC10(o->buf);
        o->buf = 0;
    }
}

typedef struct RcModelPartDesc {
    s32 type;
    s32 count;
    s32 flags;
} RcModelPartDesc;

typedef struct RcModelDesc {
    s32 num_parts;
    RcModelPartDesc *parts;
    s32 num_vtx;
    s32 num_nrm;
} RcModelDesc;

typedef struct RcModelHdr {
    s32 w00;
    s32 w04;
    s32 w08;
    s32 w0C;
    s16 h10;
    s16 h12;
    s16 h14;
    u8 b16;
    u8 b17;
    s16 h18;
    s16 h1A;
    s32 w1C;
} RcModelHdr;

typedef struct RcModelPartHdr {
    s8 b00;
    s8 b01;
    s16 h02;
    u8 b04;
    u8 b05;
    u8 b06;
    u8 b07;
    u64 d08;
} RcModelPartHdr;

typedef struct RcBgSub {
    s32 w00;
    s32 p04;
    u8 b08;
    u8 b09;
    u8 b0A;
    u8 b0B;
    s16 h0C;
    s16 h0E;
    s32 w10;
    s32 w14;
    u8 c18[4];
    u8 c1C[4];
    void *p20;
    u8 pad24[0xC];
    void *p30;
    u8 pad34[0x10];
    s32 w44;
    u8 pad48[0x28];
} RcBgSub;

void func_001950B0(S2Vt *o, RcModelDesc *desc) {
    s32 i;
    s32 total_prims = 0;
    s32 prim_size = 0;
    s32 vtx_size;
    s32 nrm_size;
    s32 total_size;
    RcModelHdr *hdr;
    u8 *ptr;
    RcBgSub *sub;

    for (i = 0; i < desc->num_parts; i++) {
        register s32 stride __asm__("$2") = 12;
        register s32 off __asm__("$3");
        register u8 *tbl __asm__("$5");
        register RcModelPartDesc *p __asm__("$4");
        register s32 type __asm__("$2");
        register s32 cnt __asm__("$4");
        __asm__("" : "+r"(stride));
        off = i * stride;
        tbl = D_00313710;
        __asm__("" : "+r"(tbl));
        p = (RcModelPartDesc *)((u32)off + (u32)desc->parts);
        __asm__("" : "+r"(p));
        type = p->type;
        cnt = p->count;
        prim_size += *(u8 *)((u32)type + (u32)tbl) * cnt + 0x10;
        total_prims += cnt;
    }
    prim_size += 0x10;
    if (prim_size & 0xF) {
        prim_size = (prim_size & ~0xF) + 0x10;
    }
    vtx_size = desc->num_vtx * 6;
    if (vtx_size & 0xF) {
        vtx_size = (vtx_size & ~0xF) + 0x10;
    }
    nrm_size = desc->num_nrm * 6;
    if (nrm_size & 0xF) {
        nrm_size = (nrm_size & ~0xF) + 0x10;
    }
    {
        s32 v = vtx_size + 0x20;
        total_size = prim_size + nrm_size + v;
    }
    ptr = _rcAlloc(total_size, D_0056D938, 0x63);
    func_002EF0D0(ptr, 0, total_size);

    hdr = (RcModelHdr *)ptr;
    {
        s32 ofs = prim_size + 0x20;
        hdr->w00 = 0;
        hdr->w04 = 0x20;
        hdr->w08 = ofs;
        hdr->w0C = ofs + vtx_size;
    }
    hdr->h10 = total_prims;
    hdr->h12 = desc->num_vtx;
    hdr->h14 = desc->num_nrm;
    hdr->b16 = 0x44;
    hdr->b17 = 0;
    hdr->h18 = 0;
    hdr->h1A = 0;
    hdr->w1C = 0;

    ptr += 0x20;
    {
        RcModelPartHdr *ph;
        for (i = 0; i < desc->num_parts; i++) {
            RcModelPartDesc *p = &desc->parts[i];
            ph = (RcModelPartHdr *)ptr;
            ph->b00 = 0;
            ph->b01 = p->type;
            ph->h02 = p->count;
            ph->b04 = p->flags;
            ph->b05 = 0;
            ph->b06 = 0;
            ph->b07 = 0;
            ph->d08 = 0;
            ptr = (u8 *)ph + (D_00313710[p->type] * p->count + 0x10);
        }
        ph = (RcModelPartHdr *)ptr;
        {
            register s8 neg1 __asm__("$2") = -1;
            register s32 c1c __asm__("$3");
            register void *p30 __asm__("$4");
            register u8 *p20_hi __asm__("$2");
            register u8 *p04_hi __asm__("$3");
            register void *p20 __asm__("$6");
            register s32 p04 __asm__("$5");
            register u8 c44 __asm__("$2");
            register u8 c80 __asm__("$3");
            __asm__ volatile("" : "+r"(neg1) : "r"(ph));
            ph->b00 = neg1;
            c1c = 0x1C;
            __asm__ volatile("" : "+r"(c1c) : "r"(neg1));
            ph->b01 = neg1;
            sub = (RcBgSub *)o->body20;
            p30 = D_00313890;
            __asm__ volatile("" : "+r"(p30) : "r"(c1c));
            sub->w00 = c1c;
            __asm__ volatile("" : "+m"(sub->w00));
            p20_hi = (u8 *)0x310000;
            __asm__ volatile("" : "+r"(p20_hi));
            p04_hi = (u8 *)0x300000;
            __asm__ volatile("" : "+r"(p04_hi));
            p20 = p20_hi + 0x38D0;
            __asm__ volatile("" : "+r"(p20));
            p04 = *(s32 *)(p04_hi + 0x3550);
            c44 = 0x44;
            __asm__ volatile("" : "+r"(p04), "+r"(c44));
            o->w14 = hdr;
            __asm__ volatile("" : "+m"(o->w14));
            c80 = 0x80;
            __asm__("" : "+r"(c80));
            sub->p30 = p30;
            sub->p04 = p04;
            sub->b08 = c44;
            sub->b09 = 0;
            sub->b0A = 0;
            sub->h0C = 0;
            sub->h0E = 0;
            sub->w10 = 0;
            sub->w14 = 0;
            sub->c18[0] = sub->c18[1] = sub->c18[2] = sub->c18[3] = c80;
            sub->p20 = p20;
        }
    }
    sub->c1C[0] = sub->c1C[1] = sub->c1C[2] = sub->c1C[3] = 0;
    __asm__("" : : : "memory");
    sub->w44 = 0;
}
