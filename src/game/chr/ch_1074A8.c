/* tu_008 0x1074a8-0x10ad70: low; ~Ch (config/tu_map.tsv) */
#define Ch_ElemCalcQuaternion _hdr_Ch_ElemCalcQuaternion
#define tex_anim_no_set _hdr_tex_anim_no_set
#define Ch_ElemGetAttr _hdr_Ch_ElemGetAttr
#include "common.h"
#include "ffx/q0.h"
#include "ffx/r0.h"
#include "ffx/u0.h"
#include "ffx/g0.h"
#include "ffx/v0.h"
#undef Ch_ElemCalcQuaternion
#undef tex_anim_no_set
#undef Ch_ElemGetAttr

s32 func_001074A8(s32 i)
{
    return D_0057E9B0[i];
}

void func_001074C0(s32 i, s32 v)
{
    D_0057E9B0[i] = v;
}

float func_001074D8(float a, float b, float step)
{
    register u8 *gp __asm__("$28");
    float diff;
    register float c __asm__("$f2");
    float res;

    __asm__("lwc1 %0, -0x7F64($gp)" : "=f"(c));
    diff = a - b;
    if (diff > c) {
        do {
            diff -= *(float *)(gp - 0x7F60);
        } while (diff > c);
    }
    __asm__ volatile("" : "+r"(gp));
    c = *(float *)(gp - 0x7F5C);
    if (diff < c) {
        do {
            diff += *(float *)(gp - 0x7F58);
        } while (diff < c);
    }
    if (diff == 0.0f) {
        return b;
    }
    if (diff > 0.0f) {
        if (diff < step) {
            step = diff;
        }
        res = a - step;
    } else {
        if (diff > -step) {
            step = -diff;
        }
        res = a + step;
    }
    {
        register float c1 __asm__("$f1");
        c1 = *(float *)(gp - 0x7F54);
        if (res > c1) {
            do {
                res -= *(float *)(gp - 0x7F50);
            } while (res > c1);
        }
        __asm__ volatile("" : "+r"(gp));
        c1 = *(float *)(gp - 0x7F4C);
        if (res < c1) {
            do {
                res += *(float *)(gp - 0x7F48);
            } while (res < c1);
        }
    }
    return res;
}

void func_00106E58(Chr *chr, s32 a);
int Ch_SetSequence(Chr *, int);

static inline float wrap_angle(float angle)
{
    while (angle > 3.141592f) {
        angle -= 2.0f * 3.141592f;
    }
    while (angle < -3.141592f) {
        angle += 2.0f * 3.141592f;
    }
    return angle;
}

#define SET_MOTION_OR_SEQUENCE(chr, mode, id) { \
    int motion = (id); \
    if ((motion & 0xFFFF) < 0x1000) { \
        Ch_SetSysMotion((int)(chr), (mode), motion); \
    } else { \
        Ch_SetSequence((chr), motion); \
    } \
}

void func_00107600(Chr *chr)
{
    if ((s32)((s64)((u64)chr->flags.raw << 22) >> 32) & 1) {
        float step;
        float from, to;

        if (chr->f160 > chr->f17C) {
            step = 30.0f * 3.141592f / 180.0f;
        } else if (chr->f160 != 0.0f) {
            step = 20.0f * 3.141592f / 180.0f;
        } else {
            step = 18.0f * 3.141592f / 180.0f;
        }

        from = wrap_angle(chr->f164);
        to = wrap_angle(chr->f174);
        chr->f164 = func_001074D8(from, to, step);
    }
    if (chr->b742) {
        chr->flags.raw &= (s32)0xF7FFFFFF;
        return;
    }
    if (chr->f160 > chr->f17C) {
        SET_MOTION_OR_SEQUENCE(chr, 0, chr->w768[2]);
        chr->b742 = 0;
        chr->flags.raw |= 0x8000000;
    } else if (chr->f160 != 0.0f) {
        SET_MOTION_OR_SEQUENCE(chr, 0, chr->w768[1]);
        chr->b742 = 0;
        chr->flags.raw |= 0x8000000;
    } else {
        if ((s32)((s64)((u64)chr->flags.raw << 5) >> 32) & 1) {
            func_00106E58(chr, 5);
        }
        chr->flags.raw &= (s32)0xF7FFFFFF;
        SET_MOTION_OR_SEQUENCE(chr, 0, chr->w768[0]);
        chr->b742 = 0;
        chr->flags.raw |= 0x4000000;
    }
    func_001127E0(chr, 0);
}

void func_00107888(float v)
{
    D_0057E9D0 = v;
    D_0057E9D4 = v;
}

float Sg_GetSuimen(void)
{
    return D_0057E9D0;
}

void func_001078B0(float v)
{
    D_0057E9D4 = v;
}

void func_001078C0(Chr *chr)
{
    float speed = chr->f160;
    register float held __asm__("$f2");

    held = speed;
    if ((s32)((s64)((u64)chr->flags.raw << 22) >> 32) & 1) {
        float step;
        float from, to;

        if (speed > chr->f17C) {
            step = (30.0f * 3.141592f / 180.0f);
        } else if (held != 0.0f) {
            step = (20.0f * 3.141592f / 180.0f);
        } else {
            step = (18.0f * 3.141592f / 180.0f);
        }
        from = wrap_angle(chr->f164);
        to = wrap_angle(chr->f174);
        chr->f164 = func_001074D8(from, to, step);
    }
    if (chr->b742 == 0) {
        if (chr->f160 != 0.0f) {
            if (chr->position.value.y < D_0057E9D0 + 1.0f) {
                SET_MOTION_OR_SEQUENCE(chr, 2, chr->w768[18]);
            } else {
                SET_MOTION_OR_SEQUENCE(chr, 2, chr->w768[19]);
            }
            chr->b742 = 0;
            if (func_002EC198(func_002ED038(chr->f510), 1.0) < 0) {
                chr->f510 = func_002EC440(func_002EBBB0(func_002ED038(chr->f510), 0.15));
            }
        } else {
            SET_MOTION_OR_SEQUENCE(chr, 2, chr->w768[16]);
            chr->b742 = 0;
        }
    }
}

