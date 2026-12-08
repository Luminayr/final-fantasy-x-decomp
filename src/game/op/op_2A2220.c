/* tu_320 0x2a2220-0x2a43d8: medium; ~opu_rgba_en (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: misc. engine helpers (see w10.h). */
#include "common.h"
#include "vu0.h"
#include "ffx/q7.h"
#include "ffx/w10.h"
#include "ffx/t6.h"
#include "ffx/v6.h"

void func_002A2558(Chr *a0, int a1, s32 a2);
void func_002A26B0(Chr *a0, int a1, s32 a2);
void opus_chara_status_rgb_set(Chr *, s32);
void func_00110C30(Chr *, s32, float);
void _op2_Ch_DrawCalcShade(Chr *, float *, float *, float *) __asm__("Ch_DrawCalcShade");
float _op2_Ch_DrawGetModelAlpha(Chr *, s32) __asm__("Ch_DrawGetModelAlpha");

#define OP_CLAMP_RGBA(out, base, off) \
    { \
        register u32 _c255 __asm__("$2"); \
        VU0_LQC2(31, off, base); \
        _c255 = 0x437F0000U; \
        __asm__ volatile("" : "+r"(_c255)); \
        VU0_CTC2_NI(21, _c255); \
        VU0_OP("vsub.xyzw $vf30, $vf0, $vf0"); \
        VU0_OP("vminii.xyzw $vf31, $vf31, I"); \
        VU0_OP("vmax.xyzw $vf31, $vf31, $vf30"); \
        VU0_OP("vftoi0.xyzw $vf31, $vf31"); \
        VU0_QMFC2_NI(out, 31); \
        MMI_OP2Z("ppach", out, out); \
        MMI_OP2Z("ppacb", out, out); \
    }

s16 *func_002A2220(ScriptThread *th, s16 *pc)
{
    register ScriptSub *sub __asm__("$18") = th->sub;
    register u32 lim __asm__("$2") = 0x01AFFFFFU;
    register u16 flags __asm__("$8") = th->flags;
    register u32 is_hi __asm__("$9") = (u32)sub > lim;
    register Chr **hd __asm__("$4") = owu_chr_hd;
    Chr *chr = hd[sub->b18];
    s32 a1;
    float f;

    switch (flags & 0xF000) {
    case 0x0000:
        {
            register u32 b800 __asm__("$2") = flags & 0x800;
            if (b800 == 0 && !is_hi) {
                goto set_rgb10;
            }
        }
        {
            register u32 rgba __asm__("$7");
            OP_CLAMP_RGBA(rgba, sub, 0x40);
            __asm__("" : "+r"(rgba));
            pc += 1;
            func_002A2558(chr, rgba, *(s8 *)((u8 *)th + 0x21E));
        }
        break;
    case 0x3000:
        {
            register u32 rgba __asm__("$2");
            register s32 idx __asm__("$2") = opus_get_chr_status_index(chr, 0, 0);
            register u8 *st __asm__("$4") = (u8 *)owu_chr_status;
            idx <<= 5;
            st = (u8 *)((u32)idx + (u32)st);
            OP_CLAMP_RGBA(rgba, sub, 0x40);
            *(u32 *)(st + 0x18) = rgba;
            __asm__ volatile("" ::: "memory");
            a1 = *(s8 *)((u8 *)th + 0x21E);
            goto call_rgb_set;
        }
    set_rgb10:
        {
            register u32 rgba __asm__("$2");
            register s32 idx __asm__("$2");
            register u8 *st __asm__("$4");
            __asm__("" : "+r"(is_hi));
            idx = opus_get_chr_status_index(chr, 0, 0);
            st = (u8 *)owu_chr_status;
            idx <<= 5;
            st = (u8 *)((u32)idx + (u32)st);
            OP_CLAMP_RGBA(rgba, sub, 0x40);
            *(u32 *)(st + 0x10) = rgba;
            a1 = *(s8 *)((u8 *)th + 0x21E);
        }
    call_rgb_set:
        opus_chara_status_rgb_set(chr, a1);
        pc += 1;
        break;
    case 0x5000:
        {
            register s32 o1 __asm__("$2") = pc[1];
            register s32 o2 __asm__("$3") = pc[2];
            register float *p1 __asm__("$2") = (float *)((u8 *)sub + o1);
            register float *p2 __asm__("$3");
            a1 = (s32)*p1;
            p2 = (float *)((u8 *)sub + o2);
            __asm__("" : "+r"(p2));
            f = *p2;
        }
        goto set_alpha;
    case 0x1000:
        f = (float)pc[2];
        a1 = pc[1];
        goto set_alpha;
    case 0x2000:
        {
            register s32 o2 __asm__("$2") = pc[2];
            register float *p2 __asm__("$2") = (float *)((u8 *)sub + o2);
            __asm__("" : "+r"(p2));
            f = *p2;
            __asm__("" : "+r"(pc) : "f"(f));
            a1 = pc[1];
        }
    set_alpha:
        f *= 0.0078125f;
        if (f < 0.0f) {
            f = 0.0f;
        }
        if (f > 1.99f) {
            f = 1.99f;
        }
        pc += 3;
        func_00110C30(chr, a1, f);
        break;
    case 0x4000:
        {
            register u32 rgba __asm__("$2");
            _op2_Ch_DrawCalcShade(chr, (float *)th, (float *)((u8 *)th + 4), (float *)((u8 *)th + 8));
            *(float *)((u8 *)th + 0x0C) = _op2_Ch_DrawGetModelAlpha(chr, 0);
            func_002B5978((float *)th, (float *)th, 256.0f);
            OP_CLAMP_RGBA(rgba, th, 0);
            *(u32 *)((u8 *)sub + 0xC8) = rgba;
            pc += 1;
        }
        break;
    case 0x6000:
        {
            register u32 rgba __asm__("$7");
            OP_CLAMP_RGBA(rgba, sub, 0x40);
            __asm__("" : "+r"(rgba));
            pc += 1;
            func_002A26B0(chr, rgba, *(s8 *)((u8 *)th + 0x21E));
        }
        break;
    }
    return pc;
}

void Ch_SetShadeCol(Chr *, int, float, float, float);
void func_00110540(Chr *, int, float);

