/* 3D clipped line + axes helpers for 09142 (0x01B03E68..0x01B04148) and 09395 (0x01B05170..0x01B05450). */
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
extern float D_01B00F20[3];

extern void func_01B03B28(void);
extern void func_01B03B68(void);
extern void func_01B03B88(u32 x0, u32 y0, u32 z0, u32 x1, u32 y1, u32 z1, u64 rgba);
extern void func_01B03E50(s32 *dst, float *src);
extern void func_002DCFD8(float *, float *, float);
extern int func_002DD9B0(float *);

#define SHARED_FN func_01B03E68
#define SHARED_S1 func_01B03B28
#define SHARED_S2 func_01B03E50
#define SHARED_S3 func_01B03B88
#define SHARED_S4 func_01B03B68
#include "shared/func_01B03E68_09142.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN func_01B04028
#define SHARED_S1 D_01B00F20
#define SHARED_S2 func_01B03E68
#include "shared/func_01B04028_09142.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
