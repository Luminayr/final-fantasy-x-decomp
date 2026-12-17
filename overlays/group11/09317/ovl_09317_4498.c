#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1B];
    u8 b1B;
} Ovl9A8;

#include "../../types/Arg8.h"

extern T6_PrOps D_01B00050;
extern u8 D_01B00990[];
extern Ovl9A8 D_01B009A8;
extern u8 D_01B009C8[];
extern u8 D_01B02270[];
extern void *D_01B0004C;
extern void *D_01B005C8;
extern HeapMgr D_01B0EE70;
extern HeapCfg *D_01B0EE9C;
extern void *D_01B0EEA0;
extern u8 D_01BC4920[];
extern u8 D_01DC4920[];

extern void func_01B02D60(void);
extern void func_01B04440(void *);
extern void func_01B05C18(Arg8 *);
extern void func_01B0DDD0(Arg4 *);

#define SHARED_FN func_01B04498
#define SHARED_S1 func_01B02D60
#define SHARED_S2 D_01DC4920
#define SHARED_S3 D_01B0EEA0
#define SHARED_S4 D_01B00990
#define SHARED_S5 func_01B0DDD0
#define SHARED_S6 D_01B009A8
#define SHARED_S7 func_01B05C18
#define SHARED_S8 D_01B009C8
#define SHARED_S9 D_01B005C8
#define SHARED_S10 D_01B0EE9C
#define SHARED_S11 D_01B0EE70
#define SHARED_S12 D_01BC4920
#define SHARED_S13 func_01B04440
#define SHARED_S14 D_01B02270
#include "shared/ovl_09316_2da0_09316.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
#undef SHARED_S10
#undef SHARED_S11
#undef SHARED_S12
#undef SHARED_S13
#undef SHARED_S14