#undef SET_MOTION_OR_SEQUENCE

s8 func_00107B18(Chr *chr)
{
    return chr->b192;
}

void JobSchedule_Ch_CalcMiddle_Batch(FloatTween *t)
{
    if (t->cur != t->dst) {
        if (t->frames != 0) {
            t->cur = t->cur + (t->dst - t->cur) / (float)t->frames;
        } else {
            t->cur = t->dst;
        }
    }
    if (t->frames != 0) {
        t->frames--;
    }
}

void func_00107B78(s32 v)
{
    D_0057E9D8 = v & 0x1;
}

s32 func_00107B88(void)
{
    return D_0057E9D8;
}

void func_00107B98(Chr *chr)
{
    if (!((s32)chr->flags.raw & 1)) {
        chr->flags.raw |= 8;
    }
}

void Ch_ReserveCalcNorm2(Chr *chr)
{
    if (!((s32)chr->flags.raw & 1)) {
        chr->flags.raw |= 0x10;
    }
}

s32 Ch_SetCalcNorm(Chr *chr, s32 v)
{
    s32 old = (s32)chr->flags.raw & 1;

    FLAGS_SET(chr, 0, v);
    return old;
}

s32 func_00107C10(Chr *chr)
{
    return (s32)chr->flags.raw & 0x1;
}

void func_00107C20(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 2, v);
}

int func_00107C40(int v) /* DEBT(TYPE): declared int in q2.h, returns nothing */
{
    Chr *p;

    for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
        if (p->active) {
            Ch_SetCalcNorm(p, v);
        }
    }
}

void Ch_AllReserveCalcNorm(void)
{
    Chr *p;

    for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
        if (p->active) {
            func_00107B98(p);
        }
    }
}

void func_00107D60(void)
{
    D_0057E9DC = 0x1;
}

void Ch_CalcNormalAutoInit(void)
{
    D_0057E9E0 = 0;
}

void func_00107D80(void)
{
    s32 n = 500 - Sg_GetFuka(0);
    Chr *p;

    if (n < 39) {
        return;
    }
    n /= 40;
    if (D_0057E9E0 == 0) {
        D_0057E9E0 = (s32)D_00300664;
    }
    p = (Chr *)D_0057E9E0;
    while (n != 0) {
        p++;
        if (p >= D_00300664 + D_00300668) {
            p = D_00300664;
        }
        if (p == (Chr *)D_0057E9E0) {
            break;
        }
        if (p->active && (p->flags.raw & 6) && ((s32)((u64)p->flags.raw >> 38) & 1)) {
            Ch_ReserveCalcNorm2(p);
            n--;
            D_0057E9E0 = (s32)p;
        }
    }
    if (n != 0) {
        D_0057E9E0 = 0;
    }
}

typedef struct {
    u16 h00;
    u16 h02;
    u16 h04;
    s16 h06;
    s32 w08;
} NormEntry12;

typedef struct {
    u8 pad00[6];
    u16 h06;
    u16 h08;
    u8 pad0A[10];
    NormEntry12 *p14;
    u8 pad18[12];
    NormEntry12 *p24;
} ChrHdrNormView;

void func_002DCF48(void *dst, void *src);
void func_00123EC4(s32 a, s32 b, void *m);
void func_00123CD8(s32 a, s32 b, void *m);
void func_00124260(s32 a, s32 b, void *m);
void func_00124058(s32 a, s32 b, void *m);
struct Vec4;
void func_001243E8(struct Vec4 *vectors, int count);

void func_00107EC8(Chr *chr)
{
    float m0[4][4];
    float m1[4][4];
    s32 do_norm = 0;
    s32 prev;
    s32 i;

    if (D_0057E9D8 != 0 || ((s32)chr->flags.raw & 1) || (FLAGS_BIT(chr, 3) && D_0057E9DC != 0) || FLAGS_BIT(chr, 4)) {
        s32 b4;

        do_norm = 1;
        if (FLAGS_BIT(chr, 3)) {
            chr->flags.raw &= ~8;
            D_0057E9DC--;
        }
        b4 = FLAGS_BIT(chr, 4);
        if (b4 != 0) {
            chr->flags.raw = (chr->flags.raw & ~0x10) | ((s64)(b4 ^ 1) << 4);
        }
    }
    prev = -1;
    for (i = 0; i < ((ChrHdrNormView *)chr->hdr)->h08; i++) {
        NormEntry12 *e = &((ChrHdrNormView *)chr->hdr)->p14[i];

        if (prev != e->h04) {
            prev = e->h04;
            func_002DCF48(m1, chr->slots[prev].u90);
        }
        func_002DCE38(m0, m1, chr->slots[e->h00].u90);
        if (e->h06 != 0) {
            func_00123EC4(e->w08, chr->ents[e->h02].w08, m0);
        } else {
            func_00123CD8(e->w08, chr->ents[e->h02].w08, m0);
        }
        if (do_norm != 0) {
            e = &((ChrHdrNormView *)chr->hdr)->p24[i];
            if (e->w08 != 0) {
                if (e->h06 != 0) {
                    func_00124260(e->w08, chr->ents[e->h02].w04, m0);
                } else {
                    func_00124058(e->w08, chr->ents[e->h02].w04, m0);
                }
            }
        }
    }
    if (do_norm != 0) {
        for (i = 0; i < ((ChrHdrNormView *)chr->hdr)->h06; i++) {
            ChrEnt *ent = &chr->ents[i];

            func_001243E8((struct Vec4 *)ent->w04, *(u16 *)((u8 *)ent->data + 0x16));
        }
    }
}

