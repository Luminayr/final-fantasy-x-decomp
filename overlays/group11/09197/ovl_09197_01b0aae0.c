#include "sprite_ring.h"
#include "vu0.h"

typedef struct {
    P6Node node;
    u8 pad1C[4];
    float position[4];
    u8 pad30[0x70];
    float basis[12];
    float translation[4];
} SpriteAnchor;

typedef struct {
    SpriteRing ring;
    u8 pad38[8];
    float direction[4];
    SpriteAnchor *origin, *transform;
    ShapeAnimation *anims[2];
    float age;
    int live;
} State;

extern void *D_01B00048;
extern float D_01B009F0[16];
extern float D_01B00A30[16];
extern float eff_sin_t[4096];

extern u32 func_001ACEA0(void);
extern float func_001ACED8(void);
extern void func_01B0A928(SpriteSpawnBatch *arg);
extern void func_01B0B1A0(State **arg);
extern void func_002DCE08(void *dst, void *m, void *v);
extern void func_002DCE38(void *dst, void *a, void *b);
extern void func_002DD038(void *dst, void *a, void *b);
extern void func_002DD0B0(void *dst, void *src);

void func_01B0AAE0(P6Iter *arg)
{
    float mat[4][4];
    float mtx[4][4];
    SpriteSpawnBatch spawn;
    SpriteDraw spr;
    P6Iter a1;
    P6Iter a2;
    float dir[4];
    float sc[4];
    State *kill_arg;
    P6Node *node;
    State *st;
    s32 k;
    s32 i;

    node = arg->cur;
    if (node->mark == arg->mark) {
        arg->done = 0;
    } else {
        P6Node *cur = node->last;
        if (cur != node) {
            do {
                arg->cur = cur;
                cur = cur->prev;
                arg->cur->vt->fn[7](arg);
            } while (cur != node);
        }
        arg->cur = node;
        node->mark = arg->mark;
        arg->done = 1;
    }

    if (!(arg->done & 1)) {
        return;
    }

    st = (State *)arg->cur;
    a1.cur = &st->origin->node;
    a1.mark = arg->mark;
    a1.cur->vt->fn[7](&a1);

    a2.cur = &st->transform->node;
    a2.mark = arg->mark;
    a2.cur->vt->fn[7](&a2);

    if (st->age < 0.4f) {
        spawn.n = ((s32)func_001ACEA0() >> 2 & 3) + 2;
        spawn.ring = &st->ring;
        func_01B0A928(&spawn);

        func_002DCE08(dir, st->transform->basis, st->direction);
        func_002DD038(dir, dir, st->transform->translation);

        for (k = 0; k < 2; k++) {
            SpriteParticle *p = spawn.out_p[k];
            for (i = 0; i < (s32)spawn.out_n[k]; i++, p++) {
                float r;
                u32 rnd;
                p->anim.frame = 0;
                p->anim.timer = 0;
                r = func_001ACED8() - 0.99f;
                rnd = func_001ACEA0();
                p->anim.timer = rnd;
                p->animationIndex = ((rnd & 3) == 0);
                if (p->animationIndex != 0) {
                    p->baseScale = (r * 0.1f + 0.05f) * 0.5f;
                    p->c.color = 0x80606060;
                    p->rot = 0;
                } else {
                    p->baseScale = 0.2f;
                    p->c.color = 0x80808000;
                    p->rot = p->anim.timer;
                }
                p->growth = 0.0f;
                r = r * 2.0f + 0.2f;
                p->vx = dir[0] * r * ((func_001ACED8() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                p->vy = dir[1] * r * ((func_001ACED8() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                p->vz = dir[2] * r * ((func_001ACED8() - 0.99f) * 0.5f + 0.8f) * 0.7f * 0.25f;
                func_002DD0B0(p->pos, st->origin->position);
            }
        }
    } else if (st->live == 0) {
        kill_arg = st;
        func_01B0B1A0(&kill_arg);
        return;
    }

    spr.field18 = 0;
    spr.flags = 0x80;
    mat[0][1] = 0.0f;
    mat[0][2] = 0.0f;
    mat[0][3] = 0.0f;
    mat[1][0] = 0.0f;
    mat[1][2] = 0.0f;
    mat[1][3] = 0.0f;
    mat[2][0] = 0.0f;
    mat[2][1] = 0.0f;
    mat[2][3] = 0.0f;
    spr.secondMatrix = mtx;
    spr.matrix = mtx;
    spr.packedParams = 0;
    {
        void *tmp = D_01B00048;
        st->live = 0;
        spr.packet = tmp;
    }

    for (k = 0; k < 2; k++) {
        SpriteParticle *p = st->ring.p[k];
        for (i = 0; i < (s32)st->ring.n[k]; i++, p++) {
            if (p->c.rgba.a != 0) {
                float scale;
                u32 rot;
                func_002DCE08(mat[3], D_01B009F0, p->pos);
                rot = p->rot;
                scale = p->baseScale * p->growth;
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
                if (p->growth < 0.7f) {
                    p->growth += 0.07f;
                    if (p->growth > 1.0f) {
                        p->growth = 0.7f;
                    }
                }
                spr.color = p->c.color;
                step_sprite_animation(&p->anim, st->anims[p->animationIndex], &spr, 1);
                p->c.rgba.a -= 4;
                p->pos[0] += p->vx;
                p->pos[1] += p->vy;
                p->pos[2] += p->vz;
                p->vy += 0.03f;
                st->live++;
            }
        }
    }

    D_01B00048 = spr.packet;
    st->age += (1.0f / 30.0f);
}
