#ifndef FFX_OPUS_COMMANDS_H
#define FFX_OPUS_COMMANDS_H

#include "ffx/types.h"

/* D_00373118, indexed by the low byte of the opcode. Shared entries
 * are declared once. The dispatcher supplies the current instruction
 * and resumes at the halfword address returned by the handler. */
OpusCommand opu_end; /* 00 */
OpusCommand func_0029A3D8; /* 01 */
OpusCommand func_0029B9B0; /* 02 */
OpusCommand func_0029C338; /* 03 */
OpusCommand func_0029C360; /* 04 */
OpusCommand func_0029DC40; /* 05 */
OpusCommand func_00295400; /* 09 */
OpusCommand func_0029E360; /* 0A, 0B, 0C, 0D, 0E, 0F */
OpusCommand func_0029E6F0; /* 12, 13, 14, 15, 16, 17 */
OpusCommand func_002A5750; /* 1A */
OpusCommand func_00295390; /* 1D */
OpusCommand func_0029C3D0; /* 1E */
OpusCommand func_0029C550; /* 1F */
OpusCommand opu_mem; /* 21 */
OpusCommand opu_damage; /* 22 */
OpusCommand func_002A1680; /* 23 */
OpusCommand ope_anm; /* 24, 25 */
OpusCommand opu_task; /* 26 */
OpusCommand opu_tc_load; /* 27 */
OpusCommand opu_clut_load; /* 28 */
OpusCommand opu_texture_load; /* 29 */
OpusCommand func_002A0C58; /* 2A */
OpusCommand func_002A8D08; /* 2B */
OpusCommand func_0029DED8; /* 2E */
OpusCommand func_0029DD98; /* 2F */
OpusCommand opu_unit; /* 32 */
OpusCommand func_0029C378; /* 33 */
OpusCommand func_0029D580; /* 35 */
OpusCommand func_0029F2B8; /* 36 */
OpusCommand func_0029E8F0; /* 37 */
OpusCommand func_002A2220; /* 38 */
OpusCommand func_0029CBD0; /* 39 */
OpusCommand func_0029D478; /* 3A */
OpusCommand func_002A4AA0; /* 3C */
OpusCommand func_0029D3A8; /* 3D */
OpusCommand func_0029E030; /* 3E */
OpusCommand opu_motion; /* 3F */
OpusCommand func_002A1C90; /* 40 */
OpusCommand func_002A5658; /* 41 */
OpusCommand ope_draw; /* 44 */
OpusCommand opu_v_en_move; /* 48 */
OpusCommand ope_anm_sippo; /* 4A */
OpusCommand func_002A1698; /* 4D */
OpusCommand opu_mimic; /* 4E */
OpusCommand func_0029D5E0; /* 4F */
OpusCommand func_002A1658; /* 51 */
OpusCommand opu_et_etc; /* 52 */
OpusCommand opu_mfifo; /* 53 */
OpusCommand opu_mdmap; /* 54 */
OpusCommand opu_et_eff; /* 55 */
OpusCommand opu_damage_motion; /* 56 */
OpusCommand func_0029C3C8; /* 57 */
OpusCommand func_002A0FF0; /* 5A */
OpusCommand func_0029D838; /* 5C */
OpusCommand opu_unit_en; /* 5D */
OpusCommand opu_v_en; /* 5F */
OpusCommand opu_v_get; /* 61 */
OpusCommand opu_length; /* 63 */
OpusCommand opu_en_lock; /* 64 */
OpusCommand func_002A4540; /* 67 */
OpusCommand func_002A4380; /* 68 */
OpusCommand func_002A1538; /* 6B */
OpusCommand opu_vibration; /* 6C */
OpusCommand func_002A9470; /* 6D */
OpusCommand func_0029FAC0; /* 6E */
OpusCommand func_002A4B40; /* 6F */
OpusCommand opu_level; /* 70 */
OpusCommand opu_v_2d; /* 71 */
OpusCommand opu_r_en; /* 72 */
OpusCommand opu_s_div; /* 73 */
OpusCommand opu_unit_max; /* 7D */
OpusCommand opu_et_no; /* 7E */
OpusCommand opu_et_end; /* 7F */
OpusCommand opu_unit_etc; /* 80 */
OpusCommand opu_v_scale; /* 81 */
OpusCommand opu_mdc_break; /* 82 */
OpusCommand opu_unit_ex; /* 83 */
OpusCommand opu_encount; /* 84 */
OpusCommand func_002A81D0; /* 85 */
OpusCommand opu_spl; /* 86 */
OpusCommand func_0029CF78; /* 88 */
OpusCommand opu_mdc; /* 89 */
OpusCommand func_002A4680; /* 8A */
OpusCommand opu_v_etc; /* 8C */
OpusCommand func_0029FD20; /* 8E */
OpusCommand func_002A1A60; /* 8F */
OpusCommand opu_rgba_map; /* 90 */
OpusCommand func_0029F208; /* 92 */
OpusCommand func_002A3600; /* 96 */
OpusCommand opu_en_on; /* 97 */
OpusCommand opu_v_en_bone; /* 98, 99 */
OpusCommand func_00295560; /* 9C */
OpusCommand opu_jump_etc; /* A1 */
OpusCommand opu_jump_etc2; /* A2 */
OpusCommand func_00295890; /* A4 */
OpusCommand opu_ffxlight; /* A8 */
OpusCommand opu_gw; /* A9, AD */
OpusCommand func_002A6878; /* AA */
OpusCommand func_002A3678; /* AB */
OpusCommand func_002A0010; /* AC */
OpusCommand opu_gw_etc; /* AF */
OpusCommand func_00295418; /* B0 */
OpusCommand opu_ffx; /* C0 */
OpusCommand func_0029D8B8; /* C9 */
OpusCommand func_0029F5F8; /* CA */
OpusCommand func_0029FF10; /* D2 */
OpusCommand func_002A6758; /* D3 */
OpusCommand opu_bind2; /* D4 */
OpusCommand opu_et_ovl; /* D5 */
OpusCommand func_0029E598; /* D6, D7, D8, D9, DA, DB */
OpusCommand opu_part_init; /* DC */
OpusCommand opu_part_run; /* DD */
OpusCommand opu_part_kill; /* DE */
OpusCommand opu_file; /* DF */
OpusCommand opu_v_256; /* E0 */
/* Original empty stub at 0xE1 leaves the return register untouched. */
void opu_vran_256(void);
OpusCommand func_0029D4D8; /* F2 */
OpusCommand opu_dvd; /* FE */
OpusCommand opu_world; /* FF */

