#include "common.h"
#include "ffx/dma_channel.h"
#include "vu0.h"

typedef unsigned long u_long64;


typedef struct F4bTri {
    u_long64 tag00;
    u8 pad08;
    s8 b09;
    u8 pad0A[6];
    u8 uv0[0x0C];
    s8 a0;
    u8 pad1D[3];
    u8 uv1[0x0C];
    s8 a1;
    u8 pad2D[3];
    u8 uv2[0x0C];
    s8 a2;
    u8 pad3D[3];
    u_long128 v0;
    u_long128 v1;
    u_long128 v2;
    u_long128 center;
} F4bTri; /* size 0x80 */

typedef struct F4bTris {
    u16 count;
    u8 pad02[0x3E];
    F4bTri ents[1];
} F4bTris;

typedef struct F4bSub {
    u8 pad00[0xC2];
    u8 bC2;
    u8 bC3;
} F4bSub;

typedef struct F4bNode {
    u8 pad00[0x30];
    float f30;
    float f34;
    u8 pad38[0x58];
    u_long128 v90;
} F4bNode;

typedef struct F4bSetupPkt {
    u_long64 dma_lo;
    u_long64 dma_hi;
    u_long64 gif_lo;
    u_long64 gif_hi;
    u32 alpha_lo;
    u32 alpha_hi;
    u_long64 alpha_reg;
} F4bSetupPkt;

typedef struct F4bTags {
    union {
        u_long128 q;
        struct {
            u_long64 lo;
            u_long64 hi;
        } u64;
    } tag0;
    u_long128 tag1;
    u_long128 tag2;
} F4bTags;

typedef struct F4bVert {
    u_long128 st;
    union {
        u_long128 q;
        struct {
            u8 pad[12];
            s8 a;
            u8 pad2[3];
        } b;
    } rgba;
    struct {
        u32 xyz[3];
        u32 pad;
    } xyz2;
} F4bVert; /* size 0x30 */

typedef struct F4bTriPkt {
    u_long64 tex0_val;
    u_long64 tex0_reg;
    u_long128 tag2;
    F4bVert v[3];
} F4bTriPkt; /* size 0xB0 */

typedef struct F4bBuf {
    union {
        F4bSetupPkt setup;
        u8 bank[2][0x800];
        u8 data[0x1020];
    } pkt;
    u32 u1020;
    u32 total_verts;
    u32 u1028;
    u32 u102C;
    u32 buf_idx;
    u32 u1034;
    u32 u1038;
    u32 u103C;
    u32 pkt_start;
    u32 pkt_cur;
    u32 last_giftag;
    u8 pad104C[0xB4];
    F4bTags tags;
    u8 pad1130[0xD0];
    float f1200;
    float f1204;
    float f1208;
    u32 pad120C;
    u_long128 v1210;
    u8 pad1220[0x60];
    float d0[4];
    float d1[4];
    float d2[4];
} F4bBuf;

extern u_long128 D_006F2CE0[];
extern u_long128 D_006F2D90[];
extern u32 D_006F2E60[];

void *func_002B3888(s32 size);
u32 func_002DA610(s32 a0, s32 a1);
void func_002B56D8(void *dst, void *a, void *b);
void func_002B21E8(void);
void func_002B39C0(s32 size);

static inline void d2_wait(void)
{
wait:
    if (*(volatile u32 *)0x1000A000 & 0x100) {
        goto wait;
    }
}

static inline void d2_kick(void *tag)
{
    u32 tadr = (u32)tag + 0x80000000UL;
    DmaRegisterMap *dma;
    u32 dummy;
    u32 chcr;
    /* DEBT(ORDER): Form the DMA tag address before materializing the channel base. */
    __asm__ volatile("" : "+r"(tadr) : "r"(tag));
    dma = (DmaRegisterMap *)0x10008000;
    /* DEBT(ORDER): Materialize the DMA channel base before the control word. */
    __asm__ volatile("" : "+r"(dma));
    dummy = 4;
    chcr = 0x105;
    /* DEBT(FAKE): Retain the unused literal 4 emitted alongside the DMA control word. */
    __asm__ volatile("" : "+r"(dma), "+r"(dummy), "+r"(chcr));
    dma->gif.qwc = 0;
    dma->gif.tadr = tadr;
    dma->gif.chcr.word = chcr;
}

