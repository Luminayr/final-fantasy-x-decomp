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
            VU0_LQC2(31, 0, src1);
            VU0_LQC2(30, 0, src2);
            VU0_OP("vsub.xyzw $vf31, $vf31, $vf30");
            VU0_SQC2(31, 0, dst);
        }
        obj->i54 = 0;
    }
}
