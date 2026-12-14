#include "common.h"
#include "p1_md_vu0.h"

extern void *func_002B3888(s32 size);
extern void func_002B39C0(s32 size);
extern s32 func_002B7320(void);
extern void func_002D10D8(void *omd, void *req, u8 *spr);
extern void P1_MD_3078_SUBFUNC(void *omd, void *req, u8 *spr);

extern u32 D_003F3900[];
extern u8 D_004F43A0[];
extern u8 D_006F2D90[];
extern s32 D_006F2E60[];

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(expr) + (offset)))

void P1_MD_3078_FUNC(void *omdArg, void *reqArg, void *arg2, void *arg3Arg, void *arg4Arg)
{
    u8 stack_pad[0xA0];
    /* DEBT(REG): match original register layout across VU0/MMI asm blocks. */
    register u8 *req_in __asm__("$16");
    register u8 *arg4 __asm__("$17");
    register u8 *arg3 __asm__("$18");
    register u8 *omd __asm__("$19");
    register u8 *spr __asm__("$20");
    register u8 *req __asm__("$21");
    register void *nrm_buf __asm__("$22");
    register u8 *prim __asm__("$24");
    register void *vtx_buf __asm__("$25");
    s32 fog;
    u8 *env;

    (void)arg2;
    __asm__("" : "=r"(omd), "=r"(arg3), "=r"(arg4), "=r"(req_in)
            : "0"(omdArg), "1"(arg3Arg), "2"(arg4Arg), "3"(reqArg));
    __asm__ volatile(""); /* DEBT(ORDER): place sd ra after move s0, a1 and before sd s6..s4 */

    spr = func_002B3888(0x1800);
    __asm__("" : "+r"(spr)); /* DEBT(CSE): keep spr in $s4 */
    req = spr + 0x300;
    __asm__("" : "+r"(req)); /* DEBT(CSE): keep req in $s5 */
    P1_MD_COPY_QW(req, req_in);
    P1_MD_COPY_QW(spr + 0x310, req_in + 0x10);
    P1_MD_COPY_QW(spr + 0x320, req_in + 0x20);
    P1_MD_COPY_QW(spr + 0x330, req_in + 0x30);
    req_in += 0x40;
    P1_MD_COPY_QW(spr + 0x340, req_in);
    P1_MD_ZERO_QW(0x1E0, spr);

    {
        float f1 = M2C_FIELD(arg4, float *, 0x14);
        float f0 = f1 - M2C_FIELD(arg4, float *, 4);
        float f2 = f0 * M2C_FIELD(arg3, float *, 0x44);
        float f3 = 0.05f;
        float f4 = 0.00390625f;
        register s32 off8 __asm__("$2") = M2C_FIELD(omd, s32 *, 8);
        register s32 offc __asm__("$3") = M2C_FIELD(omd, s32 *, 0xC);
        M2C_FIELD(req, u8 **, 0x38) = omd + off8;
        M2C_FIELD(req, u8 **, 0x3C) = omd + offc;
        f0 *= f3;
        f2 *= f4;
        M2C_FIELD(spr, float *, 0x428) = f0;
        M2C_FIELD(spr, float *, 0x420) = f0;
        f1 -= f2;
        {
            register float hi __asm__("$f2") = f1 + f0;
            M2C_FIELD(spr, float *, 0x414) = f1;
            M2C_FIELD(spr, float *, 0x418) = hi;
            M2C_FIELD(spr, float *, 0x410) = f1 - f0;
        }
    }

    {
        register u32 col __asm__("$6") = M2C_FIELD(req, u32 *, 0x18);
        P1_MD_UNPACK_COLOR(col);
    }
    P1_MD_SQC2_VF31(0x350, spr);
    fog = func_002B7320();
    P1_MD_INIT_FOG_SPECULAR(spr + 0x31C, M2C_FIELD(req, u8 *, 0x4C), fog, spr);
    {
        u8 *base = M2C_FIELD(req, u8 **, 4);
        u8 *nrm = base + (M2C_FIELD(omd, s16 *, 0x12) << P1_MD_3078_VTX_SHIFT);
        M2C_FIELD(spr, u8 **, 0x394) = base;
        M2C_FIELD(spr, u8 **, 0x390) = nrm;
        M2C_FIELD(spr, u8 **, 0x400) = nrm + (M2C_FIELD(omd, s16 *, 0x14) << 4);
    }
    func_002D10D8(omd, req, spr);
    P1_MD_3078_SUBFUNC(omd, req, spr);

    env = D_006F2D90;
    M2C_FIELD(spr, unsigned long *, 0x100) = 0x70000005UL;
    M2C_FIELD(spr, unsigned long *, 0x108) = 0UL;
    M2C_FIELD(spr, unsigned long *, 0x110) = 0x4000000000008001UL;
    M2C_FIELD(spr, unsigned long *, 0x118) = 0xEEEEEEEEUL;
    M2C_FIELD(spr, unsigned long *, 0x128) = 6UL;

    prim = omd + M2C_FIELD(omd, s32 *, 4);
    vtx_buf = M2C_FIELD(spr, void **, 0x394);
    nrm_buf = M2C_FIELD(spr, void **, 0x390);
    if (M2C_FIELD(req, s16 *, 8) != 0) {
        M2C_FIELD(spr, u32 *, 0x130) = M2C_FIELD(req, u8 *, 8);
        M2C_FIELD(spr, u32 *, 0x134) = M2C_FIELD(req, u8 *, 9);
    } else {
        M2C_FIELD(spr, u32 *, 0x130) = M2C_FIELD(omd, u8 *, 0x16);
        M2C_FIELD(spr, u32 *, 0x134) = M2C_FIELD(omd, u8 *, 0x17);
    }
    {
        register u_long128 q30 __asm__("$3") = M2C_FIELD(env, u_long128 *, 0x30);
        register unsigned long r5 __asm__("$5") = 5UL;
        register unsigned long r42 __asm__("$4") = 0x42UL;
        register unsigned long r8 __asm__("$6") = 8UL;
        M2C_FIELD(spr, unsigned long *, 0x138) = r42;
        M2C_FIELD(spr, u_long128 *, 0x140) = q30;
        M2C_FIELD(spr, unsigned long *, 0x150) = r5;
        M2C_FIELD(spr, unsigned long *, 0x158) = r8;
    }

    P1_MD_LOAD_CLIP_BOUNDS(D_004F43A0);
next_prim:
    switch (M2C_FIELD(prim, s8 *, 1)) {
    case 0x10:
#ifdef P1_MD_3078_UNPACK_PRIM_COLOR
        {
            register unsigned long reglist __asm__("$4") = 0x0000000412412412UL;
            register unsigned long tag0 __asm__("$2") = 0x903DC00000008001UL;
            register unsigned long tag1 __asm__("$3") = 0x9035C00000008001UL;
            M2C_FIELD(spr, unsigned long *, 0x1F0) = tag0;
            M2C_FIELD(spr, unsigned long *, 0x1E0) = tag1;
            M2C_FIELD(spr, unsigned long *, 0x1E8) = reglist;
            __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): store 0x1E8 before 0x1F8 */
            M2C_FIELD(spr, unsigned long *, 0x1F8) = reglist;
        }
        P1_MD_UNPACK_PRIM_COLOR(prim, spr);
        M2C_FIELD(spr, u32 *, 0x120) = M2C_FIELD(prim, u32 *, 8) + M2C_FIELD(req, u16 *, 0xC);
        M2C_FIELD(spr, u32 *, 0x124) = M2C_FIELD(prim, u32 *, 0xC) + (M2C_FIELD(req, u16 *, 0xE) << 5);
#else
        {
            register unsigned long reglist __asm__("$7") = 0x0000000412412412UL;
            register unsigned long tag0 __asm__("$5") = 0x902DC00000008001UL;
            register unsigned long tag1 __asm__("$6") = 0x9025C00000008001UL;
            M2C_FIELD(spr, u32 *, 0x120) = M2C_FIELD(prim, u32 *, 8) + M2C_FIELD(req, u16 *, 0xC);
            M2C_FIELD(spr, unsigned long *, 0x1F0) = tag0;
            M2C_FIELD(spr, unsigned long *, 0x1E0) = tag1;
            M2C_FIELD(spr, unsigned long *, 0x1E8) = reglist;
            M2C_FIELD(spr, volatile u32 *, 0x124) = M2C_FIELD(prim, u32 *, 0xC) + (M2C_FIELD(req, u16 *, 0xE) << 5);
            M2C_FIELD(spr, volatile unsigned long *, 0x1F8) = reglist;
        }
#endif
        {
            register u32 *uv_tab __asm__("$19") = D_003F3900;
            register s32 uv_u __asm__("$9") = M2C_FIELD(req, s32 *, 0x10);
            register s32 uv_v __asm__("$8") = M2C_FIELD(req, s32 *, 0x14);
            P1_MD_UV_SCROLL_AND_KICK_STATE(spr, uv_tab, uv_u, uv_v);
        }
        {
            register s32 count __asm__("$19") = M2C_FIELD(prim, s16 *, 2);
            register s32 *st __asm__("$8") = D_006F2E60;
            register s32 prev __asm__("$2");
            prim += 0x20;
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