/* jtbl_00373518. Motion updates normally pass the PC through unchanged.
 * The interpreter ignores the result, including for the void spline update. */
OpusCommand func_002B0FC0; /* 0 */
OpusCommand func_002B0FE8; /* 3 */
OpusCommand opf_sph; /* 4 */
OpusCommand func_002B10B0; /* 5 */
OpusCommand func_002B1500; /* 6 */
OpusCommand func_002B1170; /* 7 */
OpusCommand func_002B12D8; /* 8 */
OpusCommand func_002B1390; /* 9 */
void opf_spl_gw(ScriptThread *th, u16 *pc); /* 10 */
OpusCommand func_002B15B0; /* 11 */

/* D_003736C0, indexed by the resident draw selector. */
OpusDraw opp_anm; /* 1 */
OpusDraw func_002AFDC0; /* 2 */
OpusDraw func_002AD890; /* 4 */
OpusDraw opp_weapon_shadow; /* 5 */
OpusDraw opp_gline; /* 6 */
OpusDraw func_002AEDC0; /* 7 */
OpusDraw func_002AF1D0; /* 8 */
OpusDraw opp_anmm; /* 9 */
OpusDraw func_002ACD20; /* 10 */
OpusDraw opp_et_ovl; /* 11 */
OpusDraw opp_dtt; /* 12 */
OpusDraw func_002B06B0; /* 13 */
OpusDraw opp_mdc_parallel4; /* 14 */
OpusDraw opp_mdc_point4; /* 15 */
OpusDraw opp_md_point4; /* 16 */
OpusDraw opp_anm_yodare; /* 17 */
OpusDraw opp_mimic; /* 18 */

#endif
