/* tu_063 0x135e88-0x1365d0: low; ~Atel (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/q1.h"
#include "ffx/r0.h"
#include "ffx/u0.h"

extern float D_0058D160[16];
extern float D_0058D1A0[16];
void func_002DCF48(void *dst, void *src);

void AtelSetSndCameraPos(void)
{
    float mat[16];
    int old;
    Sys3D8 *ctrl;

    func_001A9EE0(D_0058D1A0);
    D_0058D1E0 = -1;
    old = AtelChangeCurrentCtrl(0);
    ctrl = (Sys3D8 *)AtelGetCurCtrlWork();
    if (ctrl->hA != 0xFFFF) {
        ActorState *st;

        func_002DCF48(mat, D_0058D1A0);
        st = AtelGetPosWorkAdrs(AtelGetBasicWork(ctrl->hA));
        mat[12] = st->x;
        mat[13] = st->y;
        mat[14] = st->z;
        func_002DCF48(D_0058D160, mat);
    } else {
        func_002DD0C0(D_0058D160, D_0058D1A0);
    }
    AtelSetCurrentCtrl(old);
}

void func_00135F50(void) {
    D_0058D1E0 = -1;
}

extern float func_002D5AE8(void *p0, void *p1, void *p2);
extern void func_00142FF0(s32 id, float *x, float *y, float *z);
extern s32 func_00148A38(s32 id);
extern void func_001430B0(s32 id, float *x, float *y, float *z);
extern void SndSepVolumeDirect(s32 id, s32 vol);
extern void SndSepPanDirect(s32 id, s32 pan);
extern void SndSepPlay(s32 id, s32 pan, s32 vol);

typedef struct {
    u16 flags;
    u8 b02;
    u8 b03;
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
} Snd3dParam;

typedef struct {
    s32 w0;
    Snd3dParam *param;
    union {
        u16 id;
        struct {
            float x, y, z;
            float x2, y2, z2;
        } pos;
    } u;
    u8 b20;
    u8 b21;
    u8 pad22[2];
} Snd3dWork;

extern u_long128 D_0058D150;

void func_00135F60(int a, int b, int c)
{
    float v0[4];
    float v1[4];
    float v2[4];
    register Snd3dWork *w __asm__("$19") = (Snd3dWork *)a;
    Snd3dParam *param;
    s32 flags;
    register float t __asm__("$f4");
    float dist;
    float angle;
    float s;
    s32 vol;
    s32 pan;

    param = w->param;
    if (w->w0 == 0 || param == 0) {
        return;
    }
    flags = param->flags;
    v0[3] = 1.0f;
    if (flags & 4) {
        if (D_0058D1E0 != 1) {
            float *m = D_0058D160;
            VU0_LQC2(16, 0, m);
            VU0_LQC2(17, 0x10, m);
            VU0_LQC2(18, 0x20, m);
            VU0_LQC2(19, 0x30, m);
        }
        D_0058D1E0 = 1;
    } else {
        if (D_0058D1E0 != 0) {
            float *m = D_0058D1A0;
            VU0_LQC2(16, 0, m);
            VU0_LQC2(17, 0x10, m);
            VU0_LQC2(18, 0x20, m);
            VU0_LQC2(19, 0x30, m);
        }
        D_0058D1E0 = 0;
    }
    if (flags & 2) {
        u16 id = w->u.id;
        s32 kind;
        func_00142FF0(id, &v0[0], &v0[1], &v0[2]);
        kind = func_00148A38(id);
        if (kind == 2 || kind == 5) {
            func_001430B0(id, &v1[0], &v1[1], &v1[2]);
            flags |= 1;
        }
    } else {
        float x = w->u.pos.x;
        float y = w->u.pos.y;
        float z = w->u.pos.z;
        v0[0] = x;
        v0[1] = y;
        v0[2] = z;
        if (flags & 1) {
            float x2 = w->u.pos.x2;
            float y2 = w->u.pos.y2;
            float z2 = w->u.pos.z2;
            v1[0] = x2;
            v1[1] = y2;
            v1[2] = z2;
        }
    }
    VU0_LQC2(24, 0, v0);
    VU0_OP("vmulax.xyzw ACC, $vf16, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf17, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf19, $vf24w");
    if (flags & 1) {
        v1[3] = 1.0f;
        VU0_LQC2(25, 0, v1);
        VU0_OP("vmulax.xyzw ACC, $vf16, $vf25x");
        VU0_OP("vmadday.xyzw ACC, $vf17, $vf25y");
        VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf25z");
        VU0_OP("vmaddw.xyzw $vf25, $vf19, $vf25w");
        VU0_SQC2(24, 0, v0);
        VU0_SQC2(25, 0, v1);
        t = func_002D5AE8(&D_0058D150, v0, v1);
    } else {
        VU0_OP("vaddx.xyzw $vf25, $vf24, $vf0x");
        t = 0.0f;
    }
    VU0_SQC2(24, 0, v0);
    v2[1] = t;
    v2[0] = 1.0f - t;
    VU0_LQC2(26, 0, v2);
    VU0_OP("vmulax.xyz ACC, $vf24, $vf26x");
    VU0_OP("vmaddy.xyz $vf24, $vf25, $vf26y");
    VU0_SQC2(24, 0, v0);
    if (flags & 0x8000) {
        VU0_OP("vmul.xyzw $vf26, $vf24, $vf24");
        VU0_OP("vaddz.x $vf26, $vf26, $vf26z");
        VU0_OP("vsqrt Q, $vf26x");
    } else {
        VU0_OP("vmul.xyzw $vf26, $vf24, $vf24");
        VU0_OP("vaddy.x $vf26, $vf26, $vf26y");
        VU0_OP("vaddz.x $vf26, $vf26, $vf26z");
        VU0_OP("vsqrt Q, $vf26x");
    }
    VU0_OP("vwaitq");
    VU0_OP("vaddq.x $vf26, $vf0, Q");
    VU0_SQC2(26, 0, v2);
    dist = v2[0];
    angle = func_002D4520(0.0f, 0.0f, v0[2], v0[0]);
    if (angle > 1.5707963705062866f) {
        angle = 3.1415927410125732f - angle;
    }
    if (angle < -1.5707963705062866f) {
        angle = -3.1415927410125732f - angle;
    }
    if (dist <= param->f10) {
        s = 0.0f;
    } else if (dist >= param->f14 || param->f14 == param->f10) {
        s = 1.0f;
    } else {
        s = (dist - param->f10) / (param->f14 - param->f10);
        s = (s < 0.0f) ? 0.0f : ((s > 1.0f) ? 1.0f : s);
    }
    s *= param->f04;
    angle *= s;
    {
        register float min_d __asm__("$f4") = param->f08;
        if (dist < min_d) {
            vol = (s32)((float)param->b03 * D_0058D1E4);
        } else {
            register float max_d __asm__("$f5") = param->f0C;
            if (dist > max_d || max_d == min_d) {
                vol = (s32)((float)param->b02 * D_0058D1E4);
            } else {
                register float u __asm__("$f4") = (dist - min_d) / (max_d - min_d);
                register float d __asm__("$f0") = D_0058D1E4;
                u = (float)param->b03 * (1.0f - u) + (float)param->b02 * u;
                vol = (s32)(u * d);
                vol = (vol < 0) ? 0 : ((vol >= 0x80) ? 0x7F : vol);
            }
        }
    }
    pan = (s32)((angle + 3.1415927410125732f) * 127.0f / 6.2831854820251465f);
    pan = (pan < 0) ? 0 : ((pan > 127) ? 127 : pan);
    if (c <= 2) {
        vol = 0;
    }
    if (b == 0) {
        SndSepVolumeDirect(w->w0, vol);
        SndSepPanDirect(w->w0, pan);
        w->b21 = vol;
    } else {
        SndSepPlay(w->w0, pan, vol);
        w->b21 = vol;
    }
    w->b20 = pan;
}

void func_00136428(int a, int b) {
    func_00135F60(a, b, 0x100);
}

void func_00136430(float v) {
    D_0058D1E4 = v;
}

void func_00136440(float v) {
    D_0058D1E8 = v;
}

/* DEBT(CAST): this table uses signed address comparisons and an integer-address helper interface. */
void func_00136450(void)
{
    Q1F0Ent *next;
    Q1F0Ent *entry;
    float value;

    value = D_0058D1E4 + D_0058D1E8;
    D_0058D1E4 = value;
    if (value < 0.0f)
    {
        D_0058D1E4 = 0.0f;
    }
    if (D_0058D1E4 > 1.0f)
    {
        D_0058D1E4 = 1.0f;
    }
    AtelSetSndCameraPos();
    next = D_0058D1F0;
    entry = D_0058D1F0;
    do
    {
        next++;
        func_00135F60((s32) entry, 0, 0x100);
        entry = next;
    } while ((s32) next < (s32) (D_0058D1F0 + 16));
}

void *AtelGetSnd3dWork(s32 id) {
    s32 n;

    if (id >= 0) {
        if (id > 15) {
            n = 15;
        } else {
            n = id;
        }
    } else {
        n = 0;
    }
    return &D_0058D1F0[n];
}

void func_00136520(int i)
{
    int idx;
    Q1F0Ent *e;

    if (i >= 0) {
        if (i > 15) {
            idx = 15;
        } else {
            idx = i;
        }
    } else {
        idx = 0;
    }
    e = &D_0058D1F0[idx];
    e->w0 = 0;
    e->w4 = 0;
    e->b20 = 0;
    e->b21 = 0;
}

void AtelClearSnd3dWorkAll(void) {
    int i;

    for (i = 0; i < 16; i++) {
        func_00136520(i);
    }
    D_0058D1E4 = 0;
    D_0058D1E8 = 0;
}

extern u_long128 D_0058D150;

void AtelInitCalcSound(void)
{
    AtelClearSnd3dWorkAll();
    VU0_STORE_VF0(&D_0058D150);
}