void func_002A2558(Chr *a0, int a1, s32 a2)
{
    float vec[0x100];
    register float *vp __asm__("$16") = vec;
    int idx;
    u8 *st;
    int h0e;
    register u32 t __asm__("$2");

    __asm__("" : "+r"(vp));
    idx = opus_get_chr_status_index(a0, 0, 0);
    st = (u8 *)owu_chr_status + (idx << 5);
    h0e = *(u16 *)(st + 0xE);
    MMI_OP2Z("pextlb", t, a1);
    MMI_OP2Z("pextlh", t, t);
    VU0_QMTC2_NI(31, t);
    VU0_OP("vitof0.xyzw $vf31, $vf31");
    VU0_SQC2(31, 0, vp);
    {
        register u32 cmax __asm__("$2") = 0x437F0000U;
        register u32 cscale __asm__("$3");
        __asm__("" : "+r"(cmax));
        cscale = 0x3C000000U;
        VU0_CTC2_NI(21, cmax);
        VU0_QMTC2_NI(29, cscale);
    }
    VU0_LQC2(31, 0, vp);
    VU0_OP("vmulx.xyzw $vf31, $vf31, $vf29x");
    VU0_OP("vsub.xyzw $vf30, $vf0, $vf0");
    VU0_OP("vminii.xyzw $vf31, $vf31, I");
    VU0_OP("vmax.xyzw $vf31, $vf31, $vf30");
    VU0_SQC2(31, 0, vp);
    Ch_SetShadeCol(a0, 0, vec[0], vec[1], vec[2]);
    func_00110540(a0, 0, vec[3]);
    if (a2 != 0 && h0e < 0x20) {
        a0 = (Chr *)MsGetWeaponHandle(h0e, 0);
        if (a0 != 0) {
            Ch_SetShadeCol(a0, 0, vec[0], vec[1], vec[2]);
            func_00110540(a0, 0, vec[3]);
        }
        a0 = (Chr *)MsGetWeaponHandle(h0e, 1);
        if (a0 != 0) {
            Ch_SetShadeCol(a0, 0, vec[0], vec[1], vec[2]);
            func_00110540(a0, 0, vec[3]);
        }
    }
}

void func_002A26B0(Chr *a0, int a1, s32 a2)
{
    float vec[0x100];
    register float *vp __asm__("$16") = vec;
    int idx;
    u8 *st;
    int h0e;
    register u32 t __asm__("$2");
    Chr *h;

    idx = opus_get_chr_status_index(a0, 0, 0);
    st = (u8 *)owu_chr_status + (idx << 5);
    h0e = *(u16 *)(st + 0xE);
    MMI_OP2Z("pextlb", t, a1);
    MMI_OP2Z("pextlh", t, t);
    VU0_QMTC2_NI(31, t);
    VU0_OP("vitof0.xyzw $vf31, $vf31");
    VU0_SQC2(31, 0, vp);
    {
        register u32 cmax __asm__("$2") = 0x437F0000U;
        register u32 cscale __asm__("$3") = 0x3C000000U;
        VU0_CTC2_NI(21, cmax);
        VU0_QMTC2_NI(29, cscale);
    }
    VU0_LQC2(31, 0, vp);
    VU0_OP("vmulx.xyzw $vf31, $vf31, $vf29x");
    VU0_OP("vsub.xyzw $vf30, $vf0, $vf0");
    VU0_OP("vminii.xyzw $vf31, $vf31, I");
    VU0_OP("vmax.xyzw $vf31, $vf31, $vf30");
    VU0_SQC2(31, 0, vp);
    if (a2 != 0 && h0e < 0x20) {
        h = (Chr *)MsGetWeaponHandle(h0e, 0);
        if (h != 0) {
            Ch_SetShadeCol(h, 0, vec[0], vec[1], vec[2]);
            func_00110540(h, 0, vec[3]);
        }
        h = (Chr *)MsGetWeaponHandle(h0e, 1);
        if (h != 0) {
            Ch_SetShadeCol(h, 0, vec[0], vec[1], vec[2]);
            func_00110540(h, 0, vec[3]);
        }
    }
}

void opus_chara_status_rgb_set(Chr *a0, s32 a1)
{
    float vec[0x100];
    register float *vp __asm__("$16") = vec;
    int idx;
    u8 *st;
    u16 h0e;
    register u32 c1 __asm__("$2");
    register u32 c2 __asm__("$3");
    register u32 cscale __asm__("$2");

    idx = opus_get_chr_status_index(a0, 0, 0);
    st = (u8 *)owu_chr_status + (idx << 5);
    h0e = *(u16 *)(st + 0xE);
    c1 = *(u32 *)(st + 0x10);
    MMI_OP2Z("pextlb", c1, c1);
    MMI_OP2Z("pextlh", c1, c1);
    VU0_QMTC2_NI(31, c1);
    VU0_OP("vitof0.xyzw $vf31, $vf31");
    c2 = *(u32 *)(st + 0x18);
    MMI_OP2Z("pextlb", c2, c2);
    MMI_OP2Z("pextlh", c2, c2);
    VU0_QMTC2_NI(30, c2);
    VU0_OP("vitof0.xyzw $vf30, $vf30");
    cscale = 0x38800000U;
    VU0_QMTC2_NI(29, cscale);
    VU0_OP("vmul.xyz $vf31, $vf30, $vf31");
    VU0_OP("vmulx.xyz $vf31, $vf31, $vf29x");
    VU0_SQC2(31, 0, vp);
    func_00110530(a0, vec[0], vec[1], vec[2]);
    if (a1 != 0) {
        a0 = (Chr *)MsGetWeaponHandle(h0e, 0);
        if (a0 != 0) {
            func_00110530(a0, vec[0], vec[1], vec[2]);
        }
        a0 = (Chr *)MsGetWeaponHandle(h0e, 1);
        if (a0 != 0) {
            func_00110530(a0, vec[0], vec[1], vec[2]);
        }
    }
}

void *op_malloc(void *, int);
void op_free(void *, void *);
void Sg_LightGetDir(int, void *);
void Sg_LightGetColor(int, void *);
s32 Sg_LightSetDir(int, void *);
s32 Sg_LightSetColor(int, void *);

