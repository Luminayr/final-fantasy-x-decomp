#include "common.h"
#include "vu0.h"

typedef struct Node Node;
struct Node {
    void (**vtable)(void *);
    u8 pad04[0x04];
    Node *next;
    u8 pad0C[0x04];
    Node *child;
    u8 pad14[0x06];
    u8 flag1A;
    u8 pad1B[0x05];
    float pos20[4];
    u8 pad30[0x70];
    float matA0[12];
    float posD0[4];
};

typedef struct {
    Node *node;
    u8 flag4;
    u8 flag5;
    u8 pad06[0x0A];
} UpdateArg;

typedef struct {
    u16 frame;
    u16 timer;
} AnimSt;

typedef struct {
    s16 off;
    s16 dur;
    u16 pad04;
    u16 pad06;
} AnimFrame;

typedef struct {
    u8 pad00[0x06];
    s16 count;
    u8 pad08[0x08];
    AnimFrame frames[1];
} Anim;

typedef struct {
    float pos[4];
    AnimSt anim;
    float vx;
    float vy;
    float vz;
    float f20;
    u32 f24;
    union {
        u32 color;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 a;
        } rgba;
    } c;
    float f2C;
    u32 rot;
    u8 pad34[0x0C];
} Particle;

typedef struct {
    u8 pad00[0x24];
    Particle *p[2];
    u16 n[2];
    u8 pad30[0x10];
    float v40[4];
    Node *p50;
    Node *p54;
    Anim *anims[2];
    float f60;
    s32 f64;
} State;

typedef struct {
    State *obj;
    u16 n;
    u16 out_n[2];
    u16 pad0A;
    Particle *out_p[2];
} ArgA928;

typedef struct {
    u16 h00;
    u16 h02;
    u32 color;
    unsigned long u08;
    void *p10;
    u32 u14;
    u8 b18;
    u8 pad19[0x03];
    void *p1C;
    u8 pad20[0x10];
} Spr;

extern u32 D_01B00048;
extern float D_01B009F0[16];
extern float D_01B00A30[16];
extern float eff_sin_t[4096];

extern u32 func_001ACEA0(void);
extern float func_001ACED8(void);
extern void func_01B0A928(ArgA928 *arg);
extern void func_01B0B1A0(State **arg);
extern void func_002DCE08(void *dst, void *m, void *v);
extern void func_002DCE38(void *dst, void *a, void *b);
extern void func_002DD038(void *dst, void *a, void *b);
extern void func_002DD0B0(void *dst, void *src);
extern u32 func_002CD590(void *data, Spr *spr);

static inline void anim_step(AnimSt *st, Anim *anim, Spr *spr)
{
    u16 frame = st->frame;
    if ((s32)frame < anim->count) {
        AnimFrame *f = &anim->frames[frame];
        spr->u14 = func_002CD590((u8 *)anim + f->off, spr);
        st->timer += 0x100;
        if ((s32)st->timer >= f->dur) {
            st->timer -= f->dur;
            st->frame++;
            if ((s32)st->frame >= anim->count) {
                st->frame = 0;
                st->timer = 0;
            }
        }
    }
}

