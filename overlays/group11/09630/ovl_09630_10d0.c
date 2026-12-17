#include "common.h"

extern void func_01B01300(void *, float *, float *, float *, float *);

#include "../../types/ModelHdr.h"

#include "../../types/SubHdr.h"

#include "../../types/Vtx3.h"

#include "../../types/UvOut.h"

#define SHARED_FN func_01B010D0
#define SHARED_S1 func_01B01300
#include "shared/func_01B01320_09206.inc.c"
#undef SHARED_FN
#undef SHARED_S1
