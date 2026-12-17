/* Battle-effect overlay 09419: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
extern char D_01B042A8[];
extern char D_01B042B8[];
int func_01B03408(char *, ...);
void func_01B03438(char *, ...);
#define SHARED_FN func_01B03D28
#define SHARED_S1 func_01B03408
#define SHARED_S2 D_01B042A8
#define SHARED_S3 func_01B03438
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int func_01B03DD8(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN func_01B03F30
#define SHARED_S1 func_01B03438
#define SHARED_S2 D_01B042B8
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
