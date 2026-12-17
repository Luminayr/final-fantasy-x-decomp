#include "particle_draw_setup.h"

#include "ovl_resident.h"
extern ParticleScene9607 *D_01B0A988;
extern void func_01B07B20(int);
extern ParticleMeshTransform *func_01B07E50(int);

#define SHARED_FN func_01B01A90
#define SHARED_S1 D_01B0A988
#define SHARED_S2 func_01B07B20
#define SHARED_S3 func_01B07E50
#include "shared/func_01B01DD0_09607.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
