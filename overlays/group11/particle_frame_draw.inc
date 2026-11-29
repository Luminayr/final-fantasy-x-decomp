#include "common.h"

typedef struct {
    float position[4];
    float scale;
    u16 timer;
    s16 frame;
    u8 pad18[8];
} PartSlot;

typedef struct {
    s16 offset;
    s16 duration;
    u8 pad04[4];
} AnimFrame;

typedef struct {
    u8 pad00[6];
    s16 count;
    u8 pad08[8];
    AnimFrame frames[1];
} AnimHdr;

typedef struct {
    u8 pad00[2];
    s16 h02;
    u32 color;
    unsigned long d08;
    void *p10;
    void *p14;
    u8 b18;
    u8 pad19[3];
    void *p1C;
    u8 pad20[0x10];
} DrawParam;

extern PartSlot PARTICLE_SLOTS[PARTICLE_COUNT];
extern u8 PARTICLE_ANIMATION[];
extern float D_006A39B0[];
extern float D_006A3A70[];
extern void *D_006A3BCC;

extern void func_002DD128(float (*)[4]);
extern void func_002DCE08(float *, float *, void *);
extern void func_002DCE38(float (*)[4], float *, float (*)[4]);
extern void *func_002CD590(void *, DrawParam *);

void PARTICLE_FRAME_RENDER(void) {
    DrawParam param;
    float mat[4][4];
    int i;
    float *origin;
    float *view;
    u8 *hdr;

    for (i = 0; i < PARTICLE_COUNT; i++) {
        PartSlot *p = &PARTICLE_SLOTS[i];
        AnimFrame *f;
        void *result;

        origin = D_006A39B0;
        view = D_006A3A70;
        if (p->frame != -1) {
            hdr = PARTICLE_ANIMATION;
            func_002DD128(mat);
            mat[0][0] = mat[1][1] = mat[2][2] = p->scale;
            func_002DCE08(mat[3], origin, p->position);
            func_002DCE38(mat, view, mat);
            f = &((AnimHdr *)hdr)->frames[p->frame];
            param.h02 = 0x80;
            param.color = PARTICLE_COLOR;
            param.d08 = 0;
            param.p14 = D_006A3BCC;
            param.b18 = 0;
            param.p1C = mat;
            param.p10 = mat;
            result = func_002CD590(hdr + f->offset, &param);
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
                    if (p->frame >= ((AnimHdr *)hdr)->count) {
                        p->frame = -1;
                    }
                }
            }
        }
    }
}
