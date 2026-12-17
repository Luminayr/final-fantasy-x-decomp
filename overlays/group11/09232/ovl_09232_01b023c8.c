#include "common.h"

#include "ovl_resident.h"
extern int D_01B007DC;
extern int D_006A3BC4;
extern void *D_006A3924;
extern u8 D_01B00808[];
extern u8 D_006A3A70[];
extern u8 D_006A3970[];
extern void *D_01B007E4;
extern void *D_006A3BCC;
extern u8 D_01B00AB8[];
extern int D_01B007F0;
extern int D_01B009C0;

extern int func_01B02B00(void *);

#define SHARED_FN func_01B023C8
#define SHARED_S1 D_01B00808
#define SHARED_S2 func_01B02B00
#define SHARED_S3 D_01B00AB8
#define SHARED_S4 D_01B009C0
#include "shared/func_01B023C8_09232.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
