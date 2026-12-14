#include "common.h"
#include "p1_md_vu0.h"

extern void *func_002B3888(s32 size);
extern void func_002B39C0(s32 size);
extern s32 func_002B7320(void);
extern void func_002D10D8(void *omd, void *req, void *spr);
extern void P1_MD_3078_SUBFUNC(void *omd, void *req, void *spr);

extern u32 D_003F3900[];
extern u8 D_004F43A0[];
extern P1MdEnv D_006F2D90[];
extern s32 D_006F2E60[];

void P1_MD_3078_FUNC(void *omdArg, void *reqArg, void *arg2, void *arg3Arg, void *arg4Arg)
{
    u8 stack_pad[0xA0];
    /* DEBT(REG): match original register layout across VU0/MMI asm blocks. */
    register u8 *req_in __asm__("$16");
    register P1MdArg4Range *arg4 __asm__("$17");
    register P1MdArg3 *arg3 __asm__("$18");
    register P1MdOmd *omd __asm__("$19");
    register P1MdSpr *spr __asm__("$20");
    register P1MdReq *req __asm__("$21");
    register void *nrm_buf __asm__("$22");
    register P1MdPrim *prim __asm__("$24");
    register void *vtx_buf __asm__("$25");
    s32 fog;
    P1MdEnv *env;

    (void)arg2;
    __asm__("" : "=r"(omd), "=r"(arg3), "=r"(arg4), "=r"(req_in)
            : "0"(omdArg), "1"(arg3Arg), "2"(arg4Arg), "3"(reqArg));
    __asm__ volatile(""); /* DEBT(ORDER): place sd ra after move s0, a1 and before sd s6..s4 */

    spr = func_002B3888(0x1800);
    __asm__("" : "+r"(spr)); /* DEBT(CSE): keep spr in $s4 */
    req = &spr->req;
    __asm__("" : "+r"(req)); /* DEBT(CSE): keep req in $s5 */
    P1_MD_COPY_QW(req, req_in);
    P1_MD_COPY_QW((u8 *)spr + 0x310, req_in + 0x10);
    P1_MD_COPY_QW((u8 *)spr + 0x320, req_in + 0x20);
    P1_MD_COPY_QW((u8 *)spr + 0x330, req_in + 0x30);
    req_in += 0x40;
    P1_MD_COPY_QW((u8 *)spr + 0x340, req_in);
    P1_MD_ZERO_QW(0x1E0, spr);

    {
        float f1 = arg4->max_z;
        float f0 = f1 - arg4->min_z;
        float f2 = f0 * arg3->range44.a;
        float f3 = 0.05f;
        float f4 = 0.00390625f;
        register s32 off8 __asm__("$2") = omd->vtx_off;
        register s32 offc __asm__("$3") = omd->nrm_off;
        req->vtx_src = (u8 *)omd + off8;
        req->nrm_src = (u8 *)omd + offc;
        f0 *= f3;
        f2 *= f4;
        spr->f428 = f0;
        spr->f420 = f0;
        f1 -= f2;
        {
            register float hi __asm__("$f2") = f1 + f0;
            spr->f414 = f1;
            spr->f418 = hi;
            spr->f410 = f1 - f0;
        }
    }

    {
        register u32 col __asm__("$6") = req->color;
        P1_MD_UNPACK_COLOR(col);
    }
    P1_MD_SQC2_VF31(0x350, spr);
    fog = func_002B7320();
    P1_MD_INIT_FOG_SPECULAR(spr->req.ambient, req->fog_alpha, fog, spr);
    {
        u8 *base = req->vtx_base;
        u8 *nrm = base + (omd->vtx_cnt << P1_MD_3078_VTX_SHIFT);
        spr->vtx_buf = base;
        spr->nrm_buf = nrm;
        spr->uv_buf = nrm + (omd->nrm_cnt << 4);
    }
    func_002D10D8(omd, req, spr);
    P1_MD_3078_SUBFUNC(omd, req, spr);

    env = D_006F2D90;
    spr->dma_tag = 0x70000005UL;
    spr->dma_pad = 0UL;
    spr->state_tag = 0x4000000000008001UL;
    spr->state_regs = 0xEEEEEEEEUL;
    spr->tex0_reg = 6UL;

    prim = (P1MdPrim *)((u8 *)omd + omd->prim_off);
    vtx_buf = spr->vtx_buf;
    nrm_buf = spr->nrm_buf;
    if (req->alpha.half != 0) {
        spr->alpha_lo = req->alpha.b.lo;
        spr->alpha_hi = req->alpha.b.hi;
    } else {
        spr->alpha_lo = omd->alpha_lo;
        spr->alpha_hi = omd->alpha_hi;
    }
    {
        register u_long128 q30 __asm__("$3") = env->q30;
        register unsigned long r5 __asm__("$5") = 5UL;
        register unsigned long r42 __asm__("$4") = 0x42UL;
        register unsigned long r8 __asm__("$6") = 8UL;
        spr->alpha_reg = r42;
        spr->env_q30 = q30;
        spr->clamp_val = r5;
        spr->clamp_reg = r8;
    }

    P1_MD_LOAD_CLIP_BOUNDS(D_004F43A0);
next_prim:
    switch (prim->type) {
    case 0x10:
#ifdef P1_MD_3078_UNPACK_PRIM_COLOR
        {
            register unsigned long reglist __asm__("$4") = 0x0000000412412412UL;
            register unsigned long tag0 __asm__("$2") = 0x903DC00000008001UL;
            register unsigned long tag1 __asm__("$3") = 0x9035C00000008001UL;
            spr->tag0 = tag0;
            spr->tag1 = tag1;
            spr->reglist1 = reglist;
            __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): store 0x1E8 before 0x1F8 */
            spr->reglist0 = reglist;
        }
        P1_MD_UNPACK_PRIM_COLOR(prim, spr);
        spr->tex0_lo = prim->tex0_lo + req->tex_off_lo;
        spr->tex0_hi = prim->tex0_hi + (req->tex_off_hi << 5);
#else
        {
            register unsigned long reglist __asm__("$7") = 0x0000000412412412UL;
            register unsigned long tag0 __asm__("$5") = 0x902DC00000008001UL;
            register unsigned long tag1 __asm__("$6") = 0x9025C00000008001UL;
            spr->tex0_lo = prim->tex0_lo + req->tex_off_lo;
            spr->tag0 = tag0;
            spr->tag1 = tag1;
            spr->reglist1 = reglist;
            *(volatile u32 *)&spr->tex0_hi = prim->tex0_hi + (req->tex_off_hi << 5);
            *(volatile unsigned long *)&spr->reglist0 = reglist;
        }
#endif
        {
            register u32 *uv_tab __asm__("$19") = D_003F3900;
            register s32 uv_u __asm__("$9") = req->uv_u;
            register s32 uv_v __asm__("$8") = req->uv_v;
            P1_MD_UV_SCROLL_AND_KICK_STATE(spr, uv_tab, uv_u, uv_v);
        }
        {
            register s32 count __asm__("$19") = prim->tri_cnt;
            register s32 *st __asm__("$8") = D_006F2E60;
            register s32 prev __asm__("$2");
            prim++;
            prev = st[1];
            st[1] = prev + count;
#ifdef P1_MD_3078_UNPACK_PRIM_COLOR
            P1_MD_DRAW_TRIS_3078(prim, count, vtx_buf, nrm_buf, spr);
#else
            P1_MD_DRAW_TRIS_2FE0(prim, count, vtx_buf, nrm_buf, spr);
#endif
        }
        goto next_prim;
    default:
        break;
    }
wait_dma:
    if (*(volatile u32 *)0x1000A000 & 0x100) {
        goto wait_dma;
    }
    func_002B39C0(0x1800);
    (void)stack_pad;
}
