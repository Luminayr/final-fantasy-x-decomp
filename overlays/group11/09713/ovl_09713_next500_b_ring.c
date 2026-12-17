/* Battle-effect overlay 09713: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
extern char D_01B04B80[];
extern char D_01B04B90[];
#include "../../types/TtVec.h"

int func_01B027D8(char *, ...);
void func_01B02808(char *, ...);
#define SHARED_FN func_01B03110
#define SHARED_S1 func_01B027D8
#define SHARED_S2 D_01B04B80
#define SHARED_S3 func_01B02808
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int func_01B031C0(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN func_01B03318
#define SHARED_S1 func_01B027D8
#define SHARED_S2 D_01B04B90
#define SHARED_S3 func_01B02808
#include "shared/func_01B02360_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