void func_00108178(Chr *chr, float a, float b)
{
    register u8 *saved_reg_gp __asm__("$28"); /* DEBT(REG): address the animation constants relative to the EE global pointer */
    float c;

    if (b != 0.0f) {
        c = *(float *)(saved_reg_gp - 0x7EEC);
        if (a > c) {
            do {
                a -= *(float *)(saved_reg_gp - 0x7EE8);
            } while (a > c);
        }
        __asm__ volatile("" : "+r"(saved_reg_gp));
        c = *(float *)(saved_reg_gp - 0x7EE4);
        if (a < c) {
            do {
                a += *(float *)(saved_reg_gp - 0x7EE0);
            } while (a < c);
        }
        __asm__ volatile("" : "+r"(saved_reg_gp));
        c = *(float *)(saved_reg_gp - 0x7EDC);
        *(float *)((u8 *)chr + 0x16C) = a;
        *(float *)((u8 *)chr + 0x170) = b * c / 180.0f;
    } else {
        __asm__ volatile("" : "+r"(saved_reg_gp));
        c = *(float *)(saved_reg_gp - 0x7ED8);
        if (a > c) {
            do {
                a -= *(float *)(saved_reg_gp - 0x7ED4);
            } while (a > c);
        }
        __asm__ volatile("" : "+r"(saved_reg_gp));
        c = *(float *)(saved_reg_gp - 0x7ED0);
        if (a < c) {
            do {
                a += *(float *)(saved_reg_gp - 0x7ECC);
            } while (a < c);
        }
        *(float *)((u8 *)chr + 0x16C) = a;
        *(float *)((u8 *)chr + 0x168) = a;
        *(float *)((u8 *)chr + 0x170) = 0.0f;
    }
}

extern char D_00308100[];
extern char D_005695C0[];
void func_002DD128(void *);
void func_002DD0C0(void *, void *);
void func_002DD270(void *, void *, float);
void func_002DD318(void *, void *, float);
void func_002DD1C8(void *, void *, float);
void func_002DCE08(void *, void *, void *);
float func_001074D8(float, float, float);
void Ch_ElemCalcQuaternion(ChrSlot *slot);

typedef union {
    u64 d[2];
    Vec4 v;
} Vec4CE;

#define SPAD_MAT ((float (*)[4])0x70000000)

void Ch_CalcElement(Chr *chr)
{
    register u8 *gp __asm__("$28");
    float m0[4][4];
    float m40[4][4];
    Vec4CE v80;
    s32 i;
    ChrSlot *slot = &chr->rootBone;

    func_002DD128(slot->u90);
    func_002DD128((u8 *)slot + 0x10);
    func_002DD128((u8 *)slot + 0x50);
    if (chr->p1A8 != 0) {
        Chr *parent;
        ChrParam *p;
        float sc;

        func_002DD128(SPAD_MAT);
        parent = chr->p1A8;
        {
            register float one __asm__("$f2") = 1.0f;
            sc = *(float *)((u8 *)chr + 0x1C0) * (one / parent->param->f30);
        }
        SPAD_MAT[2][2] = sc;
        SPAD_MAT[1][1] = sc;
        SPAD_MAT[0][0] = sc;
        func_002DCE38(m0, parent->slots[*(s32 *)((u8 *)chr + 0x1AC)].u90, SPAD_MAT);
        v80 = *(Vec4CE *)((u8 *)chr + 0x1B0);
        p = chr->p1A8->param;
        v80.v.x *= p->f30;
        v80.v.y *= p->f30;
        v80.v.z *= p->f30;
        func_002DCE08(&v80, m0, &v80);
        m0[3][0] = v80.v.x;
        m0[3][1] = v80.v.y;
        m0[3][2] = v80.v.z;
        func_002DCE38((u8 *)slot + 0x10, (u8 *)chr->p1A8 + 0x1F0, m0);
    } else if (*(void **)((u8 *)chr + 0x110) != 0) {
        func_002DD0C0((u8 *)slot + 0x10, *(void **)((u8 *)chr + 0x110));
    } else {
        register float sc __asm__("$f2");
        register float ry __asm__("$f20");
        float ry2;
        float pi;
        register float neg_pi __asm__("$f0");

        func_002DD128(SPAD_MAT);
        {
            float f30 = chr->param->f30;
            register float f38 __asm__("$f2") = chr->param->f38;
            sc = f30 / f38 * *(float *)(gp - 0x7EC8);
        }
        SPAD_MAT[0][0] = *(float *)((u8 *)chr + 0x60) * sc;
        SPAD_MAT[1][1] = *(float *)((u8 *)chr + 0x64) * sc;
        SPAD_MAT[2][2] = *(float *)((u8 *)chr + 0x68) * sc;
        if (*(float *)((u8 *)chr + 0x16C) != 0.0f) {
            *(float *)((u8 *)chr + 0x168) = func_001074D8(*(float *)((u8 *)chr + 0x168), *(float *)((u8 *)chr + 0x16C), *(float *)((u8 *)chr + 0x170));
            func_002DD270(SPAD_MAT, SPAD_MAT, *(float *)((u8 *)chr + 0x168));
        }
        {
            register float f164 __asm__("$f0") = *(float *)((u8 *)chr + 0x164);
            register float c7ec4 __asm__("$f1") = *(float *)(gp - 0x7EC4);
            ry = -f164 - c7ec4;
        }
        ry2 = ry;
        if (!(ry < *(float *)(gp - 0x7EC0) && ry > *(float *)(gp - 0x7EBC))) {
            func_002F0008(D_00308100, D_005695C0, func_002ED038(ry));
        }
        pi = *(volatile float *)(gp - 0x7EB8);
        if (ry2 > pi) {
            do {
                ry -= *(volatile float *)(gp - 0x7EB4);
            } while (ry > pi);
        }
        neg_pi = *(volatile float *)(gp - 0x7EB0);
        while (ry < neg_pi) {
            ry += *(float *)(gp - 0x7EAC);
        }
        func_002DD318(SPAD_MAT, SPAD_MAT, ry);
        SPAD_MAT[3][0] = chr->position.value.x + *(float *)((u8 *)chr + 0x70);
        SPAD_MAT[3][1] = chr->position.value.y + *(float *)((u8 *)chr + 0x74);
        SPAD_MAT[3][2] = chr->position.value.z + *(float *)((u8 *)chr + 0x78);
        func_002DD0C0((u8 *)slot + 0x10, SPAD_MAT);
    }
    func_002DD128(m40);
    {
        register float f114 __asm__("$f3") = *(float *)((u8 *)chr + 0x114);
        float sx = *(float *)((u8 *)chr + 0x60) * f114;
        float sz = *(float *)((u8 *)chr + 0x68) * f114;
        float sy = *(float *)((u8 *)chr + 0x64) * f114;
        register float f3C __asm__("$f0") = *(float *)((u8 *)chr->param + 0x3C);
        register float d2 __asm__("$f1") = f3C / sz;
        register float d0 __asm__("$f2") = f3C / sx;
        register float d1 __asm__("$f0") = f3C / sy;

        m40[2][2] = d2;
        m40[0][0] = d0;
        m40[1][1] = d1;
    }
    func_002DCE38((u8 *)slot + 0x50, (u8 *)slot + 0x10, m40);
    slot = chr->slots;
    for (i = 0; i < chr->hdr->h0A; i++, slot++) {
        if (slot->wD0 != 0) {
            func_002DD0C0(slot->u90, (void *)slot->wD0);
            slot->wD0 = 0;
        } else {
            func_002DD128(SPAD_MAT);
            SPAD_MAT[0][0] = *(float *)((u8 *)slot + 0x110);
            SPAD_MAT[1][1] = *(float *)((u8 *)slot + 0x114);
            SPAD_MAT[2][2] = *(float *)((u8 *)slot + 0x118);
            func_002DD270(SPAD_MAT, SPAD_MAT, *(float *)((u8 *)slot + 0xF0));
            func_002DD318(SPAD_MAT, SPAD_MAT, *(float *)((u8 *)slot + 0xF4));
            func_002DD1C8(SPAD_MAT, SPAD_MAT, *(float *)((u8 *)slot + 0xF8));
            SPAD_MAT[3][0] = *(float *)((u8 *)slot + 0x100);
            SPAD_MAT[3][1] = *(float *)((u8 *)slot + 0x104);
            SPAD_MAT[3][2] = *(float *)((u8 *)slot + 0x108);
            func_002DCE38(slot->u90, slot->parent->u90, SPAD_MAT);
            if (slot->wD4 != 0) {
                Ch_ElemCalcQuaternion(slot);
            }
        }
    }
}

