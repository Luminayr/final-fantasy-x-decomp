#include "frame_particle.h"
#include "sprite_animation.h"

extern FrameParticle PARTICLE_SLOTS[PARTICLE_COUNT];
extern ShapeAnimation PARTICLE_ANIMATION;
extern float D_006A39B0[];
extern float D_006A3A70[];
extern void *D_006A3BCC;

extern void func_002DD128(float (*)[4]);
extern void func_002DCE08(float *, float *, void *);
extern void func_002DCE38(float (*)[4], float *, float (*)[4]);

void PARTICLE_FRAME_RENDER(void) {
    SpriteDraw param;
    float mat[4][4];
    int i;
    float *origin;
    float *view;
    ShapeAnimation *hdr;

    for (i = 0; i < PARTICLE_COUNT; i++) {
        FrameParticle *p = &PARTICLE_SLOTS[i];
        ShapeFrame *f;
        void *result;

        origin = D_006A39B0;
        view = D_006A3A70;
        if (p->frame != -1) {
            hdr = &PARTICLE_ANIMATION;
            func_002DD128(mat);
            mat[0][0] = mat[1][1] = mat[2][2] = p->scale;
            func_002DCE08(mat[3], origin, p->position);
            func_002DCE38(mat, view, mat);
            f = &hdr->frames[p->frame];
            param.flags = 0x80;
            param.color = PARTICLE_COLOR;
            param.packedParams = 0;
            param.packet = D_006A3BCC;
            param.field18 = 0;
            param.secondMatrix = mat;
            param.matrix = mat;
            result = func_002CD590((u8 *)hdr + f->offset, &param);
            {
                int age;
                int duration;
                int limit;
                int remaining;

                age = p->timer + 512;
                p->timer = age;
                D_006A3BCC = result;
                duration = f->duration;
                limit = (u16)f->duration;
                if ((s16)age >= duration) {
                    remaining = age - limit;
                    p->timer = remaining;
                    p->frame++;
                    if (p->frame >= hdr->packetCount) {
                        p->frame = -1;
                    }
                }
            }
        }
    }
}
