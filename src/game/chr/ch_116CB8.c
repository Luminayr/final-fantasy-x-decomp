/* tu_023 0x116cb8-0x117d38: medium; ~Ch (config/tu_map.tsv) */
#define func_00117140 _hdr_func_00117140
#define func_00117700 _hdr_func_00117700
#include "common.h"
#include "ffx/q0.h"
#include "ffx/r0.h"
#include "ffx/u0.h"
#include "ffx/s0.h"
#include "ffx/v0.h"
#undef func_00117140
#undef func_00117700

void func_00117140(void *arg0, void *arg1);

void Ch_TexDataMapping(ChrParamSub *s)
{
    s32 diff;
    s32 i;

    if (s == 0 || s->h10 < 0x1029) {
        return;
    }
    diff = (s32)s - s->w00;
    if (diff == 0) {
        return;
    }
    s->w14 += diff;
    s->pairs = (ChrAnimPair *)((s32)s->pairs + diff);
    s->ents = (ChrTextureImage *)((s32)s->ents + diff);
    s->w00 = (s32)s;
    if (s->h10 >= 0x1126 && s->animation.offset != 0) {
        s->animation.offset += diff;
    }
    for (i = 0; i < s->h08; i++) {
        s->pairs[i].b += diff;
        if (((u8 *)s->pairs[i].b)[0] == 0 && ((u8 *)s->pairs[i].b)[1] == 0xFF && ((u8 *)s->pairs[i].b)[2] == 0) {
            u8 *p = (u8 *)s->pairs[i].b;
            p[0] = p[1] = p[2] = p[3] = 0;
        }
        if (((u8 *)s->pairs[i].b)[0] == 0xFF && ((u8 *)s->pairs[i].b)[1] == 0 && ((u8 *)s->pairs[i].b)[2] == 0) {
            u8 *p = (u8 *)s->pairs[i].b;
            p[0] = p[1] = p[2] = p[3] = 0;
        }
    }
    for (i = 0; i < s->h0C; i++) {
        if (s->ents[i].data != 0) {
            s->ents[i].data += diff;
        }
    }
}

void Sg_GsloadSetBase(V0TexUpload *t)
{
    t->pk.bitbltbuf.DBP = t->tbp;
}

R0Pkt *func_00116E50(R0Pkt *pkt, V0TexUpload *t)
{
    R0Pkt *ret;

    pkt->w4 = 0;
    pkt->q8 = 0;
    pkt->w0 = 0x10000006;
    pkt++;
    ret = pkt + 6;
    *(V0GsLoadPk *)pkt = t->pk;
    return ret;
}

void func_00116EB0(V0GsLoadPk *p, int dbw, int dpsm, int dsax, int dsay, int rrw, int rrh)
{
    func_002EF0D0(p, 0, sizeof(V0GsLoadPk));
    p->vif1 = 0x51000005;
    p->giftag.NLOOP = 4;
    p->giftag.EOP = 1;
    p->giftag.FLG = 0;
    p->giftag.NREG = 1;
    p->giftag.REGS0 = 0xE;
    p->bitbltbufaddr = 0x50;
    p->bitbltbuf.DBW = dbw;
    p->bitbltbuf.DPSM = dpsm;
    p->trxposaddr = 0x51;
    p->trxpos.DSAX = dsax;
    p->trxpos.DSAY = dsay;
    p->trxregaddr = 0x52;
    p->trxreg.RRW = rrw;
    p->trxreg.RRH = rrh;
    p->trxdiraddr = 0x53;
}

void func_001170A8(ChrTextureImage *h, V0TexUpload *t)
{
    t->tbw = h->w >> 6;
    t->data = h->data;
    t->h66 = h->h2;
    func_00116EB0(&t->pk, t->tbw, h->psm, h->x, h->y, h->w, h->h);
}

void func_001170E8(ChrAnimPair *in, V0TexUpload *t)
{
    int rrh;

    if (in->a <= 16) {
        t->n.i = 1;
        rrh = 2;
    } else {
        t->n.i = 4;
        rrh = 16;
    }
    t->data = in->b;
    t->h66 = t->n.h;
    func_00116EB0(&t->pk, 1, 0, 0, 0, 16, rrh);
}