s32 func_00108750(Chr *chr, s32 key)
{
    ParamTbl *t = chr->param->tbl6C;
    ParamEntry *e;
    s32 n = t->count;

    n--;
    e = t->ents;
    while (n != -1) {
        if ((e->key & 0x3FFF) == key) {
            return e->val;
        }
        e++;
        n--;
    }
    return 0;
}

s32 Ch_ElemGetAttr(Chr *chr, s32 key, s32 *out, void *vec)
{
    Vec4 *d = (Vec4 *)vec;
    ChrParam *p;
    ParamTbl *t;
    ParamEntry *e;
    s32 n;

    *out = 0;
    if (d != 0) {
        d->x = d->y = d->z = 0.0f;
        d->w = 1.0f;
    }
    p = chr->param;
    t = p->tbl6C;
    if (t == 0) {
        return 0;
    }
    n = t->count;
    n--;
    e = t->ents;
    while (n != -1) {
        if ((e->key & 0x3FFF) == key) {
            *out = e->val;
            switch (e->key & 0xC000) {
            case 0:
                if (d != 0) {
                    d->x = d->y = d->z = 0.0f;
                    d->w = 1.0f;
                }
                return 0;
            case 0x4000:
                if (d != 0) {
                    float c;
                    float s;

                    __asm__("lwc1 %0, -0x7EA8($gp)" : "=f"(c));
                    s = c / p->f30 / p->f30 * p->f38;
                    d->x = e->offset[0] * s;
                    d->y = e->offset[1] * s;
                    d->z = e->offset[2] * s;
                    d->w = 1.0f;
                }
                return 1;
            case 0x8000:
                return 2;
            }
            return 0;
        }
        e++;
        n--;
    }
    return 0;
}

s32 func_001088E0(Chr *chr, s32 i)
{
    return chr->optPositions[i].value.w != 0;
}

void Ch_OptposGet(Chr *a, int i, void *b)
{
    Chr *chr = a;
    ChrVector *dst = b;

    if (chr->optPositions[i].value.w == 0.0f) {
        if (chr->optPositions[0].value.w == 0.0f) {
            dst->value.x = chr->rootBone.matrix10[3][0];
            dst->value.y = chr->rootBone.matrix10[3][1];
            dst->value.z = chr->rootBone.matrix10[3][2];
            dst->value.w = 1.0f;
        } else {
            dst->packed = chr->optPositions[0].packed;
        }
    } else {
        dst->packed = chr->optPositions[i].packed;
    }
}

void func_00108990(Chr *chr, V128 *dst)
{
    *dst = chr->v6C0.packed;
}

void func_001089A8(Chr *a, void *b)
{
    Ch_OptposGet(a, 0, b);
}

s32 Ch_OptposGetElement(Chr *a, s32 b, s32 c)
{
    s32 out;

    Ch_ElemGetAttr(a, b, &out, (void *)c);
    return out;
}

void func_001089E0(Chr *a, s32 b, s32 c, void *d)
{
    s32 out;

    Ch_ElemGetAttr(a, b, &out, (void *)c);
    func_001072F8(a, out, d);
}

void func_00108A28(Chr *chr, V128 *dst)
{
    *dst = chr->v6A0.packed;
}

