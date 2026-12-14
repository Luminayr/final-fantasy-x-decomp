#include "../../trail_effect.h"

/* The stack slot is reused for transform visits, matrix lookup and ring queries. */
typedef union {
    P6Iter visit;
    struct {
        TrailCharacter *character;
        float *matrix;
    } lookup;
    TrailQuery query;
} TrailMessage;

extern s32 D_01B00040;
extern float D_01B00688;

extern float func_001107C0(void *);
extern float func_00110AF0(void *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCEC8(void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD038(void *, void *, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DD0B0(void *, void *);
extern TrailModelTrace func_01B0A998;
extern void func_01B0B430(TrailReservation *);
extern void func_01B0B508(TrailQuery *);
extern void func_01B0C730(void *);
extern void func_01B127C8(P6Iter *);

typedef struct {
    u8 pad00[0x40];
    float inverse[16];
    float transform[16];
    float point[4];
    TrailVector endpoint;
    TrailVector origin;
    TrailVector direction;
    float delta[4];
    u8 pad110[0x10];
    TrailMessage message;
    TrailReservation reservation;
    u8 pad144[0xC];
} TrailUpdateFrame;

static inline TrailUpdateFrame *trail_frame(TrailUpdateFrame *frame)
{
    /* DEBT(REG): Use sp as the base for the fixed stack slots passed to the helpers. */
    register TrailUpdateFrame *ptr __asm__("$29") = frame;
    /* DEBT(FAKE): Use the current stack pointer for this fixed layout at each call site. */
    __asm__("" : "+r"(ptr));
    return ptr;
}

/* A value of 1 keeps a live sample opaque. Values at or below 0.98 fade. */
static inline void fadeTrail(TrailQuery *query)
{
    s32 span, j;
    for (span = 0; span < 2; span++) {
        for (j = 0; j < query->count[span]; j++) {
            P6Vec *point = (P6Vec *)((u32)j * sizeof(P6Vec) + (u32)query->points[span]);
            if (point->w <= 0.98f) {
                float opacity = point->w - 0.03f;
                point->w = opacity;
                if (opacity < 0.0f) {
                    point->w = 0.0f;
                }
            }
        }
    }
}

void func_01B0AE80(P6Iter *visit)
{
    TrailUpdateFrame frame;
    P6Node *node = visit->cur;

    if (node->mark == visit->mark) {
        visit->done = 0;
    } else {
        P6Node *child = node->last;
        while (child != node) {
            visit->cur = child;
            child = child->prev;
            visit->cur->vt->fn[7](visit);
        }
        visit->cur = node;
        node->mark = visit->mark;
        visit->done = 1;
    }

    {
        TrailUpdateFrame *tf = trail_frame(&frame);
        if (visit->done & 1) {
            TrailAttachment *trail = (TrailAttachment *)visit->cur;
            s32 selectMinimum;
            {
                TrailMessage *msg = &tf->message;
                frame.message.visit.cur = &trail->root->node;
                frame.message.visit.mark = visit->mark;
                func_01B127C8(&msg->visit);
            }

            {
                u8 stamp = visit->mark;
                TrailMessage *msg = &trail_frame(&frame)->message;
                P6Node *node;
                /* DEBT(ORDER): Prepare the visit message before reloading the tip. */
                __asm__("" : "+r"(trail) : "r"(msg));
                node = &trail->tip->node;
                frame.message.visit.mark = stamp;
                frame.message.visit.cur = node;
                func_01B127C8(&msg->visit);
            }

            if (D_01B00040 == 0) {
                if (trail->recording != 0) {
                    frame.reservation.ring = &trail->ring;
                    frame.reservation.requested = 1;
                    selectMinimum = 0;
                    trail->hit = 0;

                    {
                        /* DEBT(REG): Keep the height calculation in f0 through the mode switch. */
                        register float height __asm__("$f0");
                        switch (trail->mode) {
                        case 0x1089:
                            selectMinimum = 1;
                        case 0x1071:
                        case 0x1088:
                        case 0x108C: {
                            float f;
                            float *mat;
                            float *dst;
                            height = trail->elapsedSquared;
                            dst = frame.point;
                            {
                                float c30 = 30.0f;
                                float *a2p;
                                /* DEBT(REG): Use a1 for the world transform passed to the vector helper. */
                                register void *a1p __asm__("$5");
                                float f20;
                                a2p = frame.delta;
                                a1p = trail->root;
                                height = height * c30;
                                f20 = 1.0f;
                                {
                                    /* DEBT(REG): Hold the local X offset in f1 while multiplying the height. */
                                    register float c10 __asm__("$f1") = 10.0f;
                                    a1p = ((TrailTransform *)a1p)->world;
                                    frame.delta[2] = 0.0f;
                                    /* DEBT(ORDER): Store Z before Y and X as the transform argument becomes live. */
                                    __asm__ volatile("" : : "r"(a1p), "f"(c10) : "memory");
                                    frame.delta[1] = height;
                                    frame.delta[0] = c10;
                                    /* DEBT(ORDER): Finish the XYZ stores before writing the homogeneous coordinate. */
                                    __asm__ volatile("" : : : "memory");
                                }
                                frame.delta[3] = f20;
                                func_002DCE08(dst, a1p, a2p);
                            }

                            {
                                TrailCharacter *p0 = trail->character;
                                TrailMessage *msg;
                                mat = frame.transform;
                                msg = &frame.message;
                                frame.message.lookup.character = p0;
                                msg->lookup.matrix = mat;
                                func_01B0C730(msg);
                            }
                            frame.delta[0] = 1.0f / func_00110AF0(trail->character->p58);
                            {
                                float *dest;
                                float c100;
                                float v100_0;
                                /* DEBT(REG): Keep the input matrix in a1 through the scale calculation. */
                                register float *a1m __asm__("$5");
                                f = func_001107C0(trail->character->p58);
                                c100 = 100.0f;
                                dest = frame.inverse;
                                v100_0 = frame.delta[0];
                                a1m = mat;
                                /* DEBT(ORDER): Load the original X value before scaling the character extent. */
                                __asm__ volatile("" : : "f"(v100_0), "r"(a1m));
                                f *= c100;
                                frame.delta[0] = v100_0 * f;
                                func_002DCF48(dest, a1m);
                            }
                            func_002DCE08(trail_frame(&frame)->endpoint, trail_frame(&frame)->inverse,
                                          trail_frame(&frame)->point);
                            {
                                float *dst = frame.endpoint;
                                float scale = frame.delta[0];
                                func_002DD068(dst, dst, scale);
                            }
                            {
                                TrailTransform *pos = trail->tip;
                                /* DEBT(REG): Pass the transformed tip destination in a0 before setting W. */
                                register u8 *dest __asm__("$4") = (u8 *)(trail_frame(&frame)->origin);
                                u8 *matr;
                                /* DEBT(ORDER): Load the tip and destination before writing the homogeneous coordinate. */
                                __asm__ volatile("" : : "r"(pos), "r"(dest));
                                frame.endpoint[3] = 1.0f;
                                matr = (u8 *)(trail_frame(&frame)->inverse);
                                /* DEBT(ORDER): Prepare the matrix before taking the translation row. */
                                __asm__("" : "+r"(pos) : "r"(matr));
                                func_002DCE08(dest, matr, pos->world[3]);
                            }
                            {
                                float *dst = frame.origin;
                                float scale = frame.delta[0];
                                func_002DD068(dst, dst, scale);
                            }
                            frame.endpoint[3] = 1.0f;

                            func_002DD038(trail_frame(&frame)->direction, trail_frame(&frame)->endpoint,
                                          trail_frame(&frame)->origin);
                            {
                                float *dst = frame.direction;
                                float scale = 2.0f;
                                func_002DD068(dst, dst, scale);
                            }
                            func_002DD020(trail_frame(&frame)->endpoint, trail_frame(&frame)->origin,
                                          trail_frame(&frame)->direction);

                            {
                                MdcHdr *model = trail->collision;
                                s32 selection = selectMinimum;
                                /* DEBT(ORDER): Preserve the fifth collision argument while addressing the stack vectors. */
                                __asm__ volatile("" : : "r"(selection));
                                trail->hit = func_01B0A998(model, trail_frame(&frame)->direction,
                                                            trail_frame(&frame)->origin,
                                                            trail_frame(&frame)->endpoint, selection);
                            }
                            if (trail->hit != 0) {
                                frame.endpoint[3] = 1.0f;
                                func_002DCE08(trail_frame(&frame)->point, mat, trail_frame(&frame)->endpoint);
                                frame.point[3] = 0.98f;
                            } else {
                                frame.endpoint[3] = 1.0f;
                                func_002DCE08(trail_frame(&frame)->point, mat, trail_frame(&frame)->endpoint);
                                {
                                    u8 *dest = (u8 *)(trail_frame(&frame)->delta);
                                    u8 *matr = (u8 *)(trail_frame(&frame)->point);
                                    TrailTransform *pos = trail->tip;
                                    /* DEBT(ORDER): Set both vector arguments before adding the translation offset. */
                                    __asm__("" : "+r"(dest), "+r"(matr), "+r"(pos));
                                    func_002DD038(dest, matr, pos->world[3]);
                                }
                                {
                                    u8 *dest = (u8 *)(trail_frame(&frame)->point);
                                    TrailTransform *matr = trail->tip;
                                    u8 *pos = (u8 *)(trail_frame(&frame)->delta);
                                    /* DEBT(ORDER): Keep the second vector address live before selecting the tip translation. */
                                    __asm__("" : "+r"(dest), "+r"(matr), "+r"(pos));
                                    func_002DD020(dest, matr->world[3], pos);
                                }
                                frame.point[3] = 1.0f;
                            }
                            break;
                        }
                        default: {
                            float *dst = frame.point;
                            float c30 = 30.0f;
                            /* DEBT(REG): Load the default X coordinate in f2 before scaling the height. */
                            register float c10 __asm__("$f2") = 10.0f;
                            height = trail->elapsedSquared;
                            frame.point[1] = height * c30;
                            frame.point[0] = c10;
                            frame.point[3] = 1.0f;
                            frame.point[2] = 0.0f;
                            func_002DCE08(dst, trail->root->world, dst);
                            frame.point[1] = D_01B00688;
                            frame.point[3] = 0.98f;
                            trail->hit = 1;
                            break;
                        }
                        }
                    }
                    func_01B0B430(&trail_frame(&frame)->reservation);
                    func_002DD0B0(frame.reservation.points[0], trail_frame(&frame)->point);
                    {
                        u8 *dest = (u8 *)(trail_frame(&frame)->delta);
                        u8 *matr = (u8 *)(trail_frame(&frame)->point);
                        TrailTransform *pos = trail->tip;
                        /* DEBT(ORDER): Set both vector arguments before adding the translation offset. */
                        __asm__("" : "+r"(dest), "+r"(matr), "+r"(pos));
                        func_002DD038(dest, matr, pos->world[3]);
                    }
                    func_002DCEC8(trail->direction, trail_frame(&frame)->delta);
                    trail->direction[3] = 1.0f;

                    if (trail->sampleCount < 10) {
                        if ((float)trail->sampleCount * 0.1f <= trail->elapsedSquared) {
                            if (trail->hit != 0) {
                                frame.point[3] = 1.0f;
                            } else {
                                frame.point[3] = 0.0f;
                            }
                            {
                                u32 off = (u32)trail->sampleCount * sizeof(trail->samples[0]);
                                float *src = trail_frame(&frame)->point;
                                /* DEBT(ORDER): Scale the sample index before forming the history destination. */
                                __asm__ volatile("" : : "r"(off), "r"(src));
                                func_002DD0B0((u8 *)trail->samples + off, src);
                            }
                            trail->sampleCount++;
                        }
                    }
                }

                if (D_01B00040 == 0) {
                    frame.message.query.ring = &trail->ring;
                    func_01B0B508(&trail_frame(&frame)->message.query);
                    fadeTrail(&frame.message.query);

                    if (D_01B00040 == 0) {
                        trail->elapsed += 1.0f / 30.0f;
                        trail->elapsedSquared = trail->elapsed * trail->elapsed;
                    }
                }
            }
        }
    }
}
