/* Twin 3D clipped line + axes helpers for 09575 (0x01B02738..0x01B02A18) and 09574 (0x01B02798..0x01B02A78). */
#include "common.h"

#include "ovl_resident.h"
typedef unsigned long u64;

typedef struct ClipVert {
    s32 x, y, z, w;
    float f10;
    u8 clipped;
    u8 pad15[0xB];
} __attribute__((aligned(16))) ClipVert;

extern u8 D_006A3970[];
extern u8 D_006A3A70[];
extern float D_01B00B00[3];

extern void func_01B023F8(void);
extern void func_01B02438(void);
extern void func_01B02458(u32 x0, u32 y0, u32 z0, u32 x1, u32 y1, u32 z1, u64 rgba);
extern void func_01B02720(s32 *dst, float *src);
extern void func_002DCFD8(float *, float *, float);
extern int func_002DD9B0(float *);

#define SHARED_FN func_01B02738
#define SHARED_S1 func_01B023F8
#define SHARED_S2 func_01B02720
#define SHARED_S3 func_01B02458
#define SHARED_S4 func_01B02438
#include "shared/func_01B03E68_09142.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN func_01B028F8
#define SHARED_S1 D_01B00B00
#define SHARED_S2 func_01B02738
#include "shared/func_01B04028_09142.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