void func_00108A40(Chr *chr, V128 *dst)
{
    *dst = chr->v6B0.packed;
}

void func_002DCE08(void *dst, void *m, void *v);

void Ch_OptposCalc(Chr *chr)
{
    register u8 *saved_reg_gp __asm__("$28"); /* DEBT(REG): address the animation constants relative to the EE global pointer */
    ChrParam *p = chr->param;
    ParamTbl *t;
    ParamEntry *e;
    s32 i;
    s32 n;
    float s;
    ChrVector v0;
    ChrVector v1;
    ChrVector v2;
    ChrVector v3;
    float m[4][4];
    float dy1;
    float dy2;

    for (i = 21; i >= 0; i--) {
        chr->optPositions[i].value.w = 0.0f;
    }
    t = p->tbl6C;
    if (t == 0) {
        return;
    }
    s = *(float *)(saved_reg_gp - 0x7EA4) / p->f30 / p->f30 * p->f38;
    n = t->count;
    e = t->ents;
    for (i = 0; i < n; i++, e++) {
        s32 idx = e->key & 0x3FFF;

        func_002DCE38(m, chr->rootBone.matrix10, chr->slots[e->val].u90);
        switch ((s16)e->key & 0xC000) {
        case 0:
        case 0x8000:
            chr->optPositions[idx].value.x = m[3][0];
            chr->optPositions[idx].value.y = m[3][1];
            chr->optPositions[idx].value.z = m[3][2];
            break;
        case 0x4000:
            v1.value.x = e->offset[0] * s;
            v1.value.y = e->offset[1] * s;
            v1.value.z = e->offset[2] * s;
            v1.value.w = 1.0f;
            func_002DCE08(&chr->optPositions[idx], m, &v1);
            break;
        }
        chr->optPositions[idx].value.w = 1.0f;
    }
    Ch_OptposGet(chr, 0, &v2);
    chr->v6C0 = v2;
    chr->v6C0.value.y -= chr->f500;
    Ch_OptposGet(chr, 7, &v2);
    Ch_OptposGet(chr, 8, &v3);
    v2.value.x = (v2.value.x + v3.value.x) * 0.5f;
    v2.value.z = (v2.value.z + v3.value.z) * 0.5f;
    v2.value.y = (v2.value.y > v3.value.y) ? v2.value.y : v3.value.y;
    Ch_OptposGet(chr, 1, &v3);
    chr->previous6A0 = chr->v6A0;
    v2.value.x = v3.value.x = (v3.value.x + v2.value.x) * 0.5f;
    v2.value.z = v3.value.z = (v3.value.z + v2.value.z) * 0.5f;
    chr->v6A0 = v2;
    chr->v6B0 = v3;
    dy1 = chr->v6B0.value.y - chr->v6A0.value.y;
    if (dy1 < 0.0f) {
        dy1 = -dy1;
    }
    chr->optHeight = dy1;
    dy2 = chr->position.value.y - chr->v6A0.value.y;
    if (dy2 < 0.0f) {
        dy2 = -dy2;
    }
    v2.value.y -= dy1 * *(float *)(saved_reg_gp - 0x7EA0);
    chr->f520 = dy2;
    chr->v6D0 = v2;
}

void func_00108DA0(Chr *chr, s32 i, s32 v)
{
    chr->slots[i].wD0 = v;
}

void func_00108DB8(Chr *chr, s32 i, float f, s32 v)
{
    /* DEBT(ORDER): sw before swc1 in source, scheduler swaps them */
    chr->slots[i].wD4 = v;
    chr->slots[i].fE8 = f;
}

float func_00108DD8(float *a, float *b)
{
    float d[3];

    d[0] = b[0] - a[0];
    d[1] = b[1] - a[1];
    d[2] = b[2] - a[2];
    return sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
}

float func_00108E50(float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void Ch_IdEnableShade(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 18, v);
}

typedef struct {
    u8 pad00[0x40];
    float pos40[4];
    u8 pad50[0x40];
    float pos90[4];
    float posA0[4];
    float posB0[4];
} ChrShadeView;

s32 Ch_IdGetShade0(Chr *chr);
s32 Ch_IdGetShade1(Chr *chr);
s32 Ch_IdGetShade2(Chr *chr);
void func_00110478(Chr *chr, float v, s32 frames);

void Ch_IdShadeCalc(Chr *chr)
{
    ChrShadeView *sv = (ChrShadeView *)chr;
    float v[4];

    if (Sg_IdExistShade() == 0) {
        return;
    }
    if (!FLAGS_BIT(chr, 18)) {
        return;
    }
    v[0] = func_00108DD8(sv->pos40, sv->pos90);
    v[1] = func_00108DD8(sv->pos40, sv->posA0);
    v[2] = func_00108DD8(sv->pos40, sv->posB0);
    func_002DCEC8(v, v);
    v[0] = 1.0f - v[0];
    v[1] = 1.0f - v[1];
    v[2] = 1.0f - v[2];
    func_002DCEC8(v, v);
    v[0] *= Ch_IdGetShade0(chr) / 31.0f;
    v[1] *= Ch_IdGetShade1(chr) / 31.0f;
    v[2] *= Ch_IdGetShade2(chr) / 31.0f;
    func_00110478(chr, func_00108E50(v), 3);
}

void func_00109030(Chr *chr, s32 a, s32 b)
{
    chr->w804 = a;
    chr->w808 = b;
}

void func_00109040(s8 v)
{
    D_00303634 = v;
}

s8 Ch_GetDumpMotEv(void)
{
    return D_00303634;
}

typedef struct {
    s8 b00;
    s8 b01;
    s16 h02;
    s16 h04;
    s16 h06;
} MotEv;