s16 *opu_ffxlight(AnimCtx *o, s16 *p)
{
    void *obj300 = (u8 *)o + 0x300;
    register u8 *t __asm__("$20") = o->p220;
    register u8 *buf __asm__("$16");

    switch (o->h21A & 0xF000) {
    case 0x0000: {
        u8 *m = op_malloc(*(void **)((u8 *)o + 0x3A8), 0x80);
        *(u8 **)(t + 0xBC) = m;
        buf = m;
        Sg_LightGetDir(0, buf + 0x00);
        Sg_LightGetDir(1, buf + 0x20);
        Sg_LightGetDir(2, buf + 0x40);
        Sg_LightGetColor(0, buf + 0x10);
        Sg_LightGetColor(1, buf + 0x30);
        Sg_LightGetColor(2, buf + 0x50);
        Sg_LightGetColor(3, buf + 0x70);
        p += 1;
        break;
    }
    case 0x1000:
        buf = *(u8 **)(t + 0xBC);
        Sg_LightSetDir(0, buf + 0x00);
        Sg_LightSetDir(1, buf + 0x20);
        Sg_LightSetDir(2, buf + 0x40);
        Sg_LightSetColor(0, buf + 0x10);
        Sg_LightSetColor(1, buf + 0x30);
        Sg_LightSetColor(2, buf + 0x50);
        Sg_LightSetColor(3, buf + 0x70);
        op_free(*(void **)((u8 *)o + 0x3A8), *(void **)(t + 0xBC));
        *(void **)(t + 0xBC) = 0;
        p += 1;
        break;
    case 0x2000:
        buf = *(u8 **)(t + 0xBC);
        if (buf != 0) {
            u8 *volatile lp[6];
            u8 *dst = (u8 *)o;
            s16 *sp = p;
            u8 *src;
            int i;

            {
                register u8 *v __asm__("$2");
                v = (u8 *)o + 0x10; lp[5] = v;
                v = (u8 *)o + 0x20; lp[0] = v;
                v = (u8 *)o + 0x30; lp[2] = v;
                v = (u8 *)o + 0x40; lp[3] = v;
                v = (u8 *)o + 0x50; lp[4] = v;
                v = (u8 *)o + 0x70; lp[1] = v;
            }
            for (i = 0; i < 4; i++) {
                if (sp[1] != 0) {
                    register u32 sc __asm__("$3");
                    src = (u8 *)opus_no_get(obj300, (ScriptSub *)t, sp[1]);
                    VU0_LQC2(16, 0x90, t);
                    VU0_LQC2(17, 0x90, src);
                    VU0_OP("vsub.xyzw $vf31, $vf16, $vf17");
                    VU0_SQC2(31, 0x0, dst);
                    sc = 0x38000000U;
                    VU0_QMTC2_NI(12, sc);
                    VU0_LQC2(31, 0x30, src);
                    VU0_OP("vmulw.xyz $vf31, $vf31, $vf31w");
                    VU0_OP("vmulx.xyz $vf31, $vf31, $vf12x");
                    VU0_SQC2(31, 0x10, dst);
                } else {
                    register u_long128 qv __asm__("$2");
                    qv = *(u_long128 *)(buf + 0x00);
                    *(u_long128 *)((u8 *)sp + 0x00) = qv;
                    qv = *(u_long128 *)(buf + 0x10);
                    *(u_long128 *)((u8 *)sp + 0x10) = qv;
                }
                func_002DCEC8(dst, dst);
                {
                    float f = *(float *)(src + 0x4C);
                    u32 sc1 = 0x3B800000U;
                    register u32 fi __asm__("$3");
                    u32 c1;
                    VU0_QMTC2_NI(12, sc1);
                    MIPS_MFC1(fi, f);
                    VU0_QMTC2_NI(13, fi);
                    VU0_LQC2(16, 0x0, dst);
                    VU0_LQC2(17, 0x0, buf);
                    VU0_OP("vsub.xyzw $vf31, $vf16, $vf17");
                    VU0_OP("vmulx.xyz $vf31, $vf31, $vf13x");
                    VU0_OP("vmulx.xyz $vf31, $vf31, $vf12x");
                    VU0_OP("vadd.xyz $vf31, $vf31, $vf17");
                    VU0_OP("vmove.w $vf31, $vf0");
                    VU0_SQC2(31, 0x0, dst);
                    c1 = 0x3F800000U;
                    VU0_CTC2_NI(21, c1);
                    VU0_OP("vsub.xyzw $vf30, $vf0, $vf0");
                    VU0_LQC2(16, 0x10, dst);
                    VU0_LQC2(17, 0x10, buf);
                    VU0_OP("vsub.xyzw $vf31, $vf16, $vf17");
                    VU0_OP("vmulx.xyz $vf31, $vf31, $vf13x");
                    VU0_OP("vmulx.xyz $vf31, $vf31, $vf12x");
                    VU0_OP("vadd.xyz $vf31, $vf31, $vf17");
                    VU0_OP("vminii.xyzw $vf31, $vf31, I");
                    VU0_OP("vmax.xyzw $vf31, $vf31, $vf30");
                    VU0_OP("vmove.w $vf31, $vf0");
                    VU0_SQC2(31, 0x10, dst);
                }
                sp += 1;
                dst += 0x20;
                buf += 0x20;
            }
            Sg_LightSetDir(0, (u8 *)o + 0x00);
            Sg_LightSetColor(0, lp[5]);
            Sg_LightSetDir(1, lp[0]);
            Sg_LightSetColor(1, lp[2]);
            Sg_LightSetDir(2, lp[3]);
            Sg_LightSetColor(2, lp[4]);
            Sg_LightSetColor(3, lp[1]);
        }
        p += 5;
        break;
    case 0x3000:
        func_002A2C68();
        p += 1;
        break;
    case 0x4000:
        opus_ffxfocus_free();
        p += 1;
        break;
    }
    return p;
}

void opus_ffxfocus_free(void) {
    if (D_00703FF0.flag8) {
        Sg_EnFocus(D_00703FF0.val9);
        D_00703FF0.flag8 = 0;
    }
}

