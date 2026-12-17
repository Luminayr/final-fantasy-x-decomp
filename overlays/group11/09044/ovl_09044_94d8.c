#include "common.h"
#include "ffx/dma_channel.h"
#include "vu0.h"

typedef unsigned long u_long64;


typedef struct F7Particle {
    u16 h00;
    u8 b02;
    u8 pad03[5];
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    s16 h1C;
    s16 h1E;
    u_long128 v20;
} F7Particle; /* size 0x30 */

typedef struct F7Pool {
    u32 count;
    u32 cur_idx;
    u8 pad08[8];
    F7Particle ents[1];
} F7Pool;

typedef struct F7EmitEntry {
    u8 pad00[9];
    s8 b09;
    u8 pad0A[0x66];
    float f70;
    float f74;
    float f78;
    u8 pad7C[4];
} F7EmitEntry; /* size 0x80 */

typedef struct F7EmitList {
    u16 count;
    u8 pad02[0x3E];
    F7EmitEntry ents[1];
} F7EmitList;

typedef struct F7Sub {
    u8 pad00[0x30];
    float f30;
    float f34;
    u8 pad38[4];
    float f3C;
    float f40;
    float f44;
    float f48;
    float f4C;
    u8 pad50[0x72];
    u8 bC2;
    u8 bC3;
} F7Sub;

typedef struct F7Node {
    u8 pad00[0x30];
    float f30;
    float f34;
    u8 pad38[0x58];
    union {
        u_long128 q;
        float f[4];
    } v90;
} F7Node;

typedef struct F7SetupPkt {
    u_long64 dma_lo;
    u_long64 dma_hi;
    u_long64 gif_lo;
    u_long64 gif_hi;
    u32 alpha_lo;
    u32 alpha_hi;
    u_long64 alpha_reg;
    u_long128 reg30;
    u_long64 test_val;
    u_long64 test_reg;
} F7SetupPkt;

typedef struct F7VertPkt {
    union {
        u_long128 q;
        struct {
            u8 pad[12];
            u8 a;
            u8 pad2[3];
        } b;
    } rgba;
    struct {
        u32 xyz[3];
        u32 pad;
    } xyz2;
} F7VertPkt; /* size 0x20 */