typedef struct {
    u8 pad000[0x198];
    s32 w198;
    u8 pad19C[0x56C];
    s32 w708;
    s32 w70C;
    u8 pad710[0x40];
    s32 w750;
    u8 pad754[0xA8];
    s16 h7FC;
    s16 h7FE;
    MotEv *p800;
    void (*p804)(s32, s32);
    s32 w808;
} ChrMotEvView;

s32 func_001E1020(s32 id, s32 a, s32 b);
void tex_anim_no_set(s32 a, s32 b, s32 c);

void Ch_MotEvent(Chr *chr)
{
    ChrMotEvView *mv = (ChrMotEvView *)chr;
    MotEv *ev;
    s32 cur;
    s32 prev;
    s32 i;

    if (mv->p800 == 0) {
        return;
    }
    cur = mv->w750 >> 8;
    prev = mv->h7FE;
    if (prev < cur) {
        for (i = 0, ev = mv->p800; i < mv->h7FC; i++) {
            s32 step;
            if (prev < ev->h04 && cur >= ev->h02) {
                switch (ev->b00) {
                case 5:
                    func_001E1020(mv->w198, ev->h06, 0);
                    break;
                case 1:
                    func_00106E58(chr, ev->h06);
                    break;
                case 3:
                    if (mv->w708 != 0) {
                        tex_anim_no_set(mv->w70C, (u16)ev->h06 >> 8, (u16)ev->h06 & 0xFF);
                    }
                    break;
                case 2:
                    if (mv->p804 != 0) {
                        mv->p804(mv->w808, ev->h06);
                    }
                    break;
                }
            }
            step = ev->b01 * 4 + 8;
            ev = (MotEv *)((u8 *)ev + step);
        }
    }
    mv->h7FE = cur;
}

void func_001091C8(void)
{
    Chr *p;

    for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
        if (p->active) {
            p->flags.raw &= ~(1L << 24);
            p->flags.raw &= ~(1L << 25);
            p->flags.raw &= ~(1L << 26);
        }
    }
}

void Ch_CbArcMapping(Rec12C *blk, s32 a);
void func_00102AF8(Chr *chr, Rec12C *blk);
void func_001603E0(s32 a, s32 b);

void Ch_MoveChrBlk(s32 a, s32 b)
{
    Rec12C *blk = 0;
    s32 i;
    Chr *chr;
    s32 diff;

    for (i = 0; i < 40; i++) {
        if (chrblk[i].w0 != -1 && chrblk[i].w6C == b) {
            blk = &chrblk[i];
        }
    }
    if (blk != 0) {
        Ch_CbArcMapping(blk, a);
        diff = a - b;
        for (chr = D_00300664; chr != D_00300664 + D_00300668; chr++) {
            if (chr->active && (Rec12C *)chr->param == blk) {
                func_00102AF8(chr, blk);
                ((s32 (*)(Chr *))Ch_TextureReMapping)(chr);
                if (chr->w708 != 0) {
                    func_001603E0(((Rec12C *)chr->param)->w14, chr->w70C);
                }
                if (chr->boneRemap != 0) {
                    chr->boneRemap = (ChrBoneRemap *)((u8 *)chr->boneRemap + diff);
                }
            }
        }
    }
}

void Ch_ClothResetRelation(Chr *chr)
{
    Chr *p;

    for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
        if (p->active && !FLAGS_BIT(p, 23) && p != chr && p->p1A8 == chr) {
            Ch_ClothReset(p);
        }
    }
}

void func_00109430(void)
{
    Chr *p;

    for (p = D_00300664; p != D_00300664 + D_00300668; p++) {
        if (p->active) {
            Ch_ClothReset(p);
        }
    }
}

int Sg_MemGetSize(u8 *p);
void func_0011D590(s32 a, s32 b);
extern char D_005695F8[];

void MoveChrBlk_(void)
{
    s32 i;

    for (i = 0; i < 40; i++) {
        if (chrblk[i].w0 != -1) {
            s32 old = chrblk[i].w6C;
            s32 size = Sg_MemGetSize((u8 *)old);
            s32 mem;

            func_0011C348(0x80);
            mem = (s32)user_malloc(size, 6, D_005695F8, 0x4B8);
            func_002EEF1C(mem, old, size);
            func_0011D590(old, 6);
            Ch_MoveChrBlk(mem, old);
        }
    }
}

void func_00109590(Chr *chr, float *out)
{
    out[0] = chr->previousPosition.value.x - chr->position.value.x;
    out[1] = chr->previousPosition.value.y - chr->position.value.y;
    out[2] = chr->previousPosition.value.z - chr->position.value.z;
}

void func_001095C8(Chr *chr, float *out)
{
    out[0] = chr->lastDrawPosition.value.x - chr->position.value.x;
    out[1] = chr->lastDrawPosition.value.y - chr->position.value.y;
    out[2] = chr->lastDrawPosition.value.z - chr->position.value.z;
}

extern float D_00307F3C;
void func_00107600(Chr *chr);
void func_001078C0(Chr *chr);
float func_002E8648(float);
float func_002E89C0(float);
void func_00122450(void);
void func_00112F78(Chr *chr, s32 a);

