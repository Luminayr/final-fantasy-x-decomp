#include "common.h"
#include "chr_vu0.h"

extern void *func_002B3888(s32 size);
extern void func_002B39C0(s32 size);
extern u_long128 D_01B02E30[];

void func_01B03F40(void *ctxArg)
{
    /* DEBT(REG): preserve spr, nrm_base, and loop registers across VU0 macro blocks. */
    ChrSpr *spr;
    u8 *nrm_base;
    register u8 *cur __asm__("$8");
    ChrTri *tri;
    register ChrPrim *prim __asm__("$9");
    ChrTri *next_tri;
    u_long128 *tbl;
    u32 init_cnt;
    u32 mesh_cnt;

    {
        ChrDrawCtx *ctx;
        __asm__("" : "=r"(ctx) : "0"(ctxArg));

        spr = func_002B3888(sizeof(ChrSpr));

        {
            register unsigned long c6 __asm__("$6") = 6UL; /* DEBT(REG): keep constant 6 in $a2 */
            register u_long128 *t __asm__("$8");
            register u8 *buf0 __asm__("$5");
            unsigned long q08;
            u8 *buf_end;
            u_long128 q;
            spr->tex0_reg = c6;
            __asm__ volatile(""); /* DEBT(ORDER): emit sd a2, 24(t2) before tbl load */
            t = D_01B02E30;
            __asm__("" : "+r"(spr) : "r"(t));
            buf0 = spr->dma_buf[0];
            __asm__("" : "+r"(ctx) : "r"(buf0));
            q08 = ctx->q08;
            __asm__("" : "+r"(spr) : "r"(q08));
            buf_end = spr->dma_buf[1];
            __asm__("" : "+r"(t) : "r"(buf_end));
            q = *(volatile u_long128 *)t;
            *(u8 *volatile *)&spr->cur = buf0;
            __asm__("" : "+r"(t) : "r"(buf0), "m"(spr->cur));
            t--;
            __asm__("" : "+r"(c6) : "r"(t));
            *(volatile unsigned long *)&spr->fog_reg = c6;
            *(u8 *volatile *)&spr->buf_start = buf0;
            *(u8 *volatile *)&spr->buf_end = buf_end;
            *(volatile u_long128 *)&spr->gif_tag = q;
            *(volatile unsigned long *)&spr->fog_tex0 = q08;
            *(volatile u32 *)&spr->buf_toggle = 0;
            tbl = t;
        }

        __asm__("" : "+r"(ctx) : : "memory");
        {
            void *mtx = ctx->mtx;
            void *col = ctx->col;
            void *scl = ctx->scl;
            CHR_VU0_INIT_STATE(spr, ctx, tbl, mtx, scl, col);
        }

        {
            ChrPayload *pl = ctx->payload;
            spr->mesh = pl->meshes;
            init_cnt = (spr->mesh_cnt = pl->mesh_cnt);
        }
    }

    if (init_cnt != 0) {
        cur = spr->cur;
        do {
            ChrMesh *mesh = spr->mesh;
            ChrModel *model;
            u8 *vtx;
            ChrPrim *pr;
            u32 offC;
            CHR_VU0_MUL_MTX(spr, mesh->local_mtx);
            model = mesh->model;
            vtx = (u8 *)model + model->vtx_off;
            pr = (ChrPrim *)((u8 *)model + model->prim_off);
            offC = model->nrm_off;
            spr->vtx_base = vtx;
            spr->prim = pr;
            __asm__("" : "+r"(offC) : : "memory");
            nrm_base = (u8 *)model + offC;
            spr->model = model;
            __asm__("" : : : "memory"); /* DEBT(ORDER): reload prim from spr->prim */
            do {
                s32 tri_cnt;
                prim = spr->prim;
                if (prim->type != 0x10) {
                    goto flush_cur_live;
                }
                tri = (ChrTri *)(prim + 1);
                tri_cnt = prim->tri_cnt;
                spr->tri_cnt = tri_cnt;
                if ((tri_cnt << 16) > 0) {
                    /* DEBT(REG): hoist DMA MMIO base pointers and constant 4 into $s3-$s6, $s8. */
                    register volatile u32 *d_stat __asm__("$22") = (volatile u32 *)0x1000E010;
                    register volatile u32 *d2_madr __asm__("$21") = (volatile u32 *)0x1000A010;
                    register volatile u32 *d2_qwc __asm__("$20") = (volatile u32 *)0x1000A020;
                    register volatile u32 *d2_chcr __asm__("$19") = (volatile u32 *)0x1000A000;
                    u32 c4 = 4;
                    goto tri_loop_entry;
                    do {
                        prim = spr->prim;
                        cur = spr->cur;
                    tri_loop_entry:
                        {
                            u8 *lim = spr->buf_end - 0x10;
                            register u8 *vtx_base __asm__("$6");
                            register u32 i0 __asm__("$17");
                            register u32 i1 __asm__("$11");
                            u32 i2;
                            u32 u0;
                            u32 v0;
                            u32 u1;
                            u32 v1;
                            u32 u2;
                            u32 v2;
                            ChrVtx *vp0;
                            ChrVtx *vp1;
                            ChrVtx *vp2;
                            if ((u32)(lim - cur) < 0x160U) {
                                u8 *buf_start;
                                u32 toggle;
                                u8 *new_buf;
                                register u8 *end_adj __asm__("$3");
                                *(unsigned long *)cur = 0x8000UL;
                                next_tri = tri + 1;
                                buf_start = spr->buf_start;
                                i0 = tri->i0;
                                vtx_base = spr->vtx_base;
                                i1 = tri->i1;
                                i2 = tri->i2;
                                u0 = tri->u0;
                                v0 = tri->v0;
                                u1 = tri->u1;
                                v1 = tri->v1;
                                u2 = tri->u2;
                                v2 = tri->v2;
                                while (*(volatile u32 *)0x1000A000 & 0x100) {
                                }
                                __asm__("" : "+r"(buf_start) : : "memory"); /* DEBT(ORDER): compute buf_start-0x10 after wait */
                                end_adj = buf_start - 0x10;
                                __asm__ volatile("" : "+r"(end_adj));
                                {
                                    u32 madr = 0x80000000U;
                                    u32 qwc;
                                    u32 c256;
                                    register u32 c7168 __asm__("$5");
                                    *d_stat = c4;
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
                                    toggle = spr->buf_toggle + 1;
                                    spr->buf_toggle = toggle;
                                    new_buf = (u8 *)spr + ((toggle & 1) * c7168 + 0x1E0);
                                }
                                spr->cur = new_buf;
                                spr->buf_end = new_buf + 0x1C00;
                                __asm__("" : "+r"(new_buf));
                                spr->buf_start = new_buf;
                            } else {
                                i0 = tri->i0;
                                next_tri = tri + 1;
                                vtx_base = spr->vtx_base;
                                i1 = tri->i1;
                                i2 = tri->i2;
                                u0 = tri->u0;
                                v0 = tri->v0;
                                u1 = tri->u1;
                                v1 = tri->v1;
                                u2 = tri->u2;
                                v2 = tri->v2;
                            }
                            __asm__("" : "+r"(i0), "+r"(i1), "+r"(i2), "+r"(vtx_base));
                            {
                                register u32 o0 __asm__("$2") = i0 << 4;
                                register u32 o1 __asm__("$4") = i1 << 4;
                                register u32 o2 __asm__("$3");
                                float f0;
                                register float f1 __asm__("$f1");
                                vp0 = (ChrVtx *)(vtx_base + o0);
                                vp1 = (ChrVtx *)(vtx_base + o1);
                                f0 = vp0->x;
                                __asm__("" : "+r"(i2) : "r"(vp1), "f"(f0));
                                o2 = i2 << 4;
                                vp2 = (ChrVtx *)(vtx_base + o2);
                                __asm__("" : "+r"(u0) : "r"(vp2));
                                *(volatile u32 *)&spr->st[0].u = u0;
                                *(volatile float *)&spr->vtx[0].x = f0;
                                *(volatile u32 *)&spr->st[0].v = v0;
                                f0 = vp0->y;
                                *(volatile u32 *)&spr->st[1].u = u1;
                                *(volatile float *)&spr->vtx[0].y = f0;
                                *(volatile u32 *)&spr->st[1].v = v1;
                                f0 = *(volatile float *)&vp0->z;
                                *(volatile u32 *)&spr->st[2].u = u2;
                                *(volatile float *)&spr->vtx[0].z = f0;
                                *(volatile u32 *)&spr->st[2].v = v2;
                                f1 = vp1->x;
                                *(ChrVtx *volatile *)&spr->vp2_save = vp2;
                                spr->vtx[1].x = f1;
                                spr->vtx[1].y = vp1->y;
                                f1 = vp1->z;
                                spr->vtx[1].z = f1;
                                spr->vtx[2].x = vp2->x;
                                f1 = vp2->y;
                                spr->vtx[2].y = f1;
                                spr->vtx[2].z = vp2->z;
                            }
                            spr->tex0 = ((unsigned long)prim->tex0_hi << 32) | (unsigned long)prim->tex0_lo;
                            CHR_VU0_DRAW_TRI(spr, tri, nrm_base);
                            tri = next_tri;
                        }
                        {
                            s32 tc = spr->tri_cnt - 1;
                            spr->tri_cnt = tc;
                            tri_cnt = tc;
                        }
                    } while ((tri_cnt << 16) > 0);
                    cur = spr->cur;
                }
                spr->prim = (ChrPrim *)tri;
            } while (((ChrPrim *)tri)->type != -1);
            {
                u32 rem = spr->mesh_cnt - 1;
                spr->mesh++;
                spr->mesh_cnt = rem;
                mesh_cnt = rem & 0xFF;
            }
        } while (mesh_cnt != 0);
    } else {
        cur = spr->cur;
    }

flush_cur_live:
    {
        u8 *buf_start = spr->buf_start;
        if (cur != buf_start) {
            register u8 *end_adj __asm__("$6");
            *(unsigned long *)cur = 0x8000UL;
            while (*(volatile u32 *)0x1000A000 & 0x100) {
            }
            __asm__("" : "+r"(buf_start) : : "memory");
            end_adj = buf_start - 0x10;
            __asm__("" : "+r"(end_adj));
            {
                u32 v_stat = 4;
                register volatile u32 *r_stat __asm__("$2") = (volatile u32 *)0x1000E010;
                volatile u32 *r_madr = (volatile u32 *)0x1000A010;
                u32 v_madr = (u32)buf_start | 0x80000000U;
                *r_stat = v_stat;
                *r_madr = v_madr;
            }
            *(volatile u32 *)0x1000A020 = (u32)(cur - end_adj) >> 4;
            *(volatile u32 *)0x1000A000 = 0x100;
            while (*(volatile u32 *)0x1000A000 & 0x100) {
            }
        }
    }
    func_002B39C0(sizeof(ChrSpr));
    __asm__ volatile(""); /* DEBT(ORDER): prevent tail-call optimization */
}