typedef struct {
    unsigned long TBP0 : 14;
    unsigned long TBW : 6;
    unsigned long PSM : 6;
    unsigned long TW : 4;
    unsigned long TH : 4;
    unsigned long TCC : 1;
    unsigned long TFX : 2;
    unsigned long CBP : 14;
    unsigned long CPSM : 4;
    unsigned long CSM : 1;
    unsigned long CSA : 5;
    unsigned long CLD : 3;
} GsTex0Bits;

typedef struct {
    u8 pad00[0x18];
    GsTex0Bits tex0;
} TexInfo7B0;

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 w;
    u16 h;
    u16 h8;
} TexSrc117140;

typedef struct {
    u16 h0;
    u16 h2;
    u16 h4;
    u16 h6;
    u16 h8;
    u16 hA;
    u16 hC;
    u16 hE;
    u8 b10;
    u8 b11;
    u8 b12;
    u8 pad13[5];
    GsTex0Bits tex0;
} TexDst117140;

void func_00117140(void *arg0, void *arg1)
{
    TexSrc117140 *src = (TexSrc117140 *)arg0;
    TexDst117140 *dst = (TexDst117140 *)arg1;
    s32 th = 0;
    s32 tw = 0;

    dst->h0 = src->b1;
    dst->h2 = src->b0;
    *(volatile u16 *)&dst->hC = src->w;
    dst->hE = src->h;
    dst->b11 = src->h8 & 0xFF;
    dst->b12 = src->h8 >> 8;
    dst->hA = 1;
    dst->h8 = 1;
    while (dst->hA < src->h) {
        dst->hA <<= 1;
        th++;
    }
    while (dst->h8 < src->w) {
        dst->h8 <<= 1;
        tw++;
    }
    dst->tex0.TBW = (u64)dst->hC >> 6;
    dst->tex0.TW = tw;
    dst->tex0.TH = th;
    dst->tex0.PSM = src->h2;
    dst->tex0.TCC = 1;
    dst->tex0.TFX = 0;
    dst->tex0.CPSM = 0;
    dst->tex0.CSM = 0;
    dst->tex0.CSA = 0;
    dst->tex0.CLD = 1;
}

s32 func_00117330(void)
{
    return D_0057F6B4;
}

s32 func_00117340(void)
{
    return D_0057F6BC;
}

s32 func_00117350(void)
{
    return (s32)D_0057F6B0;
}

s32 func_00117360(void)
{
    return D_0057F6B8;
}

s32 func_00117370(void)
{
    return D_0057F6C0;
}

void Ch_TextureReMapping(Chr *chr)
{
    ChrParamSub *s = chr->param->sub14;
    u8 *work;
    s32 i;
    s32 n;
    u16 ntex;

    if (s == 0 || s->h10 < 0x1029) {
        return;
    }
    work = chr->work6E8;
    if (work == 0) {
        return;
    }
    i = s->h04 * 32;
    n = (u16)(s16)s->h08 * 0x70; /* DEBT(FAKE): (u16)chr->h6F4 * 0x70 read back before the stores */
    chr->w6F0 = (s32)(work + i);
    chr->h6F4 = s->h08;
    chr->h6FC = s->h0C;
    ntex = s->h04;
    D_0057F6B4 = chr->w6F0;
    chr->w6EC = work;
    D_0057F6B0 = (void *)(n + chr->w6F0);
    chr->w6F8 = (s32)D_0057F6B0;
    chr->w700 = ntex;
    n = 0;
    for (i = 0; i < s->h08; i++) {
        func_001170E8(&s->pairs[i], (V0TexUpload *)D_0057F6B4 + i);
        n += ((V0TexUpload *)D_0057F6B4)[i].h66;
    }
    chr->h6F6 = n;
    n = 0;
    for (i = 0; i < s->h0C; i++) {
        func_001170A8(&s->ents[i], (V0TexUpload *)D_0057F6B0 + i);
        n += ((V0TexUpload *)D_0057F6B0)[i].h66;
    }
    chr->h6FE = n;
    for (i = 0; i < s->h04; i++) {
        func_00117140((u8 *)s->w14 + i * 16, work + i * 0x20);
    }
    if (chr->clutEnabled) {
        Ch_ClutEnable(chr, 1);
    }
    if (s->h10 >= 0x1126) {
        chr->textureAnim = s->animation.header;
    }
}

