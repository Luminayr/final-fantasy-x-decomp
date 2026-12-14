#include "common.h"
#include "p1_md_vu0.h"

extern void *func_002B3888(s32 size);
extern void func_002B39C0(s32 size);
extern void *func_002B73D8(void *omd, void *req, void *spr);
extern s32 func_002B7320(void);
extern void func_002D10D8(void *omd, void *req, void *spr);

extern u32 D_003F3900[];
extern u8 D_004F43A0[];
extern s32 D_006F2E60[];

s32 P1_MD_7938_FUNC(void *omdArg, void *reqArg, void *arg2, void *arg3, void *arg4Arg, s32 arg5Arg)
{
    /* DEBT(REG): match original register layout across VU0/MMI asm blocks. */
    register P1MdOmd *omd __asm__("$16");
    register P1MdArg4Range *arg4 __asm__("$17");
    register s32 arg5 __asm__("$18");
    register P1MdSprExt *spr __asm__("$20");
    register P1MdReq *req __asm__("$21");
    register void *nrm_buf __asm__("$22");
    register P1MdPrim *prim __asm__("$24");
    register void *vtx_buf __asm__("$25");
    s32 fog;

    (void)arg2;
    (void)arg3;
    __asm__("" : "=r"(req), "=r"(arg5), "=r"(arg4), "=r"(omd)
            : "0"(reqArg), "1"(arg5Arg), "2"(arg4Arg), "3"(omdArg));
    __asm__ volatile(""); /* DEBT(ORDER): place sd ra after move s0, a0 and before sd s6..s3 */

    spr = func_002B3888(0x1800);
    __asm__("" : "+r"(spr)); /* DEBT(CSE): keep spr in $s4 */
    req = func_002B73D8(omd, req, spr);
    __asm__("" : "+r"(req)); /* DEBT(CSE): keep req in $s5 */
    P1_MD_ZERO_QW(0x1E0, spr);
    {
        register u32 col __asm__("$6") = req->color;
        P1_MD_UNPACK_COLOR(col);
    }
    P1_MD_SQC2_VF31(0x350, spr);
    fog = func_002B7320();
    P1_MD_INIT_FOG_SPECULAR(req->ambient, req->fog_alpha, fog, spr);
    {
        u8 *base = req->vtx_base;
        u8 *nrm = base + (omd->vtx_cnt << P1_MD_7938_VTX_SHIFT);
        spr->vtx_buf = base;
        spr->nrm_buf = nrm;
        spr->uv_buf = nrm + (omd->nrm_cnt << 4);
    }
    func_002D10D8(omd, req, spr);

    spr->u420 = arg4->u0C;
    spr->s424 = arg5;
    spr->u430 = (u32)arg4->data30;
    vtx_buf = spr->vtx_buf;
    nrm_buf = spr->nrm_buf;
    prim = (P1MdPrim *)((u8 *)omd + omd->prim_off);
    P1_MD_LOAD_CLIP_BOUNDS(D_004F43A0);
next_prim:
    switch (prim->type) {
    case 0x10:
        {
            unsigned long reglist = 0x0000000412412412UL;
            register u32 off0 __asm__("$4") = req->tex_off_lo; /* DEBT(REG): swap $v1/$a0 */
            register u32 off1 __asm__("$3") = req->tex_off_hi; /* DEBT(REG): swap $v1/$a0 */
            spr->tag0 = P1_MD_7938_TAG0;
            spr->reglist0 = reglist;
            spr->tag1 = P1_MD_7938_TAG1;
            spr->reglist1 = reglist;
            spr->tex0_lo = prim->tex0_lo + off0;
            spr->tex0_hi = prim->tex0_hi + (off1 << 5);
        }
        P1_MD_UNPACK_PRIM_COLOR(prim, spr);
        {
            register u32 *uv_tab __asm__("$8") = D_003F3900;
            register s32 uv_u __asm__("$19") = req->uv_u;
            register s32 uv_v __asm__("$9") = req->uv_v;
            P1_MD_UV_SCROLL_AND_KICK_STATE(spr, uv_tab, uv_u, uv_v);
        }
        {
            register s32 count __asm__("$19") = prim->tri_cnt;
            register s32 *st __asm__("$8") = D_006F2E60;
            register s32 prev __asm__("$2");
            prim++;
            prev = st[1];
            st[1] = prev + count;
#ifdef P1_MD_7938_HAS_FOG
            P1_MD_DRAW_TRIS_7938(prim, count, vtx_buf, nrm_buf, spr, P1_MD_7938_TAIL);
#else
            P1_MD_DRAW_TRIS_73A8(prim, count, vtx_buf, nrm_buf, spr);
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
    return spr->s424;
}
