#ifndef FFX_COLOR_TRANSITION_UPDATE_H
#define FFX_COLOR_TRANSITION_UPDATE_H

#include "color_transition.h"
#include "p6_visit.h"
#include "vu0.h"

extern void *D_01B00048;
extern void *func_002B2F30(u8 *, u32, u8, u8);
extern void func_002DD038(EffectColor *, EffectColor *, EffectColor *);

extern void CLEAR_COLOR(ColorTransition **);

static inline void UpdateColorTransition(P6Iter *it)
{
    ColorTransition *o;
    u32 col[4];
    ColorTransition *msg;

    P6VisitChildren(it);

    if (it->done & 1) {
        o = (ColorTransition *)it->cur;
        if (o->remaining != 0) {
            EffectColor *color = &o->current;
            EffectColor *delta = &o->delta;
            float *progress = &o->phase;
            VU0_LQC2_INPUTS(30, delta, color, progress);
            VU0_LQC2(31, 0x0, color);
            VU0_LQC2(29, 0x0, progress);
            VU0_OP("vmuly.xyzw $vf30, $vf30, $vf29y");
            VU0_OP("vadd.xyzw $vf31, $vf31, $vf30");
            VU0_SQC2(31, 0x0, color);
            VU0_OP("vftoi0.xyzw $vf31, $vf31");
            VU0_SQC2(31, 0x0, col);
            VU0_OP("vaddy.x $vf29, $vf29, $vf29y");
            VU0_SQC2(29, 0x0, progress);
            D_01B00048 = func_002B2F30(
                D_01B00048,
                (col[0] | (col[2] << 16)) | ((col[3] << 24) | (col[1] << 8)),
                o->drawMode,
                0x80
            );
            if (o->phase >= 0.999f) {
                func_002DD038(color, &o->target, delta);
                o->phase = 0.0f;
                o->remaining--;
            }
        } else if (o->flags & 1) {
            msg = o;
            CLEAR_COLOR(&msg);
        }
    }
}

#endif