void Ch_CalcMain(void)
{
    register u8 *gp __asm__("$28"); /* DEBT(REG): read movement constants relative to the EE global pointer */
    Chr *p;
    float tmp;
    u32 t0;

    if (Sg_GetPause() != 0) {
        return;
    }
    for (p = D_00300664; p != (D_00300664 + D_00300668); p++) {
        if (!p->active) {
            continue;
        }
        p->b18C &= 0x13;
        if (p->b18C != 0 && p->b18D == 0) {
            continue;
        }
        if (!FLAGS_BIT(p, 6)) {
            switch (p->b192) {
            case 0:
                func_00107600(p);
                break;
            case 2:
                func_001078C0(p);
                break;
            }
        }
        {
            s32 gt = (p->f160 > p->f17C);
            FLAGS_SET(p, 17, gt);
        }
        if (p->f160 != 0.0f) {
            float spd;

            tmp = p->f174;
            if (Sg_GetKeepFps() == 2 && FLAGS_BIT(p, 20)) {
                spd = p->f160 * *(float *)(gp - 0x7E9C) * D_00307F3C;
            } else {
                spd = p->f160 * *(float *)(gp - 0x7E98);
            }
            p->displacement[0] = func_002E8648(tmp) * spd;
            p->displacement[2] = func_002E89C0(tmp) * spd;
            p->flags.raw |= (1ULL << 25);
        } else {
            *(volatile float *)&p->displacement[2] = 0.0f;
            *(volatile float *)&p->displacement[0] = 0.0f;
        }
        p->previousPosition = p->position;
    }
    func_00122450();
    if (D_0057E9D4 < D_0057E9D0) {
        D_0057E9D4 = D_0057E9D0;
    }
    for (p = D_00300664; p != (D_00300664 + D_00300668); p++) {
        if (!p->active) {
            continue;
        }
        if (p->b18C != 0 && p->b18D == 0) {
            continue;
        }
        {
            s32 sub = (D_0057E9D0 < p->position.value.y - 8.5f);
            register s64 flg __asm__("$4") = p->flags.raw; /* DEBT(REG): update the movement flag in a0 before the next character */
            flg = (flg & ~(1LL << 29)) | ((s64)sub << 29);
            p->flags.raw = flg;
        }
        switch (p->b18E) {
        case 0:
            p->f510 = 0.0f;
            if (!FLAGS_BIT(p, 7)) {
                if (p->f178 < p->position.value.y) {
                    p->position.value.y = p->f178;
                }
            }
            break;
        case 1:
            p->f510 = 0.0f;
            p->position.value.y = p->f178;
            break;
        case 2: {
            float damp;
            float target;
            float g = *(volatile float *)(gp - 0x7E94);

            tmp = 0.0f;
            if (D_0057E9D0 < p->position.value.y - 8.5f) {
                tmp = 1.0f;
            } else if (D_0057E9D0 < p->position.value.y) {
                tmp = (p->position.value.y - D_0057E9D0) / 8.5f;
            }
            if (tmp != 0.0f) {
                damp = 0.5f;
                p->f510 -= g * 0.5f;
                if (p->position.value.y < D_0057E9D4) {
                    p->position.value.y += (D_0057E9D4 - p->position.value.y) / 10.0f;
                    if (p->f510 < 0.0f) {
                        p->f510 = 0.0f;
                    }
                }
            } else {
                damp = 1.0f;
                p->f510 += g;
            }
            if (p->f510 < tmp * -2.0f) {
                p->f510 = tmp * -2.0f;
            }
            target = (p->f520 < p->f4F0) ? p->f4F0 : p->f520;
            p->f508 += (target - p->f508) / 30.0f;
            if (p->f178 < p->position.value.y + p->f510 + p->f508) {
                p->f510 = 0.0f;
                p->position.value.y = p->f178 - p->f508;
            }
            p->position.value.y += p->f510 * damp;
            break;
        }
        }
    }
    t0 = *(volatile u32 *)0x10000000;
    for (p = D_00300664; p != (D_00300664 + D_00300668); p++) {
        if (!p->active) {
            continue;
        }
        if (p->b18C != 0 && p->b18D == 0) {
            continue;
        }
        p->flags.raw |= (1ULL << 24);
        func_00112F78(p, FLAGS_BIT(p, 24));
        {
            s32 i;
            for (i = 0; i < CHR_TWEEN_COUNT; i++) {
                JobSchedule_Ch_CalcMiddle_Batch(&p->tweens[i]);
            }
        }
    }
    D_0057E9B0[1] = *(volatile u32 *)0x10000000 - t0;
}

void func_00109B80(void) {
}

void func_00109B88(Chr *chr, int v)
{
    chr->b4E0 = v;
}

s8 func_00109B90(Chr *chr)
{
    return chr->b4E0;
}

void func_00109B98(s32 v)
{
    if (v < 0) {
        v = 0;
    }
    if (v > 200) {
        v = 200;
    }
    D_00303638 = v;
}

s16 func_00109BC0(void)
{
    return D_00303638;
}

void func_00109BD0(s8 a, s8 b)
{
    D_00303636 = a;
    D_00303637 = b;
}

s8 func_00109BE8(void)
{
    return D_00303636;
}

/* DEBT(CAST) */ /* DEBT(FAKE) */
void func_00109BF8(void *arg0) {
    register u8 *saved_reg_gp __asm__("$28"); /* DEBT(REG): address the animation constants relative to the EE global pointer */
    (*(float *)((u8 *)(arg0) + (0x4E4))) = (float) (*(float *)((u8 *)(saved_reg_gp) + (-0x7E90)));
}

typedef struct {
    s8 b00;
    u8 pad01[7];
    s16 h08;
    s16 h0A;
    u8 pad0C;
    u8 b0D;
    u8 pad0E;
    u8 b0F;
} MouthWork;

typedef struct {
    u8 pad00[0x42];
    s8 b42;
    s8 b43;
    float f44;
    float f48;
    float f4C;
} MouthInfo;

typedef struct {
    u8 pad00[0xF0];
    float fF0;
    float fF4;
    float fF8;
    u8 padFC[0x44];
} MouthElem;

extern u8 D_00303640[];

