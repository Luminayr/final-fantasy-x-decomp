#include "vu0.h"
#include "../../color_and_scalar_fade.h"

void func_01B0A6C8(ColorAndScalarFade *arg)
{
    ColorAndScalarTarget *target = arg->object;
    target->channels.colorRate = arg->colorRate;
    target->channels.scalarRate = arg->scalarRate;
    if (arg->mode != 0) {
        target->channels.flags |= 2;
    } else {
        float *p40 = target->channels.colorDelta;
        float *p30 = target->channels.targetColor;
        float *p20 = target->channels.currentColor;
        float d;
        target->channels.flags &= ~2U;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0x0(%1)\n"
                         "vsub.xyzw $vf31, $vf31, $vf30\n"
                         "sqc2     $vf31, 0x0(%2)"
                         :
                         : "r"(p30), "r"(p20), "r"(p40)
                         : "memory");
        d = target->channels.targetScalar - target->channels.currentScalar;
        {
            float z = 0.0f;
            target->channels.scalarPhase = z;
            target->channels.colorPhase = z;
        }
        target->channels.scalarDelta = d;
    }
    target->channels.flags |= 1;
}
