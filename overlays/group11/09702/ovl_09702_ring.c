/* Overlay 09702: ring; byte-exact C. */
#include "timed_effect.h"

extern char D_01B01520[];
extern char D_01B01530[];

void *func_002EF0D0(void *p, int v, int n);

int func_01B01110(char *fmt, ...);
void func_01B01140(char *fmt, ...);

void func_01B01198(void)
{
}

void func_01B011A0(void)
{
}

void func_01B011A8(int a, int b)
{
}

void func_01B011B0(void)
{
}

void func_01B011B8(void) {}
void func_01B011C0(void) {}

#define SHARED_FN func_01B011C8
#define SHARED_S1 func_01B01110
#define SHARED_S2 D_01B01520
#define SHARED_S3 func_01B01140
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int func_01B01278(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN func_01B013D0
#define SHARED_S1 func_01B01110
#define SHARED_S2 D_01B01530
#define SHARED_S3 func_01B01140
#include "shared/func_01B02360_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
