/* tu_018 0x111b50-0x1132b8: medium; ~Ch (config/tu_map.tsv) */
#include "common.h"
#include "ffx/q0.h"
#include "ffx/r0.h"
#include "ffx/s0.h"
#include "ffx/v0.h"
#include "ffx/u0.h"

s32 func_00111B50(Chr *chr)
{
    return chr->w74C;
}

typedef struct ChrUpdateLinkView {
    struct ChrUpdateLinkView *next;
    s8 b04;
    s8 b05;
    u16 h06;
    s8 *value08;
    s8 *previous0C;
    s32 w10;
    s16 h14;
    s16 flags16;
    s16 previous18;
    s16 saved1A;
    s16 h1C;
    s16 h1E;
    u8 pad20[4];
    s8 b24;
    u8 pad25[3];
} ChrUpdateLinkView;

typedef struct ChrBoneS16Vec {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} ChrBoneS16Vec;

typedef struct ChrBoneRaw120 {
    ChrBoneS16Vec rot;
    ChrBoneS16Vec pos;
    ChrBoneS16Vec scl;
} ChrBoneRaw120;

typedef struct ChrMotionBone {
    u8 pad00[0xF0];
    float fF0;
    float fF4;
    float fF8;
    float fFC;
    float f100;
    float f104;
    float f108;
    float f10C;
    float f110;
    float f114;
    float f118;
    u8 pad11C[4];
    ChrBoneRaw120 raw120;
    u8 pad138[8];
} ChrMotionBone;

typedef struct ChrMotionExt {
    u16 h00;
    u8 pad002[0x19E];
    s64 flags;
    struct ChrMotionExt *p1A8;
    u8 pad1AC[0x20];
    ChrHdr *hdr;
    struct {
        u8 pad00[0x38];
        float f38;
    } *p1D0;
    u8 pad1D4[0x14C];
    ChrMotionBone *p320;
    u8 pad324[0x3FC];
    s32 w720;
    s32 w724;
    s32 w728;
    s32 w72C;
    s16 h730;
    s16 h732;
    s16 h734;
    u8 pad736[0x16];
    s32 w74C;
    s32 w750;
    ChrUpdateLinkView *p754;
    ChrUpdateLinkView *p758;
    s16 h75C;
    s16 h75E;
    s16 h760;
    s16 h762;
    u16 *p764;
    u8 pad768[0x80];
    s32 w7E8;
    s32 w7EC;
    u8 pad7F0[8];
    s8 b7F8;
    u8 pad7F9[3];
    u16 h7FC;
    u16 pad7FE;
    void *p800;
    u8 pad804[8];
    struct {
        s16 h00;
        s16 pad02;
        void *p04;
    } *p80C;
} ChrMotionExt;

static __inline__ float wrapMotionAngle(float radians)
{
    while (radians > 3.141592f) {
        radians -= 3.141592f * 2.0f;
    }
    while (radians < -3.141592f) {
        radians += 3.141592f * 2.0f;
    }
    return radians;
}

