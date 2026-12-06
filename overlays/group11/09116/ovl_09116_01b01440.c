#include "common.h"
#include "vu0.h"

typedef float Vec4[4] __attribute__((aligned(16)));

typedef struct {
    s16 h00;
    u16 h02;
    s8 b04;
    u8 pad05[3];
} Ovl09116Frame; /* size 8 */

typedef struct {
    u8 pad00[6];
    s16 frame_count;
    u8 pad08[8];
    Ovl09116Frame frames[1];
} Ovl09116Anim;

typedef struct {
    Ovl09116Anim *anim;
    s32 playing;
    s16 cur_frame;
    u16 timer;
    u8 pad0C[4];
    Vec4 v10;
    Vec4 v20;
    Vec4 v30;
    union {
        u32 w;
        u8 b[4];
    } c40;
    union {
        u32 w;
        u8 b[4];
    } c44;
    float f48;
    u8 pad4C[4];
    float f50;
    float f54;
    float f58;
    s32 w5C;
    s32 w60;
    s32 w64;
    s32 w68;
    s32 w6C;
} Ovl09116Elem; /* size 0x70 */

typedef struct {
    u32 w00;
    union {
        u32 w;
        u8 b[4];
    } col;
    u8 pad08[8];
    void *p10;
    void *p14;
    u8 pad18[4];
    void *p1C;
} Ovl09116Draw;

extern Ovl09116Draw D_01B00720;
extern s32 D_01B06D20;
extern Ovl09116Elem *D_01B06D28;
extern s32 D_01B06D30;
extern s32 D_01B06D34;

void func_01B033C8(float *, float *);
void func_002DD128(float *);
float func_002B3DF8(float);
void func_002DD1C8(float *, float *, float);
void func_002DCE08(Vec4, float *, Vec4);
void func_002DD0C0(float *, float *);
void func_002DCE38(float *, float *, float *);
void *func_002CD590(void *, void *);

void ovl_09116_01b01440(void) {
    float mat00[16];
    float mat40[16];
    float mat80[16];
    float matC0[16];
    float mat100[16];
    Ovl09116Elem *e;
    Ovl09116Draw *draw;
    s32 i;
    s32 active = 0;

    e = D_01B06D28;
    func_01B033C8(mat40, mat80);
    draw = &D_01B00720;
    __asm__("" : "+r"(draw));
    draw->p10 = matC0;
    draw->p1C = mat100;
    func_002DD128(mat00);

    for (i = 0; i < D_01B06D30; i++, e++) {
        if (e->w6C == 0) {
            continue;
        }
        if (e->w5C > 0) {
            e->w5C--;
            continue;
        }
        if (D_01B06D20 == 0) {
            e->f48 = 0.0f;
        }

        {
            register float *v20 __asm__("$2") = e->v20;
            register float *v30 __asm__("$3") = e->v30;
            __asm__("" : "+r"(v20));
            __asm__("" : "+r"(v30) : "r"(v20));
            VU0_LQC2(1, 0, v20);
            VU0_LQC2(2, 0, v30);
            VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
            VU0_SQC2(1, 0, v20);

            VU0_LQC2(1, 0, e->v10);
            VU0_LQC2(2, 0, v20);
            VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
            VU0_SQC2(1, 0, e->v10);
        }

        if (e->f48 > 0.0f) {
            float f = e->f48 - 1.0f;
            draw->col.w = e->c40.w;
            e->f48 = f;
        } else if (e->w60 > 0) {
            s32 t = e->w64;
            if (t < 0) {
                t = -t;
            }
            draw->col.b[0] = (e->c44.b[0] * t + e->c40.b[0] * (e->w60 - t)) / e->w60;
            draw->col.b[1] = (e->c44.b[1] * t + e->c40.b[1] * (e->w60 - t)) / e->w60;
            draw->col.b[2] = (e->c44.b[2] * t + e->c40.b[2] * (e->w60 - t)) / e->w60;
            draw->col.b[3] = (e->c44.b[3] * t + e->c40.b[3] * (e->w60 - t)) / e->w60;
            e->w64++;
            if (e->w64 > e->w60) {
                e->w60 = 0;
            }
        } else {
            draw->col.w = e->c44.w;
            e->w6C = 0;
        }

        if (e->v10[1] > e->f58) {
            e->v10[1] = e->f58;
            e->v20[1] = 0.0f;
            e->v30[1] = 0.0f;
            e->w60 <<= 1;
            e->v20[0] *= func_002B3DF8(0.5f) + 1.0f;
            e->v20[2] *= func_002B3DF8(0.5f) + 1.0f;
        }

        {
            float s = e->f50;
            *(volatile float *)&mat00[0] = s;
            *(volatile float *)&mat00[10] = s;
            *(volatile float *)&mat00[5] = s;
        }
        func_002DD1C8(matC0, mat00, e->v20[3]);
        func_002DCE08(&matC0[12], mat80, e->v10);
        func_002DD0C0(mat100, matC0);
        mat100[14] += e->f54;
        func_002DCE38(mat100, mat40, mat100);
        func_002DCE38(matC0, mat40, matC0);

        {
            Ovl09116Anim *anim = e->anim;
            Ovl09116Frame *fr = &anim->frames[e->cur_frame];
            u16 old = e->cur_frame;
            if (e->playing != 0) {
                e->timer -= 0x200;
                if ((s16)e->timer <= 0) {
                    e->cur_frame = old + 1;
                    if (e->cur_frame >= anim->frame_count) {
                        if (fr->b04 & 0x80) {
                            e->cur_frame = 0;
                        } else {
                            e->cur_frame = old;
                            e->playing = 0;
                            goto skip_fr;
                        }
                    }
                    fr = &anim->frames[e->cur_frame];
                    e->timer = fr->h02;
                }
            }
        skip_fr:
            if (e->w68 == 1 && e->playing == 0) {
                e->w6C = 0;
            }
            draw->p14 = func_002CD590((u8 *)anim + fr->h00, draw);
        }
        active++;
    }

    D_01B06D34 = active;
}
