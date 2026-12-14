#include "common.h"
#include "chr_vu0.h"

extern void *func_002B3888(s32 size);
extern void func_002B39C0(s32 size);
extern u_long128 D_01B02E30[];

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(expr) + (offset)))

void func_01B03F40(void *ctxArg)
{
    /* DEBT(REG): preserve spr, nrm_base, and loop registers across VU0 macro blocks. */
    register u8 *spr __asm__("$10");
    register u8 *nrm_base __asm__("$23");
    register u8 *cur __asm__("$8");
    register u8 *tri __asm__("$7");
    register u8 *prim __asm__("$9");
    register u8 *next_tri __asm__("$18");
    u_long128 *tbl;
    u32 init_cnt;
    u32 mesh_cnt;

    {
        register u8 *ctx __asm__("$16");
        __asm__("" : "=r"(ctx) : "0"(ctxArg));

        spr = func_002B3888(0x39F0);
        __asm__("" : "+r"(spr)); /* DEBT(CSE): keep spr in $t2 */

        {
            register unsigned long c6 __asm__("$6") = 6UL; /* DEBT(REG): keep constant 6 in $a2 */
            register u_long128 *t __asm__("$8");
            register u8 *buf0 __asm__("$5");
            register unsigned long q08 __asm__("$4");
            register u8 *buf_end __asm__("$3");
            register u_long128 q __asm__("$2");
            M2C_FIELD(spr, unsigned long *, 0x18) = c6;
            __asm__ volatile(""); /* DEBT(ORDER): emit sd a2, 24(t2) before tbl load */
            t = D_01B02E30;
            __asm__("" : "+r"(spr) : "r"(t));
            buf0 = spr + 0x1E0;
            __asm__("" : "+r"(ctx) : "r"(buf0));
            q08 = *(volatile unsigned long *)(ctx + 8);
            __asm__("" : "+r"(spr) : "r"(q08));
            buf_end = spr + 0x1DE0;
            __asm__("" : "+r"(t) : "r"(buf_end));
            q = *(volatile u_long128 *)t;
            *(u8 *volatile *)(spr + 0x10C) = buf0;
            __asm__("" : "+r"(t) : "r"(buf0), "m"(*(u8 *volatile *)(spr + 0x10C)));
            t--;
            __asm__("" : "+r"(c6) : "r"(t));
            *(volatile unsigned long *)(spr + 0x118) = c6;
            *(u8 *volatile *)(spr + 0x104) = buf0;
            *(u8 *volatile *)(spr + 0x108) = buf_end;
            *(volatile u_long128 *)spr = q;
            *(volatile unsigned long *)(spr + 0x110) = q08;
            *(volatile u32 *)(spr + 0x100) = 0;
            tbl = t;
        }

        __asm__("" : "+r"(ctx) : : "memory");
        {
            register void *mtx __asm__("$9") = M2C_FIELD(ctx, void **, 0x44);
            register void *col __asm__("$6") = M2C_FIELD(ctx, void **, 0x30);
            register void *scl __asm__("$5") = M2C_FIELD(ctx, void **, 0x4C);
            CHR_VU0_INIT_STATE(spr, ctx, tbl, mtx, scl, col);
        }

        {
            register u8 *pl __asm__("$7") = M2C_FIELD(ctx, u8 **, 0x48);
            M2C_FIELD(spr, u8 **, 0x1DC) = pl + 0x10;
            init_cnt = (M2C_FIELD(spr, u8 *, 0x39E6) = M2C_FIELD(pl, u8 *, 4));
        }
    }

    if (init_cnt != 0) {
        cur = M2C_FIELD(spr, u8 **, 0x10C);
        do {
            u8 *mesh = M2C_FIELD(spr, u8 **, 0x1DC);
            u8 *model;
            u8 *vtx, *pr;
            register u32 offC __asm__("$5");
            CHR_VU0_MUL_MTX(spr, M2C_FIELD(mesh, void **, 4));
            model = M2C_FIELD(mesh, u8 **, 0);
            vtx = model + M2C_FIELD(model, u32 *, 8);
            pr = model + M2C_FIELD(model, u32 *, 4);
            __asm__("" : "+r"(vtx));
            offC = M2C_FIELD(model, u32 *, 0xC);
            *(volatile u8 **)(spr + 0x1D4) = vtx;
            *(volatile u8 **)(spr + 0x1D8) = pr;
            __asm__("" : "+r"(offC) : : "memory");
            nrm_base = model + offC;
            M2C_FIELD(spr, u8 **, 0x1D0) = model;
            __asm__("" : : : "memory"); /* DEBT(ORDER): reload prim from spr+0x1D8 */
            do {
                register s32 tri_cnt __asm__("$2");
                prim = M2C_FIELD(spr, u8 **, 0x1D8);
                if (M2C_FIELD(prim, s8 *, 1) != 0x10) {
                    goto flush_cur_live;
                }
                tri = prim + 0x20;
                tri_cnt = M2C_FIELD(prim, u16 *, 2);
                M2C_FIELD(spr, u16 *, 0x39E4) = tri_cnt;
                if ((tri_cnt << 16) > 0) {
                    /* DEBT(REG): hoist DMA MMIO base pointers and constant 4 into $s3-$s6, $s8. */
                    register volatile u32 *d_stat __asm__("$22") = (volatile u32 *)0x1000E010;
                    register volatile u32 *d2_madr __asm__("$21") = (volatile u32 *)0x1000A010;
                    register volatile u32 *d2_qwc __asm__("$20") = (volatile u32 *)0x1000A020;
                    register volatile u32 *d2_chcr __asm__("$19") = (volatile u32 *)0x1000A000;
                    register u32 c4 __asm__("$30") = 4;
                    goto tri_loop_entry;
                    do {
                        prim = M2C_FIELD(spr, u8 **, 0x1D8);
                        cur = M2C_FIELD(spr, u8 **, 0x10C);
                    tri_loop_entry:
                        {
                            u8 *lim = M2C_FIELD(spr, u8 **, 0x108) - 0x10;
                            register u8 *vtx_base __asm__("$6");
                            register u32 i0 __asm__("$17");
                            register u32 i1 __asm__("$11");
                            register u32 i2 __asm__("$12");
                            register u32 u0 __asm__("$13");
                            register u32 v0 __asm__("$14");
                            register u32 u1 __asm__("$15");
                            register u32 v1 __asm__("$16");
                            register u32 u2 __asm__("$24");
                            register u32 v2 __asm__("$25");
                            register u8 *vp0 __asm__("$2");
                            register u8 *vp1 __asm__("$4");
                            register u8 *vp2 __asm__("$3");
                            __asm__("" : "+r"(lim)); /* DEBT(ORDER): keep buf_end - 0x10 separate from cur */
                            if ((u32)(lim - cur) < 0x160U) {
                                register u8 *buf_start __asm__("$4");
                                u32 toggle;
                                register u8 *new_buf __asm__("$3");
                                register u8 *end_adj __asm__("$3");
                                M2C_FIELD(cur, unsigned long *, 0) = 0x8000UL;
                                next_tri = tri + 0x1C;
                                buf_start = M2C_FIELD(spr, u8 **, 0x104);
                                i0 = M2C_FIELD(tri, u16 *, 0);
                                vtx_base = M2C_FIELD(spr, u8 **, 0x1D4);
                                i1 = M2C_FIELD(tri, u16 *, 2);
                                i2 = M2C_FIELD(tri, u16 *, 4);
                                u0 = M2C_FIELD(tri, u16 *, 8);
                                v0 = M2C_FIELD(tri, u16 *, 0xA);
                                u1 = M2C_FIELD(tri, u16 *, 0xC);
                                v1 = M2C_FIELD(tri, u16 *, 0xE);
                                u2 = M2C_FIELD(tri, u16 *, 0x10);
                                v2 = M2C_FIELD(tri, u16 *, 0x12);
                                while (*(volatile u32 *)0x1000A000 & 0x100) {
                                }
                                __asm__("" : "+r"(buf_start) : : "memory"); /* DEBT(ORDER): compute buf_start-0x10 after wait */
                                end_adj = buf_start - 0x10;
                                __asm__ volatile("" : "+r"(end_adj));
                                {
                                    register u32 madr __asm__("$2") = 0x80000000U;
                                    u32 qwc;
                                    register u32 c256 __asm__("$4");
                                    register u32 c7168 __asm__("$5");
                                    __asm__("" : "+r"(madr));
                                    *d_stat = c4;
                                    __asm__ volatile("" : "+r"(madr), "+r"(end_adj));
                                    madr = (u32)buf_start | madr;
                                    qwc = (u32)(cur - end_adj);
                                    *d2_madr = madr;
                                    __asm__ volatile("" : "+r"(qwc));
                                    qwc >>= 4;
                                    __asm__ volatile("" : "+r"(qwc));
                                    c256 = 0x100;
                                    __asm__("" : "+r"(qwc) : "r"(c256));
                                    *d2_qwc = qwc;
                                    __asm__ volatile("" : "+r"(c256));
                                    c7168 = 0x1C00;
                                    __asm__("" : "+r"(c256) : "r"(c7168));
                                    *d2_chcr = c256;
                                    toggle = M2C_FIELD(spr, u32 *, 0x100) + 1;
                                    M2C_FIELD(spr, u32 *, 0x100) = toggle;
                                    new_buf = spr + ((toggle & 1) * c7168 + 0x1E0);
                                }
                                M2C_FIELD(spr, u8 **, 0x10C) = new_buf;
                                M2C_FIELD(spr, u8 **, 0x108) = new_buf + 0x1C00;
                                __asm__("" : "+r"(new_buf));
                                M2C_FIELD(spr, u8 **, 0x104) = new_buf;
                            } else {
                                i0 = M2C_FIELD(tri, u16 *, 0);
                                next_tri = tri + 0x1C;
                                vtx_base = M2C_FIELD(spr, u8 **, 0x1D4);
                                i1 = M2C_FIELD(tri, u16 *, 2);
                                i2 = M2C_FIELD(tri, u16 *, 4);
                                u0 = M2C_FIELD(tri, u16 *, 8);
                                v0 = M2C_FIELD(tri, u16 *, 0xA);
                                u1 = M2C_FIELD(tri, u16 *, 0xC);
                                v1 = M2C_FIELD(tri, u16 *, 0xE);
                                u2 = M2C_FIELD(tri, u16 *, 0x10);
                                v2 = M2C_FIELD(tri, u16 *, 0x12);
                            }
                            __asm__("" : "+r"(i0), "+r"(i1), "+r"(i2), "+r"(vtx_base));
                            {
                                register u32 o0 __asm__("$2") = i0 << 4;
                                register u32 o1 __asm__("$4") = i1 << 4;
                                register u32 o2 __asm__("$3");
                                float f0;
                                register float f1 __asm__("$f1");
                                vp0 = vtx_base + o0;
                                vp1 = vtx_base + o1;
                                f0 = M2C_FIELD(vp0, float *, 0);
                                __asm__("" : "+r"(i2) : "r"(vp1), "f"(f0));
                                o2 = i2 << 4;
                                vp2 = vtx_base + o2;
                                __asm__("" : "+r"(u0) : "r"(vp2));
                                *(volatile u32 *)(spr + 0xD0) = u0;
                                *(volatile float *)(spr + 0x60) = f0;
                                *(volatile u32 *)(spr + 0xD4) = v0;
                                f0 = M2C_FIELD(vp0, float *, 4);
                                *(volatile u32 *)(spr + 0xE0) = u1;
                                *(volatile float *)(spr + 0x64) = f0;
                                *(volatile u32 *)(spr + 0xE4) = v1;
                                f0 = *(volatile float *)(vp0 + 8);
                                *(volatile u32 *)(spr + 0xF0) = u2;
                                *(volatile float *)(spr + 0x68) = f0;
                                *(volatile u32 *)(spr + 0xF4) = v2;
                                f1 = M2C_FIELD(vp1, float *, 0);
                                *(u8 *volatile *)(spr + 0x39E0) = vp2;
                                *(volatile float *)(spr + 0x70) = f1;
                                M2C_FIELD(spr, float *, 0x74) = M2C_FIELD(vp1, float *, 4);
                                f1 = M2C_FIELD(vp1, float *, 8);
                                M2C_FIELD(spr, float *, 0x78) = f1;
                                M2C_FIELD(spr, float *, 0x80) = M2C_FIELD(vp2, float *, 0);
                                f1 = M2C_FIELD(vp2, float *, 4);
                                M2C_FIELD(spr, float *, 0x84) = f1;
                                M2C_FIELD(spr, float *, 0x88) = M2C_FIELD(vp2, float *, 8);
                            }
                            M2C_FIELD(spr, unsigned long *, 0x10) =
                                ((unsigned long)M2C_FIELD(prim, u32 *, 0xC) << 32) |
                                (unsigned long)M2C_FIELD(prim, u32 *, 8);
                            CHR_VU0_DRAW_TRI(spr, tri, nrm_base);
                            tri = next_tri;
                        }
                        {
                            register s32 tc __asm__("$6") = M2C_FIELD(spr, u16 *, 0x39E4) - 1;
                            M2C_FIELD(spr, u16 *, 0x39E4) = tc;
                            tri_cnt = tc;
                        }
                    } while ((tri_cnt << 16) > 0);
                    cur = M2C_FIELD(spr, u8 **, 0x10C);
                }
                M2C_FIELD(spr, u8 **, 0x1D8) = tri;
            } while (M2C_FIELD(tri, s8 *, 1) != -1);
            {
                register u32 rem __asm__("$2") = M2C_FIELD(spr, u8 *, 0x39E6) - 1;
                M2C_FIELD(spr, u8 **, 0x1DC) += 0x10;
                M2C_FIELD(spr, u8 *, 0x39E6) = rem;
                mesh_cnt = rem & 0xFF;
            }
        } while (mesh_cnt != 0);
    } else {
        cur = M2C_FIELD(spr, u8 **, 0x10C);
    }

flush_cur_live:
    {
        u8 *buf_start = M2C_FIELD(spr, u8 **, 0x104);
        if (cur != buf_start) {
            register u8 *end_adj __asm__("$6");
            M2C_FIELD(cur, unsigned long *, 0) = 0x8000UL;
            while (*(volatile u32 *)0x1000A000 & 0x100) {
            }
            __asm__("" : "+r"(buf_start) : : "memory");
            end_adj = buf_start - 0x10;
            __asm__("" : "+r"(end_adj));
            {
                register u32 v_stat __asm__("$3") = 4;
                register volatile u32 *r_stat __asm__("$2") = (volatile u32 *)0x1000E010;
                register volatile u32 *r_madr __asm__("$5") = (volatile u32 *)0x1000A010;
                register u32 v_madr __asm__("$4") = (u32)buf_start | 0x80000000U;
                *r_stat = v_stat;
                *r_madr = v_madr;
            }
            *(volatile u32 *)0x1000A020 = (u32)(cur - end_adj) >> 4;
            *(volatile u32 *)0x1000A000 = 0x100;
            while (*(volatile u32 *)0x1000A000 & 0x100) {
            }
        }
    }
    func_002B39C0(0x39F0);
    __asm__ volatile(""); /* DEBT(ORDER): prevent tail-call optimization */
}
