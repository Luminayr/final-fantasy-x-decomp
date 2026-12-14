#include "common.h"
#include "p1_md_vu0.h"

extern void *func_002B3888(s32 size);
extern void func_002B39C0(s32 size);
extern void *func_002B73D8(void *omd, void *req, u8 *spr);
extern s32 func_002B7320(void);
extern void func_002D10D8(void *omd, void *req, u8 *spr);

extern u32 D_003F3900[];
extern u8 D_004F43A0[];
extern s32 D_006F2E60[];

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(expr) + (offset)))

s32 P1_MD_7938_FUNC(void *omdArg, void *reqArg, void *arg2, void *arg3, void *arg4Arg, s32 arg5Arg)
{
    /* DEBT(REG): match original register layout across VU0/MMI asm blocks. */
    register u8 *omd __asm__("$16");
    register u8 *arg4 __asm__("$17");
    register s32 arg5 __asm__("$18");
    register u8 *spr __asm__("$20");
    register u8 *req __asm__("$21");
    register void *nrm_buf __asm__("$22");
    register u8 *prim __asm__("$24");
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
        register u32 col __asm__("$6") = M2C_FIELD(req, u32 *, 0x18);
        P1_MD_UNPACK_COLOR(col);
    }
    P1_MD_SQC2_VF31(0x350, spr);
    fog = func_002B7320();
    P1_MD_INIT_FOG_SPECULAR(req + 0x1C, M2C_FIELD(req, u8 *, 0x4C), fog, spr);
    {
        u8 *base = M2C_FIELD(req, u8 **, 4);
        u8 *nrm = base + (M2C_FIELD(omd, s16 *, 0x12) << P1_MD_7938_VTX_SHIFT);
        M2C_FIELD(spr, u8 **, 0x394) = base;
        M2C_FIELD(spr, u8 **, 0x390) = nrm;
        M2C_FIELD(spr, u8 **, 0x400) = nrm + (M2C_FIELD(omd, s16 *, 0x14) << 4);
    }
    func_002D10D8(omd, req, spr);

    M2C_FIELD(spr, u32 *, 0x420) = M2C_FIELD(arg4, u32 *, 0xC);
    M2C_FIELD(spr, s32 *, 0x424) = arg5;
    M2C_FIELD(spr, u32 *, 0x430) = (u32)(arg4 + 0x30);
    vtx_buf = M2C_FIELD(spr, void **, 0x394);
    nrm_buf = M2C_FIELD(spr, void **, 0x390);
    prim = omd + M2C_FIELD(omd, s32 *, 4);
    P1_MD_LOAD_CLIP_BOUNDS(D_004F43A0);
next_prim:
    switch (M2C_FIELD(prim, s8 *, 1)) {
    case 0x10:
        {
            unsigned long reglist = 0x0000000412412412UL;
            register u32 off0 __asm__("$4") = M2C_FIELD(req, u16 *, 0xC); /* DEBT(REG): swap $v1/$a0 */
            register u32 off1 __asm__("$3") = M2C_FIELD(req, u16 *, 0xE); /* DEBT(REG): swap $v1/$a0 */
            M2C_FIELD(spr, unsigned long *, 0x1F0) = P1_MD_7938_TAG0;
            M2C_FIELD(spr, unsigned long *, 0x1F8) = reglist;
            M2C_FIELD(spr, unsigned long *, 0x1E0) = P1_MD_7938_TAG1;
            M2C_FIELD(spr, unsigned long *, 0x1E8) = reglist;
            M2C_FIELD(spr, u32 *, 0x120) = M2C_FIELD(prim, u32 *, 8) + off0;
            M2C_FIELD(spr, u32 *, 0x124) = M2C_FIELD(prim, u32 *, 0xC) + (off1 << 5);
        }
        P1_MD_UNPACK_PRIM_COLOR(prim, spr);
        {
            register u32 *uv_tab __asm__("$8") = D_003F3900;
            register s32 uv_u __asm__("$19") = M2C_FIELD(req, s32 *, 0x10);
            register s32 uv_v __asm__("$9") = M2C_FIELD(req, s32 *, 0x14);
            P1_MD_UV_SCROLL_AND_KICK_STATE(spr, uv_tab, uv_u, uv_v);
        }
        {
            register s32 count __asm__("$19") = M2C_FIELD(prim, s16 *, 2);
            register s32 *st __asm__("$8") = D_006F2E60;
            register s32 prev __asm__("$2");
            prim += 0x20;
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
    return M2C_FIELD(spr, s32 *, 0x424);
}
