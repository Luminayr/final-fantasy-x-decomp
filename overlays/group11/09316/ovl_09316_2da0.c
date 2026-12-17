#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1B];
    u8 b1B;
} Ovl908;

#include "../../types/Arg8.h"

extern T6_PrOps D_01B00050;
extern u8 D_01B008F0[];
extern Ovl908 D_01B00908;
extern u8 D_01B00928[];
extern u8 D_01B019E0[];
extern void *D_01B0004C;
extern void *D_01B00528;
extern HeapMgr D_01B0E130;
extern HeapCfg *D_01B0E15C;
extern void *D_01B0E160;
extern u8 D_01BB60D0[];
extern u8 D_01DB60D0[];

extern void func_01B022B0(void);
extern void func_01B02D48(void *);
extern void func_01B03C08(Arg8 *);
extern void func_01B0D098(Arg4 *);

#define SHARED_FN ovl_09316_2da0
#define SHARED_S1 func_01B022B0
#define SHARED_S2 D_01DB60D0
#define SHARED_S3 D_01B0E160
#define SHARED_S4 D_01B008F0
#define SHARED_S5 func_01B0D098
#define SHARED_S6 D_01B00908
#define SHARED_S7 func_01B03C08
#define SHARED_S8 D_01B00928
#define SHARED_S9 D_01B00528
#define SHARED_S10 D_01B0E15C
#define SHARED_S11 D_01B0E130
#define SHARED_S12 D_01BB60D0
#define SHARED_S13 func_01B02D48
#define SHARED_S14 D_01B019E0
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
