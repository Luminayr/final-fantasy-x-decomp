/* tu_151 0x194f80-0x195378: high; rcbgModel (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/v2.h"
#include "ffx/t2.h"
#include "ffx/g2.h"

void *rcbgModelNew(void) {
    void *p = _rcAlloc(sizeof(S2Vt), D_0056D938, 0x1C);

    rcbgModelInit(p);
    return p;
}

void rcbgModelDelete(void *p) {
    func_00195078(p);
    func_0018FC10(p);
}

void rcbgModelInit(void *p) {
    S2Vt *o = p;

    o->id = 0x20001;
    o->destroy = rcbgModelDelete;
    o->update = func_00195750;
    o->draw = rcbgModelDraw;
    o->flags = 0;
    o->data = 0;
    func_002EF0D0(o->drawState.bytes, 0, 0x70);
    func_0018F310(&o->v90);
    o->fB0 = o->fB4 = o->fB8 = o->fBC = 0.0f;
    func_002DD128(o->matC0);
    func_002DD128(o->mat100);
}

void func_00195078(void *p) {
    S2Vt *o = p;

    if (o->data != 0) {
        func_0018FC10(o->data);
        o->data = 0;
    }
}

void func_001950B0(S2Vt *o, RcModelDesc *desc) {
    s32 i;
    s32 total_prims = 0;
    s32 prim_size = 0;
    s32 vtx_size;
    s32 nrm_size;
    s32 total_size;
    RcModelHdr *hdr;
    u8 *ptr;
    RcDrawSetup *sub;

    for (i = 0; i < desc->num_parts; i++) {
        register s32 stride __asm__("$2") = sizeof(RcModelPartDesc); /* DEBT(REG): use v0 for the descriptor stride before multiplication */
        s32 off;
        u8 *tbl;
        register RcModelPartDesc *p __asm__("$4"); /* DEBT(REG): load the descriptor through a0 before reusing it for the count */
        s32 type;
        register s32 cnt __asm__("$4"); /* DEBT(REG): replace the descriptor pointer with its count in a0 */
        off = i * stride;
        tbl = D_00313710;
        p = (RcModelPartDesc *)((u32)off + (u32)desc->parts);
        __asm__("" : "+r"(p)); /* DEBT(ORDER): keep the address calculation ahead of the type and count loads */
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
        hdr->partsOffset = 0x20;
        hdr->verticesOffset = ofs;
        hdr->normalsOffset = ofs + vtx_size;
    }
    hdr->primitiveCount = total_prims;
    hdr->vertexCount = desc->num_vtx;
    hdr->normalCount = desc->num_nrm;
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
            ph->type = p->type;
            ph->count = p->count;
            ph->flags = p->flags;
            ph->b05 = 0;
            ph->b06 = 0;
            ph->b07 = 0;
            ph->d08 = 0;
            ptr = (u8 *)ph + (D_00313710[p->type] * p->count + 0x10);
        }
        ph = (RcModelPartHdr *)ptr;
        {
            s8 neg1 = -1;
            s32 c1c;
            void *p30;
            register u8 *p20_hi __asm__("$2"); /* DEBT(REG): build the matrix address in v0 before loading the draw ID */
            u8 *p04_hi;
            register void *p20 __asm__("$6"); /* DEBT(REG): retain the matrix pointer in a2 until the draw state stores */
            register s32 p04 __asm__("$5"); /* DEBT(REG): keep the packet address in a1 through the color setup */
            u8 c44;
            u8 c80;
            ph->b00 = neg1;
            c1c = 0x1C;
            __asm__ volatile("" : "+r"(c1c) : "r"(neg1)); /* DEBT(ORDER): materialize the flags between the two sentinel stores */
            ph->type = neg1;
            sub = &o->drawState.setup;
            p30 = D_00313890;
            sub->w00 = c1c;
            /* DEBT(FAKE): reproduce the split address loads for D_003138D0 and D_00303550. */
            p20_hi = (u8 *)0x310000;
            __asm__ volatile("" : "+r"(p20_hi)); /* DEBT(ORDER): separate the matrix base load from the low half addition */
            p04_hi = (u8 *)0x300000;
            p20 = p20_hi + 0x38D0;
            __asm__ volatile("" : "+r"(p20)); /* DEBT(ORDER): finish the matrix address before fetching the packet pointer */
            p04 = *(s32 *)(p04_hi + 0x3550);
            c44 = 0x44;
            __asm__ volatile("" : "+r"(p04), "+r"(c44)); /* DEBT(ORDER): keep the packet and draw ID live across model publication */
            o->data = hdr;
            __asm__ volatile("" : "+m"(o->data)); /* DEBT(ORDER): commit the model data pointer before the draw setup */
            c80 = 0x80;
            __asm__("" : "+r"(c80)); /* DEBT(ORDER): load the color byte after publishing the header */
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
    __asm__("" : : : "memory"); /* DEBT(ORDER): finish clearing the four bytes before clearing the pointer */
    sub->w44 = 0;
}
