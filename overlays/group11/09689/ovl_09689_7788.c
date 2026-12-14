/* PAL 0x01B07788: particle effect update state machine (1,240 B). */
#include "common.h"

#include "sprite_batch.h"

typedef struct {
    SpriteBatch batch;
    int alpha;
    int fading;
    void *attachment;
} Ovl9689State;

typedef struct {
    void *owner;
    Ovl9689State *st;
} Ovl9689Ctx;

extern void *D_01B00048;
extern float D_01B00920[];
extern float D_01B00960[];

extern void func_01B0A708(void *);
extern float func_001ACED8(void);
extern int func_001ACEA0(void);
extern void func_002DCE08(float *, void *, float *);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DD0C0(void *, void *);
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
    SpriteDraw param;
    void *msg[4];
    void *arg130;
    void *arg134;
    Ovl9689State *st = a0->st;
    /* DEBT(REG): Keep the message address in v1 while filling its matrix slot. */
    register void **pmsg __asm__("$3") = msg;
    /* DEBT(REG): Pass the completed request in a0. */
    register void **a0m __asm__("$4");

    pmsg[1] = m1;
    a0m = pmsg;
    /* DEBT(ORDER): Keep the message base live until the attachment store. */
    __asm__("" : : "r"(pmsg));
    msg[0] = st->attachment;
    func_01B0A708(a0m);