void func_002A2C68(void) {
    s32 v = Sg_EnFocus(0);

    if (!D_00703FF0.flag8) {
        D_00703FF0.val9 = v;
        D_00703FF0.flag8 = 1;
    }
}

typedef struct {
    u16 h00;
    u8 pad02[0x1D];
    s8 b1F;
} TcTexHdr;

typedef struct {
    u8 pad00[0x60];
    s8 used[8];
    u8 pad68[0x18];
    void *tex[16];
    void *clut[16];
} TcPool;

extern TcPool _tc_D_00703E20 __asm__("D_00703E20");
extern s8 D_00373680[];
extern char D_005755E8[];
extern char D_00575618[];

void _tc_func_002D02E8(int src, int a, int b) __asm__("func_002D02E8");
int func_002963E0(int idx);
int func_00296430(int idx);
int func_002CF880(void *tex, int a);
int func_002CF8D0(void *clut, int a);
void func_002B4BA8(int src, int tex_id, int clut_id, int a, int b);
void func_002EA328(int code);
void op_oef2_texture_load(void *tex, int flag);
void op_oef2_clut_load(void *clut, int flag);
void op_oef2_tex_clut_ovl_clear(u32 mask);

s16 *opu_tc_load(AnimCtx *o, s16 *p)
{
    int arg = p[1];
    u8 *t = o->p220;
    u16 flags = *(u16 *)((u8 *)o + 0x21A);
    register int c8 __asm__("$5") = 8;
    register u32 mask __asm__("$7") = 0x80000000U;
    int src = *(int *)((u8 *)o + (t[0x1E] << 2) + 0x360);
    register int idx __asm__("$19");

    if (flags & 0x800) {
        mask = c8;
    }

    switch (flags & 0xF000) {
    case 0x0000:
        {
            register u32 a1_ __asm__("$5") = (u16)arg;
            register u32 a2_ __asm__("$6") = a1_;
            __asm__("" : "+r"(a2_) : "r"(p));
            _tc_func_002D02E8(src, a1_, a2_);
        }
        p += 2;
        __asm__("" : "+r"(p));
        break;
    case 0x1000:
        if (D_00764990.mirror != 0 && (D_2008250.h40 & 2) && (u32)p <= 0x01FFFFFFU) {
            p += 2;
            break;
        }
        idx = func_00296390(src);
        if (idx < 0) {
            goto err;
        }
        if (_tc_D_00703E20.used[idx] != 0) {
            p += 2;
            break;
        }
        {
            s8 used_mask = 0;
            s8 bit;
            register int i __asm__("$4");

            for (i = 0; i < 8; i++) {
                used_mask |= _tc_D_00703E20.used[i];
            }
            bit = D_00373680[arg];
            for (i = 0; i < 2; i++) {
                if ((used_mask & bit) == 0) {
                    goto found_slot;
                }
                bit <<= 1;
            }
            goto err;
        found_slot:
            {
                register u8 *base __asm__("$2") = (u8 *)&_tc_D_00703E20;
                register int off0 __asm__("$4") = idx * 8;
                register u8 *clut_b __asm__("$5") = base + 0xC0;
                register u8 *tex_b __asm__("$6") = base + 0x80;
                __asm__("" : "+r"(base), "+r"(clut_b), "+r"(tex_b));
                base = base + idx;
                __asm__ volatile("");
                {
                    register int off0_c __asm__("$3") = off0;
                    __asm__("" : "+r"(base), "+r"(off0_c));
                    *(s8 *)(base + 0x60) = bit;
                    __asm__ volatile("");
                    {
                        register int off1 __asm__("$4") = off0 | 4;
                        register void **c0 __asm__("$2");
                        register void **c1 __asm__("$5");
                        register void **t0 __asm__("$3");
                        __asm__ volatile("" : "+r"(off1));
                        c0 = (void **)((u32)off0_c + (u32)clut_b);
                        c1 = (void **)((u32)off1 + (u32)clut_b);
                        __asm__ volatile("" : "+r"(c0), "+r"(c1));
                        t0 = (void **)((u32)off0_c + (u32)tex_b);
                        __asm__("" : "+r"(t0));
                        *t0 = 0;
                        __asm__ volatile("");
                        {
                            register void **t1 __asm__("$4") = (void **)((u32)off1 + (u32)tex_b);
                            __asm__("" : "+r"(t1));
                            *c0 = 0;
                            *t1 = 0;
                            *c1 = 0;
                        }
                    }
                }
            }
            __asm__("" : : "r"(idx));
            p += 2;
            break;
        }
    case 0x2000:
        {
            register s16 *p_next __asm__("$5");
            if (D_00764990.mirror != 0 && (D_2008250.h40 & 2) && (u32)p <= 0x01FFFFFFU) {
                p_next = p + 2;
                goto adv2;
            }
            idx = func_00296390(src);
            if (idx < 0) {
                goto err;
            }
            if ((_tc_D_00703E20.used[idx] & 0x80) == 0) {
                int t0 = func_002963E0(idx);
                int t1;
                TcTexHdr *tex;
                TcTexHdr *clut;

                if (t0 == 0) {
                    goto err;
                }
                t1 = func_00296430(idx);
                if (t1 == 0) {
                    goto err;
                }
                tex = (TcTexHdr *)op_oef2_a_get(src, 2, arg);
                clut = (TcTexHdr *)op_oef2_a_get(src, 3, arg);
                if (tex->b1F == 0) {
                    u32 tex_id = tex->h00 & 0x3FFF;
                    int a = func_002CF880(tex, t0);
                    u32 clut_id = clut->h00;
                    int b = func_002CF8D0(clut, t1);
                    func_002B4BA8(src, tex_id, clut_id, a, b);
                }
                {
                    register u8 *pool __asm__("$10") = (u8 *)&_tc_D_00703E20;
                    register int off __asm__("$3");
                    register u8 *tex_p __asm__("$2");
                    register void **tp __asm__("$7");
                    register int ii __asm__("$4");
                    register void **tp_cur __asm__("$9");
                    __asm__("" : "+r"(pool));
                    off = idx * 8;
                    tex_p = pool + 0x80;
                    __asm__ volatile("" : "+r"(tex_p));
                    p_next = p + 2;
                    __asm__ volatile("" : "+r"(p_next));
                    tp = (void **)((u32)off + (u32)tex_p);
                    __asm__ volatile("" : "+r"(tp));
                    ii = 0;
                    tp_cur = tp;
                    do {
                        register int off_s __asm__("$8") = off;
                        register void **tp_s __asm__("$6") = tp_cur;
                        if (*tp == 0) {
                            register u8 *cptr __asm__("$2") = pool + off;
                            __asm__("" : "+r"(cptr));
                            *tp_cur = tex;
                            *(void **)(cptr + 0xC0) = clut;
                            break;
                        }
                        ii++;
                        tp_cur = tp_s + 1;
                        off = off_s + 4;
                        tp++;
                    } while (ii < 2);
                }
            } else {
                p_next = p + 2;
            }
        adv2:
            p = p_next;
            break;
        err:
            if (D_00764990.mirror != 0) {
                func_00120108(D_005755E8);
                p_next = p + 2;
                goto adv2;
            } else {
                func_00120108(D_00575618);
                func_002EA328(1);
            }
        }
    case 0x3000:
        if (func_002D0570(mask) != 0) {
            *((u8 *)o + 0x210) = 1;
        } else {
            p += 1;
        }
        break;
    case 0x4000:
        _tc_func_002D02E8(src, (u16)arg, (u16)p[2]);
        p += 3;
        break;
    case 0x5000:
        p += 2;
        op_oef2_texture_load(op_oef2_a_get(src, 2, arg), 1);
        op_oef2_clut_load(op_oef2_a_get(src, 3, arg), 1);
        break;
    case 0x6000:
        op_oef2_tex_clut_ovl_clear(mask);
        p += 1;
        break;
    }
    return p;
}

