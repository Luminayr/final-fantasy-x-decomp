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

/* INLINE_ASM: Render a batch of lit textured triangles (ptype 0x10) with UV-table lookup, VU0 clip/cull,
 * and double-buffered GIF DMA kick. Evidence: COP2 macro-mode instructions; MMI/128-bit instructions;
 * vnop padding for VU0 pipeline hazards; .set noreorder with hand-filled delay slots; trapping add/addi.
 * Includes "$16", "$17", "$18" in clobbers (written by lw $18, daddu $17, and lq $18/$17/$16). */
#define P1_MD_4818_DRAW_TRIS(prim, count, vtx_buf, nrm_buf, spr, vtx_shift) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "sq $16, 0x3f0(%4)\n\t" \
        "sq $17, 0x3e0(%4)\n\t" \
        "sq $18, 0x3d0(%4)\n\t" \
        "lw $18, 0x300(%4)\n\t" \
        "daddu $17, %2, $0\n\t" \
        "addiu $12, $0, 0x1000\n\t" \
        "lui $10, 0xffff\n\t" \
        "dsrl32 $10, $10, 0\n\t" \
        "dsll32 $11, $10, 0\n\t" \
        "or $11, $11, $10\n\t" \
        "pcpyld $11, $10, $11\n\t" \
        "lbu $2, 0x1f7(%4)\n\t" \
        "srl $2, $2, 4\n\t" \
        "addiu $2, $2, 2\n\t" \
        "sh $2, 0x2c2(%4)\n\t" \
        "sll $2, $2, 4\n\t" \
        "sh $2, 0x2c0(%4)\n\t" \
        "daddu $13, $0, $0\n\t" \
        "lui $2, 0x100\n\t" \
        "lui $3, 0xffff\n\t" \
        "ori $3, $3, 0xffff\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "qmtc2.ni $2, $vf19\n\t" \
        "qmtc2.ni $3, $vf20\n\t" \
        "vitof0.xyzw $vf19, $vf19\n\t" \
        "vitof0.xyzw $vf20, $vf20\n\t" \
        "1:\n\t" \
        "beqz %1, 9f\n\t" \
        "addi $13, $13, 1\n\t" \
        "andi $13, $13, 1\n\t" \
        "lq $2, 0x1f0(%4)\n\t" \
        "sll $3, $13, 11\n\t" \
        "add $15, %4, $3\n\t" \
        "addi $15, $15, 0x820\n\t" \
        "sq $2, -0x10($15)\n\t" \
        "daddu $14, $0, $0\n\t" \
        "2:\n\t" \
        "daddu $8, $0, $0\n\t" \
        "lhu $2, 0x0(%0)\n\t" \
        "lhu $3, 0x2(%0)\n\t" \
        "lhu $4, 0x4(%0)\n\t" \
        "dsll $2, $2, " vtx_shift "\n\t" \
        "dsll $3, $3, " vtx_shift "\n\t" \
        "dsll $4, $4, " vtx_shift "\n\t" \
        "add $2, $2, $17\n\t" \
        "add $3, $3, $17\n\t" \
        "add $4, $4, $17\n\t" \
        "lqc2 $vf15, 0x0($2)\n\t" \
        "lqc2 $vf16, 0x0($3)\n\t" \
        "lqc2 $vf17, 0x0($4)\n\t" \
        "andi $2, $18, 0x10\n\t" \
        "beqz $2, 3f\n\t" \
        "nop\n\t" \
        "vsub.xyzw $vf7, $vf15, $vf16\n\t" \
        "vsub.xyzw $vf8, $vf17, $vf16\n\t" \
        "vopmula.xyz ACC, $vf7, $vf8\n\t" \
        "vopmsub.xyz $vf9, $vf8, $vf7\n\t" \
        "vftoi4.z $vf9, $vf9\n\t" \
        "qmfc2.ni $6, $vf9\n\t" \
        "pextuw $2, $0, $6\n\t" \
        "sll $2, $2, 0\n\t" \
        "blez $2, 5f\n\t" \
        "nop\n\t" \
        "3:\n\t" \
        "daddu $9, $0, $0\n\t" \
        "vsub.xyz $vf1, $vf15, $vf27\n\t" \
        "vsub.xyz $vf2, $vf16, $vf27\n\t" \
        "vsub.xyz $vf3, $vf17, $vf27\n\t" \
        "vnop\n\t" \
        "vmax.xyz $vf5, $vf1, $vf2\n\t" \
        "vmax.xyz $vf5, $vf5, $vf3\n\t" \
        "vmini.xyz $vf6, $vf1, $vf2\n\t" \
        "vmini.xyz $vf6, $vf6, $vf3\n\t" \
        ".word 0x4b9c29ff # vclipw.xyz $vf5, $vf28\n\t" \
        ".word 0x4b9c31ff # vclipw.xyz $vf6, $vf28\n\t" \
        ".word 0x4b9d29ff # vclipw.xyz $vf5, $vf29\n\t" \
        ".word 0x4b9d31ff # vclipw.xyz $vf6, $vf29\n\t" \
        "lui $2, 0x28\n\t" \
        "ori $2, $2, 0x514a\n\t" \
        "addiu $3, $0, 0x810\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        ".word 0x4a5b29ff # vclipw.z $vf5, $vf27\n\t" \
        ".word 0x4a5b31ff # vclipw.z $vf6, $vf27\n\t" \
        "and $4, $4, $2\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "vnop\n\t" \
        "cfc2.ni $4, $vi18\n\t" \
        "and $4, $4, $3\n\t" \
        "bnez $4, 5f\n\t" \
        "nop\n\t" \
        "lhu $2, 0x14(%0)\n\t" \
        "lhu $3, 0x16(%0)\n\t" \
        "lhu $4, 0x18(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, %3\n\t" \
        "add $3, $3, %3\n\t" \
        "add $4, $4, %3\n\t" \
        "lqc2 $vf22, 0x0($2)\n\t" \
        "lqc2 $vf23, 0x0($3)\n\t" \
        "lqc2 $vf24, 0x0($4)\n\t" \
        "lui $2, 0x8080\n\t" \
        "ori $2, $2, 0x8080\n\t" \
        "daddu $3, $2, $0\n\t" \
        "daddu $4, $2, $0\n\t" \
        "pextlb $2, $0, $2\n\t" \
        "pextlb $3, $0, $3\n\t" \
        "pextlb $4, $0, $4\n\t" \
        "pextlh $2, $0, $2\n\t" \
        "pextlh $3, $0, $3\n\t" \
        "pextlh $4, $0, $4\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "vitof0.xyzw $vf1, $vf1\n\t" \
        "vitof0.xyzw $vf2, $vf2\n\t" \
        "vitof0.xyzw $vf3, $vf3\n\t" \
        "lqc2 $vf9, 0x370(%4)\n\t" \
        "lqc2 $vf10, 0x350(%4)\n\t" \
        "vmul.xyz $vf1, $vf1, $vf22\n\t" \
        "vmul.xyz $vf2, $vf2, $vf23\n\t" \
        "vmul.xyz $vf3, $vf3, $vf24\n\t" \
        "vmul.xyzw $vf1, $vf1, $vf10\n\t" \
        "vmul.xyzw $vf2, $vf2, $vf10\n\t" \
        "vmul.xyzw $vf3, $vf3, $vf10\n\t" \
        "vadd.xyzw $vf1, $vf1, $vf9\n\t" \
        "vadd.xyzw $vf2, $vf2, $vf9\n\t" \
        "vadd.xyzw $vf3, $vf3, $vf9\n\t" \
        "vmini.xyzw $vf1, $vf1, $vf20\n\t" \
        "vmini.xyzw $vf2, $vf2, $vf20\n\t" \
        "vmini.xyzw $vf3, $vf3, $vf20\n\t" \
        "vmax.xyzw $vf1, $vf1, $vf19\n\t" \
        "vmax.xyzw $vf2, $vf2, $vf19\n\t" \
        "vmax.xyzw $vf3, $vf3, $vf19\n\t" \
        "vftoi0.xyzw $vf1, $vf1\n\t" \
        "vftoi0.xyzw $vf2, $vf2\n\t" \
        "vftoi0.xyzw $vf3, $vf3\n\t" \
        "sqc2 $vf1, 0x10($15)\n\t" \
        "sqc2 $vf2, 0x40($15)\n\t" \
        "sqc2 $vf3, 0x70($15)\n\t" \
        "lq $6, 0x360(%4)\n\t" \
        "lq $5, 0x400(%4)\n\t" \
        "lhu $2, 0x14(%0)\n\t" \
        "lhu $3, 0x16(%0)\n\t" \
        "lhu $4, 0x18(%0)\n\t" \
        "dsll $2, $2, 4\n\t" \
        "dsll $3, $3, 4\n\t" \
        "dsll $4, $4, 4\n\t" \
        "add $2, $2, $5\n\t" \
        "add $3, $3, $5\n\t" \
        "add $4, $4, $5\n\t" \
        "lq $2, 0x0($2)\n\t" \
        "lq $3, 0x0($3)\n\t" \
        "lq $4, 0x0($4)\n\t" \
        "pcpyld $2, $12, $2\n\t" \
        "pcpyld $3, $12, $3\n\t" \
        "pcpyld $4, $12, $4\n\t" \
        "paddw $2, $2, $6\n\t" \
        "paddw $3, $3, $6\n\t" \
        "paddw $4, $4, $6\n\t" \
        "qmtc2.ni $2, $vf1\n\t" \
        "qmtc2.ni $3, $vf2\n\t" \
        "qmtc2.ni $4, $vf3\n\t" \
        "vitof12.xyz $vf1, $vf1\n\t" \
        "vitof12.xyz $vf2, $vf2\n\t" \
        "vitof12.xyz $vf3, $vf3\n\t" \
        "vmulw.xyz $vf4, $vf1, $vf15w\n\t" \
        "vmulw.xyz $vf5, $vf2, $vf16w\n\t" \
        "vmulw.xyz $vf6, $vf3, $vf17w\n\t" \
        "sqc2 $vf4, 0x0($15)\n\t" \
        "sqc2 $vf5, 0x30($15)\n\t" \
        "sqc2 $vf6, 0x60($15)\n\t" \
        "vftoi4.xyz $vf15, $vf15\n\t" \
        "vftoi4.xyz $vf16, $vf16\n\t" \
        "vftoi4.xyz $vf17, $vf17\n\t" \
        "qmfc2.ni $2, $vf15\n\t" \
        "qmfc2.ni $3, $vf16\n\t" \
        "qmfc2.ni $4, $vf17\n\t" \
        "pand $2, $2, $11\n\t" \
        "pand $3, $3, $11\n\t" \
        "pand $4, $4, $11\n\t" \
        "paddw $5, $0, $0\n\t" \
        "addiu $5, $0, 0x4000\n\t" \
        "prot3w $5, $5\n\t" \
        "paddw $2, $2, $5\n\t" \
        "paddw $3, $3, $5\n\t" \
        "paddw $4, $4, $5\n\t" \
        "sq $2, 0x20($15)\n\t" \
        "sq $3, 0x50($15)\n\t" \
        "sq $4, 0x80($15)\n\t" \
        "addi $15, $15, 0x90\n\t" \
        "addi $14, $14, 1\n\t" \
        "5:\n\t" \
        "addi %1, %1, -1\n\t" \
        "addi $2, $14, -8\n\t" \
        "addi %0, %0, 0x1c\n\t" \
        "bgez $2, 6f\n\t" \
        "addi $3, $3, 1\n\t" \
        "bgtz %1, 2b\n\t" \
        "nop\n\t" \
        "6:\n\t" \
        "lw $2, 0x1e0(%4)\n\t" \
        "add $2, $2, $14\n\t" \
        "sw $2, 0x1e0(%4)\n\t" \
        "beqz $14, 1b\n\t" \
        "sll $4, $13, 11\n\t" \
        "add $4, %4, $4\n\t" \
        "addi $4, $4, 0x800\n\t" \
        "lui $2, 0x1000\n\t" \
        "ori $2, $2, 0xa000\n\t" \
        "7:\n\t" \
        "lw $3, 0x0($2)\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "nop\n\t" \
        "andi $3, $3, 0x100\n\t" \
        "bne $0, $3, 7b\n\t" \
        "lbu $6, 0x17($4)\n\t" \
        "srl $6, $6, 4\n\t" \
        "multu $6, $14\n\t" \
        "sb $14, 0x10($4)\n\t" \
        "sq $0, 0x0($4)\n\t" \
        "addiu $7, $0, 0x70\n\t" \
        "sb $7, 0x3($4)\n\t" \
        "mflo $6\n\t" \
        "addi $6, $6, 1\n\t" \
        "sh $6, 0x0($4)\n\t" \
        "lui $5, 0x8000\n\t" \
        "or $4, $5, $4\n\t" \
        "addiu $5, $0, -1\n\t" \
        "lw $6, 0x30($2)\n\t" \
        "bnel $6, $5, 8f\n\t" \
        "sw $4, 0x30($2)\n\t" \
        "8:\n\t" \
        "lui $4, 0xffff\n\t" \
        "ori $4, $4, 0xfff3\n\t" \
        "sw $0, 0x20($2)\n\t" \
        "and $4, $4, $3\n\t" \
        "ori $4, $4, 0x105\n\t" \
        "sw $4, 0x0($2)\n\t" \
        "b 1b\n\t" \
        "nop\n\t" \
        "9:\n\t" \
        "lq $18, 0x3d0(%4)\n\t" \
        "lq $17, 0x3e0(%4)\n\t" \
        "lq $16, 0x3f0(%4)\n\t" \
        ".set reorder\n\t" \
        : "+r"(prim), "+r"(count) \
        : "r"(vtx_buf), "r"(nrm_buf), "r"(spr) \
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", \
          "$16", "$17", "$18", "memory")

