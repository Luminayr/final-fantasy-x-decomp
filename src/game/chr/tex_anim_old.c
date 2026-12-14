/* tu_107 0x161aa0-0x162618: high; tex_anim_old (config/tu_map.tsv) */
#include "common.h"
#include "ffx/q3.h"
#include "ffx/r1.h"
#include "ffx/v1.h"
#include "ffx/g1.h"

typedef union {
    s32 w;
    char c;
} TaOldWord0;

typedef struct {
    s32 pad[0x400 / 4];
    s32 w400;
    s32 w404;
    G1Sub160BA8Ent ent[8];
    s8 b5A8[16];
    TaOldWord0 w5B8[1];
} TexAnimWorkOld;

void func_00161AA0(int a0, int a1, int a2)
{
    Rec78D898 *r = &D_0078D898[a0];

    if (r->p00 != 0) {
        G1Sub160BA8Ent *ent = &((TexAnimWorkOld *)r->w04)->ent[a1];

        ent->h1C = a2;
        ent->w04 = 0;
        ent->h14 = 0;
        ent->h16 = 0;
        ent->w24 = 0;
        ent->w28 = 0;
        ent->w2C = 0;
        ent->w30 = 0;
        ent->h18 = 0;
        ent->h1A = 0;
    }
}

extern char D_0056B9B0[];
void func_00162500(int a0, int a1, int a2);

typedef struct {
    s8 b[16];
} TaBytes16;

typedef struct {
    u8 b00;
    s8 b01;
    u8 pad02[6];
    TaOldWord0 w08;
    TaBytes16 map;
} TaFileHdrOld;

typedef union {
    u16 h;
    char c;
} TaOldHalf;

typedef struct {
    s32 pad[0x400 / 4];
    TaOldWord0 w400;
    s32 w404;
    G1Sub160BA8Ent ent[8];
    TaBytes16 map;
    TaOldWord0 w5B8[4];
    TaOldHalf h5C8[4];
    TaOldHalf h5D0[4];
} TexAnimWorkOldFull;

typedef struct {
    float f00;
    float f04;
    u8 pad08[0x90 - 8];
} TaDataEntOld;

void func_00161B00(int idx, int a1, ChrParamSub *sub)
{
    TaFileHdrOld *hdr = (TaFileHdrOld *)D_0078D898[idx].p00;
    TexAnimWorkOldFull *w;
    G1Sub160BA8Ent *ent;
    int i;
    int j;
    int cnt;

    w = (TexAnimWorkOldFull *)user_malloc(0x5D8, 10, D_0056B9B0, 0x69);
    D_0078D898[idx].w04 = (s32)w;
    D_0078D898[idx].w08 = 0;
    ent = w->ent;
    for (i = 7; i >= 0; i--, ent++) {
        ent->w04 = 0;
        ent->h14 = 0;
        ent->h16 = 0;
        ent->h18 = 0;
        ent->h1A = 0;
        ent->w24 = 0;
        ent->w28 = 0;
        ent->w2C = 0;
        ent->w30 = 0;
        ent->h1C = 0;
        ent->h1E = 0;
    }
    w->map = hdr->map;
    w->w404 = a1;
    cnt = hdr->b01;
    for (i = 0; i < 16; i++) {
        if (w->map.b[i] != -1) {
            switch (w->map.b[i]) {
            case 0:
                func_00161AA0(idx, i, 2);
                func_00162500(idx, i, 0);
                break;
            case 4:
                func_00161AA0(idx, i, 0);
                func_00162500(idx, i, 0);
                break;
            case 1:
            case 3:
                func_00161AA0(idx, i, 1);
                func_00162500(idx, i, 0);
                break;
            case 2:
                func_00161AA0(idx, i, 3);
                func_00162500(idx, i, 0);
                {
                    register int mv __asm__("$8") = w->map.b[i];
                    if (mv != -1) {
                        TaDataEntOld *d = &((TaDataEntOld *)((u8 *)hdr + hdr->w08.w))[i];
                        G1Sub160BA8Ent *e = &w->ent[i];
                        *(float *)&e->w24 = d->f00;
                        *(float *)&e->w28 = d->f04;
                    }
                }
                break;
            }
            if (cnt < i + 1) {
                cnt = i + 1;
            }
        }
    }
    w->w400.w = cnt;
    for (j = 0; j < sub->h0C; j++) {
        w->w5B8[j].w = sub->ents[j].data;
        w->h5C8[j].h = sub->ents[j].w;
        w->h5D0[j].h = sub->ents[j].h;
    }
}

typedef struct {
    s16 dur;
    u8 img_idx;
    u8 rand_dur;
} TaOldKey;

typedef struct {
    s16 h00;
    s16 h02;
    s16 w;
    s16 h;
    s32 ofs;
} TaOldTex;

typedef struct {
    s32 ofs;
    s16 cnt;
    s16 pad;
} TaOldAnim;

