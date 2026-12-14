#include "scene.h"

extern float func_001107C0(struct Chr *);
extern float func_001107C8(struct Chr *);
extern float func_001107D0(struct Chr *);

void func_01B00EA8(int a0, float *out)
{
    struct Chr *chr = func_01B00C08(a0);
    out[0] = func_001107C0(chr) * 0.01f;
    out[1] = func_001107C8(chr) * 0.01f;
    out[2] = func_001107D0(chr) * 0.01f;
}