typedef struct F7Buf {
    union {
        F7SetupPkt setup;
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
    union {
        u_long128 q;
        struct {
            u_long64 lo;
            u_long64 hi;
        } u64;
    } tag0;
} F7Buf;

extern u_long128 D_006F2CE0[];
extern float D_004F4610[];
extern u32 D_006F2E60[];

void *func_002B3888(s32 size);
u32 func_002DA610(s32 a0, s32 a1);
float func_002B3DB0(float a0);
float func_002B6190(float *a0, float f0, float f1, float f2, float f3);
void func_002B21E8(void);
void func_002B39C0(s32 size);

static inline void d2_wait(void)
{
wait:
    if (*(volatile u32 *)0x1000A000 & 0x100) {
        goto wait;
    }
}

static inline void d2_wait_ptr(u32 *chcr)
{
wait:
    if (*chcr & 0x100) {
        goto wait;
    }
}

static inline void d2_kick_kseg(void *tag, u32 kseg)
{
    u32 tadr = (u32)tag - kseg;
    DmaRegisterMap *dma;
    u32 dummy;
    u32 chcr;
    /* DEBT(ORDER): Materialize TADR before the uncached channel base. */
    __asm__ volatile("" : "+r"(tadr) : "r"(tag));
    dma = (DmaRegisterMap *)0x10008000;
    /* DEBT(ORDER): Materialize the DMA base before the control literals. */
    __asm__ volatile("" : "+r"(dma));
    dummy = 4;
    chcr = 0x105;
    /* DEBT(FAKE): Reproduce the unused literal 4 loaded alongside the DMA start command. */
    __asm__ volatile("" : "+r"(dma), "+r"(dummy), "+r"(chcr));
    dma->gif.qwc = 0;
    dma->gif.tadr = tadr;
    dma->gif.chcr.word = chcr;
}

static inline void d2_kick(void *tag)
{
    d2_kick_kseg(tag, 0x80000000U);
}

void func_01B094D8(F7Pool *pool_arg, F7EmitList *emit, F7Sub *sub, F7Node *node_arg, void *mtx1_arg, void *mtx2_arg, s32 flag)
{
    register s32 diff __asm__("$6");
    register u32 r_2_1 __asm__("$2");
    register u32 r4 __asm__("$4");
    register u32 r9 __asm__("$9");
    register u32 r11 __asm__("$11");
    register u32 r20 __asm__("$20");
    /* DEBT(REG): Preserve the pool across the randomization calls and bank submissions. */
    register F7Pool *pool __asm__("$23") = pool_arg;
    F7Buf *buf;

    buf = (F7Buf *)func_002B3888(0x1300);
    {
        F7SetupPkt *setup = &buf->pkt.setup;
        setup->dma_lo = 0x70000004ULL;
        setup->dma_hi = 0;
        setup->gif_lo = 0x3000000000008001ULL;
        setup->gif_hi = 0xEEEEEEEEULL;
        setup->alpha_lo = sub->bC2;
        setup->alpha_hi = sub->bC3;
        setup->alpha_reg = 0x42ULL;
        setup->reg30 = D_006F2CE0[3];
        setup->test_val = 0x3000DULL;
        setup->test_reg = 0x47ULL;
    }
    func_002DA610(0, 0);
    func_002DBA28(D_003F395C, (void *)((u32)buf | 0x80000000U));
    func_002DA610(0, 0);

    {
        void *v90p = &node_arg->v90;
        buf->tag0.u64.lo = 0x2024400000000001ULL;
        buf->tag0.u64.hi = 0x41ULL;

        __asm__ volatile("lqc2     $vf12, 0x00(%0)\n"
                         "lqc2     $vf13, 0x10(%0)\n"
                         "lqc2     $vf14, 0x20(%0)\n"
                         "lqc2     $vf15, 0x30(%0)\n"
                         "lqc2     $vf16, 0x00(%1)\n"
                         "lqc2     $vf17, 0x10(%1)\n"
                         "lqc2     $vf18, 0x20(%1)\n"
                         "lqc2     $vf19, 0x30(%1)\n"
                         "lqc2     $vf21, 0x00(%2)"
                         :
                         : "r"(mtx1_arg), "r"(mtx2_arg), "r"(v90p)
                         : "memory");
    }

    if (flag == 0) {
        u32 em_cnt = emit->count;
        s32 acc = 0;

        r11 = 0;
        /* DEBT(ORDER): Initialize the emission index before testing the list count. */
        __asm__ volatile("" : "+r"(r11));
        if (em_cnt != 0) {
            F7EmitEntry *e = emit->ents;
            do {
                F7EmitEntry *next_e;
                if (e->b09 != 0) {
                    acc += (s32)sub->f3C;
                    if (acc > 0) {
                        r20 = (s32)r11 + 1;
                        next_e = e + 1;
                        do {
                            F7Particle *p_base = pool->ents;
                            /* DEBT(REG): Keep the jitter range in a saved float register across both random draws. */
                            register float f2 __asm__("$f20") = 2.0f;
                            /* DEBT(REG): Keep the fixed-point scale across per-particle callbacks. */
                            register float f256 __asm__("$f22") = 1.0f / 256.0f;
                            F7Particle *pt;
                            float r;

                            r4 = pool->cur_idx % pool->count;
                            /* DEBT(ORDER): Take the remainder before computing the particle address. */
                            __asm__("" : "+r"(r4));
                            pt = (F7Particle *)((u8 *)p_base + r4 * 48);
                            pt->f10 = e->f70 + func_002B3DB0(f2);
                            pt->f14 = sub->f40 * f256;
                            pt->f18 = sub->f44 * (1.0f / 4096.0f);
                            r = func_002B6190(&pt->f08, node_arg->v90.f[1], node_arg->v90.f[2], e->f74, e->f78);
                            pt->f08 = (node_arg->f30 - node_arg->f34) + func_002B3DB0(f2);
                            pt->f0C = (sub->f48 + func_002B3DB0(sub->f48 * (1.0f / 64.0f))) * f256;
                            pt->h1C = (s16)(s32)r;
                            pt->h1E = (s16)((float)(s16)(s32)(sub->f30 + func_002B3DB0(sub->f34)) * f256);
                            pt->v20 = node_arg->v90.q;
                            /* DEBT(ORDER): Initialize the origin before decrementing the emission accumulator. */
                            __asm__ volatile("" : "+r"(acc), "+r"(next_e) : "r"(node_arg) : "memory");
                            acc -= 256;
                            pool->cur_idx++;
                            pt->h00 = (u16)(s32)sub->f4C;
                        } while (acc > 0);
                        em_cnt = emit->count;
                        goto next_emit;
                    }
                }
                next_e = e + 1;
                r20 = (s32)r11 + 1;
            next_emit:
                r11 = r20;
                e = next_e;
            } while ((s32)r11 < (s32)em_cnt);
        }
    }

    __asm__ volatile("sq       $0, 0x1020(%0)\n"
                     "sq       $0, 0x1030(%0)"
                     :
                     : "r"(buf)
                     : "memory");

    {
        /* DEBT(REG): Hold the active particle across the packet generation and bank flush paths. */
        register F7Particle *pr __asm__("$16");
        u32 nvert_r;

        r11 = 0;

        {
            buf->pkt_cur = (u32)&buf->pkt.setup.gif_lo;
            /* DEBT(ORDER): Publish the packet cursor before fetching the particle base. */
            __asm__ volatile("" : : : "memory");
            pr = pool->ents;
            /* DEBT(ORDER): Fetch the particle base before publishing the bank start. */
            __asm__ volatile("" : "+r"(pr) : : "memory");
            buf->pkt_start = (u32)&buf->pkt.setup.gif_lo;
        }
        nvert_r = 0;
        if (pool->count != 0) {
            float *sin_tbl = D_004F4610;
            u32 c128 = 128;
            s32 neg1 = -1;
            u32 tag_hi = 0x70000000;
            volatile u32 *d2_chcr = (volatile u32 *)0x1000A000;
            /* DEBT(REG): Keep the address translation constant across all full-bank submissions. */
            u32 kseg;
            kseg = 0x80000000U;
            /* DEBT(ORDER): Prepare the DMA address and control constants before entering the loop. */
            __asm__ volatile("" : "+r"(tag_hi), "+r"(d2_chcr), "+r"(kseg), "+r"(neg1), "+r"(c128));

            do {
                if (pr->h00 != 0) {
                    /* DEBT(REG): Keep the particle angle in t2 before its table lookup. */
                    register s32 ang __asm__("$10");
                    /* DEBT(REG): Load the sine table word into v0 for the packed VU transfer. */
                    /* DEBT(REG): Load the quarter-turn table word into v1 for the packed VU transfer. */
                    u32 v1;
                    u_long64 sc;
                    u_long128 qcol;

                    if (flag == 0) {
                        pr->f14 += pr->f18;
                        pr->h00--;
                        pr->f08 += pr->f0C;
                        pr->f10 += pr->f14;
                        pr->h1C += pr->h1E;
                        if (pr->h00 >= 32) {
                            pr->b02 = c128;
                        } else {
                            pr->b02 = (pr->h00 * 128) / 32;
                        }
                    }

                    /* DEBT(ORDER): Finish particle updates before reading the scratch packet cursor. */
                    __asm__ volatile("" : "+r"(nvert_r) : : "memory");
                    r9 = buf->pkt_cur;
                    buf->last_giftag = r9;
                    ang = pr->h1C;
                    /* DEBT(ORDER): Read the angle before copying the GIF tag. */
                    __asm__ volatile("" : "+r"(ang) : : "memory");
                    *(u_long128 *)r9 = buf->tag0.q;
                    /* DEBT(ORDER): Write the template before advancing the packet cursor. */
                    __asm__ volatile("" : "+r"(r9) : : "memory");
                    r9 += 0x10;

                    /* DEBT(FAKE): Select the retail 64-bit shift when converting an angle into a sine-table offset. */
                    __asm__ volatile("dsll %0, %1, 2" : "=r"(r_2_1) : "r"(ang));
                    r_2_1 &= 0x3FFC;
                    v1 = (r_2_1 + 0x1000) & 0x3FFC;
                    /* DEBT(FAKE): Select the retail signed word add for the sine-table address. */
                    __asm__("add %0, %1, %2" : "=r"(r_2_1) : "r"(r_2_1), "r"(sin_tbl));
                    /* DEBT(FAKE): Select the retail signed word add for the sine-table address. */
                    __asm__("add %0, %1, %2" : "=r"(v1) : "r"(v1), "r"(sin_tbl));
                    r_2_1 = *(u32 *)r_2_1;
                    v1 = *(u32 *)v1;
                    __asm__("ppacw %0, %1, %2" : "=r"(sc) : "0"(v1), "r"(r_2_1));
                    sc <<= 32;
                    __asm__ volatile("qmtc2 %0, $vf30" : : "r"(sc));
                    v1 = *(u32 *)&pr->f08;
                    __asm__ volatile("qmtc2 %0, $vf31" : : "r"(v1));
                    v1 = *(u32 *)&pr->f10;
                    __asm__ volatile("qmtc2    %0, $vf28\n"
                                     "vmulx.yz $vf31yz, $vf30yz, $vf31x\n"
                                     "vmove.x  $vf31x, $vf28x\n"
                                     "lqc2     $vf29, 0x20(%1)\n"
                                     "vadd.xyz $vf31xyz, $vf31xyz, $vf29xyz\n"
                                     "vmulax.xyzw ACC, $vf16, $vf31x\n"
                                     "vmadday.xyzw ACC, $vf17, $vf31y\n"
                                     "vmaddaz.xyzw ACC, $vf18, $vf31z\n"
                                     "vmaddw.xyzw $vf31, $vf19, $vf0w\n"
                                     "vdiv     Q, $vf0w, $vf31w\n"
                                     "vwaitq\n"
                                     "vmulq.xyz $vf31xyz, $vf31xyz, Q\n"
                                     "vftoi4.xyz $vf31xyz, $vf31xyz\n"
                                     "sqc2     $vf31, 0x10(%2)"
                                     :
                                     : "r"(v1), "r"(pr), "r"(r9)
                                     : "memory");
                    ((F7VertPkt *)r9)->xyz2.pad = 0;
                    /* DEBT(ORDER): Store XYZ and clear its last lane before emitting color. */
                    __asm__ volatile("" : "+r"(nvert_r) : : "memory");

                    r_2_1 = 0x80808080;
                    __asm__ volatile("pextlb   %0, $0, %1\n"
                                     "pextlh   %0, $0, %0"
                                     : "=r"(qcol)
                                     : "r"(r_2_1));
                    ((F7VertPkt *)r9)->rgba.q = qcol;
                    r_2_1 = *(s8 *)&pr->b02;
                    ((F7VertPkt *)r9)->rgba.b.a = r_2_1;
                    r9 += 0x20;
                    /* DEBT(ORDER): Form the next packet address before updating the scratch cursor. */
                    __asm__ volatile("" : "+r"(r9));
                    nvert_r++;
                    buf->pkt_cur = r9;
                    /* DEBT(ORDER): Publish the cursor before testing whether the bank is full. */
                    __asm__ volatile("" : : : "memory");

                    {
                        r4 = ((s32)nvert_r < 32);
                        if (!r4) {
                            /* DEBT(REG): Use a3 for the full-bank DMA header address. */
                            register u8 *start __asm__("$7");

                            start = (u8 *)buf->last_giftag;
                            *(u32 *)start |= 0x8000;
                            start = (u8 *)buf->pkt_start;
                            r_2_1 = buf->pkt_cur;
                            diff = (u8 *)r_2_1 - start;
                            /* DEBT(ORDER): Calculate the byte length before clearing the DMA header. */
                            __asm__ volatile("" : "+r"(diff));
                            start -= 0x10;
                            __asm__ volatile("sq $0, 0(%0)" : : "r"(start) : "memory");
                            v1 = diff + 15;
                            if (diff > neg1) {
                                v1 = diff;
                            }
                            v1 = (s32)v1 >> 4;
                            diff = v1 + tag_hi;
                            *(u32 *)start = diff;
                            diff = buf->buf_idx;
                            r9 = buf->total_verts;
                        wait_in:
                            if (*d2_chcr & 0x100) {
                                goto wait_in;
                            }
                            d2_kick_kseg(start, kseg);
                            /* DEBT(ORDER): Preserve the bank index and total through the DMA kick. */
                            __asm__ volatile("" : "+r"(diff), "+r"(r9));
                            diff = (diff + 1) & 1;
                            v1 = r9 + nvert_r;
                            buf->total_verts = v1;
                            buf->buf_idx = diff;
                            {
                                register u32 next = (u32)buf->pkt.bank[diff];
                                nvert_r = 0;
                                buf->pkt_cur = next;
                                buf->pkt_start = next;
                            }
                        }
                    }
                }
                {
                    /* DEBT(REG): Advance the particle pointer in t0 before the loop test. */
                    register F7Particle *next_p __asm__("$8");
                    r20 = r11 + 1;
                    next_p = pr + 1;
                    /* DEBT(ORDER): Advance the index and particle pointer together before the loop test. */
                    __asm__ volatile("" : "+r"(r20), "+r"(next_p), "+r"(nvert_r));
                    r11 = r20;
                    pr = next_p;
                }
            } while (r11 < pool->count);
        }

        {
            if (nvert_r != 0) {
                u8 *start = (u8 *)buf->last_giftag;

                *(u32 *)start |= 0x8000;
                start = (u8 *)buf->pkt_start;
                r_2_1 = buf->pkt_cur;
                diff = (u8 *)r_2_1 - start;
                start -= 0x10;
                __asm__ volatile("sq $0, 0(%0)" : : "r"(start) : "memory");
                {
                    s32 neg1_f = -1;
                    u32 tag_hi_f;
                    r_2_1 = diff + 15;
                    tag_hi_f = 0x70000000;
                    if (diff > neg1_f) {
                        r_2_1 = diff;
                    }
                    diff = ((s32)r_2_1 >> 4) + tag_hi_f;
                    *(u32 *)start = diff;
                }
                r9 = buf->total_verts;
                d2_wait();
                d2_kick(start);
                /* DEBT(ORDER): Keep the previous total live until the last DMA submission completes. */
                __asm__ volatile("" : "+r"(r9));
                diff = r9 + nvert_r;
                buf->total_verts = diff;
            }
            {
                u32 *st = D_006F2E60;
                st[1] += buf->total_verts;
                st[4] += buf->total_verts;
            }
        }
    }
    d2_wait();
    func_002B21E8();
    func_002B39C0(0x1300);
}