void func_00111B58(Chr *chr, s16 *arg1, s32 arg2, s32 arg3)
{
    ChrMotionExt *ce = (ChrMotionExt *)chr;
    register s16 *base __asm__("$10");
    s16 *f1;
    register s16 *f0 __asm__("$7");
    register s32 stride __asm__("$6");
    s32 bones;
    s32 i;
    s32 j;
    u8 unused[0x80];

    if (arg1 == 0) {
        return;
    }
    bones = arg1[1];
    base = arg1 + 8;
    {
        register s32 sh3 __asm__("$2") = arg3 >> 8;
        register u32 h0a __asm__("$4") = ce->hdr->h0A;
        sh3 <<= 1;
        __asm__ volatile("" : "+r"(sh3), "+r"(base), "+r"(h0a) : "r"(bones));
        {
            register s32 sh2 __asm__("$3") = arg2 >> 8;
            stride = arg1[0];
            sh2 <<= 1;
            f1 = (s16 *)((u8 *)base + sh3);
            arg1 = (s16 *)((u8 *)base + sh2);
        }
        __asm__("" : "+r"(arg1));
        f0 = arg1;
        if ((s32)h0a < bones) {
            bones = h0a;
        }
    }
    __asm__ volatile("");
    for (i = 0; i < bones; i++) {
        register s32 si __asm__("$3") = stride * i;
        register s16 *p0 __asm__("$5") = f0 + si * 9;
        register s16 *p1 __asm__("$10") = f1 + si * 9;
        ChrMotionBone *bone;
        if (ce->p764 != 0) {
            u32 idx = ce->p764[i + 4];
            if (idx == 0xFFFF) {
                continue;
            }
            bone = &ce->p320[idx];
        } else {
            bone = &ce->p320[i];
        }
        j = 0;
        {
            register s32 frac __asm__("$12") = arg2 & 0xFF;
            for (; j < 9; j++, p0 += stride, p1 += stride) {
                s32 val;
                if (frac != 0) {
                if (j < 3 ? j >= 0 : 0) {
                    s32 a = *p0;
                    s32 b = *p1;
                    s32 d;

                    a &= 0xFFF;
                    b &= 0xFFF;
                    d = b - a;
                    if (d >= 0x800) {
                        a += 0x1000;
                        d = b - a;
                    }
                    if (d < -0x7FF) {
                        b += 0x1000;
                        d = b - a;
                    }
                    val = a + ((d * frac) >> 8);
                } else {
                    val = *p0 + (((*p1 - *p0) * frac) >> 8);
                }
            } else {
                val = *p0;
            }
            switch (j) {
            case 0:
                bone->raw120.rot.x = val;
                break;
            case 1:
                bone->raw120.rot.y = val;
                break;
            case 2:
                bone->raw120.rot.z = val;
                break;
            case 3:
                bone->raw120.pos.x = val;
                break;
            case 4:
                bone->raw120.pos.y = val;
                break;
            case 5:
                bone->raw120.pos.z = val;
                break;
            case 6:
                bone->raw120.scl.x = val;
                break;
            case 7:
                bone->raw120.scl.y = val;
                break;
            case 8:
                bone->raw120.scl.z = val;
                break;
            }
            }
        }
    }
    switch (ce->b7F8) {
    case 1: {
        ChrMotionBone *b = ce->p320;
        ChrMotionBone *b2;
        b[25].raw120.rot = b[24].raw120.rot;
        b[25].raw120.pos = b[24].raw120.pos;
        b[25].raw120.scl = b[24].raw120.scl;
        b2 = ce->p320;
        b2[26].raw120.rot = b[24].raw120.rot;
        b2[26].raw120.pos = b[24].raw120.pos;
        b2[26].raw120.scl = b[24].raw120.scl;
        break;
    }
    case 2: {
        ChrMotionBone *b = ce->p320;
        b[43].raw120.rot = b[42].raw120.rot;
        b[43].raw120.pos = b[42].raw120.pos;
        b[43].raw120.scl = b[42].raw120.scl;
        break;
    }
    case 3: {
        ChrMotionBone *b = ce->p320;
        ChrMotionBone *b2;
        b[43].raw120.rot = b[42].raw120.rot;
        b[43].raw120.pos = b[42].raw120.pos;
        b[43].raw120.scl = b[42].raw120.scl;
        b2 = ce->p320;
        b2[44].raw120.rot = b[42].raw120.rot;
        b2[44].raw120.pos = b[42].raw120.pos;
        b2[44].raw120.scl = b[42].raw120.scl;
        break;
    }
    }
    {
        float scale = ce->p1D0->f38;
        for (i = 0; i < ce->hdr->h0A; i++) {
            ce->p320[i].fF0 = wrapMotionAngle((float)ce->p320[i].raw120.rot.x * 3.141592f * (1.0f / 2048.0f));
            ce->p320[i].fF4 = wrapMotionAngle((float)ce->p320[i].raw120.rot.y * 3.141592f * (1.0f / 2048.0f));
            ce->p320[i].fF8 = wrapMotionAngle((float)ce->p320[i].raw120.rot.z * 3.141592f * (1.0f / 2048.0f));
            ce->p320[i].f100 = (float)ce->p320[i].raw120.pos.x * scale;
            ce->p320[i].f104 = (float)ce->p320[i].raw120.pos.y * scale;
            ce->p320[i].f108 = (float)ce->p320[i].raw120.pos.z * scale;
            ce->p320[i].f110 = (float)ce->p320[i].raw120.scl.x * (1.0f / 4096.0f);
            ce->p320[i].f114 = (float)ce->p320[i].raw120.scl.y * (1.0f / 4096.0f);
            ce->p320[i].f118 = (float)ce->p320[i].raw120.scl.z * (1.0f / 4096.0f);
        }
    }
}

