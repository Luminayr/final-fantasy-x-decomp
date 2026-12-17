/* Battle-effect overlay 09533: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
extern char D_01B03978[];
extern char D_01B03988[];
int func_01B02BC0(char *, ...);
void func_01B02BF0(char *, ...);
#define SHARED_FN func_01B034E0
#define SHARED_S1 func_01B02BC0
#define SHARED_S2 D_01B03978
#define SHARED_S3 func_01B02BF0
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int func_01B03590(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN func_01B036E8
#define SHARED_S1 func_01B02BF0
#define SHARED_S2 D_01B03988
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
