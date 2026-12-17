#include "p8_types.h"
/* 09286 particle pool init & alloc (288 B, 2 funcs). */

#include "../../types/OvlPoolPart.h"

extern OvlPoolPart *g_part_buf;
extern int g_part_cur;
extern int g_part_max;
extern int g_part_unk;

extern P8Task *fn_ovl_3850(P8TaskFn);
extern void fn_ovl_3a18(P8Task *);
extern void fn_ovl_5718(P8Task *);

#define SHARED_FN ovl_09286_55e8
#include "shared/ovl_09286_55e8_09286.inc.c"
#undef SHARED_FN

#define SHARED_FN ovl_09286_5680
#include "shared/ovl_09286_5680_09286.inc.c"
#undef SHARED_FN