void Ch_ClutCreate(Chr *chr);
void *func_001175D8(Chr *chr, int idx, int *n);
void op_free(void *heap, void *p);
#define HEAP(o) (*(void **)((u8 *)(o) + 0x3A8))

/* DEBT(CAST): script stream read as s16 words, raw byte offsets */
s16 *opu_clut_load(AnimCtx *o, s16 *p)
{
    u8 *t = o->p220;
    Chr *chr = owu_chr_hd[t[0x18]];
    int src = *(int *)((u32)o + (t[0x1E] << 2) + 0x360);
    int n;
    u8 *x;

    switch ((s16)o->h21A & 0xF000) {
    case 0:
        op_oef2_clut_load(op_oef2_a_get(src, 3, p[1]), 1);
        p += 2;
        break;
    case 0x1000:
        Ch_ClutCreate(chr);
        n = op_chara_hsv_size_get(chr);
        if (n != 0) {
            op_free(HEAP(o), *(void **)(t + 0xBC));
            *(void **)(t + 0xBC) = op_malloc(HEAP(o), n);
            func_002A3BD8(chr, *(T6_PackBuf **)(t + 0xBC));
        } else {
            *(int *)(t + 0xBC) = 0;
        }
        p += 1;
        break;
    case 0x2000:
        if (*(int *)(t + 0xBC) != 0) {
            op_chara_hsv(chr, *(T6_PackBuf **)(t + 0xBC), (int)*(float *)(t + 0x40), (int)*(float *)(t + 0x44),
                         (int)*(float *)(t + 0x48), (int)*(float *)(t + 0x3C));
        }
        p += 1;
        break;
    case 0x5000:
        if (*(int *)(t + 0xBC) != 0) {
            u8 *e = (u8 *)&owu_chr_status[opus_get_chr_status_index(chr, 0, 0)];
            int v = e[0x17];

            e[0x17] = v & 0xFE;
            op_chara_hsv(chr, *(T6_PackBuf **)(t + 0xBC), (int)*(float *)(t + 0x40), (int)*(float *)(t + 0x44),
                         (int)*(float *)(t + 0x48), (int)*(float *)(t + 0x3C));
            e[0x17] = v;
        }
        p += 1;
        break;
    case 0x3000:
        if (*(int *)(t + 0xBC) != 0) {
            op_free(HEAP(o), *(void **)(t + 0xBC));
            *(int *)(t + 0xBC) = 0;
        }
        Ch_ClutDispose(chr);
        p += 1;
        break;
    case 0x4000: {
        u8 *s = (u8 *)op_oef2_a_get(src, 9, p[2]);
        int i;

        x = func_001175D8(chr, p[1], &n);
        for (i = 0; i < n; i += 16) {
            *(u_long128 *)(x + i) = *(u_long128 *)(s + i);
        }
        p += 3;
        break;
    }
    case 0x6000: {
        int v = p[1];
        int *s;
        u8 *big;
        u8 *d;

        p += 2;
        s = op_oef2_a_get(src, 3, v);
        big = op_malloc(HEAP(o), 0x20000);
        d = big + ((v & 7) << 14);
        *(u_long128 *)(d + 0x2000) = *(u_long128 *)s;
        func_002A3EC8(d, (void *)s[1], (u32)((u16 *)s)[1] >> 2);
        x = d + 0x1000;
        op_hsv_to_rgba(x, d, (u32)((u16 *)s)[1] >> 2, (int)*(float *)(t + 0x40), (int)*(float *)(t + 0x44),
                       (int)*(float *)(t + 0x48), (int)*(float *)(t + 0x3C));
        d += 0x2000;
        *(u8 **)(d + 4) = x;
        op_oef2_clut_load((int *)d, 1);
        op_free(HEAP(o), big);
        break;
    }
    }
    return p;
}

void *Ch_TextureGetImagePtr(Chr *chr, int idx, int *w, int *h);