u16 Ch_TextureGetNbImage(Chr *chr)
{
    ChrParamSub *s = chr->param->sub14;

    if (s == 0) {
        return 0;
    }
    return s->h0C;
}

u16 func_00117580(Chr *chr)
{
    ChrParamSub *s = chr->param->sub14;

    if (s == 0) {
        return 0;
    }
    return s->h08;
}

void *Ch_TextureGetImagePtr(Chr *chr, s32 i, s32 *width, s32 *height)
{
    ChrParamSub *s = chr->param->sub14;
    ChrTextureImage *e;

    if (s == 0) {
        return 0;
    }
    e = &s->ents[i];
    *width = e->w;
    *height = e->h;
    return (void *)e->data;
}

void *func_001175D8(Chr *chr, int i, s32 *out)
{
    ChrParamSub *sub = chr->param->sub14;
    ChrAnimPair *p;
    void *data;

    if (sub == 0) {
        return 0;
    }
    p = &sub->pairs[i];
    data = (void *)p->b;
    *out = p->a;
    return data;
}

extern ChrParamSub *D_00307EA8;
extern V0TexUpload D_0057F6D0;
extern V0TexUpload D_0057F740;

void func_00117608(void)
{
    ChrParamSub *s = D_00307EA8;

    Ch_TexDataMapping(s);
    func_001170E8(s->pairs, &D_0057F740);
    func_001170A8(s->ents, &D_0057F6D0);
    func_00117140((void *)s->w14, &D_0057F7B0);
    D_0057F6D0.tbp = 0x2EA0;
    D_0057F740.tbp = 0x2EF8;
    Sg_GsloadSetBase(&D_0057F6D0);
    Sg_GsloadSetBase(&D_0057F740);
    ((TexInfo7B0 *)&D_0057F7B0)->tex0.TBP0 = D_0057F6D0.tbp;
    ((TexInfo7B0 *)&D_0057F7B0)->tex0.CBP = D_0057F740.tbp;
}

s32 *func_001176F0(void)
{
    return &D_0057F7B0;
}

typedef struct {
    u8 pad[0x7FEC];
    u32 vif1;
    u32 gif;
} TexDataHdr;

typedef union {
    struct {
        u32 w0;
        u32 w4;
        u64 q8;
    } s;
    s16 h[8];
} Pkt16;

Pkt16 *func_00117700(Pkt16 *pkt)
{
    V0TexUpload *t;
    s32 d;

    t = &D_0057F6D0;
    pkt->s.w0 = 0x30000006;
    pkt->s.w4 = (u32)t;
    pkt->s.q8 = 0;
    pkt++;
    {
        TexDataHdr *h;
        d = t->data;
        h = (TexDataHdr *)(d - 0x8000);
        h->vif1 = (u16)h->vif1 | 0x51000000;
        pkt->s.w0 = ((h->gif & 0x7FFF) + 2) | 0x30000000;
    }
    pkt->s.w4 = t->data - 0x20;
    pkt->s.q8 = 0;
    pkt++;
    t = &D_0057F740;
    pkt->s.w0 = 0x30000006;
    pkt->s.w4 = (u32)t;
    pkt->s.q8 = 0;
    pkt++;
    {
        TexDataHdr *h;
        d = t->data;
        h = (TexDataHdr *)(d - 0x8000);
        h->vif1 = (u16)h->vif1 | 0x51000000;
        pkt->s.w0 = ((h->gif & 0x7FFF) + 2) | 0x30000000;
    }
    pkt->s.w4 = t->data - 0x20;
    pkt->s.q8 = 0;
    return pkt + 1;
}

/* DEBT(CAST): integer-width views follow the existing shared interfaces. */
void Ch_TextureSetup(Chr *chr)
{
    ChrParamSub *parameters;
    u8 *work;

    parameters = chr->param->sub14;
    if ((parameters != 0) && ((u16) parameters->h10 >= 0x1029U))
    {
        work = user_malloc((parameters->h04 << 5) + (parameters->h08 * 0x70) + (parameters->h0C * 0x70), 6, D_005699E8, 0x170);
        func_002EF0D0(work, 0, Sg_MemGetSize(work));
        func_0011BB08(work, D_005699F0, -1);
        chr->work6E8 = work;
        Ch_TextureReMapping(chr);
        if (chr->textureAnim != 0)
        {
            chr->textureAnimSlot = chr_texanim_set(chr->param->sub14, chr);
        }
    }
}

