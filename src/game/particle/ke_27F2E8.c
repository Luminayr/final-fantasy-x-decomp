/* tu_305 0x27f2e8-0x2803c0: low; ~KeLnsLp (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "vu0.h"
#include "ffx/r6.h"
#include "ffx/w9.h"
#include "ffx/q6.h"
#include "ffx/u4.h"
#include "ffx/v6.h"
#include "ffx/g4.h"

void func_0027F2E8(ParticleFrameCursor *dst, ShapeAnimation **p) {
    dst->elapsed = (*p)->frames[0].duration;
    dst->frame.index = 0;
}

void func_0027F300(G4PtPlayer *p)
{
    ParticleFrameCursor *pos = p->pos;
    ShapeFrame *key;
    union { u8 b; } prev; /* DEBT(TYPE): 1-byte union keeps QImode without PROMOTE_MODE zero-extend */

    pos->elapsed += 0x200;
    key = &(*p->anim)->frames[pos->frame.index];
    if ((s16)pos->elapsed >= key->duration) {
        pos->elapsed -= key->duration;
        prev.b = pos->frame.index++;
        if (pos->frame.index >= (*p->anim)->packetCount) {
            if (key->flags & 0x80) {
                pos->frame.index = 0;
                pos->elapsed = 0;
            } else {
                pos->frame.index = prev.b;
                pos->elapsed = 0;
            }
        }
    }
}

void func_0027F3A0(G4PtPlayer *p)
{
    ShapeAnimation **anim = p->anim;
    ParticleFrameCursor *pos = p->pos;
    ShapeFrame *key = &(*anim)->frames[pos->frame.index];

    p->draw.field18 = 0;
    *(u8 **)((char *)p + 0x18) = 0; /* DEBT(CAST): scalar u8* store so D_006A3BCC load depends on it */
    p->draw.params[2] = 0x11;
    p->draw.packet = D_006A3BCC;
    p->draw.flags |= 0xB0;
    D_006A3BCC = func_002CD590((u8 *)*anim + key->offset, &p->draw);
}

