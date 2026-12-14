#include "scene.h"

#define COPY_VEC4(dst, src) do { \
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory"); \
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory"); \
} while (0)

extern const P8MotCmd D_01B00590[];

extern void func_01B02A30(int, void *, int);
extern void func_01B01610(TargetMotion *);
extern void func_01B04418(int, P8Motion *, const P8MotCmd *);
extern float func_01B06228(void *, void *);

void func_01B01B70(TargetMotion *s)
{
    float tmp[4];
    int frames;

    if (s->next == 0) {
        func_01B02A30(-1, s->pivot, 0);
        func_01B01610(s);
        {
            void *d = s->turnRotation;
            /* DEBT(REG): Keep the target rotation in v0 for the copy. */
            register void *src __asm__("$2") = s->targetRotation;
            int six;
            int one;
            copy_vec4_a3(d, src);
            six = 6;
            /* DEBT(ORDER): Keep the source live across the frame count load. */
            __asm__("" : : "r"(src));
            one = 1;
            /* DEBT(ORDER): Keep the destination live until the side flag is ready. */
            __asm__("" : : "r"(d));
            s->turnFrames = six;
            s->alternateSide = one;
            func_01B04418(-1, &D_01B09078, D_01B00590);
        }
    }
    func_01B02A30(-1, tmp, 0);
    {
        float dist = func_01B06228(tmp, s->destination);
        void *p770 = s->waypoint;
        void *p760 = s->approach;
        frames = (int)(dist / 3.5f);
        if (frames > 300) {
            frames = 300;
        }
        frames++;
        s->duration = frames;
        s->remaining = frames;
        copy_vec4_a3(p770, p760);
        {
            void *d = s->start;
            copy_vec4_a3(d, tmp);
        }
        {
            void *d = s->end;
            copy_vec4_a3(d, p770);
        }
        COPY_VEC4(s->pivot, s->destination);
    }
}
