/* Battle-effect overlay 09532: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
extern char D_01B02010[];
extern char D_01B02020[];
int func_01B01380(char *, ...);
void func_01B013B0(char *, ...);
#define SHARED_FN func_01B01CA0
#define SHARED_S1 func_01B01380
#define SHARED_S2 D_01B02010
#define SHARED_S3 func_01B013B0
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int func_01B01D50(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN func_01B01EA8
#define SHARED_S1 func_01B013B0
#define SHARED_S2 D_01B02020
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
