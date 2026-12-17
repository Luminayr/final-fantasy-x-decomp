/* Battle-effect overlay 09685: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
extern char D_01B04560[];
extern char D_01B04570[];
#include "../../types/TtVec.h"

int func_01B02910(char *, ...);
void func_01B02940(char *, ...);
#define SHARED_FN func_01B03248
#define SHARED_S1 func_01B02910
#define SHARED_S2 D_01B04560
#define SHARED_S3 func_01B02940
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int func_01B032F8(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN func_01B03450
#define SHARED_S1 func_01B02910
#define SHARED_S2 D_01B04570
#define SHARED_S3 func_01B02940
#include "shared/func_01B02360_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
