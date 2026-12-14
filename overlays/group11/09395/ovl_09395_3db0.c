#include "animated_particle.h"

extern float D_01B05A90[16];
extern float D_01B05AD0[16];
extern float D_01B05B10[16];
extern float D_01B05B50[16];

extern void func_001AACA0(void *);
extern void func_001A9EE0(void *);
extern void func_002DD128(void *);
extern void func_002B57D0(void *, float);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DD1C8(void *, void *, float);

void *func_01B03DB0(ParticleAnimation *s4, ShapeDrawParams *s5, void *s6, float f20) {
    float m0[16];
    float m1[16];

    func_001AACA0(m1);
    func_001A9EE0(m0);
    func_002DD128(D_01B05A90);
    func_002DD128(D_01B05B10);
    func_002DD128(D_01B05B50);
    func_002B57D0(D_01B05A90, s4->scale);
    func_002DCE38(D_01B05A90, D_01B05B50, D_01B05A90);
    func_002DD1C8(D_01B05A90, D_01B05A90, s4->rotation);
    func_002DCE38(D_01B05A90, D_01B05B10, D_01B05A90);
    func_002DCE08(&D_01B05A90[12], m0, s4->pos);
    func_002DD0C0(D_01B05AD0, D_01B05A90);
    D_01B05AD0[14] -= f20;
    func_002DCE38(D_01B05AD0, m1, D_01B05AD0);
    func_002DCE38(D_01B05A90, m1, D_01B05A90);

    s5->matrix = D_01B05A90;
    s5->secondMatrix = D_01B05AD0;
    s4->timer -= 0x200;
    if (s4->timer == 0) {
        ShapeAnimation *anim = s4->data;
        ShapeFrame *frame;
        int offset;
        s4->index++;
        if (s4->index >= anim->frameCount) {
            s4->index = 0;
        }
        frame = (ShapeFrame *)((u8 *)anim + s4->index * sizeof(*frame));
        frame += sizeof(*anim) / sizeof(*frame);
        offset = frame->offset;
        s4->frame = frame;
        /* DEBT(ORDER): Read duration after the signed displacement. */
        s4->timer += ((volatile ShapeFrame *)frame)->duration;
        s4->image = ParticleFrameImage(anim, offset);
    }
    s5->color.channel[0] = s4->r;
    s5->packet = s6;
    s5->color.channel[1] = s4->g;
    s5->color.channel[2] = s4->b;
    s5->color.channel[3] = (s32)(s4->alpha * 127.0f);
    return func_002CD590(s4->image, s5);
}