void Ch_Mouth(Chr *chr)
{
    MouthWork *m = (MouthWork *)((u8 *)chr + 0x4E0);
    s32 elem_idx;

    switch (D_00303636) {
    case 1:
    case 3:
        break;
    case 2:
        goto close_mouth;
    default:
        if (m->b00 == 0) {
            goto close_mouth;
        }
        break;
    }

    if (m->b0D == 0) {
        m->h0A = func_002EFD78() >> 5;
        if (m->h0A < 0) {
            m->h0A = -m->h0A;
        }
        m->h0A = (m->h0A % 100) - 30;
        if (m->h0A < 0) {
            m->h0A = 0;
        }
        goto pick_rand;
    close_mouth:
        if (m->h08 == m->h0A && m->h08 == 0) {
            return;
        }
        m->h0A = 0;
    pick_rand:
        m->b0D = ((func_002EFD78() >> 5) & 3) + 1;
        {
            register u32 r __asm__("$4") = (u8)(func_002EFD78() >> 5);
            m->b0F = (r % 20) + 1;
        }
    }

    if (D_00303636 == 1) {
        m->h0A = D_00303640[D_00303637];
    }
    m->b0D--;

    if (m->h08 != m->h0A) {
        if (m->h08 > m->h0A) {
            m->h08 -= m->b0F;
            if (m->h08 < m->h0A) {
                m->h08 = m->h0A;
            }
        } else {
            m->h08 += m->b0F;
            if (m->h08 > m->h0A) {
                m->h08 = m->h0A;
            }
        }
    }

    elem_idx = Ch_OptposGetElement(chr, 0xD, 0);
    if (elem_idx != 0) {
        register u8 *gp __asm__("$28");
        float pi;
        float ang2;
        MouthElem *elem = *(MouthElem **)((u8 *)chr + 0x320) + elem_idx;
        MouthInfo *info = *(MouthInfo **)((u8 *)chr + 0x1D0);
        register float f44 __asm__("$f4");
        float f48;
        register float f4C __asm__("$f1");
        float neg_pi;
        float ang;

        {
            register float deg __asm__("$f2");
            register float a __asm__("$f1");
            register float prod __asm__("$f0");
            deg = (float)m->h08;
            deg /= 10.0f;
            if (info->b43 != 0) {
                deg = -deg;
            }
            pi = *(float *)(gp - 0x7E8C);
            prod = deg * pi;
            a = prod / 180.0f;
            if (a > pi) {
                do {
                    a -= *(volatile float *)(gp - 0x7E88);
                } while (a > pi);
            }
            __asm__ volatile("" : "+r"(gp), "+r"(info));
            neg_pi = *(float *)(gp - 0x7E84);
            if (a < neg_pi) {
                float two_pi = *(float *)(gp - 0x7E80);
                do {
                    a += two_pi;
                } while (a < neg_pi);
            }
            ang = a;
        }

        f44 = info->f44;
        ang2 = ang;
        elem->fF0 = f44;
        f48 = info->f48;
        elem->fF4 = f48;
        f4C = info->f4C;
        elem->fF8 = f4C;
        switch (info->b42) {
        case 0:
            {
                float tmp;
                register float sum __asm__("$f0") = f44 + ang2;
                __asm__ volatile("" : "+r"(gp));
                pi = *(float *)(gp - 0x7E7C);
                tmp = ang2;
                elem->fF0 = sum;
                if (tmp > pi) {
                    float two_pi = *(float *)(gp - 0x7E78);
                    do {
                        tmp -= two_pi;
                    } while (tmp > pi);
                }
                __asm__ volatile("" : "+r"(gp));
                neg_pi = *(float *)(gp - 0x7E74);
                if (tmp < neg_pi) {
                    float two_pi = *(float *)(gp - 0x7E70);
                    do {
                        tmp += two_pi;
                    } while (tmp < neg_pi);
                }
            }
            break;
        case 1:
            {
                float tmp;
                float sum;
                pi = *(float *)(gp - 0x7E6C);
                sum = f48 + ang2;
                tmp = ang2;
                elem->fF4 = sum;
                if (tmp > pi) {
                    float two_pi = *(float *)(gp - 0x7E68);
                    do {
                        tmp -= two_pi;
                    } while (tmp > pi);
                }
                __asm__ volatile("" : "+r"(gp));
                neg_pi = *(float *)(gp - 0x7E64);
                if (tmp < neg_pi) {
                    float two_pi = *(float *)(gp - 0x7E60);
                    do {
                        tmp += two_pi;
                    } while (tmp < neg_pi);
                }
            }
            break;
        case 2:
            {
                register float tmp __asm__("$f1");
                float sum = f4C + ang2;
                pi = *(float *)(gp - 0x7E5C);
                tmp = ang2;
                elem->fF8 = sum;
                if (tmp > pi) {
                    float two_pi = *(float *)(gp - 0x7E58);
                    do {
                        tmp -= two_pi;
                    } while (tmp > pi);
                }
                __asm__ volatile("" : "+r"(gp));
                neg_pi = *(float *)(gp - 0x7E54);
                if (tmp < neg_pi) {
                    float two_pi = *(float *)(gp - 0x7E50);
                    do {
                        tmp += two_pi;
                    } while (tmp < neg_pi);
                }
            }
            break;
        }
    }

    if (*(s32 *)((u8 *)chr + 0x708) != 0) {
        if (m->h08 > D_00303638) {
            tex_anim_pos_set(*(s32 *)((u8 *)chr + 0x70C), 1, 0);
        } else {
            tex_anim_pos_set(*(s32 *)((u8 *)chr + 0x70C), 1, 1);
        }
    }
}

void func_00120958(float *q, float (*m)[4]);

void Ch_ElemCalcQuaternion(ChrSlot *slot) {
    float q1[4];
    float q0[4];
    float t = slot->fE8;
    float x, y, z;

    if (t != 0.0f) {
        x = slot->pos[0];
        y = slot->pos[1];
        z = slot->pos[2];
        if (t == 1.0f) {
            func_002DD0C0(slot->u90, (void *)slot->wD4);
        } else if (t != 0.0f) {
            Sg_MatrixToQuaternion((float (*)[4])slot->u90, q0);
            Sg_MatrixToQuaternion((float (*)[4])slot->wD4, q1);
            Sg_QuaternionSlerp(q0, q1, q1, slot->fE8);
            func_00120958(q1, (float (*)[4])slot->u90);
        }
        slot->pos[0] = x;
        slot->pos[1] = y;
        slot->pos[2] = z;
    }
}
