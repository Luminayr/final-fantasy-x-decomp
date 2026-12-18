#include "scene.h"

static __inline__ void copy_vec4(void *dst, void *src)
{
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
}

extern const P8MotCmd D_01B00590[];

extern void func_01B02A30(int, void *, int);
extern void func_01B01610(TargetMotion_09492 *);
extern void func_01B04418(int, P8Motion *, const P8MotCmd *);
extern float func_01B06228(void *, void *);

void func_01B01B70(TargetMotion_09492 *s)
{
    float tmp[4];
    int frames;

    if (s->next == 0) {
        func_01B02A30(-1, s->pivot, 0);
        func_01B01610(s);
        copy_vec4(s->turnRotation, s->targetRotation);
        s->turnFrames = 6;
        s->alternateSide = 1;
        func_01B04418(-1, &D_01B09078, D_01B00590);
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
        copy_vec4(s->pivot, s->destination);
    }
}
