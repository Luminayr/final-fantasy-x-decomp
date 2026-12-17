/* Overlay 09549: vector, matrix, and timed callback helpers. */
#include "timed_effect.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern float D_01B070D0[4];

#include "../../types/TtVec.h"

void func_01B05F48(float *m)
{
    func_002DCEC8(m, m);
    func_002DCEC8(m + 4, m + 4);
    func_002DCEC8(m + 8, m + 8);
}

void func_01B05F88(void *chr, int bone, float *m)
{
    func_001072F8(chr, bone, m);
    func_01B05F48(m);
}
void func_01B05FB0(float *dst, float *src)
{
    func_002DD0B0(dst, src + 8);
}

void func_01B05FB8(float *v)
{
    OVL_VEC3_RANDOM_UNIT_BODY(v);
}

void func_01B06088(float *m, float scale)
{
    func_002DD128(m);
    m[10] = scale;
    m[5] = scale;
    m[0] = scale;
}

void func_01B060C8(float *a, float *b)
{
    float tmp[4];

    func_002DD0B0(tmp, a);
    func_002DD0B0(a, b);
    func_002DD0B0(b, tmp);
}

#define SHARED_FN func_01B06118
#define SHARED_S1 D_01B070D0
#include "shared/func_01B01DC8_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B06210
#define SHARED_S1 D_01B070D0
#include "shared/func_01B01EC0_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1

float func_01B06330(float *v)
{
    OVL_VEC3_NORMALIZE_LEN_BODY(v);
}

int func_01B063F0(char *fmt, ...)
{
    return 0;
}

void func_01B06420(char *fmt, ...)
{
}

int func_01B06448(char *fmt, ...)
{
    return 0;
}

void func_01B06478(void)
{
}

void func_01B06480(void)
{
}

void func_01B06488(int a, int b)
{
}

void func_01B06490(void)
{
}

void func_01B06498(void) {}
void func_01B064A0(void) {}