extern float D_006A39B0[];
extern float D_006A39E8;
extern void func_002DD0C0(void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DCE38(void *, const void *, const void *);
extern void func_002DCEC8(void *, void *);
extern float func_002DCEA0(void *, void *);
extern float KeVu0VecLenXY(void *);

void KeLnsLp_Update(ParticleLensUpdate *arg)
{
    float mat0[16] __attribute__((aligned(16)));
    float mat1[16] __attribute__((aligned(16)));
    Qword v0;
    Qword v1;
    float v2[4] __attribute__((aligned(16)));
    ParticleLensWork *w;
    float len;

    w = arg->work;
    func_002DD0C0(mat1, arg->view);
    if (w->directional != 0) {
        func_002DD0C0(mat0, mat1);
        mat0[12] = 0.0f;
        mat0[13] = 0.0f;
        mat0[14] = 0.0f;
        func_002DCE08(v0.f32, mat0, arg->position);
        func_002DD068(v1.f32, &mat1[12], -1.0f);
        func_002DD038(v2, v1.f32, v0.f32);
    } else {
        v0.ul128 = 0;
        v1.ul128 = 0;
        v0.f32[3] = 1.0f;
        v1.f32[3] = 1.0f;
        func_002DD128(mat0);
        mat0[12] = D_006A39B0[12] + w->position[0];
        mat0[13] = D_006A39B0[13] + w->position[1];
        mat0[14] = D_006A39B0[14] + w->position[2];
        func_002DCE38(mat0, D_006A3A70, mat0);
        func_002DCE08(v0.f32, mat0, v0.f32);
        func_002DD068(v0.f32, v0.f32, 1.0f / v0.f32[3]);
        func_002DD128(mat0);
        func_002DD0B0(&mat0[12], &D_006A39B0[12]);
        func_002DCE38(mat0, D_006A3A70, mat0);
        func_002DCE08(v1.f32, mat0, v1.f32);
        func_002DD068(v1.f32, v1.f32, 1.0f / v1.f32[3]);
        func_002DD038(v2, v1.f32, v0.f32);
        v2[1] *= 0.9230768680572509765625f;
        v2[2] = 512.0f;
    }

    func_002DD128(w->transform);
    func_002DCE08(&w->transform[3], mat1, arg->position);
    if (v2[0] == 0.0f && v2[1] == 0.0f) {
        func_002DD0B0(&w->basis.rows[3], &w->transform[3]);
    } else {
        Vec4 *basis = w->basis.rows;
        VU0_LQC2(18, 0, v2);
        VU0_OP("vmul.xy $vf26, $vf18, $vf18");
        VU0_OP("vaddy.x $vf26, $vf26, $vf26y");
        VU0_OP("vsqrt Q, $vf26x");
        VU0_OP("vsub.zw $vf22, $vf0, $vf0");
        VU0_OP("vsub.w $vf21, $vf0, $vf0");
        VU0_OP("vsub.xyw $vf20, $vf0, $vf0");
        VU0_OP("vaddw.z $vf20, $vf0, $vf0w");
        VU0_SQC2(20, 0x20, basis);
        VU0_OP("vwaitq");
        VU0_OP("vaddq.x $vf26, $vf0, Q");
        VU0_OP("vdiv Q, $vf0w, $vf26x");
        VU0_LQC2(17, 0, &w->transform[3]);
        VU0_SQC2(17, 0x30, basis);
        VU0_OP("vwaitq");
        VU0_OP("vmulq.xy $vf22, $vf18, Q");
        VU0_SQC2(22, 0, basis);
        VU0_OP("vopmula.xyz ACC, $vf22, $vf20");
        VU0_OP("vopmsub.xyz $vf21, $vf20, $vf22");
        VU0_SQC2(21, 0x10, basis);
    }

    if (w->directional != 0) {
        w->basis.offset.z = w->transform[3].z * 0.001953125f;
    } else {
        w->basis.offset.z = (D_006A39E8 + w->position[2]) * 0.001953125f;
    }
    func_002DCEC8(v2, v2);
    w->basis.offset.x = v2[0] * w->basis.offset.z;
    w->basis.offset.y = v2[1] * w->basis.offset.z;
    func_002DD038(v1.f32, v1.f32, v0.f32);
    len = KeVu0VecLen(v1.f32);
    w->distanceXY = KeVu0VecLenXY(v1.f32);
    func_002DCEC8(v0.f32, v1.f32);

    if (w->directional != 0) {
        float val;
        v1.f32[0] = 0.0f;
        v1.f32[1] = 0.0f;
        v1.f32[2] = 1.0f;
        v1.f32[0] = (1.0f - (1.0f - func_002DCEA0(v1.f32, v0.f32)) * 0.5f) / 0.3f;
        if (v1.f32[0] > 1.0f) {
            val = 0.0f;
        } else {
            val = 1.0f - v1.f32[0];
        }
        w->basis.offset.intensity = val;
        if (w->direction.angularLimit >= 0.0f) {
            func_002DD0C0(mat0, mat1);
            mat0[12] = 0.0f;
            mat0[13] = 0.0f;
            mat0[14] = 0.0f;
            func_002DCE08(v1.f32, mat0, v1.f32);
            v1.f32[0] = (1.0f - func_002DCEA0(&w->direction, v0.f32)) * 0.5f;
            v1.f32[0] /= w->direction.angularLimit;
            if (v1.f32[0] > 1.0f) {
                val = 0.0f;
            } else {
                val = 1.0f - v1.f32[0];
            }
            v1.f32[0] = val;
            w->basis.offset.intensity *= val;
        }
        v0.f32[0] = w->range - (float)w->rangeBias;
        if (v0.f32[0] > 0.0f) {
            v0.f32[0] = len / v0.f32[0];
            if (v0.f32[0] >= 1.0f) {
                len = 0.0f;
            } else {
                len = 1.0f - v0.f32[0];
            }
            w->basis.offset.intensity *= len;
        } else {
            w->basis.offset.intensity = 0.0f;
        }
    } else {
        if (w->range > 0.0f) {
            float r = w->distanceXY / w->range;
            float val;
            w->basis.offset.intensity = r;
            if (r > 1.0f) {
                val = 0.0f;
            } else {
                val = 1.0f - r;
            }
            w->basis.offset.intensity = val;
        } else {
            w->basis.offset.intensity = 0.0f;
        }
    }
}

void func_0027F928(ParticleLensWork *w)
{
    func_002DD128(w->basis.rows);
    w->attenuation = 1.0f;
}

extern float D_006A39B0[];
extern float D_006A39E8;
void func_002DD0C0(void *, void *);
void func_002DD0B0(void *, void *);
void func_002DD068(void *, void *, float);
void func_002DCE38(void *, const void *, const void *);


void func_0027F960(ParticleLineDraw *arg, int flags)
{
    float m0[4][4];
    float m1[4][4];
    G4PtPlayer pl;
    u8 pad[0x10];
    KeLnsSlot *s = arg->slot;
    ParticleLensWork *lens = s->lens;
    float py;
    float px;
    float sx;
    float sy;
    float t;
    s32 cnt;
    KeLnsItem *it;

    if (lens == (void *)D_006EA450) {
        return;
    }
    if (s->anim == 0) {
        return;
    }
    if (lens->basis.offset.intensity == 0.0f) {
        return;
    }
    if (lens->directional != 0) {
        func_002DD0C0(m0, lens->transform);
    } else {
        func_002DD128(m0);
        m0[3][2] = D_006A39E8 + lens->position[2];
    }
    {
        ShapeAnimation **anim = s->anim;
        __asm__ volatile("" : "+r"(anim) : "r"(m1)); /* DEBT(ORDER): Form matrix address before saving animation pointer. */
        pl.anim = anim;
    }
    pl.draw.color.word = arg->color.word;
    pl.draw.flags = flags;
    pl.draw.matrix = m1;
    pl.draw.secondMatrix = 0;
    __builtin_memset(pl.draw.params, 0, sizeof(u32));
    pl.draw.params[2] = 0;
    pl.draw.params[3] = 0;
    if (lens->directional != 0) {
        py = 0.0f;
        px = 0.0f;
    } else {
        float *b = D_006A39B0;
        py = b[13];
        __asm__("" : "+r"(b) : "f"(py)); /* DEBT(ORDER): Load view y before x. */
        px = b[12];
    }
    {
        float start = (float)s->start;
        float spacing = (float)s->spacing;

        t = lens->basis.offset.x;
        px += t * start;
        sx = t * spacing;
        t = lens->basis.offset.y;
        py += t * start;
        sy = t * spacing;
    }
    t = lens->distanceXY;
    t -= (float)lens->rangeBias;
    if (t <= 0.0f) {
        t = 0.0f;
    } else {
        t = t / (arg->length * lens->basis.offset.z);
        if (t > 1.0f) {
            t = 1.0f;
        }
    }
    if (s->invertAlpha != 0) {
        t = 1.0f - t;
    }
    t = t * ((float)pl.draw.color.channel[3] * lens->basis.offset.intensity);
    it = s->items;
    cnt = s->count;
    while (cnt > 0) {
        float f = it->fraction;

        pl.pos = &it->cursor;
        func_0027F300(&pl);
        cnt--;
        it++;
        px += sx * f;
        py += sy * f;
        m0[3][0] = px;
        m0[3][1] = py;
        pl.draw.color.channel[3] = (u8)(u32)((double)t * ((double)f * 0.75 + 0.25));
        f *= arg->scale;
        m0[0][0] = lens->transform[0].x * f * arg->axisScale[0];
        m0[1][1] = lens->transform[1].y * f * arg->axisScale[1];
        func_002DCE38(m1, arg->matrix, m0);
        func_0027F3A0(&pl);
    }
}

void func_0027FC48(KeLnsSlot *s, ShapeAnimation **anim, int seed)
{
    int i;

    s->anim = anim;
    for (i = 0; i < s->count; i++) {
        func_0027F2E8(&s->items[i].cursor, anim);
    }
    if ((s->flags & 1) == 0) {
        int r = seed;
        for (i = 0; i < s->count; i++) {
            r = (r * 0x80D + 7) & 0xFFFF;
            s->items[i].fraction = (float)r / 65535.0f;
        }
        s->flags |= 1;
    }
}

void func_0027FD48(KeLnsSlot *o) {
    o->anim = 0;
    o->flags = 0;
    o->lens = (void *)D_006EA450;
}





void func_0027FD60(ParticleAttachDraw *arg, int flags)
{
    float m[4][4];
    G4PtPlayer pl;
    u8 pad[0x10];
    AttachWork *w = arg->work;
    ParticleLensWork *lens = w->lens;
    float s;

    if (lens != (void *)D_006EA450 && w->anim != 0 && lens->basis.offset.intensity != 0.0f) {
        if (lens->directional != 0) {
            func_002DD0C0(m, lens->transform);
        } else {
            func_002DD128(m);
            m[3][0] = D_006A39B0[12] + lens->position[0];
            m[3][1] = D_006A39B0[13] + lens->position[1];
            m[3][2] = D_006A39B0[14] + lens->position[2];
        }
        s = arg->scale;
        m[0][0] *= s;
        m[1][1] *= s;
        func_002DD068(m[0], m[0], arg->axisScale[0]);
        func_002DD068(m[1], m[1], arg->axisScale[1]);
        func_002DD068(m[2], m[2], arg->axisScale[2]);
        func_002DCE38(m, arg->matrix, m);
        {
            u32 col = arg->color.word;
            ParticleFrameCursor *pos = &w->cursor;
            float alpha = lens->basis.offset.intensity;
            __asm__ volatile("" : : "r"(lens)); /* DEBT(ORDER): Keep lens work live through the intensity load. */
            pl.draw.color.word = col;
            pl.pos = pos;
            pl.draw.color.channel[3] = (u8)((float)pl.draw.color.channel[3] * alpha);
        }
        pl.anim = w->anim;
        func_0027F300(&pl);
        pl.draw.flags = flags;
        pl.draw.matrix = m;
        pl.draw.secondMatrix = 0;
        __builtin_memset(pl.draw.params, 0, sizeof(u32));
        __builtin_memset(pl.draw.params + 2, 0, sizeof(u32));
        func_0027F3A0(&pl);
    }
}

void func_0027FF00(AttachWork *o) {
    o->anim = 0;
    o->lens = (void *)D_006EA450;
}

void func_0027FF18(ParticleTimedDraw *arg, int flags)
{
    float m[4][4];
    G4PtPlayer pl;
    u8 pad[0x10];
    AttachWork *w = arg->work;
    ParticleLensWork *lens = w->lens;
    float s;
    float a;

    if (lens == (void *)D_006EA450) {
        return;
    }
    if (w->anim == 0) {
        return;
    }
    if (lens->basis.offset.intensity == 0.0f) {
        return;
    }
    func_002DD0B0(m[0], &lens->basis.rows[0]);
    func_002DD0B0(m[1], &lens->basis.rows[1]);
    func_002DD0B0(m[2], &lens->basis.rows[2]);
    func_002DD0B0(m[3], &lens->transform[3]);
    s = (arg->scale * lens->distanceXY) / (float)arg->duration;
    func_002DD068(m[0], m[0], -s);
    func_002DD068(m[1], m[1], s);
    if (lens->directional == 0) {
        m[3][0] = D_006A39B0[12] + lens->position[0];
        m[3][1] = D_006A39B0[13] + lens->position[1];
        m[3][2] = D_006A39B0[14] + lens->position[2];
    }
    func_002DD068(m[0], m[0], arg->axisScale[0]);
    func_002DD068(m[1], m[1], arg->axisScale[1]);
    func_002DD068(m[2], m[2], arg->axisScale[2]);
    func_002DCE38(m, arg->matrix, m);
    s = lens->distanceXY / (float)arg->mode;
    pl.draw.color.word = arg->color.word;
    a = (s > 1.0f) ? 1.0f : s;
    {
        u8 b = pl.draw.color.channel[3];
        ParticleFrameCursor *pos = &w->cursor;
        float alpha = lens->basis.offset.intensity;
        __asm__ volatile("" : : "r"(lens)); /* DEBT(ORDER): Keep lens work live through the intensity load. */
        pl.pos = pos;
        pl.draw.color.channel[3] = (u8)((float)b * alpha * a);
    }
    pl.anim = w->anim;
    func_0027F300(&pl);
    pl.draw.flags = flags;
    pl.draw.matrix = m;
    pl.draw.secondMatrix = 0;
    __builtin_memset(pl.draw.params, 0, sizeof(u32));
    pl.draw.params[2] = 0;
    pl.draw.params[3] = 0;
    func_0027F3A0(&pl);
}

void func_00280150(AttachWork *w, ShapeAnimation **p) {
    w->anim = p;
    func_0027F2E8(&w->cursor, p);
}

void func_00280168(AttachWork *o) {
    o->anim = 0;
    o->lens = (void *)D_006EA450;
}

void func_00280180(ParticleTimedDraw *arg, int flags)
{
    float m[4][4];
    G4PtPlayer pl;
    u8 pad[0x10];
    AttachWork *w = arg->work;
    ParticleLensWork *lens = w->lens;
    float r;
    float inv;
    float s;

    if (lens == (void *)D_006EA450) {
        return;
    }
    if (w->anim == 0) {
        return;
    }
    if (lens->basis.offset.intensity == 0.0f) {
        return;
    }
    inv = 0.0f;
    r = lens->distanceXY / (float)arg->duration;
    if (r > 1.0f) {
    } else {
        inv = 1.0f - r;
    }
    if (lens->directional != 0) {
        func_002DD0C0(m, lens->transform);
    } else {
        func_002DD128(m);
        m[3][0] = D_006A39B0[12] + lens->position[0];
        m[3][1] = D_006A39B0[13] + lens->position[1];
        m[3][2] = D_006A39B0[14] + lens->position[2];
    }
    m[0][0] = arg->scale;
    switch (((u8 *)&arg->mode)[0]) {
    case 1:
        m[0][0] = arg->scale * inv;
        break;
    case 2:
        m[0][0] = r * arg->scale + arg->scale;
        break;
    }
    m[1][1] = arg->scale;
    switch (((u8 *)&arg->mode)[1]) {
    case 1:
        m[1][1] = arg->scale * inv;
        break;
    case 2:
        m[1][1] = r * arg->scale + arg->scale;
        break;
    }
    func_002DD068(m[0], m[0], arg->axisScale[0]);
    func_002DD068(m[1], m[1], arg->axisScale[1]);
    func_002DCE38(m, arg->matrix, m);
    {
        u32 col = arg->color.word;
        ParticleFrameCursor *pos = &w->cursor;
        float alpha = lens->basis.offset.intensity;
        __asm__ volatile("" : : "r"(lens)); /* DEBT(ORDER): Keep lens work live through the intensity load. */
        pl.draw.color.word = col;
        pl.pos = pos;
        pl.draw.color.channel[3] = (u8)((float)pl.draw.color.channel[3] * alpha * inv);
    }
    pl.anim = w->anim;
    func_0027F300(&pl);
    pl.draw.flags = flags;
    pl.draw.matrix = m;
    pl.draw.secondMatrix = 0;
    __builtin_memset(pl.draw.params, 0, sizeof(u32));
    pl.draw.params[2] = 0;
    pl.draw.params[3] = 0;
    func_0027F3A0(&pl);
}

void func_002803A8(AttachWork *o) {
    o->anim = 0;
    o->lens = (void *)D_006EA450;
}