void P1_MD_4818_FUNC(P1MdOmd *omd, P1MdReq *req, P1MdArg2 *arg2, void *arg3, P1MdArg4Tex *arg4)
{
    register s32 count __asm__("$19"); /* DEBT(REG): keep count in $s3 across UV scroll and draw asm */
    P1MdSprTex *spr;
    register void *nrm_buf __asm__("$22"); /* DEBT(REG): keep nrm_buf in $s6 across prim loop */
    P1MdPrim *prim;
    void *vtx_buf;
    s32 fog;
    register s32 prev __asm__("$2"); /* DEBT(REG): match $v0 stat-add allocation */

    (void)arg3;
    __asm__(""); /* DEBT(ORDER): place sd ra after move s0, a0 and before sd s8..s2 */

    spr = func_002B3888(0x1800);
    omd->flags |= 4;
    req = func_002B73D8(omd, req, spr);
    {
        register u32 col __asm__("$6") = req->color; /* DEBT(REG): pass color in $a2 */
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
        func_002D1AB8(omd, req, spr, uv, u0, u1, u2);
    }
    vtx_buf = spr->vtx_buf;
    nrm_buf = spr->nrm_buf;
    prim = (P1MdPrim *)((u8 *)omd + omd->prim_off);
    P1_MD_LOAD_CLIP_BOUNDS(D_004F43A0);
next_prim:
    switch (prim->type) {
    case 0x10:
        {
            unsigned long tag0 = 0x902DC00000008001UL;
            unsigned long reglist = 0x0000000412412412UL;
#ifdef P1_MD_4818_UNPACK_PRIM_COLOR
            register unsigned long tex0 __asm__("$4"); /* DEBT(REG): match tex0 register ($a0) */
#else
            register unsigned long tex0 __asm__("$6"); /* DEBT(REG): match tex0 register ($a2) */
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
            register s32 *r8 __asm__("$8") = (s32 *)D_003F3900; /* DEBT(REG): pass uv_tab in $t0 */
            register s32 uv_v __asm__("$9"); /* DEBT(REG): pass uv_v in $t1 */
            count = req->uv_u;
            uv_v = req->uv_v;
            P1_MD_UV_SCROLL_AND_KICK_STATE(spr, r8, count, uv_v);
            r8 = D_006F2E60;
            count = prim->tri_cnt;
            prev = r8[1];
            r8[1] = prev + count;
        }
        prim++;
        P1_MD_4818_DRAW_TRIS(prim, count, vtx_buf, nrm_buf, spr, P1_MD_4818_VTX_SHIFT);
        goto next_prim;
    default:
        break;
    }
    {
        s32 *st = D_006F2E60;
        s32 n = spr->tri_stat;
        prev = st[4];
        st[4] = prev + n;
    }
    P1_MD_WAIT_DMA_END();
    func_002B39C0(0x1800);
}