/* DEBT(CAST): script stream read as s16 words, raw byte offsets */
s16 *opu_texture_load(AnimCtx *o, s16 *p)
{
    u8 *t = o->p220;
    int src = *(int *)((u32)o + (t[0x1E] << 2) + 0x360);
    Chr *chr = owu_chr_hd[t[0x18]];
    int *s;
    u_long128 *d;
    int w[2];
    int n;
    int i;

    switch ((s16)o->h21A & 0xF000) {
    case 0:
        op_oef2_texture_load(op_oef2_a_get(src, 2, p[1]), 1);
        p += 2;
        break;
    case 0x1000:
        op_et_tex_load_triger(1);
        p += 1;
        break;
    case 0x2000:
        op_et_tex_load_triger(0);
        p += 1;
        break;
    case 0x4000:
        s = op_oef2_a_get(src, 9, p[2]);
        d = Ch_TextureGetImagePtr(chr, p[1], &w[0], &w[1]);
        n = w[0] * w[1];
        for (i = 0; i < n; i += 16) {
            *(u_long128 *)((u8 *)d + i) = *(u_long128 *)((u8 *)s + i);
        }
        p += 3;
        break;
    case 0x5000:
        func_0010B9B8(chr, 0);
        p += 1;
        break;
    }
    return p;
}

u16 *func_002A3600(W10Ctx *c, u16 *pc) {
    W10Actor *a;

    a = c->actor;
    switch (c->h21A & 0xF000) {
    case 0:
        a->hA8 = 0;
        a->bBB = 7;
        pc++;
        opus_draw_on(&c->list300, c->h214);
        break;
    case 0x1000:
        pc++;
        func_002AEFB8(a);
        break;
    }
    return pc;
}

extern int func_002CFA20(int, void *, int, int, int, int, int, int, int, int);
extern void func_002A38A0(AnimCtx *, u8 *, int);
extern void func_002B2E50(void *, int, int, int);
extern void func_002CF040(void *, int);
extern void func_002CF1D0(void *, int);

s16 *func_002A3678(AnimCtx *o, s16 *p)
{
    u8 *t = o->p220;

    switch ((s16)o->h21A & 0xF000) {
    case 0: {
        u32 v = ((u16 *)p)[2];
        void *tex;
        u16 *q;
        u16 lo;
        u16 hi;

        if (v & 0x8000) {
            v = (v & 0x3FFF) + 0x1A00;
        }
        tex = op_oef2_a_get(*(int *)((u32)o + (t[0x1E] << 2) + 0x360), 2, p[1]);
        q = (u16 *)((u8 *)p + ((u16 *)p)[3]);
        lo = q[0];
        hi = q[1];
        *(int *)((u8 *)o + 0x354) = func_002CFA20(*(int *)((u8 *)o + 0x354), tex, v, (hi << 16) | lo, p[4],
                                                  (int)*(float *)(t + 0x40), (int)*(float *)(t + 0x44),
                                                  *(int *)(t + 0xC8), t[0xC2], t[0xC3]);
        p += 5;
        break;
    }
    case 0x1000:
        func_002A38A0(o, t, p[1]);
        p += 2;
        break;
    case 0x2000:
        func_002A3B38();
        p += 1;
        break;
    case 0x3000:
        func_002B2730(0);
        func_002A2C68();
        p += 1;
        break;
    case 0x6000:
        func_002B2E50((void *)func_002B2730, 0, 0, 1);
        p += 1;
        break;
    case 0x7000:
        func_002B2730((int)*(float *)(t + p[1]) << 8);
        p += 2;
        break;
    case 0x4000:
        func_002CF040(&p[2], p[1] << 16);
        p += 9;
        break;
    case 0x5000:
        func_002CF1D0(&p[2], p[1] << 16);
        p += 9;
        break;
    }
    return p;
}

extern u8 _a38_gsenv[] __asm__("D_006F2CE0");
extern void *_a38_D_003F395C __asm__("D_003F395C");

/* DEBT(ORDER)/DEBT(REG): the original builds this GS packet with every value in a fixed register and the stores
 * interleaved by hand-scheduled constants; B() pins a value and keeps the statement order (it emits nothing). */
#define A38_B(x) __asm__ volatile("" : "+r"(x))
#define A38_S() __asm__ volatile("")
#define A38_FTOI(r, off) \
    r = *(u32 *)(t + off); \
    VU0_QMTC2_NI(31, r); \
    VU0_OP("vftoi0.xyzw $vf31, $vf31"); \
    VU0_QMFC2_NI(r, 31)
#define A38_Q(off) (*(u64 *)((u8 *)p + (off)))
#define A38_W(off) (*(u32 *)((u8 *)p + (off)))
#define A38_F(off) (*(float *)((u8 *)p + (off)))
#define A38_T(off) (*(u_long128 *)((u8 *)p + (off)))