void func_00112100(Chr *chr, int mode)
{
    ChrUpdateLinkView *link = (ChrUpdateLinkView *)chr->w758;
    s32 i;

    while (link != 0) {
        for (i = 0; i < mode; i++) {
            if (link->h06 != 0) {
                link->h06--;
            } else {
                s8 c = *link->previous0C++;

                if (c & 0x80) {
                    s32 v = c & 0x3F;

                    if (c & 0x40) {
                        v |= *link->previous0C++ << 6;
                        link->h14 = v;
                    } else {
                        link->h06 = v;
                    }
                } else {
                    c = (c << 25) >> 25;
                    link->h14 = c;
                }
            }
            link->previous18 = link->flags16;
            link->flags16 += link->h14;
        }
        link = link->next;
    }
}

void func_001121C8(Chr *chr)
{
    ChrUpdateLink *link;

    /* DEBT(CAST): relocated integer offset is a list pointer at this point. */
    link = (ChrUpdateLink *)chr->w758;
    if (link != 0)
    {
        do
        {
            link->saved1A = (u16) link->flags16;
            link->previous0C = (s32) link->value08;
            link->h06 = 0;
            link->flags16 = 0U;
            link->h14 = 0;
            link = link->next;
        } while (link != 0);
    }
    func_00112100(chr, 1);
    link = (ChrUpdateLink *)chr->w758;
    if (link != 0)
    {
        do
        {
            link->previous18 = (u16) link->saved1A;
            link = link->next;
        } while (link != 0);
    }
    chr->w7E8 = 1;
}

void Ch_MotionRemappingFcurve(Chr *chr, int d)
{
    int i;
    s32 *p;

    if (chr->w758 != 0) {
        chr->w758 += d;
        p = chr->p754;
        for (i = 0; i < chr->hdr->h0A * 9; i++, p += 10) {
            if (*p != 0) {
                *p += d;
            }
        }
    }
}

typedef struct MotionFcurveHdr {
    s16 h00;
    s16 h02;
    s16 h04;
    s16 h06;
    s32 w08;
    s32 w0C;
    s32 w10;
} MotionFcurveHdr;

void Ch_MotionSetupFcurve(Chr *chr, void *arg)
{
    ChrMotionExt *ce = (ChrMotionExt *)chr;
    MotionFcurveHdr *hdr = (MotionFcurveHdr *)arg;
    u64 *bits;
    register u16 *data __asm__("$7");
    u64 cur_bits;
    s32 bits_left;
    ChrUpdateLinkView *head;
    ChrUpdateLinkView *p;
    s32 bones;
    s32 i;

    if (hdr == 0) {
        return;
    }
    {
        register s32 fps __asm__("$4") = hdr->h04;
        register s32 data_off __asm__("$3");
        bits = (u64 *)((u8 *)hdr + hdr->w08);
        data_off = hdr->w0C;
        bones = hdr->h02;
        ce->w7EC = fps;
        data = (u16 *)((u8 *)hdr + data_off);
    }
    bits_left = 0;
    cur_bits = 0;
    head = 0;
    p = ce->p754;
    if (hdr->h06 != 0) {
        ce->h7FC = hdr->h06;
        ce->p800 = (u8 *)hdr + hdr->w10;
    } else {
        ce->p800 = 0;
    }
    if (ce->hdr->h0A < bones) {
        bones = ce->hdr->h0A;
    }
    for (i = 0; i < bones * 9; i++, p++) {
        if (bits_left == 0) {
            cur_bits = *bits++;
            bits_left = 32;
        }
        p->b04 = cur_bits & 3;
        switch (p->b04) {
        case 0:
            p->h1C = 0;
            break;
        case 1:
            p->h1C = 0x1000;
            break;
        case 2:
            p->h1C = *data++;
            break;
        case 3:
            p->b05 = (i % 9) < 3;
            p->h06 = 0;
            p->flags16 = 0;
            p->h14 = 0;
            p->value08 = (s8 *)(data + 1);
            p->previous0C = (s8 *)(data + 1);
            p->next = head;
            head = p;
            data += (s16)*data / 2;
            break;
        }
        p->b24 = 1;
        cur_bits >>= 2;
        bits_left--;
    }
    ce->p758 = head;
    func_00112100(chr, 1);
    p = ce->p758;
    while (p != 0) {
        p->previous18 = p->flags16;
        p = p->next;
    }
    ce->w7E8 = 1;
}

