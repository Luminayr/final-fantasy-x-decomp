/* Battle-effect overlay 09420: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
extern char D_01B046F8[];
extern char D_01B04708[];
int func_01B03858(char *, ...);
void func_01B03888(char *, ...);
#define SHARED_FN func_01B04178
#define SHARED_S1 func_01B03858
#define SHARED_S2 D_01B046F8
#define SHARED_S3 func_01B03888
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int func_01B04228(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN func_01B04380
#define SHARED_S1 func_01B03888
#define SHARED_S2 D_01B04708
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
