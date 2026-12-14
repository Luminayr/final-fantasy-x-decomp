#include "particle_runtime.h"
#include "common.h"

extern HeapCfg *D_01B004F4;
extern HeapMgr D_01B004F8;

void func_01B0B0D8(Slot80 *a0)
{
    PppPdt **p = D_01B004F4->parts;
    D_006A3924 = &D_01B004F8;
    func_00267658(a0, 0x1000, p[0], 1);
    a0->pose.position.x = 0;
    {
        float f0 = 0.13197001f;
        float f1 = 1.0f;
        a0->pose.angles[3] = 1;
        a0->pose.scale[3] = f1;
        a0->pose.scale[2] = f0;
        a0->pose.position.y = 0;
        a0->pose.position.z = 0;
        /* DEBT(ORDER): finish XYZ before writing the homogeneous coordinate. */
        __asm__ volatile("");
        a0->pose.position.w = f1;
        a0->pose.angles[0] = 0;
        a0->pose.angles[1] = 0;
        a0->pose.angles[2] = 0;
        a0->pose.scale[0] = f0;
        /* DEBT(ORDER): keep the Y scale store after X. */
        __asm__ volatile("");
        a0->pose.scale[1] = f0;
    }
}