static inline int _ch_HokanAngle(int cur, int tgt, int n)
{
    int d;

    cur &= 0xFFF;
    d = (cur - tgt) & 0xFFF;
    if (d != 0) {
        if (d < 0x800) {
            cur -= d / n;
        } else {
            cur += (0x1000 - d) / n;
        }
    }
    return cur;
}

#define HOKAN_LIN(q, n)                         \
    {                                           \
        int d_ = (q)->h1C - (q)->h1E;           \
        if (d_ != 0) {                          \
            (q)->h1E += d_ / (n);               \
        }                                       \
    }

void Ch_MotionCalcHokan(Chr *chr, int n)
{
    ChrMotionExt *ce = (ChrMotionExt *)chr;
    ChrUpdateLinkView *p;
    int i;

    if ((int)(ce->flags >> 16) & 1) {
        for (p = ce->p758; p != 0; p = p->next) {
            if (p->b05 != 0) {
                p->h1E = _ch_HokanAngle(p->h1E, p->h1C, n);
            } else {
                HOKAN_LIN(p, n);
            }
            p->b24 = 1;
        }
    } else {
        for (i = 0, p = ce->p754; i < ce->hdr->h0A; i++, p += 9) {
            p[0].h1E = _ch_HokanAngle(p[0].h1E, p[0].h1C, n);
            p[1].h1E = _ch_HokanAngle(p[1].h1E, p[1].h1C, n);
            p[2].h1E = _ch_HokanAngle(p[2].h1E, p[2].h1C, n);
            HOKAN_LIN(&p[3], n);
            HOKAN_LIN(&p[4], n);
            HOKAN_LIN(&p[5], n);
            HOKAN_LIN(&p[6], n);
            HOKAN_LIN(&p[7], n);
            HOKAN_LIN(&p[8], n);
            p[0].b24 = p[1].b24 = p[2].b24 = p[3].b24 = p[4].b24 = p[5].b24 = p[6].b24 = p[7].b24 = p[8].b24 = 1;
        }
        if (n == 1) {
            ce->flags |= 0x10000;
        }
    }
}

void func_001127E0(Chr *chr, s16 v)
{
    chr->h732 = v;
}

s16 func_001127E8(Chr *chr)
{
    return chr->h730;
}

s8 Ch_GetWaitMotion(Chr *chr)
{
    return chr->b742;
}

typedef struct ChrFrameView {
    u8 pad000[0x1A0];
    union {
        s64 flags;
        s16 h;
    } u1A0;
    u8 pad1A8[0x57C];
    s32 w724;
    s32 w728;
    s32 w72C;
    s16 h730;
    s16 h732;
    s16 h734;
    u8 pad736[0x16];
    s32 w74C;
    s32 w750;
    s32 w754;
    s32 w758;
    s16 h75C;
    s16 h75E;
    s16 h760;
    s16 h762;
    u8 pad764[0x84];
    s32 w7E8;
    s32 w7EC;
} ChrFrameView;

s32 Ch_IncrementFrame(Chr *chr)
{
    ChrFrameView *fv = (ChrFrameView *)chr;
    s32 end;

    if (fv->w74C < 0) {
        fv->w74C = 0;
    }
    end = fv->w728;
    if (((fv->w74C + fv->h762 + 0x1FF) >> 8) > ((end + 1) >> 8)) {
        if (fv->h730 == 1) {
            fv->h734 = 0;
            fv->w74C = end & 0xFFFFFF00U;
            return 1;
        }
    }
    while (fv->w74C > end) {
        if (fv->h730 != 0) {
            if (--fv->h730 != 0) {
                fv->w74C -= fv->w72C;
            } else {
                fv->w74C = end & 0xFFFFFF00U;
                fv->h734 = 0;
                fv->h760 = 0;
                return 1;
            }
        } else {
            if (fv->w72C == 0) {
                fv->w74C = fv->w724;
                return 1;
            }
            fv->w74C -= fv->w72C;
        }
    }
    return 0;
}