typedef struct {
    float f00;
    float f04;
    s16 h08;
    s16 h0A;
    s16 h0C;
    s16 h0E;
    TaOldAnim anim[16];
} TaOldData;

typedef struct {
    s32 w00;
    s32 w04;
    s16 h08, h0A, h0C, h0E, h10, h12;
    s16 h14, h16, h18, h1A, h1C, h1E;
    s16 h20, h22;
    float f24, f28, f2C, f30;
} TaOldEntF;

void chr_texanim_main_sub_old(int idx)
{
    Rec78D898 *r;
    u8 *hdr;
    TexAnimWorkOldFull *w;
    TaOldTex *tex_tbl;
    int anim;
    int i;
    int cnt;
    TaOldKey *keys;
    TaOldKey *key;
    TaOldTex *tex;

    r = &D_0078D898[idx];
    hdr = (u8 *)r->p00;
    if (hdr == 0) {
        return;
    }
    switch (*(s8 *)hdr) {
    case 1:
        break;
    case 2:
        w = (TexAnimWorkOldFull *)r->w04;
        tex_tbl = (TaOldTex *)(hdr + *(s32 *)(hdr + 4));
        anim = r->w08;
        for (i = 0; i < w->w400.w; i++) {
            register int mv __asm__("$16") = w->map.b[i];
            if (mv != -1) {
                TaOldData *dat = (TaOldData *)(hdr + *(s32 *)(hdr + 8));
                TaOldEntF *ent = (TaOldEntF *)&w->ent[i];
                dat += i;

                switch (ent->h1C) {
                case 0:
                case 5:
                default:
                    cnt = dat->anim[anim].cnt;
                    if (cnt != 0) {
                        keys = (TaOldKey *)(hdr + dat->anim[anim].ofs);
                        key = &keys[ent->w04];
                        if (key->dur >= 0) {
                            ent->h14++;
                            if (ent->h14 > key->dur + ent->h16) {
                                ent->h14 = 0;
                                ent->w04++;
                                if (ent->w04 >= cnt) {
                                    ent->w04 = 0;
                                    key = keys;
                                }
                                ent->h16 = ((func_002EFD78() & 0xFF) * key->rand_dur) / 256;
                            }
                        }
                    }
                    break;
                case 1:
                case 4:
                    cnt = dat->anim[anim].cnt;
                    if (cnt != 0) {
                        keys = (TaOldKey *)(hdr + dat->anim[anim].ofs);
                        key = &keys[ent->w04];
                    }
                    break;
                case 2:
                    cnt = dat->anim[anim].cnt;
                    if (cnt != 0) {
                        keys = (TaOldKey *)(hdr + dat->anim[anim].ofs);
                        switch (ent->h1A) {
                        case 0:
                            ent->h18 = func_002EFD78() % 90 + 60;
                            ent->h1A = 1;
                            ent->w04 = 0;
                            break;
                        case 1:
                            ent->h18--;
                            if (ent->h18 < 0) {
                                ent->h1A = 2;
                                ent->h18 = 4;
                            }
                            break;
                        case 2:
                            ent->h18--;
                            if (ent->h18 < 0) {
                                ent->w04++;
                                if (ent->w04 < cnt) {
                                    ent->h18 = 1;
                                } else {
                                    ent->w04--;
                                    ent->h18 = 0;
                                    ent->h1A = 0;
                                }
                            }
                            break;
                        }
                        key = &keys[ent->w04];
                    }
                    break;
                case 3:
                    cnt = dat->anim[anim].cnt;
                    if (cnt != 0) {
                        keys = (TaOldKey *)(hdr + dat->anim[anim].ofs);
                        key = &keys[ent->w04];
                        if (key->dur >= 0) {
                            ent->h14++;
                            if (ent->h14 > key->dur + ent->h16) {
                                ent->h14 = 0;
                                ent->w04++;
                                if (ent->w04 >= cnt) {
                                    ent->w04 = 0;
                                    key = keys;
                                }
                                ent->h16 = ((func_002EFD78() & 0xFF) * key->rand_dur) / 256;
                            }
                        }
                        ent->f2C += ent->f24;
                        ent->f30 += ent->f28;
                        tex = &tex_tbl[key->img_idx];
                        if (ent->f2C < 0.0f) {
                            ent->f2C += tex->w;
                        }
                        if (ent->f30 < 0.0f) {
                            ent->f30 += tex->h;
                        }
                        if (ent->f2C >= tex->w) {
                            ent->f2C -= tex->w;
                        }
                        if (ent->f30 >= tex->h) {
                            ent->f30 -= tex->h;
                        }
                    }
                    break;
                }
                if (cnt != 0) {
                    u16 x;
                    u8 *img;

                    ent->h1E = 0;
                    tex = &tex_tbl[key->img_idx];
                    img = hdr + tex->ofs;
                    x = dat->h08;
                    ent->h08 = x;
                    ent->h0A = dat->h0A;
                    ent->h20 = dat->h0C;
                    ent->h0C = tex->w;
                    ent->h0E = tex->h;
                    ent->h10 = tex->h00;
                    ent->h12 = tex->h02;
                    ent->w00 = (s32)img;
                    if (ent->h1C == 3) {
                        u8 *src = img + 0x20;
                        u8 *dst = (u8 *)w->w5B8[dat->h0C].w;
                        int pitch = (s16)w->h5C8[dat->h0C].h;
                        int y0 = (int)ent->f30;
                        int y;

                        dst += (s16)x;
                        for (y = 0; y < tex->h; y++) {
                            int sy = (y + y0) % ent->h0E;
                            func_002EEF1C(dst + pitch * (y + ent->h0A), src + ent->h0C * sy, ent->h0C);
                        }
                    }
                } else {
                    ent->h1E = 1;
                }
            }
        }
        break;
    }
}

