#include "trail_draw.h"
#include "p9_motion_types.h"

typedef struct {
    ShapePlayer animation;
    u8 pad0C[4];
    float position[4];
    ShapeColor color;
    float scale;
    u8 pad28[8];
} ShapeInstance;

extern s32 func_00116068(void);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DCE38(float *, float *, float *);
extern void func_002DD998(float *, float *, float);
extern void func_01B06120(float *, float *);

void func_01B08780(ShapeInstance *arg0, float *arg1, s32 arg2) {
    float mat0[16];
    float mat1[16];
    float mat2[16];
    ShapeDrawParams *draw;
    s32 i;

    func_01B06120(mat1, mat2);
    draw = &D_01B00F20;
    draw->matrix = mat0;
    draw->secondMatrix = 0;

    for (i = 0; i < arg2; i++, arg0++) {
        ShapeAnimation *data;
        ShapeFrame *ent;
        ShapeFrame *cur;

        float scaleX = arg0->scale;
        draw->color.word = arg0->color.packed;
        func_002DD998(&mat0[0], &arg1[0], scaleX);
        func_002DD998(&mat0[4], &arg1[4], arg0->scale);
        func_002DD998(&mat0[8], &arg1[8], arg0->scale);
        func_002DCE08(&mat0[12], mat2, arg0->position);
        func_002DCE38(mat0, mat1, mat0);

        data = arg0->animation.data;
        ent = &data->frames[arg0->animation.frame];
        if (func_00116068() == 0 && arg0->animation.frame <= 0) {
            cur = &data->frames[0];
        } else {
            if (func_00116068() != 0 && arg0->animation.playing != 0) {
                arg0->animation.timer -= 0x200;
                if (arg0->animation.timer <= 0) {
                    arg0->animation.frame++;
                    if (arg0->animation.frame >= data->packetCount) {
                        if (ent->flags & 0x80) {
                            arg0->animation.frame = 0;
                        } else {
                            arg0->animation.frame--;
                            arg0->animation.playing = 0;
                            cur = ent;
                            goto draw_it;
                        }
                    }
                    ent = &data->frames[arg0->animation.frame];
                    arg0->animation.timer = ent->duration;
                }
            }
            cur = ent;
        }
    draw_it:
        draw->packet = func_002CD590((u8 *)arg0->animation.data + cur->offset, draw);
    }
}