void Ch_MotionApply(Chr *chr)
{
    ChrFrameView *fv = (ChrFrameView *)chr;
    s32 f74C = fv->w74C;
    s32 frame = (f74C + 0x1FF) >> 8;
    s32 end = (fv->w728 + 1) >> 8;
    s32 diff;
    ChrUpdateLinkView *link;

    fv->w750 = f74C;
    if (frame > end) {
        if (fv->h730 == 1) {
            frame = end;
        } else {
            frame -= fv->w72C >> 8;
        }
    }
    diff = frame - fv->w7E8;
    if (diff < 0) {
        func_001121C8(chr);
        diff = frame - 1;
    }
    if (fv->w7E8 < frame) {
        func_00112100(chr, diff);
        fv->w7E8 += diff;
    }
    f74C &= 0xFF;
    link = (ChrUpdateLinkView *)fv->w758;
    if (f74C != 0) {
        while (link != 0) {
            if (link->b05 != 0) {
                s32 a = link->previous18;
                s32 b = link->flags16;
                s32 d;

                a &= 0xFFF;
                b &= 0xFFF;
                d = b - a;
                if (d >= 0x800) {
                    a += 0x1000;
                    d = b - a;
                }
                if (d < -0x7FF) {
                    b += 0x1000;
                    d = b - a;
                }
                link->h1C = a + ((d * f74C) >> 8);
            } else {
                link->h1C = link->previous18 + (((link->flags16 - link->previous18) * f74C) >> 8);
            }
            link = link->next;
        }
    } else {
        while (link != 0) {
            link->h1C = link->flags16;
            link = link->next;
        }
    }
}

typedef struct ChrVmSetupView {
    s32 w00;
    s32 w04;
    s32 w08;
    s32 w0C;
    s32 w10;
    s32 w14;
    s16 h18;
    s16 h1A;
    s16 h1C;
    u8 pad1E[0x10];
    s16 h2E;
} ChrVmSetupView;

void Ch_MotionSetupFcurve(Chr *chr, void *arg);

s32 func_00112A70(Chr *chr, void *arg, s32 id, s32 x, s32 y)
{
    ChrFrameView *fv = (ChrFrameView *)chr;
    ChrVmSetupView *vm = (ChrVmSetupView *)((u8 *)chr + 0x718);

    fv->w7EC = 0x1E00;
    Ch_MotionSetupFcurve(chr, arg);
    vm->w0C = x;
    if (y < 0) {
        y = *(s16 *)arg << 8;
    }
    vm->w14 = y - x;
    vm->w10 = y - 1;
    if (vm->h1A == -1) {
        vm->h18 = id;
    } else {
        vm->h18 = vm->h1A;
    }
    vm->h1A = -1;
    fv->h760 = 0x100;
    fv->w74C = vm->w0C;
    fv->h75E = vm->h2E;
    if (fv->h75E == 0) {
        fv->h75E = 1;
    }
    fv->u1A0.flags &= ~0x10000L;
    vm->h1C = 1;
}

void Ch_AnimCopy2(Chr *chr)
{
    ChrMotionExt *ce = (ChrMotionExt *)chr;
    float scale = ce->p1D0->f38;
    s32 remap_cnt = 0;
    ChrUpdateLinkView *p;
    s32 i;

    p = ce->p754;
    if (ce->p764 != 0) {
        remap_cnt = ce->p764[1];
    }
    for (i = 0; i < ce->hdr->h0A; i++, p += 9) {
        ChrMotionBone *bone;

        if (ce->p764 != 0) {
            u32 idx;
            if (i >= remap_cnt) {
                break;
            }
            idx = ce->p764[i + 4];
            if (idx == 0xFFFF) {
                continue;
            }
            bone = &ce->p320[idx];
        } else {
            bone = &ce->p320[i];
        }
        if (p[0].b24 != 0) {
            p[0].b24 = 0;
            bone->fF0 = wrapMotionAngle((float)p[0].h1E * 3.141592f * (1.0f / 2048.0f));
        }
        if (p[1].b24 != 0) {
            p[1].b24 = 0;
            bone->fF4 = wrapMotionAngle((float)p[1].h1E * 3.141592f * (1.0f / 2048.0f));
        }
        if (p[2].b24 != 0) {
            p[2].b24 = 0;
            bone->fF8 = wrapMotionAngle((float)p[2].h1E * 3.141592f * (1.0f / 2048.0f));
        }
        if (p[3].b24 != 0) {
            p[3].b24 = 0;
            bone->f100 = (float)p[3].h1E * scale;
        }
        if (p[4].b24 != 0) {
            p[4].b24 = 0;
            bone->f104 = (float)p[4].h1E * scale;
        }
        if (p[5].b24 != 0) {
            p[5].b24 = 0;
            bone->f108 = (float)p[5].h1E * scale;
        }
        if (p[6].b24 != 0) {
            p[6].b24 = 0;
            bone->f110 = (float)p[6].h1E * (1.0f / 4096.0f);
        }
        if (p[7].b24 != 0) {
            p[7].b24 = 0;
            bone->f114 = (float)p[7].h1E * (1.0f / 4096.0f);
        }
        if (p[8].b24 != 0) {
            p[8].b24 = 0;
            bone->f118 = (float)p[8].h1E * (1.0f / 4096.0f);
        }
    }
}

