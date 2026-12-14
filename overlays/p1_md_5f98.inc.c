#include "common.h"
#include "p1_md_vu0.h"

extern void *func_002B3888(s32 size);
extern void func_002B39C0(s32 size);
extern void *func_002B73D8(void *omd, void *req, u8 *spr);
extern s32 func_002B7320(void);
extern void func_002D0AF0(void *dst, void *a1, void *a2);
extern void func_002D0F58(void *omd, void *req, u8 *spr);

extern u8 D_004F43A0[];
extern s32 D_006F2E60[];

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(expr) + (offset)))

u16 P1_MD_5F98_FUNC(void *omdArg, void *reqArg, void *arg2, void *arg3Arg)
{
    /* DEBT(REG): match original register layout across VU0/MMI asm blocks. */
    register u8 *omd __asm__("$16");
    register u8 *arg3 __asm__("$17");
    register u8 *req __asm__("$18");
    register u8 *spr __asm__("$20");
    register void *nrm_buf __asm__("$21");
    register u8 *prim __asm__("$24");
    register void *vtx_buf __asm__("$25");
    s32 fog;

    (void)arg2;
    __asm__("" : "=r"(req), "=r"(arg3), "=r"(omd)
            : "0"(reqArg), "1"(arg3Arg), "2"(omdArg));
    __asm__ volatile(""); /* DEBT(ORDER): place sd ra after move s0, a0 and before sd s5..s3 */

    spr = func_002B3888(0x1800);
    __asm__("" : "+r"(spr)); /* DEBT(CSE): keep spr in $s4 */
    {
        register u32 f __asm__("$2") = M2C_FIELD(omd, u32 *, 0);
        M2C_FIELD(omd, u32 *, 0) = f | 4;
    }
    req = func_002B73D8(omd, req, spr);
    __asm__("" : "+r"(req)); /* DEBT(CSE): keep req in $s2 */
    {
        register u32 col __asm__("$6") = M2C_FIELD(req, u32 *, 0x18);
        P1_MD_UNPACK_COLOR(col);
    }
    P1_MD_SQC2_VF31(0x350, spr);
    fog = func_002B7320();
    P1_MD_INIT_FOG_SPECULAR(req + 0x1C, M2C_FIELD(req, u8 *, 0x4C), fog, spr);

    {
        float f1 = 0.05f;
        float g;
        u8 *base;
        void *a0_dst = spr + 0x2C0;
        void *m1;
        void *m2;
        __asm__("" : "+r"(a0_dst)); /* DEBT(ORDER): compute spr+0x2C0 at start of block */
        M2C_FIELD(spr, volatile float *, 0x414) = M2C_FIELD(arg3, float *, P1_MD_5F98_ARG3_OFF);
        base = M2C_FIELD(req, u8 **, 4);
        g = M2C_FIELD(arg3, float *, P1_MD_5F98_ARG3_OFF + 4);
        __asm__("" : "+f"(g), "+r"(base)); /* DEBT(ORDER): load base and g before swc1 0x428 */
        M2C_FIELD(spr, volatile float *, 0x428) = f1;
        M2C_FIELD(spr, volatile float *, 0x418) = g;
        M2C_FIELD(spr, volatile float *, 0x424) = f1;
        m1 = M2C_FIELD(req, void **, 0x28);
        {
            s32 n12 = M2C_FIELD(omd, s16 *, 0x12);
            __asm__("" : "+r"(m1), "+r"(n12)); /* DEBT(ORDER): load m1 and n12 before sw 0x394 */
            M2C_FIELD(spr, volatile u8 **, 0x394) = base;
            __asm__ volatile("" : "+r"(n12) : : "memory"); /* DEBT(ORDER): sw 0x394 before sll and lw m2 */
            n12 <<= P1_MD_5F98_VTX_SHIFT;
            __asm__("" : "+r"(n12)); /* DEBT(ORDER): sll before lw m2 */
            m2 = M2C_FIELD(req, void **, 0x2C);
            base += n12;
        }
        M2C_FIELD(spr, u8 **, 0x390) = base;
        base += M2C_FIELD(omd, s16 *, 0x14) << 4;
        M2C_FIELD(spr, u8 **, 0x400) = base;
        func_002D0AF0(a0_dst, m1, m2);
    }

#ifdef P1_MD_5F98_HAS_FOG
    P1_MD_TRANSFORM_VERTS_5F98(omd, req, spr);
#else
    P1_MD_TRANSFORM_VERTS_5E50(omd, req, spr);
#endif
    func_002D0F58(omd, req, spr);

    prim = omd + M2C_FIELD(omd, s32 *, 4);
    vtx_buf = M2C_FIELD(spr, void **, 0x394);
    nrm_buf = M2C_FIELD(spr, void **, 0x390);
    P1_MD_LOAD_CLIP_BOUNDS(D_004F43A0);
next_prim:
    switch (M2C_FIELD(prim, s8 *, 1)) {
    case 0x10:
#ifdef P1_MD_5F98_HAS_FOG
        {
            register u32 c128 __asm__("$2") = 0x43000000;
            register unsigned long tag0 __asm__("$4") = 0x903DC00000008001UL;
            register unsigned long reglist __asm__("$5");
            register u32 t8 __asm__("$3");
            register u32 t12 __asm__("$2");
            __asm__("" : "+r"(c128), "+r"(tag0)); /* DEBT(ORDER): build c128 and tag0 before sw 0x2EC */
            M2C_FIELD(spr, volatile u32 *, 0x2EC) = c128;
            __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): sw 0x2EC before building reglist */
            reglist = 0x0000000412412412UL;
            __asm__("" : "+r"(c128) : "r"(reglist)); /* DEBT(ORDER): build reglist before sw 0x2E0..0x2E8 */
            M2C_FIELD(spr, volatile u32 *, 0x2E0) = c128;
            M2C_FIELD(spr, volatile u32 *, 0x2E4) = c128;
            M2C_FIELD(spr, volatile u32 *, 0x2E8) = c128;
            M2C_FIELD(spr, volatile unsigned long *, 0x1F0) = tag0;
            t8 = M2C_FIELD(prim, u32 *, 8);
            __asm__("" : "+r"(t8)); /* DEBT(ORDER): load prim+8 before sd 0x1F8 */
            M2C_FIELD(spr, volatile unsigned long *, 0x1F8) = reglist;
            M2C_FIELD(spr, volatile u32 *, 0x120) = t8;
            t12 = M2C_FIELD(prim, u32 *, 0xC);
            M2C_FIELD(spr, volatile u32 *, 0x124) = t12;
        }
#else
        {
            register u32 t8 __asm__("$4") = M2C_FIELD(prim, u32 *, 8);
            register u32 t12 __asm__("$2");
            M2C_FIELD(spr, volatile unsigned long *, 0x1F0) = 0x902DC00000008001UL;
            M2C_FIELD(spr, volatile u32 *, 0x120) = t8;
            M2C_FIELD(spr, volatile unsigned long *, 0x1F8) = 0x0000000412412412UL;
            t12 = M2C_FIELD(prim, u32 *, 0xC);
            M2C_FIELD(spr, volatile u32 *, 0x124) = t12;
        }
#endif
        P1_MD_KICK_STATE_ZERO_UV(spr);
        {
            register s32 count __asm__("$19") = M2C_FIELD(prim, s16 *, 2);
            register s32 *st __asm__("$8") = D_006F2E60;
            register s32 prev __asm__("$2");
            prim += 0x20;
            prev = st[1];
            st[1] = prev + count;
#ifdef P1_MD_5F98_HAS_FOG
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
    return M2C_FIELD(spr, u16 *, 0x430);
}