void func_002A38A0(AnimCtx *p, u8 *t, int flag)
{
    u8 *g = _a38_gsenv;
    u16 fba;
    register u64 q2 __asm__("$2");
    register s32 r2 __asm__("$2");
    register s32 r3 __asm__("$3");
    register u64 q4 __asm__("$4");
    register s32 r4 __asm__("$4");
    register s32 r5 __asm__("$5");
    register s32 r6 __asm__("$6");
    register u64 q7 __asm__("$7");
    register s32 r8 __asm__("$8");
    register s32 r9 __asm__("$9");
    register u64 q10 __asm__("$10");
    register s32 r11 __asm__("$11");
    register s32 r12 __asm__("$12");
    register s32 r13 __asm__("$13");
    register s32 r14 __asm__("$14");
    register s32 r15 __asm__("$15");
    register u64 e __asm__("$16");
    register float f0 __asm__("$f0");
    register float f1 __asm__("$f1");
    register u_long128 t2 __asm__("$2");
    register u_long128 t3 __asm__("$3");

    fba = *(u64 *)(g + 0x20) & 0x1FF;
    if (flag == 0) {
        if (fba != 0) {
            fba = 0xD00;
        }
    } else {
        if (fba != 0) {
            fba = 0;
        } else {
            fba = 0xD00;
        }
    }
    q2 = 0x9000000000000001UL;
    A38_B(q2);
    q4 = 0x264020000UL;
    A38_B(q4);
    A38_Q(0x10) = q2;
    A38_S();
    q4 = fba | q4;
    A38_B(q4);
    r5 = 5;
    A38_B(r5);
    r2 = 0xD;
    A38_B(r2);
    A38_FTOI(r6, 0x34);
    A38_Q(0x30) = r5;
    A38_S();
    A38_Q(0x60) = q4;
    A38_S();
    r6 = r6 * r2;
    A38_B(r6);
    r3 = 0x3F;
    A38_B(r3);
    q7 = 8;
    A38_B(q7);
    r8 = 0x30003;
    A38_B(r8);
    r9 = 0x47;
    A38_B(r9);
    q10 = 0xA0800D0;
    A38_B(q10);
    r11 = 0x4C;
    A38_B(r11);
    r12 = 6;
    A38_B(r12);
    e = 0xEEEEEEEEEEUL;
    A38_B(e);
    A38_Q(0x28) = r3;
    A38_S();
    r2 = 0x8000;
    A38_B(r2);
    A38_Q(0x38) = q7;
    A38_S();
    A38_FTOI(r5, 0x90);
    A38_Q(0x40) = r8;
    A38_S();
    A38_FTOI(r4, 0x94);
    A38_Q(0x48) = r9;
    A38_S();
    r5 += r2;
    A38_B(r5);
    A38_Q(0x50) = q10;
    A38_S();
    r4 += r2;
    A38_B(r4);
    A38_Q(0x58) = r11;
    A38_S();
    r14 = 0x3B;
    A38_B(r14);
    A38_Q(0x68) = r12;
    A38_S();
    A38_FTOI(r3, 0x30);
    A38_Q(0x18) = e;
    A38_S();
    r3 <<= 4;
    A38_B(r3);
    A38_Q(0x20) = 0;
    A38_S();
    r15 = r5 - r3;
    A38_B(r15);
    f0 = 1.0f;
    __asm__ volatile("" : "+f"(f0));
    r12 = 0x42;
    A38_B(r12);
    r2 = t[0xCB];
    A38_B(r2);
    r13 = 1;
    A38_B(r13);
    A38_Q(0x78) = r14;
    A38_S();
    r11 = 0x14;
    A38_B(r11);
    A38_Q(0x70) = r2;
    A38_S();
    q10 = 0x019F000001FF0000UL;
    A38_B(q10);
    f1 = 0.8125f;
    __asm__ volatile("" : "+f"(f1));
    r9 = 0x40;
    A38_B(r9);
    r2 = t[0xC2];
    A38_B(r2);
    q7 = 0x502B400000000001UL;
    A38_B(q7);
    r8 = 0x42412;
    A38_B(r8);
    r14 = r4 - r6;
    A38_B(r14);
    A38_W(0x80) = r2;
    A38_S();
    r5 += r3;
    A38_B(r5);
    r4 += r6;
    A38_B(r4);
    r3 = 1;
    A38_B(r3);
    r2 = t[0xC3];
    A38_B(r2);
    A38_W(0x88) = r12;
    A38_S();
    A38_W(0x84) = r2;
    A38_S();
    A38_Q(0x90) = r13;
    A38_S();
    A38_Q(0x98) = r11;
    A38_S();
    A38_Q(0xA0) = q10;
    A38_S();
    A38_Q(0xA8) = r9;
    A38_S();
    A38_Q(0xB0) = q7;
    A38_S();
    A38_Q(0xB8) = r8;
    A38_S();
    A38_F(0xF4) = f1;
    A38_S();
    A38_F(0xF8) = f0;
    A38_S();
    A38_W(0xE0) = r15;
    A38_S();
    A38_F(0xC8) = f0;
    A38_S();
    A38_F(0xF0) = f0;
    A38_S();
    A38_W(0xC0) = 0;
    A38_S();
    A38_W(0xC4) = 0;
    A38_S();
    A38_W(0xE4) = r14;
    A38_S();
    A38_W(0x100) = r5;
    A38_S();
    A38_W(0x104) = r4;
    A38_S();
    A38_W(0x108) = r3;
    A38_S();
    A38_W(0xE8) = r3;
    A38_S();
    A38_W(0xEC) = 0;
    A38_S();
    A38_W(0x10C) = 0;
    A38_S();
    r2 = *(u32 *)(t + 0xC8);
    MMI_OP2Z("pextlb", r2, r2);
    MMI_OP2Z("pextlh", r2, r2);
    MMI_ASM_SQ(2, 0xD0, p);
    t3 = *(u_long128 *)(g + 0x20);
    A38_B(t3);
    q2 = 0x5000000000008001UL;
    A38_B(q2);
    A38_Q(0x110) = q2;
    A38_S();
    r6 = 0x70000016;
    A38_B(r6);
    A38_T(0x130) = t3;
    A38_S();
    {
        register int z0 __asm__("$4");
        register int z1 __asm__("$5");
        z0 = 0;
        A38_B(z0);
        A38_Q(8) = 0;
        A38_S();
        z1 = 0;
        A38_B(z1);
        t2 = *(u_long128 *)(g + 0x60);
        A38_B(t2);
        A38_Q(0x118) = e;
        A38_S();
        A38_T(0x120) = t2;
        A38_S();
        A38_Q(0) = r6;
        A38_S();
        t2 = *(u_long128 *)(g + 0x70);
        A38_B(t2);
        A38_T(0x140) = t2;
        A38_S();
        t3 = *(u_long128 *)(g + 0x50);
        A38_B(t3);
        A38_T(0x150) = t3;
        A38_S();
        t2 = *(u_long128 *)(g + 0x80);
        A38_B(t2);
        A38_T(0x160) = t2;
        func_002DA610(z0, z1);
    }
    func_002DBA28(_a38_D_003F395C, (s32)p - (s32)0x80000000);
    func_002DA610(0, 0);
}


void func_002A3B38(void) {
    func_002B2748(0, 0);
}

s32 op_chara_hsv_size_get(Chr *a) {
    s32 total = 0;
    s32 n = func_00117BB8(a);
    s32 i;

    if (n == 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        total += Ch_ClutGetSize(a, i) << 3;
    }
    total = (total + 0xF) & 0xFFFFFFF0;
    if (total != 0) {
        return total + 0x20;
    }
    return 0;
}

void func_002A3BD8(Chr *chr, T6_PackBuf *buf)
{
    int n;
    u8 *dst;
    int i;
    int len;

    if (op_get_chr_status_stone(chr) == 0) {
        dst = buf->data;
        buf->n = n = func_00117BB8(chr);
        for (i = 0; i < n; i++) {
            buf->len[i] = len = Ch_ClutGetSize(chr, i);
            if (len != 0) {
                dst = func_002A3EC8(dst, func_00117C18(chr, i), len);
            }
        }
    }
}