s8 func_00112EE8(void)
{
    return Sg_GetKeepFps();
}

void func_00112F08(int a)
{
    Sg_SetKeepFps(a);
}

s32 func_00112F10(Chr *chr, s32 v)
{
    s32 old = FLAGS_BIT(chr, 20);

    FLAGS_SET(chr, 20, v);
    return old;
}

s32 func_00112F40(Chr *chr)
{
    return FLAGS_BIT(chr, 20);
}

void func_00112F58(s32 v)
{
    D_003038B8 = v;
}

s32 func_00112F68(void)
{
    return D_003038B8;
}

s32 Ch_SeqFrame(Chr *chr);
typedef struct { u64 a, b; } BoneQ16;

#define ce ((ChrMotionExt *)chr)
void func_00112F78(Chr *chr, s32 apply)
{
    s32 step;
    ChrMotionBone *src;
    ChrMotionBone *dst;

    if (FLAGS_BIT(ce, 6)) {
        s32 n;

        if (ce->p80C == 0) {
            return;
        }
        if (!FLAGS_BIT(ce, 31)) {
            Ch_IncrementFrame(chr);
            step = (ce->h760 * ce->h75C) >> 8;
            step = step * ce->w7EC / 0x1E00;
            if (D_003038B8 != 0) {
                step /= 2;
            }
            goto apply;
        }
        step = ce->h760;
        if (D_003038B8 != 0) {
            step /= 2;
        }
        ce->w74C += step;
        while (ce->w74C >= ce->p80C->h00 << 8) {
            ce->w74C -= ce->p80C->h00 << 8;
        }
        while (ce->w74C < 0) {
            ce->w74C += ce->p80C->h00 << 8;
        }
        n = (ce->w74C >> 8) + 1;
        while (n >= ce->p80C->h00) {
            n -= ce->p80C->h00;
        }
        while (n < 0) {
            n += ce->p80C->h00;
        }
        func_00111B58(chr, ce->p80C->p04, ce->w74C, n);
    } else if (ce->w720 != 0) {
        step = (ce->h760 * ce->h75C) >> 8;
            step = step * ce->w7EC / 0x1E00;
        if (FLAGS_BIT(ce, 20)) {
            if (Sg_GetKeepFps() != 0) {
                step = (u32)(step * D_00307F38) >> 8;
            }
        }
        ce->h762 = step;
        Ch_SeqFrame(chr);
        if (D_003038B8 != 0) {
            step /= 2;
        }
        if (apply != 0) {
apply:
            Ch_MotionApply(chr);
            Ch_MotionCalcHokan(chr, ce->h75E);
            Ch_AnimCopy2(chr);
            if (ce->h75E >= 2) {
                ce->h75E--;
                if (ce->h75E <= 0) {
                    ce->h75E = 1;
                }
            }
        }
        ce->w74C += step;
    }
    if (ce->p1A8 != 0) {
        if ((u32)(ce->h00 - 0x403D) < 5) {
            /* DEBT(FAKE): the two nested do { } while (0) emit no code; their loop notes only raise the
             * reference weight of chr (loop depth) so the global allocator ranks chr ahead of step (chr=s0, step=s1). */
            do { do {
            src = &ce->p1A8->p320[9];
            dst = &ce->p320[1];
            *(BoneQ16 *)&dst->fF0 = *(BoneQ16 *)&src->fF0;
            dst = &ce->p320[2];
            src = &ce->p1A8->p320[10];
            *(BoneQ16 *)&dst->fF0 = *(BoneQ16 *)&src->fF0;
            dst = &ce->p320[3];
            src = &ce->p1A8->p320[11];
            *(BoneQ16 *)&dst->fF0 = *(BoneQ16 *)&src->fF0;
        } while (0); } while (0);
        }
    }
}
#undef ce
