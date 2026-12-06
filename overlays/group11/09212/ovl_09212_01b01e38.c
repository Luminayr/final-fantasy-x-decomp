#include "common.h"
#include "vu0.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    s16 h00;
    s16 h02;
    s8 b04;
    u8 pad05[3];
} TrailFrame;

typedef struct {
    u8 pad00[6];
    s16 count;
    u8 pad08[8];
    TrailFrame frames[1];
} TrailRes;

typedef struct {
    TrailRes *res;
    int active;
    s16 frame;
    s16 timer;
    u8 pad0C[4];
    Vec4 pos[128];
    u8 c0[4];
    u8 c1[4];
    float f818;
    float f81C;
    float f820;
    int head;
    int steps;
    s8 valid[128];
} OvlTrail;

typedef struct {
    u8 pad00[4];
    u8 rgba[4];
    u8 pad08[8];
    void *mat;
    void *w14;
    u8 pad18[4];
    void *w1C;
} OvlDraw;

extern OvlDraw D_01B012F0;

extern void func_01B05268(void *, void *);
extern void func_002DD038(void *, void *, void *);
extern void func_002DD998(void *, void *, float);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD128(void *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void *func_002CD590(void *, void *);

void func_01B01E38(OvlTrail *tr, Vec4 *basis, Vec4 *curPos)
{
    Vec4 mat0[4];
    Vec4 mat1[4];
    Vec4 mat2[4];
    Vec4 p0;
    Vec4 diff;
    Vec4 interp;
    OvlDraw *draw;
    int remain;
    Vec4 *m1 = mat1;
    Vec4 *m2 = mat2;
    register Vec4 *b __asm__("$23") = basis;
    register int i __asm__("$18");
    int idx;
    float acc;
    float segLen;
    TrailFrame *fr;

    func_01B05268(m1, m2);
    fr = &tr->res->frames[tr->frame];
    if (tr->active != 0) {
        tr->timer -= 512;
        if (tr->timer <= 0) {
            tr->frame++;
            if (tr->frame >= tr->res->count) {
                if (fr->b04 & 0x80) {
                    tr->frame = 0;
                } else {
                    tr->frame--;
                    tr->active = 0;
                    goto done_anim;
                }
            }
            fr = &tr->res->frames[tr->frame];
            tr->timer = fr->h02;
        }
    }
done_anim:
    {
        Vec4 *dst = (Vec4 *)((u32)(tr->head << 4) + (u32)tr + 16);
        draw = &D_01B012F0;
        draw->mat = mat0;
        draw->w1C = 0;
        MMI_COPY_LQ_A3(dst, curPos);
        MMI_COPY_SQ_A3(dst);
    }
    tr->valid[tr->head] = 1;
    idx = tr->head;
    {
        int h = idx + 1;
        tr->head = h;
        if (h >= 128) {
            tr->head = 0;
        }
    }

    remain = 128;
    acc = 0.0f;
    i = 0;
    if (tr->steps > 0) {
        int prev;
        register int neg1 __asm__("$3") = -1;
        register int c127 __asm__("$4") = 127;
        prev = idx - 1;
        if (prev <= neg1) {
            prev = c127;
        }
        if (tr->valid[prev] != 0) {
            register Vec4 *pp0 __asm__("$20") = &p0;
next_seg:
            {
                register u32 lenBits __asm__("$7");
                MMI_COPY_LQ_A3(pp0, (Vec4 *)((u32)(idx << 4) + (u32)tr + 16));
                MMI_COPY_SQ_A3(pp0);
                func_002DD038(&diff, &tr->pos[prev], pp0);
                VU0_LQC2(1, 0, &diff);
                VU0_OP("vmul.xyz $vf1, $vf1, $vf1");
                VU0_OP("vaddy.x $vf1, $vf1, $vf1");
                VU0_OP("vaddz.x $vf1, $vf1, $vf1");
                VU0_OP("vsqrt Q, $vf1x");
                VU0_OP("vwaitq");
                VU0_OP("vaddq.x $vf1, $vf0, Q");
                VU0_QMFC2_NI(lenBits, 1);
                __asm__ volatile("mtc1 %1, %0" : "=f"(segLen) : "r"(lenBits));
                idx--;
                if (idx < 0) {
                    idx = 127;
                }
                if (--remain <= 0) {
                    return;
                }
            }
            if (segLen != 0.0f) {
draw_step:
                draw->rgba[0] = (tr->c1[0] * i + tr->c0[0] * (tr->steps - i)) / tr->steps;
                draw->rgba[1] = (tr->c1[1] * i + tr->c0[1] * (tr->steps - i)) / tr->steps;
                draw->rgba[2] = (tr->c1[2] * i + tr->c0[2] * (tr->steps - i)) / tr->steps;
                draw->rgba[3] = (tr->c1[3] * i + tr->c0[3] * (tr->steps - i)) / tr->steps;

                if (acc >= segLen) {
                    MMI_COPY_LQ_A3(&interp, pp0);
                    MMI_COPY_SQ_A3(&interp);
                } else {
                    func_002DD998(&interp, &diff, acc / segLen);
                    func_002DD020(&interp, pp0, &interp);
                    acc += tr->f820;
                }
                i++;

                {
                    float t = (float)i / (float)tr->steps;
                    float scale = tr->f818 * (1.0f - t) + tr->f81C * t;
                    interp.w = 1.0f;
                    func_002DD128(mat0);
                    func_002DD998(&mat0[0], &b[0], scale);
                    func_002DD998(&mat0[1], &b[1], scale);
                    func_002DD998(&mat0[2], &b[2], scale);
                    func_002DCE08(&mat0[3], m2, &interp);
                    func_002DCE38(mat0, m1, mat0);
                }

                if (draw->rgba[3] != 0) {
                    draw->w14 = func_002CD590((u8 *)tr->res + fr->h00, draw);
                }
            } else {
                i++;
            }

            {
                register int cmp __asm__("$2");
                int steps;
                __asm__("" : "=r"(cmp));
                steps = tr->steps;
                __asm__("" : : "r"(cmp));
                cmp = (i < steps);
                if (cmp) {
                    if (!(acc >= segLen)) {
                        goto draw_step;
                    }
                    {
                        register int neg1_2 __asm__("$3") = -1;
                        prev = idx - 1;
                        if (prev <= neg1_2) {
                            prev = 127;
                        }
                    }
                    acc -= segLen;
                    if (tr->valid[prev] != 0) {
                        goto next_seg;
                    }
                }
            }
        }
    }
}