loop:
    switch (st->batch.phase) {
    case 0:
        st->batch.timer = 20;
        st->batch.phase = 1;
        /* fallthrough */
    case 1:
        if (st->batch.timer > 0) {
            break;
        }
        st->alpha = 0xFF;
        st->batch.phase = 10;
        goto loop;

    case 10:
        if (st->alpha <= 0) {
            st->batch.phase = 10000;
            goto loop;
        }
        {
            int i = st->batch.count;
            /* DEBT(REG): Preserve the spawn limit in s7 across random samples. */
            register int end __asm__("$23") = i + 1;
            /* DEBT(REG): Carry the next spawn index in s0 across calls. */
            register int next __asm__("$16");
            next = end;
            st->batch.count = end;
            if (i < end) {
                goto loop_body;
            loop_top:
                next = i + 1;
            loop_body:
                {
                u8 *p;
                u8 *cursorBase;
                SpriteFrameCursor *pa;
                float r;
                /* DEBT(REG): Keep the wrapped slot in s5 through initialization. */
                register int idx __asm__("$21");
                {
                    /* DEBT(REG): Compute the remainder in v1 before copying to s5. */
                    register int rem __asm__("$3") = i % 96;
                    /* DEBT(ORDER): Separate the wrap calculation from the slot assignment. */
                    __asm__("" : "+r"(rem));
                    idx = rem;
                }
                i = next;

                cursorBase = (u8 *)((__SIZE_TYPE__)(idx * sizeof(SpriteFrameCursor)) + (__SIZE_TYPE__)st);
                pa = (SpriteFrameCursor *)(cursorBase + SPRITE_BATCH_OFFSET(frames));
                pa->timer = 0;
                /* DEBT(ORDER): Clear the timer before the frame index. */
                __asm__("" : "+r"(pa));
                pa->frame = 0;
                p = (u8 *)st + idx * 16;
                r = func_001ACED8() - 0.99f;
                st->batch.frames[idx].timer = func_001ACEA0();
                vec[0] = (0.5f - (func_001ACED8() - 0.99f)) * 8.0f * 1000.0f;
                vec[1] = (0.5f - (func_001ACED8() - 0.99f)) * 8.0f * 1000.0f;
                vec[2] = 0.0f;
                vec[3] = 1.0f;
                func_002DCE08(st->batch.pos[idx], m1, vec);
                SPRITE_VELOCITY(p)[0] = 0.5f - (func_001ACED8() - 0.99f);
                SPRITE_VELOCITY(p)[1] = 0.5f - (func_001ACED8() - 0.99f);
                SPRITE_VELOCITY(p)[2] = 0.5f - (func_001ACED8() - 0.99f);
                st->batch.angle[idx] = st->batch.frames[idx].timer;
                {
                    float w = r * 0.75f;
                    /* DEBT(REG): Keep the loop condition in a0 while scaling the particle. */
                    register int cont __asm__("$4") = (i < end);
                    /* DEBT(ORDER): Finish the indexed angle store before scaling. */
                    __asm__("" : "+f"(w) : "r"(idx));
                    /* DEBT(ORDER): Keep the scale product live across the EE multiply latency. */
                    __asm__("" : "+f"(w));
                    /* DEBT(ORDER): Preserve the second scheduling slot before scaling. */
                    __asm__("" : "+f"(w));
                    /* DEBT(ORDER): Preserve the third scheduling slot before scaling. */
                    __asm__("" : "+f"(w));
                    /* DEBT(ORDER): Test continuation after the scale product is ready. */
                    __asm__("" : "+r"(cont));
                    SPRITE_VELOCITY(p)[3] = (w + 0.15f) * 1.6f * 0.5f;
                    if (cont) goto loop_top;
                }
                }
            }
        }
        /* fallthrough */

    case 11:
        {
            int n;
            /* DEBT(REG): Carry the draw index in s4 across matrix and sprite calls. */
            register int i __asm__("$20");
            param.field18 = 0;
            param.flags = 0x80;
            param.matrix = m1;
            m0[0][1] = 0.0f;
            m0[0][2] = 0.0f;
            m0[0][3] = 0.0f;
            m0[1][0] = 0.0f;
            m0[1][2] = 0.0f;
            m0[1][3] = 0.0f;
            m0[2][0] = 0.0f;
            m0[2][1] = 0.0f;
            m0[2][3] = 0.0f;
            param.secondMatrix = m2;
            param.packedParams = 0;
            param.packet = D_01B00048;
            param.color = 0x00808080;
            ((u8 *)&param.color)[3] = (u8)st->alpha;

            {
                int lim = 95;
                int cnt;
                n = 96;
                /* DEBT(ORDER): Materialize capacity before loading the live count. */
                __asm__("" : "+r"(n));
                cnt = st->batch.count;
                if (cnt <= lim) {
                    n = cnt;
                }
            }
            for (i = 0; i < n; i++) {
                int off = i * 16;
                int off2;
                float sc;
                func_002DCE08(m0[3], D_01B00920, st->batch.pos[i]);
                off2 = off;
                sc = SPRITE_VELOCITY((u8 *)st + off2)[3];
                m0[2][2] = sc;
                m0[1][1] = sc;
                m0[0][0] = sc;
                func_002DCE38(m1, D_01B00960, m0);
                func_002DD0C0(m2, m0);
                m2[3][2] -= 20.0f;
                func_002DCE38(m2, D_01B00960, m2);

                draw_batch_frame(&st->batch, i * sizeof(SpriteFrameCursor), &param);
                {
                    u8 *p = (u8 *)st + off2;
                    float vy = SPRITE_VELOCITY(p)[1];
                    float px = SPRITE_POSITION(p)[0];
                    float py = SPRITE_POSITION(p)[1];
                    float vx = SPRITE_VELOCITY(p)[0];
                    SPRITE_VELOCITY(p)[1] = vy - 0.05f;
                    SPRITE_POSITION(p)[1] = py + vy;
                    SPRITE_POSITION(p)[0] = px + vx;
                }
            }
            D_01B00048 = param.packet;
            if (st->fading != 0) {
                st->alpha -= 4;
            }
        }
        break;

    case 10000:
        arg130 = a0->owner;
        func_01B119A8(&arg130);
        arg134 = a0->owner;
        func_01B11980(&arg134);
        st->batch.phase = 20000;
        break;
    }

    st->batch.timer--;
}
