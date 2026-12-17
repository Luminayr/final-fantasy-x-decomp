#include "color_track.h"
#include "common.h"

#include "../../types/Ovl09436Work.h"

extern Ovl09436Work *D_01B09358;

extern void func_01B08BF8(void *, int);

#define SHARED_FN func_01B01C48
#define SHARED_S1 D_01B09358
#define SHARED_S2 func_01B08BF8
#include "shared/func_01B01C48_09436.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
