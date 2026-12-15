#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x20];
    float v20[4];  /* 0x20 */
    float v30[4];  /* 0x30 */
    float v40[4];  /* 0x40 */
    float f50;     /* 0x50 */
    float f54;     /* 0x54 */
    float f58;     /* 0x58 */
    float f5C;     /* 0x5C */
    float f60;     /* 0x60 */
    float f64;     /* 0x64 */
    float f68;     /* 0x68 */
    s32 w6C;       /* 0x6C */
} ObjB8B8;

typedef struct {
    ObjB8B8 *obj;  /* 0x00 */
    s32 flag;      /* 0x04 */
    float f08;     /* 0x08 */
    float f0C;     /* 0x0C */
} ArgsB8B8;

void ovl_09197_01b0b8b8(ArgsB8B8 *a)
{
    ObjB8B8 *o = a->obj;

    o->f50 = a->f08;
    o->f58 = a->f0C;
    if (a->flag != 0) {
        o->w6C = 1;
        return;
    }

    o->w6C = 0;
    {
        float *v40 = o->v40;
        float *v30 = o->v30;
        float *v20 = o->v20;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0(%2)\n"
                         "vsub.xyzw $vf31, $vf31, $vf30\n"
                         "sqc2     $vf31, 0(%1)"
                         :
                         : "r"(v30), "r"(v40), "r"(v20)
                         : "memory");
    }

    o->f54 = o->f5C = 0.0f;
    o->f68 = o->f64 - o->f60;
}
