#include "model_trail.h"
#include "vu0.h"
#include "ffx/types.h"

static __inline__ TrailPoint4 *trailPosition(ModelTrail *trail, int index)
{
    return (TrailPoint4 *)(index * sizeof(TrailPoint4) + (u32)trail + (u32)&((ModelTrail *)0)->pos);
}

extern ShapeDrawParams D_01B012F0;

extern void func_01B05268(void *, void *);
extern void func_002DD038(void *, void *, void *);
extern void func_002DD998(void *, void *, float);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD128(void *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void *func_002CD590(void *, ShapeDrawParams *);

void func_01B01E38(ModelTrail *tr, TrailPoint4 *basis, TrailPoint4 *curPos)
{
    TrailPoint4 mat0[4];
    TrailPoint4 mat1[4];
    TrailPoint4 mat2[4];
    TrailPoint4 p0;
    TrailPoint4 diff;
    TrailPoint4 interp;
    ShapeDrawParams *draw;
    int remain;
    TrailPoint4 *m1 = mat1;
    TrailPoint4 *m2 = mat2;
    /* DEBT(REG): Keep the basis in s7 throughout the interpolation loop. */
    register TrailPoint4 *b __asm__("$23") = basis;
    /* DEBT(REG): Carry the draw step in s2 between segments. */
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
                if (fr->flags & 0x80) {
                    tr->frame = 0;
                } else {
                    tr->frame--;
                    tr->active = 0;
                    goto done_anim;
                }
            }
            fr = &tr->res->frames[tr->frame];
            tr->timer = fr->duration;
        }
    }
done_anim:
    {
        TrailPoint4 *dst = trailPosition(tr, tr->head);
        draw = &D_01B012F0;
        draw->matrix = mat0;
        draw->secondMatrix = 0;
        __asm__ volatile("lq       $7, 0(%1)\n"
                         "sq       $7, 0(%0)"
                         :
                         : "r"(dst), "r"(curPos)
                         : "$7", "memory");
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
        /* DEBT(REG): Compare the previous ring index against -1 in v1. */
        register int neg1 __asm__("$3") = -1;
        int c127 = 127;
        prev = idx - 1;
        if (prev <= neg1) {
            prev = c127;
        }
        if (tr->valid[prev] != 0) {
            /* DEBT(REG): Keep the first endpoint in s4 across vector calls. */
            register TrailPoint4 *pp0 __asm__("$20") = &p0;
next_seg:
            {
                /* DEBT(REG): Transfer the VU length to the FPU through a3. */
                register u32 lenBits __asm__("$7");
                __asm__ volatile("lq       $7, 0(%1)\n"
                                 "sq       $7, 0(%0)"
                                 :
                                 : "r"(pp0), "r"(trailPosition(tr, idx))
                                 : "$7", "memory");
                func_002DD038(&diff, &tr->pos[prev], pp0);
                __asm__ volatile("lqc2     $vf1, 0(%2)\n"
                                 "vmul.xyz $vf1, $vf1, $vf1\n"
                                 "vaddy.x  $vf1, $vf1, $vf1\n"
                                 "vaddz.x  $vf1, $vf1, $vf1\n"
                                 "vsqrt    Q, $vf1x\n"
                                 "vwaitq\n"
                                 "vaddq.x  $vf1, $vf0, Q\n"
                                 "qmfc2.ni %0, $vf1\n"
                                 "mtc1     %0, %1"
                                 : "=r"(lenBits), "=f"(segLen)
                                 : "r"(&diff)
                                 : "memory");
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
                draw->color.channel[0] = (tr->endColor.rgba[0] * i + tr->startColor.rgba[0] * (tr->steps - i)) / tr->steps;
                draw->color.channel[1] = (tr->endColor.rgba[1] * i + tr->startColor.rgba[1] * (tr->steps - i)) / tr->steps;
                draw->color.channel[2] = (tr->endColor.rgba[2] * i + tr->startColor.rgba[2] * (tr->steps - i)) / tr->steps;
                draw->color.channel[3] = (tr->endColor.rgba[3] * i + tr->startColor.rgba[3] * (tr->steps - i)) / tr->steps;

                if (acc >= segLen) {
                    __asm__ volatile("lq       $7, 0(%1)\n"
                                     "sq       $7, 0(%0)"
                                     :
                                     : "r"(&interp), "r"(pp0)
                                     : "$7", "memory");
                } else {
                    func_002DD998(&interp, &diff, acc / segLen);
                    func_002DD020(&interp, pp0, &interp);
                    acc += tr->spacing;
                }
                i++;

                {
                    float t = (float)i / (float)tr->steps;
                    float scale = tr->startScale * (1.0f - t) + tr->endScale * t;
                    interp.w = 1.0f;
                    func_002DD128(mat0);
                    func_002DD998(&mat0[0], &b[0], scale);
                    func_002DD998(&mat0[1], &b[1], scale);
                    func_002DD998(&mat0[2], &b[2], scale);
                    func_002DCE08(&mat0[3], m2, &interp);
                    func_002DCE38(mat0, m1, mat0);
                }

                if (draw->color.channel[3] != 0) {
                    draw->packet = func_002CD590((u8 *)tr->res + fr->shapeOffset, draw);
                }
            } else {
                i++;
            }

            {
                /* DEBT(REG): Reserve v0 for the loop bound comparison. */
                register int cmp __asm__("$2");
                int steps;
                /* DEBT(FAKE): Reserve v0 with a dummy output during the steps reload. */
                steps = tr->steps;
                /* DEBT(ORDER): Release v0 before the comparison. */
                __asm__("" : : "r"(cmp));
                cmp = (i < steps);
                if (cmp) {
                    if (!(acc >= segLen)) {
                        goto draw_step;
                    }
                    {
                        int neg1_2 = -1;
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