typedef struct {
    s32 w00;
    s32 w04;
    s16 h08, h0A, h0C, h0E, h10, h12;
    s16 h14, h16, h18, h1A, h1C, h1E;
    s16 h20, h22;
    s32 w24, w28, w2C, w30;
} TaOldSubEnt;

u16 Ch_TextureGetImageBase(void *o, s32 i);
u32 *setLoadImageTagsTexAnim(u32 *tag, u32 *data, u32 x, u32 y, int w, int h, int tbw, u32 tbp);

int chr_texanim_draw_sub_old(int index, int value)
{
    Rec78D898 *r = &D_0078D898[index];
    TexAnimWorkOld *w;
    int i;

    if (r->p00 != 0) {
        switch (*(s8 *)r->p00) {
        case 1:
            break;
        case 2:
            w = (TexAnimWorkOld *)r->w04;
            for (i = 0; i < w->w400; i++) {
                if (w->b5A8[i] != -1) {
                    TaOldSubEnt *ent = (TaOldSubEnt *)&w->ent[i];

                    if (ent->h1E == 0 && ent->h1C != 3) {
                        s32 base = Ch_TextureGetImageBase((void *)w->w404, ent->h20);

                        value = (int)setLoadImageTagsTexAnim(
                            (u32 *)value,
                            (u32 *)ent->w00,
                            ent->h08,
                            ent->h0A,
                            ent->h0C,
                            ent->h0E,
                            ent->h10,
                            base
                        );
                    }
                }
            }
            break;
        }
    }
    return value;
}

void func_00162488(int a, int idx)
{
    ChrParamSub *sub = (ChrParamSub *)a;
    TexAnimWorkOld *w;
    int i = 0;

    *(TaOldWord0 *)&D_0078D898[idx].p00 = *(TaOldWord0 *)((u8 *)sub + 0x20);
    w = (TexAnimWorkOld *)D_0078D898[idx].w04;
    if (sub->h0C != 0) {
        do {
            w->w5B8[i] = *(TaOldWord0 *)&sub->ents[i].data;
            i++;
        } while (i < sub->h0C);
    }
}

void func_00162500(int a0, int a1, int a2)
{
    Rec78D898 *r = &D_0078D898[a0];

    if (r->p00 != 0) {
        TexAnimWorkOld *w = (TexAnimWorkOld *)r->w04;
        G1Sub160BA8Ent *ent;

        if (a1 == 1) {
            s8 *p = &w->b5A8[1];
            int n;

            for (n = 0; n < 8; n++) {
                if (*p == 1) {
                    ent = &w->ent[1];
                    ent->w04 = a2;
                    ent->h14 = 0;
                    ent->h16 = 0;
                    ent->w24 = 0;
                    ent->w28 = 0;
                    ent->w2C = 0;
                    ent->w30 = 0;
                    ent->h18 = 0;
                    ent->h1A = 0;
                }
            }
        } else {
            ent = &w->ent[a1];
            ent->w04 = a2;
            ent->h14 = 0;
            ent->h16 = 0;
            ent->w24 = 0;
            ent->w28 = 0;
            ent->w2C = 0;
            ent->w30 = 0;
            ent->h18 = 0;
            ent->h1A = 0;
        }
    }
}

/* DEBT(NAME): 0x34-byte sub entries at (Rec78D898.w04 + 0x408); this is tex_anim_no_set_new (ffx-rust) */
typedef struct TaSub34 {
    u8 pad0[4];
    s32 w04;
    u8 pad08[0xC];
    s16 h14, h16, h18, h1A;
    u8 pad1C[0x10];
    s32 w2C, w30;
} TaSub34;

void func_001625B0(int i, int mode, int v)
{
    Rec78D898 *r;
    TaSub34 *s;
    int n;

    if (mode == 4) {
        r = &D_0078D898[i];
        if (r->p00 != 0) {
            r->w08 = v;
            s = (TaSub34 *)(r->w04 + 0x408);
            for (n = 7; n >= 0; n--) {
                s->w04 = 0;
                s->h14 = 0;
                s->h16 = 0;
                s->h18 = 0;
                s->w2C = 0;
                s->w30 = 0;
                s->h1A = 0;
                s++;
            }
        }
    }
}
