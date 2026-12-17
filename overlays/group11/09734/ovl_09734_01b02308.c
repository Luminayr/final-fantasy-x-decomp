#include "common.h"

#include "ovl_resident.h"
extern int D_01B007DC;
extern int D_006A3BC4;
extern void *D_006A3924;
extern u8 D_01B00800[];
extern u8 D_006A3A70[];
extern u8 D_006A3970[];
extern void *D_01B007E4;
extern void *D_006A3BCC;
extern u8 D_01B00AA8[];
extern int D_01B007F0;
extern int D_01B009B0;

extern int func_01B029B8(void *);

#define SHARED_FN func_01B02308
#define SHARED_S1 D_01B00800
#define SHARED_S2 func_01B029B8
#define SHARED_S3 D_01B00AA8
#define SHARED_S4 D_01B009B0
#include "shared/func_01B023C8_09232.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