void Ch_ClutEnable(Chr *chr, int v)
{
    ChrClut *p = chr->cluts;
    U0Rec70 *d = (U0Rec70 *)chr->w6F0; /* DEBT(CAST): w6F0 points at 0x70-byte records */
    int i;

    if (p) {
        for (i = 0, chr->clutEnabled = v; i < chr->h6F4; i++) {
            d[i].w60 = (u32)(v ? p[i].copy : p[i].source);
        }
    }
}

void Ch_ClutDispose(void *p)
{
    Chr *chr = p;

    if (chr->cluts && op_get_chr_status_stone(chr) == 0) {
        Ch_ClutEnable(chr, 0);
        func_0011D590((s32)chr->cluts, 6); /* DEBT(CAST): handle */
        chr->cluts = 0;
    }
}

static inline s32 clutCopySize(const u8 *src)
{
    return ((*(const u32 *)(src - 0x10) & 0x7FFF) + 2) << 4;
}

void Ch_ClutMapping(Chr *chr, s32 copy)
{
    u8 unused[0x20];
    ChrParamSub *sub = chr->param->sub14;
    ChrClut *tbl = chr->cluts;
    s32 i, off, dataOff;

    if (tbl != 0) {
        off = chr->h6F4 * sizeof(ChrClut);
        for (i = 0; i < chr->h6F4; i++) {
            u8 *src;

            while ((off + 0x20) & 0x7F) {
                off++;
            }
            dataOff = off + 0x20;
            src = (u8 *)sub->pairs[i].b;
            tbl[i].copy = (u8 *)tbl + dataOff;
            tbl[i].size = clutCopySize(src);
            tbl[i].source = src;
            tbl[i].count = sub->pairs[i].a;
            if (copy != 0) {
                func_002EEF1C(tbl[i].copy - 0x20, src - 0x20, tbl[i].size);
            }
            off = dataOff + tbl[i].size;
        }
    }
}

extern char D_005699F8[];

void Ch_ClutCreate(Chr *chr)
{
    char name[0x20];
    ChrParamSub *sub = chr->param->sub14;
    s32 i, off, dataOff;

    if (op_get_chr_status_stone(chr) == 0) {
        Ch_ClutDispose(chr);
        off = chr->h6F4 * sizeof(ChrClut);
        for (i = 0; i < chr->h6F4; i++) {
            u8 *src;

            while ((off + 0x20) & 0x7F) {
                off++;
            }
            dataOff = off + 0x20;
            src = (u8 *)sub->pairs[i].b;
            off = dataOff + clutCopySize(src);
        }
        func_0011C348(0x40);
        chr->cluts = user_malloc(off, 6, D_005699E8, 0x1CA);
        func_002F0008(name, D_005699F8, (char *)chr->w04);
        func_0011BB08(chr->cluts, (u8 *)name, -1);
        Ch_ClutMapping(chr, 1);
        Ch_ClutEnable(chr, 1);
    }
}

s16 func_00117BB8(Chr *chr)
{
    return chr->h6F4;
}

s32 Ch_ClutGetSize(Chr *chr, s32 i)
{
    if (chr->cluts == 0) {
        return 0;
    }
    return (chr->cluts[i].size - 32) / 4;
}

u8 *Ch_ClutGetPtr(Chr *chr, s32 i)
{
    ChrClut *tbl = chr->cluts;

    if (tbl == 0) {
        return 0;
    }
    return tbl[i].copy;
}

void *func_00117C18(Chr *chr, s32 i)
{
    ChrClut *tbl = chr->cluts;

    if (tbl == 0) {
        return 0;
    }
    return tbl[i].source;
}

void rcefChgChrClut(Chr *chr)
{
    int i, j;
    int n = func_00117BB8(chr);

    for (i = 0; i < n; i++) {
        int size = Ch_ClutGetSize(chr, i);
        u8 *dst = Ch_ClutGetPtr(chr, i);
        u8 *src = func_00117C18(chr, i);

        for (j = 0; j < size; j++) {
            int v = (src[0] + src[1] + src[2]) / 3;

            src += 4;
            dst[2] = v;
            dst[1] = v;
            dst[0] = v;
            dst += 4;
        }
    }
}
