#include "p3_overlay.h"
#include "p3_mesh_geometry.h"
#include "vu0.h"

typedef unsigned long u_long64;

typedef struct S7110Mesh {
    u32 u00;
    u32 u04;
    u32 u08;
    u8 pad0C[6];
    u16 vtx_cnt;
} S7110Mesh;

typedef struct S7110Sub {
    S7110Mesh *mesh;
    void *p04;
} S7110Sub;

typedef struct S7110A0 {
    u32 u00;
    u16 count;
    u8 pad06[10];
    S7110Sub sub;
} S7110A0;


void func_002B56D8(void *mat, void *a1, void *a2);
float func_002B3DB0(float f);
void func_01B06CA8(void *a0, float *a1, float *a2);

void func_01B07110(S7110A0 *a0, P3FadePool *a1, void *a2, void *a3, float (*vbuf)[4], float f12)
{
    u_long128 mat[4];
    float vec1[4];
    float vec2[4];
    S7110Sub *sub = &a0->sub;
    s32 tri_idx = 0;
    s32 i = 0;

    if ((s32)a0->count > 0) {
        i = 0;
        do {
        S7110Mesh *mesh = sub->mesh;
        u8 *vsrc = (u8 *)mesh + mesh->u08;
        P3MeshGroup *group;

        func_002B56D8(mat, a3, sub->p04);
        {
            /* DEBT(REG): Retail loads the scratchpad address into a1 before transforming vertices. */
            register u32 dead_a1 __asm__("$5") = 0x70003F00;
            /* DEBT(REG): The projection setup takes the output buffer in a2 before advancing a separate destination pointer. */
            register float (*vb_tmp)[4] __asm__("$6") = vbuf;
            /* DEBT(REG): The transform setup materializes an unused 32-bit mask in t1. */
            register u_long64 dead_t1 __asm__("$9");
            /* DEBT(REG): The VU transform loop decrements the vertex count in t2. */
            register u32 vcnt __asm__("$10");
            /* DEBT(REG): The VU loop advances its input vector address in t0. */
            register u8 *src_p __asm__("$8");
            /* DEBT(REG): The VU loop advances its output vector address in a3. */
            register float (*dst_p)[4] __asm__("$7");

            /* DEBT(FAKE): Retain the unused scratchpad address alongside the destination buffer in the projection setup. */
            __asm__ volatile("vmove.xyzw $vf28, $vf0");
            dead_t1 = 0xFFFFFFFFULL;
            /* DEBT(FAKE): Retain the unused mask load emitted by the original transform setup. */
            __asm__ volatile("" : "+r"(dead_a1), "+r"(vb_tmp), "+r"(dead_t1));
            __asm__ volatile("lqc2     $vf24, 0(%0)\n"
                             "lqc2     $vf25, 0x10(%0)\n"
                             "lqc2     $vf26, 0x20(%0)\n"
                             "lqc2     $vf27, 0x30(%0)"
                             :
                             : "r"(mat)
                             : "memory");
            vcnt = mesh->vtx_cnt;
            src_p = vsrc;
            dst_p = vb_tmp;
            do {
                __asm__ volatile("lqc2 $vf28, 0(%0)" : : "r"(src_p) : "memory");
                __asm__ volatile("vmulax.xyzw ACC, $vf24, $vf28x");
                __asm__ volatile("vmadday.xyzw ACC, $vf25, $vf28y");
                __asm__ volatile("vmaddaz.xyzw ACC, $vf26, $vf28z");
                __asm__ volatile("vmaddw.xyzw $vf31, $vf27, $vf0w");
                vcnt--;
                src_p += 16;
                __asm__ volatile("sqc2 $vf31, 0(%0)" : : "r"(dst_p) : "memory");
                dst_p++;
            } while ((s32)vcnt > 0);
        }

        {
            /* DEBT(REG): The packet offset occupies a2 when computing the group pointer. */
            register u32 off4 __asm__("$6") = mesh->u04;
            /* DEBT(REG): The first packet type is compared with the literal 16 in t0. */
            register s32 c16 __asm__("$8") = 16;
            group = (P3MeshGroup *)((u8 *)mesh + off4);
            /* DEBT(ORDER): Keep the outer index live before testing the first packet type. */
            __asm__ volatile("" : "+r"(i));
            if (group->type != c16) {
                goto next_i;
            }
        }
        do {
            P3MeshFace *tri = (P3MeshFace *)(group + 1);
            s32 j;

            for (j = 0; j < group->count; tri++, tri_idx++, j++) {
                /* DEBT(REG): The face lookup and eviction paths share the map pointer in t2. */
                register s16 *tbl __asm__("$10") = a1->map;
                if (tbl[tri_idx] == -1) {
                    u32 i0 = tri->vertex[0];
                    u32 i1 = tri->vertex[1];
                    /* DEBT(REG): The indexed vertex loads form their addresses from the transformed buffer in t0. */
                    float (*vb)[4];
                    /* DEBT(REG): The third vertex index is scaled in a0 while loading the first two heights. */
                    u32 i2;
                    /* DEBT(REG): The center and relative-coordinate calculations both read the first vertex through t3. */
                    float *v0;
                    float *v1;
                    float *v2;
                    /* DEBT(REG): The Y sum accumulates in f3 before the threshold comparison. */
                    register float y0 __asm__("$f3");
                    float y1;
                    float y2;
                    /* DEBT(REG): The mean-height division takes its divisor from f2. */
                    register float c3 __asm__("$f2");

                    /* DEBT(ORDER): Fetch the first two vertex indices before forming their byte offsets. */
                    vb = vbuf;
                    i0 <<= 4;
                    i1 <<= 4;
                    i2 = tri->vertex[2];
                    v0 = (float *)((u8 *)vb + i0);
                    v1 = (float *)((u8 *)vb + i1);
                    y0 = v0[1];
                    i2 <<= 4;
                    y1 = v1[1];
                    v2 = (float *)((u8 *)vb + i2);
                    y2 = v2[1];
                    y0 += y1;
                    c3 = 3.0f;
                    y0 += y2;
                    y0 = y0 / c3;
                    if (y0 <= f12) {
                        P3FadeEnt *ent;
                        /* DEBT(REG): The VU center calculation transfers the float bits for one third from v0. */
                        register u32 third __asm__("$2");
                        /* DEBT(REG): The optional particle-emission test uses v1 after updating the slot. */
                        void *a2_chk;

                        tbl[tri_idx] = a1->nextSlot;
                        ent = &a1->ent[a1->nextSlot];
                        if (ent->faceIndex >= 0) {
                            s32 off = ent->faceIndex << 1;
                            s16 *ep;
                            s32 ev;
                            /* DEBT(FAKE): Select the original 32-bit address add for the evicted face map entry. */
                            __asm__("addu %0, %1, %2" : "=r"(ep) : "r"(tbl), "r"(off));
                            ev = *ep;
                            if (ev >= 0) {
                                *ep = -2;
                            }
                        }
                        a1->nextSlot = (a1->nextSlot + 1) % a1->n;
                        /* DEBT(ORDER): Finish updating the fade ring index before writing the new center and vertices. */
                        __asm__ volatile("" : : : "memory");

                        third = 0x3EAAAAAB;
                        __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                                         "lqc2     $vf2, 0(%1)\n"
                                         "lqc2     $vf3, 0(%2)\n"
                                         "vadd.xyzw $vf31, $vf1, $vf2\n"
                                         "qmtc2    %3, $vf4\n"
                                         "vadd.xyzw $vf31, $vf31, $vf3\n"
                                         "vmulx.xyz $vf31, $vf31, $vf4x\n"
                                         "vsub.xyz $vf1, $vf1, $vf31\n"
                                         "vsub.xyz $vf2, $vf2, $vf31\n"
                                         "vsub.xyz $vf3, $vf3, $vf31\n"
                                         "sqc2     $vf31, 0(%4)\n"
                                         "sqc2     $vf1, 0x20(%4)\n"
                                         "sqc2     $vf2, 0x30(%4)\n"
                                         "sqc2     $vf3, 0x40(%4)\n"
                                         "sq       $0, 0x50(%4)"
                                         :
                                         : "r"(v0), "r"(v1), "r"(v2), "r"(third), "r"(ent)
                                         : "memory");
                        {
                            s32 c4096 = 4096;
                            ent->h1C = 0;
                            ent->faceIndex = tri_idx;
                            ent->age = 0;
                            ent->alpha = c4096;
                        }

                        a2_chk = a2;
                        if (a2_chk != 0) {
                            s32 k;
                            for (k = 0; k < 8; k++) {
                                /* DEBT(REG): The position jitter returned in f0 is copied to f3 and added to all three coordinates. */
                                register float r __asm__("$f3") = func_002B3DB0(4.0f);
                                float r2;
                                vec1[0] = ent->center[0] + r;
                                vec1[1] = ent->center[1] + r;
                                vec1[2] = ent->center[2] + r;
                                r2 = func_002B3DB0(16.0f) + -20.0f;
                                vec2[0] = 0.0f;
                                vec2[2] = 0.0f;
                                vec2[1] = r2;
                                func_01B06CA8(a2, vec1, vec2);
                            }
                        }
                    }
                }
            }
            group = (P3MeshGroup *)tri;
            {
                s32 b1 = group->type;
                /* DEBT(REG): The next packet header is compared with 16 in a2. */
                register s32 c16_end __asm__("$6");
                c16_end = 16;
                if (b1 != c16_end) {
                    break;
                }
            }
        } while (1);
    next_i:
        i++;
        {
            /* DEBT(REG): The outer loop reloads the model count through t0 at its back edge. */
            S7110A0 *a0_t0 = a0;
            /* DEBT(ORDER): Keep the model pointer and updated loop index available together at the count test. */
            if (i >= (s32)a0_t0->count) {
                break;
            }
        }
        } while (1);
    }
}
