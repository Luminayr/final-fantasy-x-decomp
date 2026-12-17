/* Battle-effect overlay 09530: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
extern char D_01B01AC8[];
extern char D_01B01AD8[];
int func_01B016A0(char *, ...);
void func_01B016D0(char *, ...);
#define SHARED_FN func_01B01740
#define SHARED_S1 func_01B016A0
#define SHARED_S2 D_01B01AC8
#define SHARED_S3 func_01B016D0
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int func_01B017F0(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN func_01B01948
#define SHARED_S1 func_01B016D0
#define SHARED_S2 D_01B01AD8
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
