#include "animated_particle.h"

extern float D_01B02030[4][4];
extern float D_01B02070[4][4];
extern float D_01B020B0[4][4];
extern float D_01B020F0[4][4];

extern void func_001A9EE0(void *);
extern void func_001AACA0(void *);
extern void func_002B57D0(void *, float);

extern void func_002DCE38(void *, void *, void *);

extern void func_002DD128(void *);
extern void func_002DD1C8(void *, void *, float);

void *func_01B014A8(ParticleAnimation *s, ShapeDrawParams *d, void *a2, float f0)
{
    float m0[4][4];
    float m1[4][4];

    func_001AACA0(m1);
    func_001A9EE0(m0);
    func_002DD128(D_01B02030);
    func_002DD128(D_01B020B0);
    func_002DD128(D_01B020F0);
    func_002B57D0(D_01B02030, s->scale);
    func_002DCE38(D_01B02030, D_01B020F0, D_01B02030);
    func_002DD1C8(D_01B02030, D_01B02030, s->rotation);
    func_002DCE38(D_01B02030, D_01B020B0, D_01B02030);
    func_002DCE08(D_01B02030[3], m0, s->pos);
    func_002DD0C0(D_01B02070, D_01B02030);
    D_01B02070[3][2] -= f0;
    func_002DCE38(D_01B02070, m1, D_01B02070);
    func_002DCE38(D_01B02030, m1, D_01B02030);
    d->matrix = D_01B02030;
    d->secondMatrix = D_01B02070;
    s->timer -= 0x200;
    if (s->timer == 0) {
        ShapeFrame *f;
        s->index++;
        if (s->index >= s->data->frameCount) {
            s->index = 0;
        }
        f = &s->data->frames[s->index];
        s->frame = f;
        s->image = ParticleFrameImage(s->data, f->offset);
        s->timer += f->duration;
    }
    d->color.channel[0] = s->r;
    d->color.channel[1] = s->g;
    d->color.channel[2] = s->b;
    d->color.channel[3] = (u8)(int)(s->alpha * 127.0f);
    d->packet = a2;
    return func_002CD590(s->image, d);
}
