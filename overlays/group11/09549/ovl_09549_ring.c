/* Overlay 09549: vector, matrix, and timed callback helpers. */
#include "timed_effect.h"

extern char D_01B070E0[];
extern char D_01B070F0[];

void *func_002EF0D0(void *p, int v, int n);
double func_002ED038(float f);
double func_002E9290(double d);
float func_002EC440(double d);

int func_01B063F0(char *fmt, ...);
void func_01B06420(char *fmt, ...);

#include "../../types/TtVec.h"
double func_002ED038(float);
double func_002E9290(double);
float func_002EC440(double);

#define SHARED_FN func_01B06D28
#define SHARED_S1 func_01B063F0
#define SHARED_S2 D_01B070E0
#define SHARED_S3 func_01B06420
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int func_01B06DD8(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN func_01B06F30
#define SHARED_S1 func_01B063F0
#define SHARED_S2 D_01B070F0
#define SHARED_S3 func_01B06420
#include "shared/func_01B02360_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