void func_01B08E08(F4bTris *tris, F4bSub *sub_arg, F4bNode *node, void *mtx0_arg, void *mtx1_arg, void *mtx2_arg)
{
    register u32 r2 __asm__("$2");
    register s32 r6 __asm__("$6");
    register u32 r7 __asm__("$7");
    register u8 *r8 __asm__("$8");
    register u32 r9 __asm__("$9");
    register s32 a2v __asm__("$11");
    F4bSub *sub = sub_arg;
    /* DEBT(REG): Keep the first transform across the initial GIF submission and matrix callbacks. */
    void *mtx1 = mtx1_arg;
    void *mtx2 = mtx2_arg;
    F4bBuf *buf;
    u_long128 *t_ce0;
    u_long128 *t_d90;
    /* DEBT(REG): Keep the second scratch pointer across the matrix callback for the VU input loads. */
    register F4bBuf *buf2 __asm__("$19");

    buf = (F4bBuf *)func_002B3888(0x1300);
    {
        F4bSetupPkt *setup = &buf->pkt.setup;
        setup->dma_lo = 0x70000002ULL;
        setup->dma_hi = 0;
        setup->gif_lo = 0x1000000000008001ULL;
        setup->gif_hi = 0xEEEEEEEEULL;
        t_ce0 = D_006F2CE0;
        t_d90 = D_006F2D90;
        /* DEBT(ORDER): Keep a separate scratch pointer live across the matrix call. */
        __asm__("" : "=r"(buf2) : "0"(buf));
        setup->alpha_lo = sub->bC2;
        setup->alpha_hi = sub->bC3;
        setup->alpha_reg = 0x42ULL;
    }
    func_002DA610(0, 0);
    {
        u32 a1_hi = 0x80000000;
        DmaChannel *a0_arg = D_003F395C;
        func_002DBA28(a0_arg, (void *)((u32)buf | a1_hi));
    }
    func_002DA610(0, 0);

    {
        u_long128 q3 = t_ce0[3];
        u8 *p1100 = (u8 *)&buf->tags;
        u_long64 tag_lo = 0xB02DC00000000001ULL;
        register u_long64 tag_hi __asm__("$7") = 0x0412412412EEULL;
        *(u_long128 *)(p1100 + 0x10) = q3;
        *(u_long64 *)&buf->tags.tag0.u64.lo = tag_lo;
        *(u_long64 *)(p1100 + 0x08) = tag_hi;
        *(u_long128 *)(p1100 + 0x20) = t_d90[3];
    }
    func_002B56D8(buf, mtx2, mtx1);
    {
        void *v90p = &node->v90;
        __asm__ volatile("lqc2     $vf12, 0x00(%0)\n"
                         "lqc2     $vf13, 0x10(%0)\n"
                         "lqc2     $vf14, 0x20(%0)\n"
                         "lqc2     $vf15, 0x30(%0)\n"
                         "lqc2     $vf16, 0x00(%1)\n"
                         "lqc2     $vf17, 0x10(%1)\n"
                         "lqc2     $vf18, 0x20(%1)\n"
                         "lqc2     $vf19, 0x30(%1)\n"
                         "lqc2     $vf20, 0x1200(%1)\n"
                         "lqc2     $vf21, 0x00(%2)"
                         :
                         : "r"(mtx0_arg), "r"(buf2), "r"(v90p)
                         : "memory");
    }

    buf->f1200 = node->f30;
    {
        float diff = *(float *)&node->f30 - node->f34;
        if (diff < 0.0f) {
            diff = 0.0f;
        }
        buf->f1204 = diff;
    }
    if (node->f34 >= 0.1f) {
        buf->f1208 = 128.0f / node->f34;
    } else {
        buf->f1208 = 0.0f;
    }
    buf->v1210 = node->v90;

    __asm__ volatile("sq       $0, 0x1020(%0)\n"
                     "sq       $0, 0x1030(%0)"
                     :
                     : "r"(buf)
                     : "memory");

    {
        /* DEBT(REG): Keep the triangle index in t6 across bank submissions. */
        register u32 ir __asm__("$14") = 0;
        /* DEBT(REG): The VU input loads use t4 as the current triangle address. */
        register F4bTri *tr __asm__("$12");
        u32 nvert_r;
        F4bTris *tp = tris;
        u32 p10 = (u32)&buf->pkt.setup.gif_lo;
        u32 cnt0;

        *(volatile u32 *)&buf->pkt_cur = p10;
        cnt0 = tp->count;
        tr = tp->ents;
        *(volatile u32 *)&buf->pkt_start = p10;
        nvert_r = 0;
        if (cnt0 != 0) {
            do {
                /* DEBT(REG): Retail clears a0 at triangle entry even though its value is unused. */
                register u32 a0_z __asm__("$4") = 0;
                /* DEBT(FAKE): Reproduce the unused zero assigned at each triangle entry. */
                __asm__ volatile("" : "+r"(a0_z));

                __asm__ volatile("lqc2     $vf24, 0x40(%0)\n"
                                 "vsub.xyz $vf24xyz, $vf24xyz, $vf21xyz\n"
                                 "vmul.xyz $vf24xyz, $vf24xyz, $vf24xyz\n"
                                 "vaddy.z  $vf24z, $vf24z, $vf24y\n"
                                 "vsqrt    Q, $vf24z\n"
                                 "vwaitq\n"
                                 "vaddq.x  $vf24x, $vf0x, Q\n"
                                 "sqc2     $vf24, 0x1280(%1)"
                                 :
                                 : "r"(tr), "r"(buf)
                                 : "memory");

                __asm__ volatile("lqc2     $vf25, 0x50(%0)\n"
                                 "vsub.xyz $vf25xyz, $vf25xyz, $vf21xyz\n"
                                 "vmul.xyz $vf25xyz, $vf25xyz, $vf25xyz\n"
                                 "vaddy.z  $vf25z, $vf25z, $vf25y\n"
                                 "vsqrt    Q, $vf25z\n"
                                 "vwaitq\n"
                                 "vaddq.x  $vf25x, $vf0x, Q\n"
                                 "sqc2     $vf25, 0x1290(%1)"
                                 :
                                 : "r"(tr), "r"(buf)
                                 : "memory");

                __asm__ volatile("lqc2     $vf26, 0x60(%0)\n"
                                 "vsub.xyz $vf26xyz, $vf26xyz, $vf21xyz\n"
                                 "vmul.xyz $vf26xyz, $vf26xyz, $vf26xyz\n"
                                 "vaddy.z  $vf26z, $vf26z, $vf26y\n"
                                 "vsqrt    Q, $vf26z\n"
                                 "vwaitq\n"
                                 "vaddq.x  $vf26x, $vf0x, Q\n"
                                 "sqc2     $vf26, 0x12A0(%1)"
                                 :
                                 : "r"(tr), "r"(buf)
                                 : "memory");

                {
                    /* DEBT(REG): The three distance comparisons read the outer radius from f0. */
                    register float r0 __asm__("$f0") = buf->f1200;
                    float r1 = buf->f1204;
                    float sc = buf->f1208;
                    float d;

                    tr->b09 = 0;

                    d = buf->d0[0];
                    if (d >= r0) {
                        d = 0.0f;
                    } else if (d <= r1) {
                        d = 128.0f;
                    } else {
                        d = r0 - d;
                        {
                            u32 one = 1;
                            tr->b09 = one;
                        }
                        d *= sc;
                    }
                    tr->a0 = (s8)(s32)d;

                    d = buf->d1[0];
                    if (d >= r0) {
                        d = 0.0f;
                    } else if (d <= r1) {
                        d = 128.0f;
                    } else {
                        d = r0 - d;
                        {
                            u32 one = 1;
                            tr->b09 = one;
                        }
                        d *= sc;
                    }
                    tr->a1 = (s8)(s32)d;

                    d = buf->d2[0];
                    if (d >= r0) {
                        d = 0.0f;
                    } else if (d <= r1) {
                        d = 128.0f;
                    } else {
                        d = r0 - d;
                        {
                            u32 one = 1;
                            tr->b09 = one;
                        }
                        d *= sc;
                    }
                    {
                        /* DEBT(REG): Convert the third vertex alpha in t3 before its byte store. */
                        a2v = (s32)d;
                        tr->a2 = (s8)a2v;
                    }
                }

                {
                    u_long128 qcol;
                    s32 b0;
                    s32 b1;
                    s32 b2;
                    /* DEBT(REG): Keep the following triangle address in t2 across the bank switch. */
                    register F4bTri *next_tr __asm__("$10");
                    u32 tri_cnt;

                    r9 = buf->pkt_cur;
                    buf->last_giftag = r9;
                    /* DEBT(ORDER): Publish the last GIF tag address before filling that tag. */
                    __asm__ volatile("" : : : "memory");
                    *(u_long128 *)r9 = buf->tags.tag0.q;
                    /* DEBT(ORDER): Write the tag template before advancing the output cursor. */
                    __asm__ volatile("" : "+r"(r9) : : "memory");
                    r9 += 0x10;

                    __asm__ volatile("lqc2     $vf24, 0x40(%0)\n"
                                     "lqc2     $vf25, 0x50(%0)\n"
                                     "lqc2     $vf26, 0x60(%0)"
                                     :
                                     : "r"(tr)
                                     : "memory");

                    __asm__ volatile("vmulax.xyzw ACC, $vf16, $vf24x\n"
                                     "vmadday.xyzw ACC, $vf17, $vf24y\n"
                                     "vmaddaz.xyzw ACC, $vf18, $vf24z\n"
                                     "vmaddw.xyzw $vf24, $vf19, $vf0w\n"
                                     "vdiv     Q, $vf0w, $vf24w\n"
                                     "vwaitq\n"
                                     "vmulq.xyz $vf24xyz, $vf24xyz, Q\n"
                                     "vmulq.w  $vf24w, $vf0w, Q");

                    __asm__ volatile("vmulax.xyzw ACC, $vf16, $vf25x\n"
                                     "vmadday.xyzw ACC, $vf17, $vf25y\n"
                                     "vmaddaz.xyzw ACC, $vf18, $vf25z\n"
                                     "vmaddw.xyzw $vf25, $vf19, $vf0w\n"
                                     "vdiv     Q, $vf0w, $vf25w\n"
                                     "vwaitq\n"
                                     "vmulq.xyz $vf25xyz, $vf25xyz, Q\n"
                                     "vmulq.w  $vf25w, $vf0w, Q");

                    __asm__ volatile("vmulax.xyzw ACC, $vf16, $vf26x\n"
                                     "vmadday.xyzw ACC, $vf17, $vf26y\n"
                                     "vmaddaz.xyzw ACC, $vf18, $vf26z\n"
                                     "vmaddw.xyzw $vf26, $vf19, $vf0w\n"
                                     "vdiv     Q, $vf0w, $vf26w\n"
                                     "vwaitq\n"
                                     "vmulq.xyz $vf26xyz, $vf26xyz, Q\n"
                                     "vmulq.w  $vf26w, $vf0w, Q");

                    __asm__ volatile("vftoi4.xyz $vf24xyz, $vf24xyz\n"
                                     "vftoi4.xyz $vf25xyz, $vf25xyz\n"
                                     "vftoi4.xyz $vf26xyz, $vf26xyz\n"
                                     "sqc2     $vf24, 0x40(%0)\n"
                                     "sqc2     $vf25, 0x70(%0)\n"
                                     "sqc2     $vf26, 0xA0(%0)"
                                     :
                                     : "r"((u8 *)r9)
                                     : "memory");
                    ((F4bTriPkt *)r9)->v[0].xyz2.pad = 0;
                    ((F4bTriPkt *)r9)->v[1].xyz2.pad = 0;
                    ((F4bTriPkt *)r9)->v[2].xyz2.pad = 0;

                    __asm__ volatile("lqc2     $vf28, 0x10(%0)\n"
                                     "lqc2     $vf29, 0x20(%0)\n"
                                     "lqc2     $vf30, 0x30(%0)\n"
                                     "vmulw.xyz $vf28xyz, $vf28xyz, $vf24w\n"
                                     "vmulw.xyz $vf29xyz, $vf29xyz, $vf25w\n"
                                     "vmulw.xyz $vf30xyz, $vf30xyz, $vf26w\n"
                                     "sqc2     $vf28, 0x20(%1)\n"
                                     "sqc2     $vf29, 0x50(%1)\n"
                                     "sqc2     $vf30, 0x80(%1)"
                                     :
                                     : "r"(tr), "r"((u8 *)r9)
                                     : "memory");

                    ((F4bTriPkt *)r9)->tex0_val = tr->tag00;
                    /* DEBT(ORDER): Write the texture data before its register selector. */
                    __asm__ volatile("" : : : "memory");
                    ((F4bTriPkt *)r9)->tex0_reg = 6;
                    /* DEBT(ORDER): Write the register selector before the secondary tag. */
                    __asm__ volatile("" : : : "memory");
                    {
                        /* DEBT(REG): Copy the secondary packet tag through v1. */
                        register u_long128 q2 __asm__("$3") = buf->tags.tag2;
                        ((F4bTriPkt *)r9)->tag2 = q2;
                    }
                    /* DEBT(ORDER): Finish the secondary tag before the vertex color stores. */
                    __asm__ volatile("" : : : "memory");

                    r2 = 0x80808080;
                    __asm__ volatile("pextlb   %0, $0, %1\n"
                                     "pextlh   %0, $0, %0"
                                     : "=r"(qcol)
                                     : "r"((u32)r2));
                    ((F4bTriPkt *)r9)->v[1].rgba.q = qcol;
                    ((F4bTriPkt *)r9)->v[2].rgba.q = qcol;
                    ((F4bTriPkt *)r9)->v[0].rgba.q = qcol;

                    b0 = tr->a0;
                    b1 = tr->a1;
                    b2 = tr->a2;
                    ((F4bTriPkt *)r9)->v[0].rgba.b.a = b0;
                    ((F4bTriPkt *)r9)->v[1].rgba.b.a = b1;
                    ((F4bTriPkt *)r9)->v[2].rgba.b.a = b2;
                    r9 += 0xB0;
                    /* DEBT(ORDER): Compute the advanced packet cursor before storing it in scratch. */
                    __asm__ volatile("" : "+r"(r9));
                    nvert_r++;
                    buf->pkt_cur = r9;
                    /* DEBT(ORDER): Publish the packet cursor before checking the batch limit. */
                    __asm__ volatile("" : : : "memory");

                    {
                        /* DEBT(REG): Branch on the eight-triangle bank limit using t3. */
                        a2v = ((s32)nvert_r < 8);
                        if (!a2v) {
                            s32 qwc;
                            u32 tot;

                            r8 = (u8 *)buf->last_giftag;
                            *(u32 *)r8 |= 0x8000;
                            r8 = (u8 *)buf->pkt_start;
                            r2 = buf->pkt_cur;
                            r6 = (u8 *)r2 - r8;
                            /* DEBT(ORDER): Compute the byte count before clearing the DMA header. */
                            __asm__ volatile("" : "+r"(r6));
                            r8 -= 0x10;
                            __asm__ volatile("sq $0, 0(%0)" : : "r"(r8) : "memory");
                            {
                                s32 neg1 = -1;
                                u32 tag_hi;
                                F4bTris *tp2;
                                qwc = r6 + 15;
                                tag_hi = 0x70000000;
                                if (r6 > neg1) {
                                    qwc = r6;
                                }
                                next_tr = tr + 1;
                                qwc >>= 4;
                                tp2 = tris;
                                r6 = qwc + tag_hi;
                                r9 = ir + 1;
                                *(u32 *)r8 = (u32)r6;
                                tri_cnt = *(u16 *)&tp2->count;
                            }
                            r6 = buf->buf_idx;
                            tot = buf->total_verts;
                            d2_wait();
                            d2_kick(r8);
                            /* DEBT(ORDER): Preserve the bank index and total across the DMA kick. */
                            __asm__ volatile("" : "+r"(r6), "+r"(tot));
                            r6 = (r6 + 1) & 1;
                            {
                                u32 new_tot = tot + nvert_r;
                                buf->total_verts = new_tot;
                            }
                            buf->buf_idx = (u32)r6;
                            {
                                u32 next = (u32)buf->pkt.bank[(u32)r6];
                                nvert_r = 0;
                                buf->pkt_cur = next;
                                /* DEBT(ORDER): Publish the new bank start before its current cursor. */
                                buf->pkt_start = next;
                            }
                            goto next_tri;
                        }
                    }
                    {
                        F4bTris *tp_else = tris;
                        next_tr = tr + 1;
                        r9 = ir + 1;
                        tri_cnt = tp_else->count;
                    }
                next_tri:
                    ir = r9;
                    tr = next_tr;
                    {
                        /* DEBT(REG): Test the loop index against the reloaded count in v0. */
                        s32 cmp = ((s32)ir < (s32)tri_cnt);
                        if (cmp) {
                            continue;
                        }
                    }
                    break;
                }
            } while (1);
        }

        if (nvert_r != 0) {
            u8 *start;

            start = (u8 *)buf->last_giftag;
            *(u32 *)start |= 0x8000;
            start = (u8 *)buf->pkt_start;
            r2 = buf->pkt_cur;
            r6 = (u8 *)r2 - start;
            start -= 0x10;
            __asm__ volatile("sq $0, 0(%0)" : : "r"(start) : "memory");
            {
                s32 neg1_f = -1;
                s32 qwc;
                u32 tag_hi_f;
                qwc = r6 + 15;
                tag_hi_f = 0x70000000;
                if (r6 > neg1_f) {
                    qwc = r6;
                }
                r6 = (qwc >> 4) + tag_hi_f;
                *(u32 *)start = (u32)r6;
            }
            r7 = buf->total_verts;
            d2_wait();
            d2_kick(start);
            /* DEBT(ORDER): Keep the previous triangle total live through the partial-bank submission. */
            __asm__ volatile("" : "+r"(r7));
            {
                r6 = r7 + nvert_r;
                buf->total_verts = (u32)r6;
            }
        }
        D_006F2E60[1] += buf->total_verts;
        D_006F2E60[4] += buf->total_verts;
    }

    d2_wait();
    func_002B21E8();
    func_002B39C0(0x1300);
}
