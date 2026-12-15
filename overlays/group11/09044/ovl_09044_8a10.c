#include "common.h"
#include "vu0.h"

typedef unsigned long u_long64;

typedef struct F4aEntry {
    u8 *mesh;
    void *mtx;
    u32 pad08;
    u32 pad0C;
} F4aEntry;

typedef struct F4aList {
    u32 pad00;
    u16 count;
    u8 pad06[10];
    F4aEntry ents[1];
} F4aList;

typedef struct F4aOut {
    u16 count;
    u8 pad02[0x1E];
    u8 v20[0x10];
    u8 v30[0x10];
    u8 data[1];
} F4aOut;

void *func_002B3888(s32 size);
void func_002B56D8(void *dst, void *a, void *b);
void func_002B7EA0(void *a0, void *a1, void *a2, void *a3);
void func_002B39C0(s32 size);

void func_01B08A10(F4aOut *out, F4aList *list, void *mtx_arg)
{
    u8 *buf;
    u8 *dst;
    F4aEntry *ent;
    register s32 i __asm__("$21");
    register s32 total __asm__("$22");

    void *p20;
    void *mat_dst;
    void *p30;

    buf = (u8 *)func_002B3888(0x100);
    __asm__ volatile("" : : : "memory");
    dst = out->data;
    ent = list->ents;
    i = 0;
    total = 0;

    if (list->count != 0) {
        mat_dst = buf + 0x40;
        p20 = out->v20;
        p30 = out->v30;
        do {
            u8 *mesh = ent->mesh;
            void *a0_m = mat_dst;
            u32 voff = *(u32 *)(mesh + 8);
            u8 *cur = mesh + 0x20;
            void *a2_m;
            void *a1_m;
            u8 *verts;
            F4aEntry *next_ent;
            u32 cnt_list;
            register s32 next_i __asm__("$10");
            s32 tag;
            s32 neg1;

            a2_m = ent->mtx;
            a1_m = mtx_arg;
            verts = mesh + voff;
            func_002B56D8(a0_m, a1_m, a2_m);
            __asm__ volatile("lqc2 $vf8, 0x40(%0)" : : "r"(buf) : "memory");
            __asm__ volatile("lqc2 $vf9, 0x50(%0)" : : "r"(buf) : "memory");
            __asm__ volatile("lqc2 $vf10, 0x60(%0)" : : "r"(buf) : "memory");
            __asm__ volatile("lqc2 $vf11, 0x70(%0)" : : "r"(buf) : "memory");

            tag = *(s8 *)(cur + 1);
            neg1 = -1;
            if (tag != neg1) {
                next_ent = ent + 1;
                cnt_list = list->count;
                next_i = i + 1;
                do {
                    s16 ntri;
                    u8 *tri;

                    *(u32 *)(buf + 0) = *(u32 *)(cur + 8);
                    *(u32 *)(buf + 4) = *(u32 *)(cur + 12);
                    ntri = *(s16 *)(cur + 2);
                    tri = cur + 0x20;
                    if (ntri > 0) {
                        s32 k = ntri;
                        do {
                            register u8 *p0 __asm__("$7") = verts + (*(u16 *)(tri + 0) << 4);
                            register u8 *p1 __asm__("$6") = verts + (*(u16 *)(tri + 2) << 4);
                            register u8 *p2 __asm__("$5") = verts + (*(u16 *)(tri + 4) << 4);
                            u32 v0;
                            register u32 v1 __asm__("$3");
                            register u32 a0 __asm__("$4");
                            register u32 c4096 __asm__("$5");
                            u_long64 hdr;
                            register u8 *outp __asm__("$2");

                            __asm__ volatile("lqc2     $vf16, 0(%0)\n"
                                             "lqc2     $vf17, 0(%1)\n"
                                             "lqc2     $vf18, 0(%2)\n"
                                             "vmulax.xyzw ACC, $vf8, $vf16x\n"
                                             "vmadday.xyzw ACC, $vf9, $vf16y\n"
                                             "vmaddaz.xyzw ACC, $vf10, $vf16z\n"
                                             "vmaddw.xyzw $vf16, $vf11, $vf0w\n"
                                             "vmulax.xyzw ACC, $vf8, $vf17x\n"
                                             "vmadday.xyzw ACC, $vf9, $vf17y\n"
                                             "vmaddaz.xyzw ACC, $vf10, $vf17z\n"
                                             "vmaddw.xyzw $vf17, $vf11, $vf0w\n"
                                             "vmulax.xyzw ACC, $vf8, $vf18x\n"
                                             "vmadday.xyzw ACC, $vf9, $vf18y\n"
                                             "vmaddaz.xyzw ACC, $vf10, $vf18z\n"
                                             "vmaddw.xyzw $vf18, $vf11, $vf0w"
                                             :
                                             : "r"(p0), "r"(p1), "r"(p2)
                                             : "memory");

                            v0 = 0x3F000000;
                            __asm__ volatile("qmtc2 %0, $vf14" : : "r"(v0));
                            v0 = 0x3EAAAAAB;
                            __asm__ volatile("qmtc2    %0, $vf15\n"
                                             "vadd.xyz $vf19xyz, $vf16xyz, $vf17xyz\n"
                                             "vadd.xyz $vf19xyz, $vf19xyz, $vf18xyz\n"
                                             "vmulx.xyz $vf19xyz, $vf19xyz, $vf15x\n"
                                             "vadd.xyz $vf20xyz, $vf16xyz, $vf17xyz\n"
                                             "vmulx.xyz $vf20xyz, $vf20xyz, $vf14x\n"
                                             "vadd.xyz $vf21xyz, $vf17xyz, $vf18xyz\n"
                                             "vmulx.xyz $vf21xyz, $vf21xyz, $vf14x\n"
                                             "vadd.xyz $vf22xyz, $vf18xyz, $vf16xyz\n"
                                             "vmulx.xyz $vf22xyz, $vf22xyz, $vf14x"
                                             :
                                             : "r"(v0));

                            v0 = *(u32 *)(tri + 8);
                            v1 = *(u32 *)(tri + 12);
                            a0 = *(u32 *)(tri + 16);
                            __asm__ volatile("pextlh %0, $0, %1" : "=r"(v0) : "r"(v0));
                            __asm__ volatile("pextlh %0, $0, %1" : "=r"(v1) : "r"(v1));
                            __asm__ volatile("pextlh %0, $0, %1" : "=r"(a0) : "r"(a0));
                            __asm__ volatile("psllw %0, %1, 0x10" : "=r"(v0) : "r"(v0));
                            __asm__ volatile("psllw %0, %1, 0x10" : "=r"(v1) : "r"(v1));
                            __asm__ volatile("psllw %0, %1, 0x10" : "=r"(a0) : "r"(a0));
                            __asm__ volatile("psraw %0, %1, 0x10" : "=r"(v0) : "r"(v0));
                            __asm__ volatile("psraw %0, %1, 0x10" : "=r"(v1) : "r"(v1));
                            __asm__ volatile("psraw %0, %1, 0x10" : "=r"(a0) : "r"(a0));
                            c4096 = 0x1000;
                            __asm__ volatile("pcpyld %0, %1, %2" : "=r"(v0) : "r"(c4096), "r"(v0));
                            __asm__ volatile("pcpyld %0, %1, %2" : "=r"(v1) : "r"(c4096), "r"(v1));
                            __asm__ volatile("pcpyld %0, %1, %2" : "=r"(a0) : "r"(c4096), "r"(a0));
                            __asm__ volatile("qmtc2    %0, $vf24\n"
                                             "qmtc2    %1, $vf25\n"
                                             "qmtc2    %2, $vf26\n"
                                             "vitof12.xyz $vf24xyz, $vf24xyz\n"
                                             "vitof12.xyz $vf25xyz, $vf25xyz\n"
                                             "vitof12.xyz $vf26xyz, $vf26xyz\n"
                                             "vmove.zw $vf27zw, $vf24zw\n"
                                             "vmove.zw $vf28zw, $vf24zw\n"
                                             "vmove.zw $vf29zw, $vf24zw\n"
                                             "vmove.zw $vf30zw, $vf24zw\n"
                                             "vadd.xy  $vf27xy, $vf24xy, $vf25xy\n"
                                             "vadd.xy  $vf27xy, $vf27xy, $vf26xy\n"
                                             "vmulx.xy $vf27xy, $vf27xy, $vf15x\n"
                                             "vadd.xy  $vf28xy, $vf24xy, $vf25xy\n"
                                             "vmulx.xy $vf28xy, $vf28xy, $vf14x\n"
                                             "vadd.xy  $vf29xy, $vf25xy, $vf26xy\n"
                                             "vmulx.xy $vf29xy, $vf29xy, $vf14x\n"
                                             "vadd.xy  $vf30xy, $vf26xy, $vf24xy\n"
                                             "vmulx.xy $vf30xy, $vf30xy, $vf14x"
                                             :
                                             : "r"(v0), "r"(v1), "r"(a0));

                            hdr = *(u_long64 *)buf;
                            outp = dst;
                            __asm__ volatile("" : "+r"(hdr), "+r"(outp));

                            __asm__ volatile("sqc2     $vf19, 0x40(%0)\n"
                                             "sqc2     $vf16, 0x50(%0)\n"
                                             "sqc2     $vf20, 0x60(%0)\n"
                                             "sqc2     $vf27, 0x10(%0)\n"
                                             "sqc2     $vf24, 0x20(%0)\n"
                                             "sqc2     $vf28, 0x30(%0)\n"
                                             "vadd.xyz $vf31xyz, $vf19xyz, $vf16xyz\n"
                                             "vadd.xyz $vf31xyz, $vf31xyz, $vf20xyz\n"
                                             "vmulx.xyz $vf31xyz, $vf31xyz, $vf15x\n"
                                             "sqc2     $vf31, 0x70(%0)"
                                             :
                                             : "r"(outp)
                                             : "memory");
                            *(u_long64 *)(outp + 0) = hdr;
                            *(u32 *)(outp + 8) = 0;
                            outp += 0x80;
                            __asm__ volatile("" : "+r"(outp));

                            __asm__ volatile("sqc2     $vf19, 0x40(%0)\n"
                                             "sqc2     $vf20, 0x50(%0)\n"
                                             "sqc2     $vf17, 0x60(%0)\n"
                                             "sqc2     $vf27, 0x10(%0)\n"
                                             "sqc2     $vf28, 0x20(%0)\n"
                                             "sqc2     $vf25, 0x30(%0)\n"
                                             "vadd.xyz $vf31xyz, $vf19xyz, $vf20xyz\n"
                                             "vadd.xyz $vf31xyz, $vf31xyz, $vf17xyz\n"
                                             "vmulx.xyz $vf31xyz, $vf31xyz, $vf15x\n"
                                             "sqc2     $vf31, 0x70(%0)"
                                             :
                                             : "r"(outp)
                                             : "memory");
                            *(u_long64 *)(outp + 0) = hdr;
                            *(u32 *)(outp + 8) = 0;
                            outp += 0x80;
                            __asm__ volatile("" : "+r"(outp));

                            __asm__ volatile("sqc2     $vf19, 0x40(%0)\n"
                                             "sqc2     $vf17, 0x50(%0)\n"
                                             "sqc2     $vf21, 0x60(%0)\n"
                                             "sqc2     $vf27, 0x10(%0)\n"
                                             "sqc2     $vf25, 0x20(%0)\n"
                                             "sqc2     $vf29, 0x30(%0)\n"
                                             "vadd.xyz $vf31xyz, $vf19xyz, $vf17xyz\n"
                                             "vadd.xyz $vf31xyz, $vf31xyz, $vf21xyz\n"
                                             "vmulx.xyz $vf31xyz, $vf31xyz, $vf15x\n"
                                             "sqc2     $vf31, 0x70(%0)"
                                             :
                                             : "r"(outp)
                                             : "memory");
                            *(u_long64 *)(outp + 0) = hdr;
                            *(u32 *)(outp + 8) = 0;
                            outp += 0x80;
                            __asm__ volatile("" : "+r"(outp));

                            __asm__ volatile("sqc2     $vf19, 0x40(%0)\n"
                                             "sqc2     $vf21, 0x50(%0)\n"
                                             "sqc2     $vf18, 0x60(%0)\n"
                                             "sqc2     $vf27, 0x10(%0)\n"
                                             "sqc2     $vf29, 0x20(%0)\n"
                                             "sqc2     $vf26, 0x30(%0)\n"
                                             "vadd.xyz $vf31xyz, $vf19xyz, $vf21xyz\n"
                                             "vadd.xyz $vf31xyz, $vf31xyz, $vf18xyz\n"
                                             "vmulx.xyz $vf31xyz, $vf31xyz, $vf15x\n"
                                             "sqc2     $vf31, 0x70(%0)"
                                             :
                                             : "r"(outp)
                                             : "memory");
                            *(u_long64 *)(outp + 0) = hdr;
                            *(u32 *)(outp + 8) = 0;
                            outp += 0x80;
                            __asm__ volatile("" : "+r"(outp));

                            __asm__ volatile("sqc2     $vf19, 0x40(%0)\n"
                                             "sqc2     $vf18, 0x50(%0)\n"
                                             "sqc2     $vf22, 0x60(%0)\n"
                                             "sqc2     $vf27, 0x10(%0)\n"
                                             "sqc2     $vf26, 0x20(%0)\n"
                                             "sqc2     $vf30, 0x30(%0)\n"
                                             "vadd.xyz $vf31xyz, $vf19xyz, $vf18xyz\n"
                                             "vadd.xyz $vf31xyz, $vf31xyz, $vf22xyz\n"
                                             "vmulx.xyz $vf31xyz, $vf31xyz, $vf15x\n"
                                             "sqc2     $vf31, 0x70(%0)"
                                             :
                                             : "r"(outp)
                                             : "memory");
                            *(u_long64 *)(outp + 0) = hdr;
                            *(u32 *)(outp + 8) = 0;
                            outp += 0x80;
                            __asm__ volatile("" : "+r"(outp));

                            __asm__ volatile("sqc2     $vf19, 0x40(%0)\n"
                                             "sqc2     $vf22, 0x50(%0)\n"
                                             "sqc2     $vf16, 0x60(%0)\n"
                                             "sqc2     $vf27, 0x10(%0)\n"
                                             "sqc2     $vf30, 0x20(%0)\n"
                                             "sqc2     $vf24, 0x30(%0)\n"
                                             "vadd.xyz $vf31xyz, $vf19xyz, $vf22xyz\n"
                                             "vadd.xyz $vf31xyz, $vf31xyz, $vf16xyz\n"
                                             "vmulx.xyz $vf31xyz, $vf31xyz, $vf15x\n"
                                             "sqc2     $vf31, 0x70(%0)"
                                             :
                                             : "r"(outp)
                                             : "memory");
                            *(u_long64 *)(outp + 0) = hdr;
                            *(u32 *)(outp + 8) = 0;
                            __asm__ volatile("" : : : "memory");

                            dst += 0x300;
                            total += 6;
                            tri += 0x1C;
                            k--;
                        } while (k != 0);
                    }
                    cur = tri;
                    {
                        s32 neg1_2 = -1;
                        s32 tag2 = *(s8 *)(cur + 1);
                        __asm__ volatile("" : "+r"(neg1_2), "+r"(tag2));
                        if (tag2 != neg1_2) {
                            continue;
                        }
                    }
                    break;
                } while (1);
                goto next_ent_lbl;
            }
            next_ent = ent + 1;
            cnt_list = list->count;
            next_i = i + 1;
        next_ent_lbl:
            i = next_i;
            ent = next_ent;
            {
                s32 cmp = (i < (s32)cnt_list);
                if (cmp) {
                    continue;
                }
            }
            break;
        } while (1);
        out->count = total;
    } else {
        p20 = out->v20;
        p30 = out->v30;
        __asm__ volatile("" : : : "memory");
        out->count = total;
    }

    {
        F4aList *a0_f = list;
        __asm__ volatile("" : "+r"(a0_f));
        func_002B7EA0(a0_f, mtx_arg, p20, p30);
    }
    func_002B39C0(0x100);
}
