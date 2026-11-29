/* Unmatched work in progress. ee-gcc2.9-991111-01 -O2 -Btools/cc/ee-as-delay/. Original 1240 B, compiled 1228 B. */
#include "common.h"

typedef struct {
    u16 frame;
    u16 timer;
} PartAnim;

typedef struct {
    u8 pad00[6];
    s16 count;
    u8 pad08[8];
} AnimHdr;

typedef struct {
    s16 off;
    s16 dur;
    u8 pad04[4];
} AnimFrame;

typedef struct {
    u8 pad00[0x10];
    float pos[96][4];
    float vel[96][4];
    u16 unkC10[96];
    PartAnim anim[96];
    AnimHdr *hdrE50;
    u8 padE54[0x18];
    u32 state;
    int timer;
    int count;
    int alpha;
    int flagE7C;
    void *pE80;
} Ovl9689State;

typedef struct {
    void *w00;
    Ovl9689State *st;
} Ovl9689Ctx;

typedef struct {
    u8 pad00[2];
    s16 h02;
    u32 w04;
    unsigned long d08;
    void *p10;
    void *p14;
    u8 b18;
    u8 pad19[3];
    void *p1C;
    u8 pad20[0x10];
} DrawParam;

extern void *D_01B00048;
extern float D_01B00920[];
extern float D_01B00960[];

extern void func_01B0A708(void *);
extern float func_001ACED8(void);
extern int func_001ACEA0(void);
extern void func_002DCE08(float *, void *, float *);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DD0C0(void *, void *);
extern void *func_002CD590(void *, DrawParam *);
extern void func_01B119A8(void *);
extern void func_01B11980(void *);

void func_01B07788(Ovl9689Ctx *a0)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float padC0[4];
    float vec[4];
    u8 padE0[0x10];
    DrawParam param;
    void *msg[4];
    void *arg130;
    void *arg134;
    register Ovl9689State *st __asm__("$19") = a0->st;
    register void **pmsg __asm__("$3") = msg;
    __asm__("" : "+r"(pmsg));

    pmsg[1] = m1;
    msg[0] = st->pE80;
    func_01B0A708(pmsg);

loop:
    switch (st->state) {
    case 0:
        st->timer = 20;
        st->state = 1;
        /* fallthrough */
    case 1:
        if (st->timer > 0) {
            break;
        }
        st->alpha = 0xFF;
        st->state = 10;
        goto loop;

    case 10:
        if (st->alpha <= 0) {
            st->state = 10000;
            goto loop;
        }
        {
            int i = st->count;
            register int end __asm__("$23") = i + 1;
            st->count = end;
            while (i < end) {
                u8 *p;
                PartAnim *pa;
                float r;
                register int idx __asm__("$21");
                register int next __asm__("$16");
                next = i + 1;
                idx = i % 96;
                __asm__("" : "+r"(next));
                i = next;

                p = (u8 *)st + idx * 16;
                pa = &st->anim[idx];
                pa->timer = 0;
                pa->frame = 0;
                r = func_001ACED8() - 0.99f;
                st->anim[idx].timer = func_001ACEA0();
                vec[0] = (0.5f - (func_001ACED8() - 0.99f)) * 8.0f * 1000.0f;
                vec[1] = (0.5f - (func_001ACED8() - 0.99f)) * 8.0f * 1000.0f;
                vec[2] = 0.0f;
                vec[3] = 1.0f;
                func_002DCE08((float *)((u8 *)st + (idx * 16 + 0x10)), m1, vec);
                *(float *)(p + 0x610) = 0.5f - (func_001ACED8() - 0.99f);
                *(float *)(p + 0x614) = 0.5f - (func_001ACED8() - 0.99f);
                *(float *)(p + 0x618) = 0.5f - (func_001ACED8() - 0.99f);
                st->unkC10[idx] = st->anim[idx].timer;
                *(float *)(p + 0x61C) = (r * 0.75f + 0.15f) * 1.6f * 0.5f;
            }
        }
        /* fallthrough */

    case 11:
        {
            int n;
            int i;
            param.b18 = 0;
            param.h02 = 0x80;
            param.p10 = m1;
            m0[0][1] = 0.0f;
            m0[0][2] = 0.0f;
            m0[0][3] = 0.0f;
            m0[1][0] = 0.0f;
            m0[1][2] = 0.0f;
            m0[1][3] = 0.0f;
            m0[2][0] = 0.0f;
            m0[2][1] = 0.0f;
            m0[2][3] = 0.0f;
            param.p1C = m2;
            param.d08 = 0;
            param.p14 = D_01B00048;
            param.w04 = 0x00808080;
            ((u8 *)&param.w04)[3] = (u8)st->alpha;

            n = 96;
            if (st->count <= 95) {
                n = st->count;
            }
            for (i = 0; i < n; i++) {
                int off = i * 16;
                float sc;
                AnimHdr *hdr;
                PartAnim *pa;
                u16 fr;
                func_002DCE08(m0[3], D_01B00920, (float *)((u8 *)st + (off + 0x10)));
                sc = *(float *)((u8 *)st + off + 0x61C);
                m0[0][0] = sc;
                m0[2][2] = sc;
                m0[1][1] = sc;
                func_002DCE38(m1, D_01B00960, m0);
                func_002DD0C0(m2, m0);
                m2[3][2] -= 20.0f;
                func_002DCE38(m2, D_01B00960, m2);

                hdr = st->hdrE50;
                pa = &st->anim[i];
                fr = pa->frame;
                if (fr < hdr->count) {
                    AnimFrame *af = (AnimFrame *)((u8 *)hdr + 0x10 + fr * 8);
                    param.p14 = func_002CD590((u8 *)hdr + af->off, &param);
                    pa->timer += 0x100;
                    if (pa->timer >= af->dur) {
                        pa->timer -= af->dur;
                        pa->frame++;
                    }
                }
                {
                    u8 *p = (u8 *)st + off;
                    float vy = *(float *)(p + 0x614);
                    *(float *)(p + 0x614) = vy - 0.05f;
                    *(float *)(p + 0x14) += vy;
                    *(float *)(p + 0x10) += *(float *)(p + 0x610);
                }
            }
            D_01B00048 = param.p14;
            if (st->flagE7C != 0) {
                st->alpha -= 4;
            }
        }
        break;

    case 10000:
        arg130 = a0->w00;
        func_01B119A8(&arg130);
        arg134 = a0->w00;
        func_01B11980(&arg134);
        st->state = 20000;
        break;
    }

    st->timer--;
}