void op_chara_hsv(Chr *chr, T6_PackBuf *buf, int a, int b, int c, int d)
{
    u8 *src;
    int n;
    int i;
    int len;

    if (op_get_chr_status_stone(chr) == 0) {
        n = buf->n;
        src = buf->data;
        for (i = 0; i < n; i++) {
            len = buf->len[i];
            if (len != 0) {
                src = op_hsv_to_rgba(Ch_ClutGetPtr((int)chr, i), src, len, a, b, c, d); /* DEBT(TYPE): funcs.h takes s32 */
            }
        }
    }
}

void func_002A3D88(u32 *dst, u32 *src, int count, int a3, int t0, int t1, int t2)
{
    u32 *d;
    u32 *s;
    void *buf;
    int n;

    buf = (void *)func_002B3888(0x800); /* DEBT(CAST): int vs void* */
    d = dst;
    s = src;
    n = count / 256;
    while (n > 0) {
        func_002A3EC8(buf, s, 0x100);
        s += 0x100;
        op_hsv_to_rgba(d, buf, 0x100, a3, t0, t1, t2);
        d += 0x100;
        n--;
    }
    n = count / 256;
    if (count == n * 256) {
        func_002A3EC8(buf, s, 0);
        op_hsv_to_rgba(d, buf, 0, a3, t0, t1, t2);
    }
    func_002B39C0(0x800);
}

typedef struct OpHsv {
    s16 h;
    s16 s;
    s16 v;
    s16 a;
} OpHsv;

u8 *func_002A3EC8(u8 *dst, void *src, s32 n)
{
    OpHsv *out = (OpHsv *)dst;
    u8 *in = src;
    int r, g, b;
    int max, min, d;
    int h, s;
    long i; /* DEBT(TYPE): the counter is decremented as a 64-bit value */

    for (i = n; i > 0; i--) {
        if (*(u32 *)in == 0) {
            *(u64 *)out = 0;
        } else {
            r = in[0];
            g = in[1];
            b = in[2];
            if (r >= g) {
                max = r;
            } else {
                max = g;
            }
            if (r <= g) {
                min = r;
            } else {
                min = g;
            }
            if (max < b) {
                max = b;
            }
            if (b < min) {
                min = b;
            }
            d = max - min;
            if (d == 0) {
                s = 0;
                h = 0;
            } else {
                if (max == 0) {
                    s = 0;
                } else {
                    s = (d << 8) / max;
                }
                if (r == max) {
                    h = ((g - b) << 7) / d;
                } else if (g == max) {
                    h = ((b - r) << 7) / d + 0x100;
                } else {
                    h = ((r - g) << 7) / d + 0x200;
                }
            }
            out->h = h;
            out->s = s;
            out->v = max;
            out->a = in[3];
        }
        in += 4;
        out++;
    }
    return (u8 *)out;
}

u8 *_impl_op_hsv_to_rgba(u8 *dst, void *src_p, long n, int hue_deg, int arg4, int arg5, int arg6) __asm__("op_hsv_to_rgba");
u8 *_impl_op_hsv_to_rgba(u8 *dst, void *src_p, long n, int hue_deg, int arg4, int arg5, int arg6)
{
    OpHsv *src = (OpHsv *)src_p;
    long r, g, b;
    long s_ofs = arg4;
    long v_ofs = arg5;
    long blend = arg6;
    long target_h = (int)((float)hue_deg / (16.0f / 3.0f)) % 0x300;

    if (blend > 0x100) {
        blend = 0x100;
    } else if (blend < 0) {
        blend = 0;
    }

    for (; n > 0; n--, dst += 4, src++) {
        if (*(u64 *)src == 0) {
            *(u32 *)dst = 0;
        } else {
            long h = src->h;
            long s;
            long v;
            long hi;
            long f;
            long p;
            long q;
            long t;

            if (h < target_h) {
                p = target_h - h;
                if (p >= 0x180) {
                    h += 0x300;
                }
            } else {
                p = h - target_h;
                if (p >= 0x180) {
                    target_h += 0x300;
                }
            }

            h += ((target_h - h) * blend) / 256;
            if (h >= 0x300) {
                h -= 0x300;
            } else if (h < 0) {
                h += 0x300;
            }

            s = src->s + s_ofs;
            if (s > 0x100) {
                s = 0x100;
            } else if (s < 0) {
                s = 0;
            }

            v = src->v + v_ofs;
            if (v >= 0x100) {
                v = 0xFF;
            } else if (v < 0) {
                v = 0;
            }

            hi = h / 128;
            f = h - (hi << 7);
            p = (v * (0x100 - s)) / 256;
            q = (v * (0x8000 - s * f)) / 32768;
            t = (v * (0x8000 - s * (0x80 - f))) / 32768;

            if (hi == 0) {
                r = v;
                g = t;
                b = p;
            } else if (hi == 1) {
                r = q;
                g = v;
                b = p;
            } else if (hi == 2) {
                r = p;
                g = v;
                b = t;
            } else if (hi == 3) {
                r = p;
                g = q;
                b = v;
            } else if (hi == 4) {
                r = t;
                g = p;
                b = v;
            } else if (hi == 5) {
                r = v;
                g = p;
                b = q;
            }

            dst[0] = r;
            dst[1] = g;
            dst[2] = b;
            dst[3] = src->a;
        }
    }
    return (u8 *)src;
}

void func_002A4318(s32 a, s16 b) {
    func_002D07A0(a, b);
}

void opus_all_clut_dispose(void) {
    s32 i;

    for (i = 0; i < 0xD0; i++) {
        if (owu_chr_status[i].chr != 0) {
            Ch_ClutDispose(owu_chr_status[i].chr);
        }
    }
}

u16 *func_002A4380(AnimCtx *o, u16 *p)
{
    AnimTgt *t = o->p220;

    switch ((s16)o->h21A & 0xF000) { /* DEBT(TYPE): read as signed here, h21A is declared u16 */
    case 0:
        t->hB8 = p[1];
        t->b19 &= 0x7F;
        break;
    case 0x1000:
        t->hB8 = p[1];
        t->b19 |= 0x80;
        break;
    }
    return p + 2;
}
