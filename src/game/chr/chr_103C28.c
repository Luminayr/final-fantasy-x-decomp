/* tu_001 0x103c28-0x1041c8: low; unk_103C28 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/q0.h"
#include "ffx/r0.h"
#include "ffx/s0.h"
#include "ffx/u0.h"
#include "ffx/v0.h"

/* DEBT(TYPE): global type guessed from the access width only */
void func_00103C28(s32 a, s32 b)
{
    D_0057D680 = a;
    D_0057D684 = b;
}

u32 func_00103C40(u32 *p)
{
    u32 i;

    for (i = 1; i <= p[0]; i++) {
        p[i] += (u32)p; /* offsets to addresses */
    }
    return p[0];
}

void func_00103C78(s32 v)
{
    D_0057D688 = v;
}

ResParse *func_00103C88(ResParse *out)
{
    s32 *hdr = (s32 *)D_0057D688; /* DEBT(CAST): the global holds the block address as an int */
    u8 *p = (u8 *)hdr;

    p += 8;
    if (hdr[0] != 0x10) {
        func_002EA328(-1);
    }
    out->flags = hdr[1];
    if (hdr[1] & 8) {
        out->p4 = p + 4;
        out->p8 = p + 0xC;
        p += *(s32 *)p;
    }
    out->pC = p + 4;
    out->p10 = p + 0xC;
    return out;
}

extern char D_005693C0[];

typedef struct ChrTex103D08 {
    u16 cbp;
    u16 tbp;
    u16 stride;
    s8 bpp;
    s8 clut_h;
    u8 *img_buf;
    u8 *clut_buf;
    u8 img_dma[0x60];
    u8 clut_dma[0x60];
    u16 tex_w;
    u16 tex_h;
    u16 src_w;
    u16 src_h;
} ChrTex103D08;

static __inline__ u16 _chr_src_w(ChrTex103D08 *t)
{
    return t->src_w;
}

void func_00103D08(ChrTex103D08 *tex, s32 tim_addr)
{
    ResParse rp;
    u8 pad[0x270];
    s32 psm;
    s32 ofs;
    s32 i;
    u16 new_var;
    s32 j;
    u8 *src;
    u8 *dst;
    s32 clut_cnt;
    s16 *csrc;
    u8 *cdst;

    func_00103C78(tim_addr);
    func_00103C88(&rp);
    psm = 0;
    switch (rp.flags & 7) {
    case 0: {
        s32 w = ((s16 *)rp.pC)[2] * 4;
        tex->bpp = 4;
        psm = 0x14;
        tex->src_w = w;
        break;
    }
    case 1: {
        s32 w = ((s16 *)rp.pC)[2] * 2;
        tex->bpp = 8;
        psm = 0x13;
        tex->src_w = w;
        break;
    }
    }
    tex->tbp = D_0057D680;
    tex->cbp = D_0057D684;
    tex->src_h = ((u16 *)rp.pC)[3];
    tex->tex_w = 1;
    tex->tex_h = 1;
    while (tex->tex_w < tex->src_w) {
        tex->tex_w <<= 1;
    }
    while (tex->tex_h < tex->src_h) {
        tex->tex_h <<= 1;
    }
    if (tex->bpp == 4) {
        new_var = tex->tex_w;
        tex->stride = new_var >> 1;
    } else {
        tex->stride = tex->tex_w;
    }
    dst = user_malloc(tex->stride * tex->src_h, 6, D_005693C0, 0x9C);
    tex->img_buf = dst;
    src = rp.p10;
    if (tex->bpp == 4) {
        new_var = tex->tex_w;
        tex->stride = new_var >> 1;
        for (i = 0; i < tex->src_h; i++) {
            ofs = (i * tex->tex_w) / 2;
            for (j = 0; j < (_chr_src_w(tex) >> 1); j++) {
                dst[ofs++] = *src++;
            }
        }
    } else {
        for (i = 0; i < tex->src_h; i++) {
            ofs = i * tex->tex_w;
            for (j = 0; j < tex->src_w; j++) {
                dst[ofs++] = *src++;
            }
        }
    }
    D_0057D680 += (tex->stride * tex->tex_h) / 256;
    if (tex->bpp == 4) {
        tex->clut_h = 2;
        clut_cnt = 16;
        D_0057D684 += 1;
        tex->clut_buf = user_malloc(0x80, 6, D_005693C0, 0xC3);
    } else {
        tex->clut_h = 16;
        clut_cnt = 256;
        D_0057D684 += 4;
        tex->clut_buf = user_malloc(0x400, 6, D_005693C0, 0xC8);
    }
    cdst = tex->clut_buf;
    {
        register s16 *cs __asm__("$2") = (s16 *)rp.p8;
        csrc = cs;
    }
    for (j = 0; j < clut_cnt; j++) {
        s32 idx = j & 0xE7;
        s8 *out;
        if (j & 8) {
            idx += 0x10;
        }
        if (j & 0x10) {
            idx = (idx + 8) * 4;
        } else {
            idx = idx * 4;
        }
        out = (s8 *)cdst + idx;
        out[0] = (csrc[j] & 0x1F) << 3;
        out[1] = (((u16)csrc[j] >> 5) & 0x1F) << 3;
        out[2] = (((u16)csrc[j] >> 10) & 0x1F) << 3;
        if (csrc[j] != 0) {
            out[3] = -0x80;
        } else {
            out[3] = 0;
        }
        out[3] = -0x80;
    }
    __asm__("" : : : "$3");
    tex->clut_buf[3] = 0;
    func_002DA928(tex->img_dma, (s16)tex->tbp, tex->stride >> 6, (s16)psm, 0, 0, (s16)tex->tex_w, (s16)tex->tex_h);
    func_002DA928(tex->clut_dma, (s16)tex->cbp, 1, 0, 0, 0, 0x10, tex->clut_h);
}

void func_00104158(R0Obj104158 *p)
{
    func_002F8660(0);
    func_002DA610(0, 0);
    func_002DAC50(p->u10, (void *)p->w08);
    func_002DA610(0, 0);
    func_002DAC50(p->u70, (void *)p->w0C);
    func_002DA610(0, 0);
}

s32 func_001041B8(Chr *chr)
{
    return chr->w04;
}

void func_001041C0(void) {
}
