#include "vu0.h"

typedef struct {
    char pad00[0x20];
    float v20[4];
    float v30[4];
    float v40[4];
    float f50;
    int i54;
    int i58;
} ObjC680;

typedef struct {
    ObjC680 *obj;
    int flag;
    float val;
} ArgC680;

void ovl_09197_01b0c680(ArgC680 *a0)
{
    ObjC680 *obj = a0->obj;
    obj->f50 = a0->val;
    if (a0->flag != 0) {
        obj->i58 = 1;
    } else {
        obj->i58 = 0;
        {
            register float *dst = obj->v40;
            register float *src1 = obj->v30;
            register float *src2 = obj->v20;
            __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                             "lqc2     $vf30, 0(%1)\n"
                             "vsub.xyzw $vf31, $vf31, $vf30\n"
                             "sqc2     $vf31, 0(%2)"
                             :
                             : "r"(src1), "r"(src2), "r"(dst)
                             : "memory");
        }
        obj->i54 = 0;
    }
}
