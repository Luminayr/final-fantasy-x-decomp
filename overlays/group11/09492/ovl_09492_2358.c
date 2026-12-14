#include "scene.h"

extern const P8MotCmd g_data_620[];
extern const P8MotCmd g_data_630[];
extern P8Motion g_state_9078;

extern void func_ovl_1610(TargetMotion *);
extern void func_ovl_2a30(int, void *, int);
extern void func_ovl_4418(int, P8Motion *, const P8MotCmd *);
extern float func_ovl_6358(float, float);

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
    {
        /* DEBT(REG): Use a0 for the end position during the copy. */
        register void *d __asm__("$4") = s->end;
        void *src = s->pivot;
        /* DEBT(ORDER): Form the destination before loading the pivot. */
        __asm__("" : "+r"(d));
        copy_vec4_a3(d, src);
    }
    {
        /* DEBT(REG): Store both frame counters from v1. */
        register int v __asm__("$3") = 0x1A;
        s->duration = v;
        s->remaining = v;
    }
}
