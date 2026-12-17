#include "particle_draw_setup.h"

extern ParticleScene9649 *D_01B0B1F8;

extern u8 *D_01B0B200;
extern void func_01B05768(void *, void *);

#define SHARED_FN func_01B01AE0
#define SHARED_S1 func_01B05768
#define SHARED_S2 D_01B0B1F8
#define SHARED_S3 D_01B0B200
#include "shared/func_01B023E0_09351.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
