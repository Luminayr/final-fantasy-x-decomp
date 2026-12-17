#include "scene.h"

extern const P8MotCmd g_data_620[];
extern const P8MotCmd g_data_630[];
extern P8Motion g_state_9078;

extern void func_ovl_1610(TargetMotion *);
extern void func_ovl_2a30(int, void *, int);
extern void func_ovl_4418(int, P8Motion *, const P8MotCmd *);
extern float func_ovl_6358(float, float);

static __inline__ void copy_vec4(void *dst, void *src)
{
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
}

void func_01B02358(TargetMotion *s)
{
    float ang;
    const P8MotCmd *tbl;

    func_ovl_1610(s);
    ang = func_ovl_6358(s->initialRotation[1], s->targetRotation[1]);
    if (s->initialRotation[1] <= ang) {
        tbl = g_data_620;
    } else {
        tbl = g_data_630;
    }
    func_ovl_4418(-1, &g_state_9078, tbl);
    func_ovl_2a30(-1, s->start, 0);
    copy_vec4(s->end, s->pivot);
    s->duration = 0x1A;
    s->remaining = 0x1A;
}
