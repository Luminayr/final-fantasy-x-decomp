#include "ffx/particle_step.h"
#include "scene.h"

#define DRAW_SCENE_PART(part, matrix, factor) { \
    part.pose.scale[3] = factor; \
    part.pose.scale[2] = factor; \
    part.pose.scale[1] = factor; \
    part.pose.scale[0] = factor; \
    func_002DD068(D_006A3930[0], matrix[0], part.pose.scale[0]); \
    func_002DD068(D_006A3930[1], matrix[1], part.pose.scale[1]); \
    func_002DD068(D_006A3930[2], matrix[2], part.pose.scale[2]); \
    *(u_long128 *)D_006A3930[3] = *(u_long128 *)matrix[3]; \
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930); \
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0); \
    SelectParticleHeap(&D_01B01BC0); \
    if (func_00267FA0(&part, PARTICLE_STEP_CALLBACKS) != 0) { \
        part.slotIndex = 0; \
    } \
}

s32 func_01B010A0(void) {
    /* DEBT(FAKE): Reserve the original unused 16-byte stack slot. */
    u8 pad[16];
    s32 t0;
    s32 t1;
    s32 t2;
    (void)pad;

    if (D_01B00458 == 0) {
        return 0;
    }

    if (D_01D01C00 == 0) {
        func_00294B70(D_01B01A34, 0x40, 0x100);
        func_00294B70(D_01B01A38, 0x40, 0x100);
    }

    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);

    {
        s32 f = D_01D01C00;
        u8 *p = D_01C01C00;
        /* DEBT(REG): Keep the particle window offset in $6 across the packet setup. */
        register u32 d __asm__("$6") = (u32)(f - 0x28);
        s32 ok;
        /* DEBT(ORDER): Form the packet address before testing the frame range. */
        __asm__("" : "+r"(d) : "r"(p));
        ok = (d < 0x43);
        /* DEBT(ORDER): Publish the packet pointer after the range check. */
        __asm__("" : "+r"(p) : "r"(ok), "r"(d));
        D_006A3BCC = p;
        if (ok) {
            func_002DD0C0(D_006A39B0, D_006A3970);
            func_01B00BA8();
            f = D_01D01C00;
        }
        t0 = f - 0x65;
        t1 = f - 0x6F;
    }
    if (t0 >= 0 || t1 >= 0) {
        BindParticleResources(&D_01B01BC0, &D_01D02EF0);
        SelectParticleHeap(&D_01B01BC0);

        if (D_01B01A40.slotIndex != 0 && t0 >= 0) {
            DRAW_SCENE_PART(D_01B01A40, D_01D01E10, 0.12f);
        }

        if (D_01B01AC0.slotIndex != 0 && t1 >= 0) {
            DRAW_SCENE_PART(D_01B01AC0, D_01D01E50, 0.2f);
        }

        if (D_01B01B40.slotIndex != 0 && t1 >= 0) {
            DRAW_SCENE_PART(D_01B01B40, D_01D01E90, 0.2f);
        }

        {
            s32 v = t1;
            /* DEBT(ORDER): Keep a separate frame counter across the target loops. */
            __asm__("" : "+r"(v));
            if (v >= 0) {
                if (v == 0) {
                    s32 i1;
                    for (i1 = 0; i1 < D_01D01C0C; i1++) {
                        func_001CE050(D_01D01C10[i1].id, 0x40);
                    }
                }
                if ((u32)(v - 10) < 10) {
                    s32 i2;
                    for (i2 = 0; i2 < D_01D01C0C; i2++) {
                        SceneTarget *a = &D_01D01C10[i2];
                        func_00110820(a->chr, 0);
                    }
                }
                if (v >= 20) {
                    s32 i34;
                    if (t1 == 20) {
                        for (i34 = 0; i34 < D_01D01C0C; i34++) {
                            SceneTarget *a = &D_01D01C10[i34];
                            func_00110820(a->chr, 0x100);
                        }
                    }
                    for (i34 = 0; i34 < D_01D01C0C; i34++) {
                        if (func_001DC7C0(D_01D01C10[i34].id) != 0) {
                            func_001CE2F0(D_01D01C10[i34].id, 0);
                        }
                    }
                }
                if (v < 50) {
                    float f = (float)(1.0 - (double)((float)t1 / 50.0f));
                    /* Eight phases spaced 512 floats apart. */
                    float tbl = D_004F4610[(t1 << 9) & 0xE00];
                    func_001AAC18(0.0f, tbl * f * f * 16.0f);
                } else if (t1 == 50) {
                    func_001AAC18(0.0f, 0.0f);
                }
                if (v < 20) {
                    s32 i5;
                    float f = (float)(1.0 - (double)((float)t1 / 40.0f));
                    for (i5 = 0; i5 < D_01D01C0C; i5++) {
                        float tbl = D_004F4610[((t1 + i5) << 9) & 0xE00];
                        float r = (float)((double)tbl + 1.0) * f * 10.0f;
                        SceneTarget *a = &D_01D01C10[i5];
                        a->displaced.matrix[3][1] = a->root.matrix[3][1] - r;
                        func_00110830(a->chr, a->displaced.matrix);
                    }
                } else if (t1 == 20) {
                    s32 i6;
                    for (i6 = 0; i6 < D_01D01C0C; i6++) {
                        SceneTarget *a = &D_01D01C10[i6];
                        func_00110830(a->chr, 0);
                        func_001C5E90(D_01B01A30, -5, 0);
                    }
                }
            }

            t2 = v - 10;
        }
        if (t2 >= 0) {
            if (t2 < 20) {
                func_01B00568(0x60);
            } else if (t2 < 50) {
                func_01B00568((50 - t2) * 0x60 / 30);
            }
        }
    }

    if (D_01D01C00 == 0xDE) {
        func_001CE2F0(D_01D01C04, 0);
        func_001CDDD8(D_01B01A30);
    }
    D_01D01C00++;
    return 0;
}
