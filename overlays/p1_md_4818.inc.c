#include "common.h"
#include "p1_md_vu0.h"

extern void *func_002B3888(s32 size);
extern void func_002B39C0(s32 size);
extern void *func_002B73D8(void *omd, void *req, void *spr);
extern s32 func_002B7320(void);
extern void func_002D10D8(void *omd, void *req, void *spr);
extern void func_002D1AB8(void *omd, void *req, void *spr, void *uv_buf, s32 a4, s32 a5, s32 a6);

extern u32 D_003F3900[];
extern u8 D_004F43A0[];
extern s32 D_006F2E60[];

void P1_MD_4818_FUNC(void *omdArg, void *reqArg, void *arg2Arg, void *arg3, void *arg4Arg)
{
    /* DEBT(REG): match original register layout across VU0/MMI asm blocks. */
    register P1MdOmd *omd __asm__("$16");
    register P1MdArg2 *arg2 __asm__("$17");
    register s32 keep_s2 __asm__("$18");
    register s32 count __asm__("$19");
    register P1MdSprTex *spr __asm__("$20");
    register P1MdReq *req __asm__("$21");
    register void *nrm_buf __asm__("$22");
    register P1MdArg4Tex *arg4 __asm__("$23");
    register P1MdPrim *prim __asm__("$24");
    register void *vtx_buf __asm__("$25");
    s32 fog;

    (void)arg3;
    __asm__("" : "=r"(arg4), "=r"(req), "=r"(arg2), "=r"(omd)
            : "0"(arg4Arg), "1"(reqArg), "2"(arg2Arg), "3"(omdArg));
    __asm__ volatile(""); /* DEBT(ORDER): place sd ra after move s0, a0 and before sd s8..s2 */

    spr = func_002B3888(0x1800);
    __asm__("" : "+r"(spr), "=r"(keep_s2)); /* DEBT(CSE): keep spr in $s4 and save $s2 */
    {
        register u32 f __asm__("$2") = omd->flags;
        omd->flags = f | 4;
    }
    req = func_002B73D8(omd, req, spr);
    __asm__("" : "+r"(req)); /* DEBT(CSE): keep req in $s5 */
    {
        register u32 col __asm__("$6") = req->color;
        P1_MD_UNPACK_COLOR(col);
    }
    P1_MD_SQC2_VF31(0x350, spr);
    fog = func_002B7320();
    P1_MD_INIT_FOG_SPECULAR(req->ambient, req->fog_alpha, fog, spr);
#ifdef P1_MD_4818_INIT_BUFS
    {
        u8 *base = req->vtx_base;
        u8 *nrm = base + (omd->vtx_cnt << 5);
        spr->vtx_buf = base;
        spr->nrm_buf = nrm;
        spr->uv_buf = nrm + (omd->nrm_cnt << 4);
    }
#else
    spr->uv_buf = spr->nrm_buf + (omd->nrm_cnt << 4);
#endif
    func_002D10D8(omd, req, spr);
    {
        s32 u0 = (s32)(arg2->scale * 16.0f);
        s32 u1 = arg4->u1 << 4;
        s32 u2 = arg4->u2 << 4;
        void *uv = spr->uv_buf;
        __asm__("" : "+r"(uv)); /* DEBT(ORDER): load uv from spr ($s4) instead of $a2 */
        func_002D1AB8(omd, req, spr, uv, u0, u1, u2);
    }
    vtx_buf = spr->vtx_buf;
    nrm_buf = spr->nrm_buf;
    prim = (P1MdPrim *)((u8 *)omd + omd->prim_off);
    P1_MD_LOAD_CLIP_BOUNDS(D_004F43A0);
    __asm__("" : "+r"(omd), "+r"(arg2)); /* DEBT(REG): occupy $s0/$s1 across loop so D_006F2E60 hi lands in $s8 */
next_prim:
    switch (prim->type) {
    case 0x10:
        {
            register unsigned long tag0 __asm__("$2") = 0x902DC00000008001UL;
            register unsigned long reglist __asm__("$3") = 0x0000000412412412UL;
#ifdef P1_MD_4818_UNPACK_PRIM_COLOR
            register unsigned long tex0 __asm__("$4");
#else
            register unsigned long tex0 __asm__("$6");
#endif
            spr->tag0 = tag0;
            spr->reglist0 = reglist;
            tex0 = arg4->tex0;
            spr->tex0 = tex0;
        }
#ifdef P1_MD_4818_UNPACK_PRIM_COLOR
        P1_MD_UNPACK_PRIM_COLOR(prim, spr);
#endif
        {
            register u32 *uv_tab __asm__("$8") = D_003F3900;
            register s32 uv_u __asm__("$19") = req->uv_u;
            register s32 uv_v __asm__("$9") = req->uv_v;
            P1_MD_UV_SCROLL_AND_KICK_STATE(spr, uv_tab, uv_u, uv_v);
        }
        {
            register s32 *st __asm__("$8") = D_006F2E60;
            register s32 prev __asm__("$2");
            count = prim->tri_cnt;
            prev = st[1];
            st[1] = prev + count;
        }
        prim++;
        P1_MD_DRAW_TRIS_4818(prim, count, vtx_buf, nrm_buf, spr, P1_MD_4818_VTX_SHIFT);
        goto next_prim;
    default:
        break;
    }
    {
        register s32 *st __asm__("$4") = D_006F2E60;
        register s32 n __asm__("$3") = spr->tri_stat;
        register s32 prev __asm__("$2") = st[4];
        st[4] = prev + n;
    }
    __asm__("" : : "r"(omd), "r"(arg2), "r"(keep_s2));
    P1_MD_WAIT_DMA_END();
    func_002B39C0(0x1800);
}
