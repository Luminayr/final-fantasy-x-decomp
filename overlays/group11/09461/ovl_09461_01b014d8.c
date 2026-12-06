#include "common.h"
#include "vu0.h"

typedef struct {
    s16 off;     /* 0x00 */
    u16 dur;     /* 0x02 */
    s8 flags;    /* 0x04 */
    u8 pad05[3]; /* stride 8 */
} TexFrame14D8;

typedef struct {
    u8 pad00[6];
    s16 numFrames;         /* 0x06 */
    u8 pad08[8];
    TexFrame14D8 frames[1]; /* 0x10 */
} TexHdr14D8;

typedef struct {
    TexHdr14D8 *tex; /* 0x00 */
    s32 animOn;      /* 0x04 */
    s16 frameIdx;    /* 0x08 */
    s16 frameTimer;  /* 0x0A */
    u8 pad0C[4];
    float pos[4];    /* 0x10 */
    float vel[4];    /* 0x20 */
    float acc[4];    /* 0x30 */
    union {
        u32 w;
        u8 b[4];
    } rgba0;         /* 0x40 */
    union {
        u32 w;
        u8 b[4];
    } rgba1;         /* 0x44 */
    float life;      /* 0x48 */
    u8 pad4C[4];
    float scale;     /* 0x50 */
    float scale0;    /* 0x54 */
    float scale1;    /* 0x58 */
    float zOff;      /* 0x5C */
    float floorY;    /* 0x60 */
    s32 delay;       /* 0x64 */
    s32 fadeMax;     /* 0x68 */
    s32 fadeCur;     /* 0x6C */
    s32 scaleMax;    /* 0x70 */
    s32 scaleCur;    /* 0x74 */
    s32 killOnEnd;   /* 0x78 */
    s32 alive;       /* 0x7C */
} Part14D8;          /* stride 0x80 */

typedef struct {
    u32 u00;
    union {
        u32 w;
        u8 b[4];
    } rgba;          /* 0x04 */
    u32 u08;
    u32 u0C;
    void *p10;       /* 0x10 */
    void *p14;       /* 0x14 */
    u32 u18;
    void *p1C;       /* 0x1C */
} DrawPkt14D8;

extern Part14D8 *D_01B06D68;
extern DrawPkt14D8 D_01B00720;
extern s32 D_01B06D70;
extern s32 D_01B06D74;

extern void func_01B03408(float *, float *);
extern void func_002DD128(float *);
extern float func_002B3DF8(float);
extern void func_002DD1C8(float *, float *, float);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DD0C0(float *, float *);
extern void func_002DCE38(float *, float *, float *);
extern void *func_002CD590(void *, void *);

void ovl_09461_01b014d8(void)
{
    float mat0[4][4];
    float mat1[4][4];
    float mat2[4][4];
    float mat3[4][4];
    float mat4[4][4];
    Part14D8 *p = D_01B06D68;
    DrawPkt14D8 *pkt;
    s32 drawn = 0;
    s32 i;

    func_01B03408(&mat1[0][0], &mat2[0][0]);
    pkt = &D_01B00720;
    __asm__("" : "+r"(pkt));
    pkt->p10 = &mat3[0][0];
    pkt->p1C = &mat4[0][0];
    func_002DD128(&mat0[0][0]);

    for (i = 0; i < D_01B06D70; i++, p++) {
        TexHdr14D8 *hdr;
        TexFrame14D8 *fr;
        float *vel;
        float *acc;
        register float *pos __asm__("$17");
        float s;
        u16 prev;

        if (p->alive == 0) {
            continue;
        }
        if (p->delay > 0) {
            p->delay--;
            continue;
        }

        vel = p->vel;
        acc = p->acc;
        __asm__("" : "+r"(vel), "+r"(acc));
        VU0_LQC2(1, 0, vel);
        VU0_LQC2(2, 0, acc);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, vel);

        pos = p->pos;
        VU0_LQC2(1, 0, pos);
        VU0_LQC2(2, 0, vel);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, pos);

        if (p->life > 0.0f) {
            float nl = p->life - 1.0f;
            pkt->rgba.w = p->rgba0.w;
            p->life = nl;
        } else if (p->fadeMax > 0) {
            s32 t = p->fadeCur;
            if (t < 0) {
                t = -t;
            }
            pkt->rgba.b[0] = (p->rgba1.b[0] * t + p->rgba0.b[0] * (p->fadeMax - t)) / p->fadeMax;
            pkt->rgba.b[1] = (p->rgba1.b[1] * t + p->rgba0.b[1] * (p->fadeMax - t)) / p->fadeMax;
            pkt->rgba.b[2] = (p->rgba1.b[2] * t + p->rgba0.b[2] * (p->fadeMax - t)) / p->fadeMax;
            pkt->rgba.b[3] = (p->rgba1.b[3] * t + p->rgba0.b[3] * (p->fadeMax - t)) / p->fadeMax;
            p->fadeCur++;
            if (p->fadeCur > p->fadeMax) {
                p->fadeMax = 0;
            }
        } else {
            pkt->rgba.w = p->rgba1.w;
            p->alive = 0;
        }

        if (p->pos[1] > p->floorY) {
            p->pos[1] = p->floorY;
            p->vel[1] = 0.0f;
            p->acc[1] = 0.0f;
            p->fadeMax *= 2;
            p->vel[0] *= func_002B3DF8(0.5f) + 1.0f;
            p->vel[2] *= func_002B3DF8(0.5f) + 1.0f;
        }

        s = p->scale;
        if (p->scaleMax > 0) {
            float t = (float)p->scaleCur / (float)p->scaleMax;
            s *= p->scale0 * (1.0f - t) + p->scale1 * t;
            p->scaleCur++;
            if (p->scaleCur > p->scaleMax) {
                p->scaleMax = 0;
            }
        } else {
            s *= p->scale1;
        }

        mat0[0][0] = mat0[1][1] = mat0[2][2] = s;
        func_002DD1C8(&mat3[0][0], &mat0[0][0], p->vel[3]);
        func_002DCE08(mat3[3], &mat2[0][0], pos);
        func_002DD0C0(&mat4[0][0], &mat3[0][0]);
        mat4[3][2] += p->zOff;
        func_002DCE38(&mat4[0][0], &mat1[0][0], &mat4[0][0]);
        func_002DCE38(&mat3[0][0], &mat1[0][0], &mat3[0][0]);

        hdr = p->tex;
        fr = &hdr->frames[p->frameIdx];
        prev = p->frameIdx;
        if (p->animOn != 0) {
            p->frameTimer -= 512;
            if (p->frameTimer <= 0) {
                p->frameIdx = prev + 1;
                if (p->frameIdx >= hdr->numFrames) {
                    if (fr->flags & 0x80) {
                        p->frameIdx = 0;
                    } else {
                        p->frameIdx = prev;
                        p->animOn = 0;
                        goto draw;
                    }
                }
                fr = &hdr->frames[p->frameIdx];
                p->frameTimer = fr->dur;
            }
        }
    draw:
        if (p->killOnEnd == 1 && p->animOn == 0) {
            p->alive = 0;
        }
        pkt->p14 = func_002CD590((u8 *)hdr + fr->off, pkt);
        drawn++;
    }

    D_01B06D74 = drawn;
}