void func_01B0AAE0(UpdateArg *arg)
{
    float mat[4][4];
    float mtx[4][4];
    ArgA928 spawn;
    Spr spr;
    UpdateArg a1;
    UpdateArg a2;
    float dir[4];
    float sc[4];
    State *kill_arg;
    Node *node;
    State *st;
    s32 k;
    s32 i;

    node = arg->node;
    if (node->flag1A == arg->flag5) {
        arg->flag4 = 0;
    } else {
        Node *cur = node->child;
        if (cur != node) {
            do {
                arg->node = cur;
                cur = cur->next;
                ((void (*)(void *))arg->node->vtable[7])(arg);
            } while (cur != node);
        }
        arg->node = node;
        node->flag1A = arg->flag5;
        arg->flag4 = 1;
    }

    if (!(arg->flag4 & 1)) {
        return;
    }

    st = (State *)arg->node;
    a1.node = st->p50;
    a1.flag5 = arg->flag5;
    ((void (*)(void *))a1.node->vtable[7])(&a1);

    a2.node = st->p54;
    a2.flag5 = arg->flag5;
    ((void (*)(void *))a2.node->vtable[7])(&a2);

    if (st->f60 < 0.4f) {
        spawn.n = ((s32)func_001ACEA0() >> 2 & 3) + 2;
        spawn.obj = st;
        func_01B0A928(&spawn);

        func_002DCE08(dir, st->p54->matA0, st->v40);
        func_002DD038(dir, dir, st->p54->posD0);

        for (k = 0; k < 2; k++) {
            Particle *p = spawn.out_p[k];
            for (i = 0; i < (s32)spawn.out_n[k]; i++, p++) {
                float r;
                u32 rnd;
                p->anim.frame = 0;
                p->anim.timer = 0;
                r = func_001ACED8() - 0.99f;
                rnd = func_001ACEA0();
                p->anim.timer = rnd;
                p->f24 = ((rnd & 3) == 0);
                if (p->f24 != 0) {
                    p->f20 = (r * 0.1f + 0.05f) * 0.5f;
                    p->c.color = 0x80606060;
                    p->rot = 0;
                } else {
                    p->f20 = 0.2f;
                    p->c.color = 0x80808000;
                    p->rot = p->anim.timer;
                }
                p->f2C = 0.0f;
                r = r * 2.0f + 0.2f;
                p->vx = dir[0] * r * ((func_001ACED8() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                p->vy = dir[1] * r * ((func_001ACED8() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                p->vz = dir[2] * r * ((func_001ACED8() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                func_002DD0B0(p->pos, st->p50->pos20);
            }
        }
    } else if (st->f64 == 0) {
        kill_arg = st;
        func_01B0B1A0(&kill_arg);
        return;
    }

    spr.b18 = 0;
    spr.h02 = 0x80;
    mat[0][1] = 0.0f;
    mat[0][2] = 0.0f;
    mat[0][3] = 0.0f;
    mat[1][0] = 0.0f;
    mat[1][2] = 0.0f;
    mat[1][3] = 0.0f;
    mat[2][0] = 0.0f;
    mat[2][1] = 0.0f;
    mat[2][3] = 0.0f;
    spr.p1C = mtx;
    spr.p10 = mtx;
    spr.u08 = 0;
    {
        u32 tmp = D_01B00048;
        st->f64 = 0;
        spr.u14 = tmp;
    }

    for (k = 0; k < 2; k++) {
        Particle *p = st->p[k];
        for (i = 0; i < (s32)st->n[k]; i++, p++) {
            if (p->c.rgba.a != 0) {
                float scale;
                u32 rot;
                func_002DCE08(mat[3], D_01B009F0, p->pos);
                rot = p->rot;
                scale = p->f20 * p->f2C;
                mat[2][2] = scale;
                mat[1][1] = scale;
                mat[0][0] = scale;
                sc[0] = eff_sin_t[(rot >> 4) & 0xFFF];
                sc[1] = eff_sin_t[((rot + 0x4000) >> 4) & 0xFFF];
                VU0_LQC2(31, 0, sc);
                VU0_LQC2(30, 0, mat);
                VU0_LQC2(29, 0x10, mat);
                VU0_OP("vmove.xyzw $vf28, $vf30");
                VU0_OP("vmulay.xyzw ACC, $vf30, $vf31y");
                VU0_OP("vmaddx.xyzw $vf30, $vf29, $vf31x");
                VU0_SQC2(30, 0, mat);
                VU0_OP("vmulay.xyzw ACC, $vf29, $vf31y");
                VU0_OP("vmsubx.xyzw $vf29, $vf28, $vf31x");
                VU0_SQC2(29, 0x10, mat);
                func_002DCE38(mtx, D_01B00A30, mat);
                if (p->f2C < 0.7f) {
                    p->f2C += 0.07f;
                    if (p->f2C > 1.0f) {
                        p->f2C = 0.7f;
                    }
                }
                spr.color = p->c.color;
                anim_step(&p->anim, st->anims[p->f24], &spr);
                p->c.rgba.a -= 4;
                p->pos[0] += p->vx;
                p->pos[1] += p->vy;
                p->pos[2] += p->vz;
                p->vy += 0.03f;
                st->f64++;
            }
        }
    }

    D_01B00048 = spr.u14;
    st->f60 += (1.0f / 30.0f);
}
