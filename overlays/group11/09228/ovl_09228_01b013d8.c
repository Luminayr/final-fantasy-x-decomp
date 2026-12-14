#include "ffx/particle_step.h"
#include "scene.h"

s32 func_01B013D8(void)
{
    s32 frame;
    s32 t0;
    s32 t1;
    s32 t2;

    if (D_01B00458 == 0) {
        return 0;
    }

    if (D_01D023C0 == 0x83) {
        func_00294B70(D_01B01944, 0x40, 0x100);
        func_00294B70(D_01B01948, 0x40, 0x100);
    }
    if (D_01D023C0 == 0xD3) {
        func_00294B70(D_01B0194C, 0x40, 0x100);
        func_00294B70(D_01B01950, 0x40, 0x100);
    }

    frame = D_01D023C0;
    t1 = frame - 0xDD;
    t0 = frame - 0x83;
    t2 = frame - 0xF1;
    if (t0 >= 0 || t1 >= 0 || t2 >= 0) {
        BindParticleResources(&D_01B01B60, &D_01D02620);
        SelectParticleHeap(&D_01B01B60);
        func_001AACA0(&D_006A3A70);
        func_001A9EE0(&D_006A3970);
        D_006A3BCC = D_01C01BC0;

        if (t0 >= 0 && D_01B01AE0.slotIndex != 0) {
            D_01B01AE0.pose.scale[0] = D_01B01AE0.pose.scale[1] = D_01B01AE0.pose.scale[2] = D_01B01AE0.pose.scale[3] = 0.8f;
            func_002DD068(D_006A3930[0], D_01D02500[0], D_01B01AE0.pose.scale[0]);
            func_002DD068(D_006A3930[1], D_01D02500[1], D_01B01AE0.pose.scale[1]);
            func_002DD068(D_006A3930[2], D_01D02500[2], D_01B01AE0.pose.scale[2]);
            *(u_long128 *)D_006A3930[3] = *(u_long128 *)D_01D02500[3];
            func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
            func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
            SelectParticleHeap(&D_01B01B60);
            if (func_00267FA0(&D_01B01AE0, PARTICLE_STEP_CALLBACKS) != 0) {
                D_01B01AE0.slotIndex = 0;
            }
        }
        if (t1 >= -5 && D_01B01960.slotIndex != 0) {
            D_01B01960.pose.scale[0] = D_01B01960.pose.scale[1] = D_01B01960.pose.scale[2] = D_01B01960.pose.scale[3] = 1.0f;
            func_002DD068(D_006A3930[0], D_01D02440[0], D_01B01960.pose.scale[0]);
            func_002DD068(D_006A3930[1], D_01D02440[1], D_01B01960.pose.scale[1]);
            func_002DD068(D_006A3930[2], D_01D02440[2], D_01B01960.pose.scale[2]);
            *(u_long128 *)D_006A3930[3] = *(u_long128 *)D_01D02440[3];
            func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
            func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
            SelectParticleHeap(&D_01B01B60);
            if (func_00267FA0(&D_01B01960, PARTICLE_STEP_CALLBACKS) != 0) {
                D_01B01960.slotIndex = 0;
            }
        }
        if (t1 >= 0 && D_01B01A60.slotIndex != 0) {
            D_01B01A60.pose.scale[0] = D_01B01A60.pose.scale[1] = D_01B01A60.pose.scale[2] = D_01B01A60.pose.scale[3] = 1.0f;
            func_002DD068(D_006A3930[0], D_01D024C0[0], D_01B01A60.pose.scale[0]);
            func_002DD068(D_006A3930[1], D_01D024C0[1], D_01B01A60.pose.scale[1]);
            func_002DD068(D_006A3930[2], D_01D024C0[2], D_01B01A60.pose.scale[2]);
            *(u_long128 *)D_006A3930[3] = *(u_long128 *)D_01D024C0[3];
            func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
            func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
            SelectParticleHeap(&D_01B01B60);
            if (func_00267FA0(&D_01B01A60, PARTICLE_STEP_CALLBACKS) != 0) {
                D_01B01A60.slotIndex = 0;
            }
        }
        if (t2 >= 0 && D_01B019E0.slotIndex != 0) {
            D_01B019E0.pose.scale[0] = D_01B019E0.pose.scale[1] = D_01B019E0.pose.scale[2] = D_01B019E0.pose.scale[3] = 1.0f;
            func_002DD068(D_006A3930[0], D_01D02480[0], D_01B019E0.pose.scale[0]);
            func_002DD068(D_006A3930[1], D_01D02480[1], D_01B019E0.pose.scale[1]);
            func_002DD068(D_006A3930[2], D_01D02480[2], D_01B019E0.pose.scale[2]);
            *(u_long128 *)D_006A3930[3] = *(u_long128 *)D_01D02480[3];
            func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
            func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
            SelectParticleHeap(&D_01B01B60);
            if (func_00267FA0(&D_01B019E0, PARTICLE_STEP_CALLBACKS) != 0) {
                D_01B019E0.slotIndex = 0;
            }
        }
        if (t2 >= 0) {
            func_002DD0C0(D_006A39B0, D_006A3970);
            func_01B004E0();
        }
    }

    if (D_01D023C0 >= 0x11E && func_001DC7C0(D_01D023C8) != 0) {
        func_001CE2F0(D_01D023C4, 0);
        func_001CE2F0(D_01D023C8, 4);
        func_001CDDD8(D_01B01940);
    }

    D_01D023C0++;
    return 0;
}
