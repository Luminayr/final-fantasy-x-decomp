/* Group 11 effect 09208. State controller at 0x01B0CE38.
 * WIP: the outer dispatch has 30 explicit state values. Call signatures,
 * local variable lifetimes and compiler scheduling still need verification.
 */
#include "common.h"

typedef float f32;
typedef double f64;
typedef struct {
    void *node;
    void *object;
} EffectUpdate;
#define FIELD(base, type, offset) (*(type)((u8 *)(base) + (offset)))

#ifndef NULL
#define NULL ((void *)0)
#endif

extern float func_001ACED8(void);
extern int func_001AF358(void);
extern int func_001B4E18(int);
extern void func_001B5810(int);
extern void *func_001E4F58(int, void *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_01B0C710(void *);
extern void func_01B10380(void *);
extern void func_01B10C40(void *);
extern void func_01B10C60(void *);
extern void func_01B10CE0(void *);
extern void func_01B10CF8(void *);
extern void func_01B10EA0(void *);
extern void func_01B10F30(void *);
extern void func_01B11080(void *);
extern void func_01B11110(void *);
extern void func_01B11220(void *);
extern void func_01B11820(void *);
extern void func_01B11F68(void *);
extern void func_01B11FF0(void *);
extern void func_01B125C0(void *);
extern void func_01B12628(void *);
extern void func_01B138D8(void *);
extern void func_01B13BB0(void *);
extern void func_01B13CC8(void *);
extern void func_01B13D38(void *);
extern int func_01B17790(void *);
extern void func_01B17C60(void *);
extern void func_01B182F8(void *);
extern void func_01B18FB0(void *);
extern void func_01B1CFE0(void *);
extern unsigned char D_01B09560[];
extern unsigned char D_01B08FE0[];
extern unsigned char D_01B08EA0[];
extern unsigned char D_01B08CC0[];
extern unsigned char D_01B070C0[];
extern unsigned char D_01B09230[];
extern unsigned char D_01B00D10[];
extern int D_01B00904;
extern unsigned char D_01B0B9D8[];
extern unsigned char D_01B09140[];
extern unsigned char D_01B09DA0[];
extern unsigned char D_01B00AB0[];
extern unsigned char D_01B00A50[];
extern unsigned char D_01B07240[];
extern float D_01B1E338;
extern unsigned char D_01B09EF0[];
extern unsigned char D_01B07100[];
extern unsigned char D_01B00D30[];
extern unsigned char D_01B00A20[];
extern unsigned char D_01B08C00[];

extern unsigned char D_01B00000[];

void ovl_09208_ce38(EffectUpdate *update)
{
    u8 frame[0xC0] __attribute__((aligned(16)));
    f32 temp_f0;
    f32 temp_f1;
    f32 var_f0;
    f32 var_f1;
    f32 var_f2;
    s32 temp_2;
    s32 temp_2_3;
    s32 temp_2_4;
    s32 temp_2_5;
    s32 var_20;
    s32 var_2;
    s32 var_2_2;
    s32 var_2_3;
    s32 var_3;
    s32 var_3_2;
    s32 var_5;
    u32 var_2_4;
    u32 state;
    u8 *temp_16;
    u8 *temp_23;
    u8 *temp_2_2;
    u8 *temp_30;
    u8 *var_16;
    u8 *var_19;
    u8 *var_3_3;
    u8 temp_4;
    void *object;

    *(void **)&frame[0xB8] = update;
    temp_30 = D_01B09560 + 0x30;
    object = update->object;
    state = FIELD(object, u32 *, 0x18);
    temp_23 = D_01B08FE0 + 0x50;
    switch (state) { /* switch 1 */
    default:         /* switch 1 */
        var_3 = FIELD(object, s32 *, 0x38);
        break;
    case 0x0: /* switch 1 */
    block_69:
        var_3 = FIELD(object, s32 *, 0x38);
        FIELD(object, u32 *, 0x18) = (u32)(state + 1);
        break;
    case 0x1: /* switch 1 */
        var_3 = FIELD(object, s32 *, 0x38);
        break;
    case 0x64: /* switch 1 */
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        *(u32 *)&frame[0x78] = (u32)D_01B00904;
        *(void **)&frame[0x70] = D_01B08EA0;
        *(u8 *)&frame[0x7C] = 0;
        func_01B13D38(&frame[0x70]);
        func_01B0C710(D_01B0B9D8);
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        *(void **)&frame[0x70] = D_01B09140;
        func_01B17790(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B08EA0;
        *(void **)&frame[0x74] = D_01B09230 - 0xD0;
        func_01B13BB0(&frame[0x70]);
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        FIELD(D_01B09140, f32 *, 0x2C) = 1.0f;
        *(void **)&frame[0x70] = D_01B09560;
        func_01B182F8(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B08EA0;
        *(void **)&frame[0x74] = D_01B09560 + 0x20;
        func_01B13CC8(&frame[0x70]);
        *(void **)&frame[0x8C] = D_01B09140;
        *(void **)&frame[0x80] = D_01B09DA0;
        FIELD(&frame[0x80], u8 **, 8) = D_01B00AB0;
        *(void **)&frame[0x90] = D_01B09560;
        FIELD(&frame[0x80], u8 **, 4) = D_01B00D10;
        FIELD(&frame[0x80], u8 **, 0x14) = D_01B00A50;
        func_01B18FB0(&frame[0x80]);
        *(void **)&frame[0x70] = D_01B08EA0;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)0xB8;
        func_01B138D8(&frame[0x70]);
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        *(u32 *)&frame[0x78] = (u32)D_01B00904;
        *(u32 *)&frame[0x7C] = 0;
        *(u8 *)&frame[0x80] = 0;
        *(void **)&frame[0x70] = D_01B07240;
        func_01B10380(&frame[0x70]);
        var_16 = func_001E4F58(0x10, &frame[0xA0]);
        var_3_2 = 0;
        if ((*((s32 *)&frame[0xA0])) > 0) {
            do {
                temp_4 = *var_16;
                if (temp_4 != D_01B00904) {
                    var_5 = 0;
                    if (FIELD(D_01B07240, s32 *, 0x1720) > 0) {
                        var_20 = var_3_2 + 1;
                        var_19 = var_16 + 1;
                        var_3_3 = D_01B07240;
                    loop_38:
                        var_5 += 1;
                        if (temp_4 != FIELD((var_3_3 + (var_5 * 0x290)), s32 *, 0x114)) {
                            var_3_3 = (u8 *)D_01B00000;
                            if (var_5 >= FIELD(D_01B07240, s32 *, 0x1720)) {
                                goto block_42;
                            }
                            goto loop_38;
                        }
                    } else {
                        var_20 = var_3_2 + 1;
                        var_19 = var_16 + 1;
                    block_42:
                        temp_2 = func_001B4E18((s32)temp_4);
                        if (temp_2 != 0x10F8) {
                            var_2 = 0x106A;
                            if (temp_2 >= 0x10F9) {
                                var_2 = 0x10FA;
                            }
                            if (temp_2 != var_2) {
                                func_001B5810((s32)*var_16);
                            }
                        }
                    }
                } else {
                    var_19 = var_16 + 1;
                    var_20 = var_3_2 + 1;
                }
                var_3_2 = var_20;
                var_16 = var_19;
            } while (var_3_2 < (*((s32 *)&frame[0xA0])));
        }
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
    block_52:
        *(void **)&frame[0x70] = D_01B09230;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        func_01B17790(&frame[0x70]);
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        FIELD(D_01B09230, f32 *, 0x20) = -10.0f;
        FIELD(D_01B09230, f32 *, 0x24) = -18.0f;
        FIELD(D_01B09230, f32 *, 0x28) = (f32)D_01B1E338;
        FIELD(D_01B09230, f32 *, 0x2C) = 1.0f;
        *(void **)&frame[0x70] = temp_30;
        func_01B182F8(&frame[0x70]);
        FIELD(temp_30, s32 *, 0x20) = 0;
        var_2_2 = -0x2000;
        if (func_001AF358() == 0x024F000A) {
            var_2_2 = -0x3000;
        }
        FIELD(temp_30, s32 *, 0x24) = var_2_2;
        *(void **)&frame[0x7C] = D_01B09230;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        *(void **)&frame[0x80] = temp_30;
        FIELD(&frame[0x70], u8 **, 0x14) = D_01B00A50;
        FIELD(temp_30, s32 *, 0x28) = 0;
        *(void **)&frame[0x70] = D_01B09EF0;
        *(void **)&frame[0x78] = D_01B09DA0;
        func_01B18FB0(&frame[0x70]);
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        *(void **)&frame[0x78] = D_01B09DA0;
        *(void **)&frame[0x70] = temp_23;
        func_01B17C60(&frame[0x70]);
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        FIELD(temp_23, f32 *, 0x30) = (f32)FIELD(D_01B09230, f32 *, 0x20);
        FIELD(temp_23, f32 *, 0x34) = (f32)FIELD(D_01B09230, f32 *, 0x24);
        FIELD(temp_23, f32 *, 0x38) = (f32)FIELD(D_01B09230, f32 *, 0x28);
        *(void **)&frame[0x78] = D_01B09EF0;
        *(void **)&frame[0x70] = D_01B08FE0;
        func_01B17C60(&frame[0x70]);
        FIELD(D_01B08FE0, f32 *, 0x38) = -40.0f;
        FIELD(D_01B08FE0, f32 *, 0x30) = 0.0f;
        FIELD(D_01B08FE0, f32 *, 0x34) = 0.0f;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        FIELD(&frame[0x70], f32 *, 8) = 600.0f;
        *(void **)&frame[0x70] = D_01B07100;
        func_01B11110(&frame[0x70]);
        *(void **)&frame[0x74] = NULL;
        *(void **)&frame[0x70] = D_01B07100;
        func_01B10CE0(&frame[0x70]);
        *(void **)&frame[0x74] = temp_23;
        *(void **)&frame[0x70] = D_01B07100;
        func_01B10C40(&frame[0x70]);
        *(void **)&frame[0x74] = D_01B08FE0;
        *(void **)&frame[0x70] = D_01B07100;
        func_01B10C60(&frame[0x70]);
        FIELD(object, s32 *, 0x38) = 0;
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        var_3 = FIELD(object, s32 *, 0x38);
        var_2_3 = var_3 < 0x10;
    block_55:
        if (var_2_3 == 0) {
            var_3 = 0;
            FIELD(object, f32 *, 0x1C) = (f32)FIELD(D_01B08FE0, f32 *, 0x38);
            FIELD(object, f32 *, 0x20) = 10.0f;
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
            FIELD(object, f32 *, 0x24) = 10.0f;
            FIELD(object, s32 *, 0x38) = 0;
        }
        break;
    case 0x65: /* switch 1 */
        goto block_52;
    case 0x66: /* switch 1 */
        var_3 = FIELD(object, s32 *, 0x38);
        var_2_3 = var_3 < 0x10;
        goto block_55;
    case 0x67: /* switch 1 */
        var_3 = FIELD(object, s32 *, 0x38);
        FIELD(temp_23, f32 *, 0x34) = (f32)(FIELD(temp_23, f32 *, 0x34) - 1.0f);
        FIELD(D_01B08FE0, f32 *, 0x38) =
            (f32)((FIELD(object, f32 *, 0x1C) - FIELD(object, f32 *, 0x20)) +
                  FIELD(object, f32 *, 0x24));
        FIELD(object, f32 *, 0x24) = (f32)(FIELD(object, f32 *, 0x24) * 0.9f);
        if (var_3 >= 0x14) {
            var_2_4 = 0x68;
        block_61:
            FIELD(object, s32 *, 0x38) = 0;
            FIELD(object, u32 *, 0x18) = var_2_4;
            var_3 = 0;
        }
        break;
    case 0x68: /* switch 1 */
        var_3 = FIELD(object, s32 *, 0x38);
        if (var_3 >= 0xA) {
            var_2_4 = state + 1;
            goto block_61;
        }
        break;
    case 0x69: /* switch 1 */
        *(void **)&frame[0x70] = D_01B08CC0;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D30;
        FIELD(&frame[0x70], u8 **, 8) = D_01B00A20;
        FIELD(&frame[0x70], u8 **, 0xC) = D_01B00AB0;
        func_01B11F68(&frame[0x70]);
        FIELD(D_01B08CC0, f32 *, 0x30) = 128.0f;
        FIELD(D_01B08CC0, f32 *, 0x2C) = 96.0f;
        *(void **)&frame[0x70] = D_01B08CC0;
        FIELD(&frame[0x70], u8 **, 0xC) = (u8 *)0x3D0D3DCB;
        FIELD(D_01B08CC0, f32 *, 0x28) = 128.0f;
        FIELD(D_01B08CC0, f32 *, 0x24) = 128.0f;
        FIELD(D_01B08CC0, f32 *, 0x20) = 128.0f;
        FIELD(D_01B08CC0, f32 *, 0x38) = 128.0f;
        FIELD(D_01B08CC0, f32 *, 0x34) = 128.0f;
        FIELD(D_01B08CC0, s32 *, 0x3C) = 0;
        FIELD(D_01B08CC0, f32 *, 0x60) = 1.0f;
        FIELD(D_01B08CC0, f32 *, 0x64) = 1.0f;
        *(void **)&frame[0x74] = NULL;
        FIELD(&frame[0x70], u8 **, 8) = (u8 *)0x3D0D3DCB;
        func_01B12628(&frame[0x70]);
        FIELD(D_01B09230, f32 *, 0x20) = 0.0f;
        FIELD(D_01B08FE0, f32 *, 0x38) = -10.0f;
        FIELD(temp_23, f32 *, 0x34) = -1.0f;
        FIELD(temp_23, f32 *, 0x38) = -10.0f;
        FIELD(D_01B09230, f32 *, 0x24) = -1.0f;
        FIELD(D_01B09230, f32 *, 0x28) = -10.0f;
        FIELD(temp_23, f32 *, 0x30) = (f32)FIELD(D_01B09230, f32 *, 0x20);
        FIELD(D_01B08FE0, f32 *, 0x30) = (f32)FIELD(D_01B09230, f32 *, 0x20);
        FIELD(D_01B08FE0, f32 *, 0x34) = (f32)FIELD(D_01B09230, f32 *, 0x20);
        FIELD(object, f32 *, 0x1C) = 60.0f;
        FIELD(object, f32 *, 0x20) = 1.0f;
        *(float *)&frame[0x40] = FIELD(D_01B09230, f32 *, 0x20);
        FIELD(temp_30, s32 *, 0x24) = -0x1000;
        FIELD(temp_30, s32 *, 0x28) = 0;
        *(float *)&frame[0x44] = FIELD(object, f32 *, 0x1C);
        *(float *)&frame[0x48] = FIELD(D_01B09230, f32 *, 0x20);
        *(void **)&frame[0x70] = D_01B07100;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        FIELD(temp_30, s32 *, 0x20) = 0;
        func_01B10F30(&frame[0x70]);
    block_109:
        var_3 = FIELD(object, s32 *, 0x38);
    block_110:
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        break;
    case 0x6A: /* switch 1 */
        *(u32 *)&frame[0x40] = 0.0f;
        temp_f0 = func_001ACED8() - 0.99f;
        *(void **)&frame[0x70] = D_01B07100;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        *(u32 *)&frame[0x48] = 0.0f;
        *(float *)&frame[0x44] =
            FIELD(object, f32 *, 0x1C) + (temp_f0 * 10.0f * FIELD(object, f32 *, 0x20));
        func_01B10F30(&frame[0x70]);
        var_3 = FIELD(object, s32 *, 0x38);
        FIELD(object, f32 *, 0x20) = (f32)(FIELD(object, f32 *, 0x20) * 0.98f);
        break;
    case 0x96: /* switch 1 */
        FIELD(object, u32 *, 0x18) = 0x97U;
    block_65:
        FIELD(D_01B09EF0, s8 *, 0x14C) = 1;
        FIELD(temp_23, f32 *, 0x34) = -20.0f;
        FIELD(temp_23, f32 *, 0x38) = 0.0f;
        FIELD(D_01B09230, f32 *, 0x20) = 15.0f;
        FIELD(D_01B09230, f32 *, 0x24) = -1.0f;
        FIELD(D_01B09230, f32 *, 0x28) = 0.0f;
        FIELD(D_01B08FE0, f32 *, 0x38) = -50.0f;
        FIELD(temp_23, f32 *, 0x30) = 0.0f;
        FIELD(D_01B08FE0, f32 *, 0x30) = 0.0f;
        FIELD(D_01B08FE0, f32 *, 0x34) = 0.0f;
        FIELD(object, f32 *, 0x24) = 0.0f;
        *(u32 *)&frame[0x40] = 0.0f;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        FIELD(temp_30, s32 *, 0x24) = -0x800;
        *(float *)&frame[0x44] = FIELD(object, f32 *, 0x24);
        FIELD(temp_30, s32 *, 0x20) = 0;
        FIELD(temp_30, s32 *, 0x28) = 0;
        *(u32 *)&frame[0x48] = 0.0f;
        *(void **)&frame[0x70] = D_01B07100;
        func_01B10F30(&frame[0x70]);
        FIELD(object, u8 **, 0x3C) = NULL;
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
    block_67:
        FIELD(temp_30, s32 *, 0x20) = (s32)(FIELD(temp_30, s32 *, 0x20) - 0x14);
        FIELD(temp_30, s32 *, 0x24) = (s32)(FIELD(temp_30, s32 *, 0x24) + 0x80);
        *(void **)&frame[0x70] = D_01B07100;
        temp_2_2 = FIELD(object, u8 **, 0x3C) - 0x10;
        FIELD(object, u8 **, 0x3C) = temp_2_2;
        FIELD(D_01B08FE0, f32 *, 0x38) = (f32)(FIELD(D_01B08FE0, f32 *, 0x38) - 0.3f);
        *(void **)&frame[0x74] = temp_2_2;
        func_01B10EA0(&frame[0x70]);
        *(u32 *)&frame[0x40] = 0.0f;
        FIELD(&frame[0x70], f32 **, 4) = (float *)&frame[0x40];
        *(void **)&frame[0x70] = D_01B07100;
        *(float *)&frame[0x44] = FIELD(object, f32 *, 0x24);
        *(u32 *)&frame[0x48] = 0.0f;
        func_01B10F30(&frame[0x70]);
    block_112:
        var_3 = FIELD(object, s32 *, 0x38);
        break;
    case 0x97: /* switch 1 */
        goto block_65;
    case 0x98: /* switch 1 */
        goto block_67;
    case 0xA0: /* switch 1 */
        FIELD(object, u32 *, 0x18) = 0xA1U;
        state = 0xA1;
        goto block_69;
    case 0xA1: /* switch 1 */
        goto block_69;
    case 0xB4: /* switch 1 */
        FIELD(object, u32 *, 0x18) = 0xB5U;
    block_80:
        temp_f1 = FIELD(object, f32 *, 0x1C) + 1.5f;
        var_3 = FIELD(object, s32 *, 0x38);
        FIELD(object, f32 *, 0x1C) = temp_f1;
        FIELD(object, f32 *, 0x20) = (f32)(FIELD(object, f32 *, 0x20) - 1.0f);
        *(float *)&frame[0x40] = temp_f1;
        *(u32 *)&frame[0x48] = 0.0f;
        *(float *)&frame[0x44] = FIELD(object, f32 *, 0x20);
        FIELD(object, u8 **, 0x3C) = (u8 *)(FIELD(object, u8 **, 0x3C) - 0x10);
        FIELD(temp_23, f32 *, 0x34) = (f32)(FIELD(temp_23, f32 *, 0x34) - FIELD(object, f32 *, 0x28));
        FIELD(temp_23, f32 *, 0x38) = (f32)(FIELD(temp_23, f32 *, 0x38) - FIELD(object, f32 *, 0x2C));
        FIELD(D_01B09230, f32 *, 0x28) =
            (f32)(FIELD(D_01B09230, f32 *, 0x28) - FIELD(object, f32 *, 0x2C));
        break;
    case 0xB5: /* switch 1 */
        goto block_80;
    case 0xC8: /* switch 1 */
        FIELD(temp_23, f32 *, 0x34) = -25.0f;
        FIELD(temp_23, f32 *, 0x38) = 0.0f;
        FIELD(D_01B09230, f32 *, 0x24) = -4.0f;
        FIELD(D_01B09230, f32 *, 0x28) = 0.0f;
        FIELD(D_01B08FE0, f32 *, 0x30) = 10.0f;
        FIELD(D_01B08FE0, f32 *, 0x34) = -10.0f;
        FIELD(temp_30, s32 *, 0x28) = 0;
        FIELD(temp_30, s32 *, 0x20) = 0;
        FIELD(temp_30, s32 *, 0x24) = 0;
        FIELD(temp_23, f32 *, 0x30) = 0.0f;
        FIELD(object, u8 **, 0x3C) = (u8 *)0x3E8;
        FIELD(D_01B09230, f32 *, 0x20) = 0.0f;
        FIELD(object, f32 *, 0x1C) = 200.0f;
        FIELD(object, f32 *, 0x20) = 80.0f;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        *(u32 *)&frame[0x40] = 0.0f;
        *(float *)&frame[0x44] = 100.0f;
        *(u32 *)&frame[0x48] = 0.0f;
        *(void **)&frame[0x70] = D_01B07100;
        func_01B10F30(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B07100;
        *(void **)&frame[0x74] = FIELD(object, u8 **, 0x3C);
        func_01B10EA0(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B07100;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)0x44448000;
        *(u32 *)&frame[0x78] = 0;
        *(u32 *)&frame[0x7C] = 0;
        func_01B11080(&frame[0x70]);
        temp_2_3 = func_001AF358();
        if (temp_2_3 != 0x024B0005) {
            if (temp_2_3 != 0x024F000A) {
                FIELD(D_01B08FE0, f32 *, 0x38) = 100.0f;
                FIELD(object, f32 *, 0x2C) = 0.8f;
                FIELD(object, f32 *, 0x28) = 0.0f;
            } else {
                FIELD(D_01B08FE0, f32 *, 0x38) = 70.0f;
                FIELD(object, f32 *, 0x28) = 0.15f;
                FIELD(object, f32 *, 0x2C) = 0.4f;
            }
        } else {
            FIELD(D_01B08FE0, f32 *, 0x38) = 100.0f;
            FIELD(object, f32 *, 0x28) = 0.15f;
            FIELD(object, f32 *, 0x2C) = 0.5f;
        }
        var_3 = 0;
        FIELD(object, s32 *, 0x38) = 0;
        goto block_110;
    case 0xC9: /* switch 1 */
        var_3 = FIELD(object, s32 *, 0x38);
        FIELD(temp_23, f32 *, 0x34) = (f32)(FIELD(temp_23, f32 *, 0x34) - FIELD(object, f32 *, 0x28));
        FIELD(temp_23, f32 *, 0x38) = (f32)(FIELD(temp_23, f32 *, 0x38) - FIELD(object, f32 *, 0x2C));
        FIELD(D_01B08FE0, f32 *, 0x38) =
            (f32)(FIELD(D_01B08FE0, f32 *, 0x38) - FIELD(object, f32 *, 0x2C));
        break;
    case 0xCA: /* switch 1 */
        goto block_112;
    case 0x190: /* switch 1 */
        FIELD(temp_30, s32 *, 0x20) = -0x3000;
        FIELD(temp_30, s32 *, 0x24) = 0x1000;
        FIELD(temp_30, s32 *, 0x28) = 0;
        temp_2_4 = func_001AF358();
        if (temp_2_4 != 0x024B0005) {
            if (temp_2_4 == 0x024F000A) {
                goto block_87;
            }
            FIELD(D_01B08FE0, f32 *, 0x38) = -80.0f;
            FIELD(D_01B09230, f32 *, 0x24) = -14.0f;
            FIELD(D_01B09230, f32 *, 0x28) = 0.0f;
            FIELD(D_01B09230, f32 *, 0x20) = 0.0f;
            FIELD(D_01B08FE0, f32 *, 0x30) = 0.0f;
            FIELD(D_01B08FE0, f32 *, 0x34) = 0.0f;
            FIELD(&frame[0x70], u8 **, 4) = (u8 *)0x44448000;
            *(void **)&frame[0x70] = D_01B07100;
            *(u32 *)&frame[0x78] = 0;
            *(u32 *)&frame[0x7C] = 0;
            func_01B11080(&frame[0x70]);
        } else {
        block_87:
            FIELD(D_01B08FE0, f32 *, 0x38) = -40.0f;
            FIELD(D_01B09230, f32 *, 0x24) = -14.0f;
            FIELD(D_01B09230, f32 *, 0x28) = 0.0f;
            FIELD(D_01B09230, f32 *, 0x20) = 0.0f;
            FIELD(D_01B08FE0, f32 *, 0x30) = 0.0f;
            FIELD(D_01B08FE0, f32 *, 0x34) = 0.0f;
            FIELD(&frame[0x70], u8 **, 4) = (u8 *)0x43C80000;
            *(void **)&frame[0x70] = D_01B07100;
            *(u32 *)&frame[0x78] = 0;
            *(u32 *)&frame[0x7C] = 0;
            func_01B11080(&frame[0x70]);
        }
        *(u32 *)&frame[0x40] = 0.0f;
        FIELD(&frame[0x70], f32 **, 4) = (float *)&frame[0x40];
        *(u32 *)&frame[0x44] = 0.0f;
        *(u32 *)&frame[0x48] = 0.0f;
        *(void **)&frame[0x70] = D_01B07100;
        func_01B10F30(&frame[0x70]);
        *(void **)&frame[0x74] = NULL;
        *(void **)&frame[0x70] = D_01B07100;
        func_01B10EA0(&frame[0x70]);
        *(void **)&frame[0x74] = D_01B070C0;
        *(void **)&frame[0x70] = D_01B07100;
        func_01B10C40(&frame[0x70]);
        goto block_109;
    case 0x191: /* switch 1 */
        *(void **)&frame[0x70] = D_01B07100;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)0x3F666666;
        func_01B10CF8(&frame[0x70]);
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
    block_91:
        FIELD(D_01B070C0, f32 *, 0x34) = (f32)(FIELD(D_01B070C0, f32 *, 0x34) + 13.0f);
        if (FIELD(D_01B070C0, s32 *, 0x38) & 1) {
            FIELD(temp_23, u8 **, 0x40) = D_01B00AB0;
            func_002DD0B0(temp_23 + 0x30, D_01B070C0 + 0x20);
            *(void **)&frame[0x74] = temp_23;
            *(void **)&frame[0x70] = D_01B07100;
            func_01B10C40(&frame[0x70]);
            goto block_109;
        }
        goto block_112;
    case 0x192: /* switch 1 */
        goto block_91;
    case 0x193: /* switch 1 */
        goto block_112;
    case 0x19A: /* switch 1 */
        FIELD(D_01B09EF0, s8 *, 0x14C) = 0;
        FIELD(temp_23, u8 **, 0x40) = D_01B00AB0;
        func_002DD0B0(D_01B08FE0 + 0x80, D_01B070C0 + 0x20);
        FIELD(D_01B08FE0, f32 *, 0x38) = -40.0f;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        FIELD(D_01B09230, f32 *, 0x24) = -14.0f;
        FIELD(D_01B09230, f32 *, 0x28) = 0.0f;
        FIELD(D_01B09230, f32 *, 0x20) = 0.0f;
        FIELD(temp_30, s32 *, 0x20) = -0x3000;
        FIELD(temp_30, s32 *, 0x24) = 0x1000;
        FIELD(temp_30, s32 *, 0x28) = 0;
        FIELD(D_01B08FE0, f32 *, 0x30) = 0.0f;
        FIELD(D_01B08FE0, f32 *, 0x34) = 0.0f;
        *(u32 *)&frame[0x40] = 0.0f;
        *(u32 *)&frame[0x44] = 0.0f;
        *(u32 *)&frame[0x48] = 0.0f;
        *(void **)&frame[0x70] = D_01B07100;
        func_01B10F30(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B07100;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)0x44448000;
        *(u32 *)&frame[0x78] = 0;
        *(u32 *)&frame[0x7C] = 0;
        func_01B11080(&frame[0x70]);
        *(void **)&frame[0x74] = NULL;
        *(void **)&frame[0x70] = D_01B07100;
        func_01B10EA0(&frame[0x70]);
        goto block_109;
    case 0x19B: /* switch 1 */
        FIELD(object, s32 *, 0x38) = 0;
        FIELD(object, u32 *, 0x18) = 0x19CU;
    block_83:
        var_3 = FIELD(object, s32 *, 0x38);
        FIELD(D_01B08FE0, f32 *, 0x38) = (f32)(FIELD(D_01B08FE0, f32 *, 0x38) - 1.0f);
        if (var_3 >= 0x28) {
            goto block_110;
        }
        break;
    case 0x19C: /* switch 1 */
        goto block_83;
    case 0x19D: /* switch 1 */
        goto block_112;
    case 0x2BC: /* switch 1 */
        *(void **)&frame[0x74] = NULL;
        *(void **)&frame[0x70] = D_01B07100;
        temp_16 = D_01B08FE0 + 0x80;
        func_01B10CF8(&frame[0x70]);
        func_002DD0B0(temp_16, D_01B08C00 + 0x20);
        *(void **)&frame[0x70] = D_01B08EA0;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        func_01B13BB0(&frame[0x70]);
        FIELD(temp_23, f32 *, 0x34) = (f32)((*((f32 *)&frame[0x44])) - 20.0f);
        func_002DCF48(frame, D_01B09EF0 - 0xB0);
        func_002DCE08(D_01B09230 + 0x20, frame, temp_16);
        FIELD(temp_30, s32 *, 0x28) = 0;
        FIELD(D_01B08FE0, u8 **, 0x40) = D_01B09DA0;
        FIELD(temp_23, f32 *, 0x38) = -400.0f;
        FIELD(temp_23, u8 **, 0x40) = D_01B09DA0;
        FIELD(temp_23, f32 *, 0x30) = 50.0f;
        FIELD(temp_23, f32 *, 0x34) = 0.0f;
        FIELD(temp_30, s32 *, 0x20) = 0;
        FIELD(temp_30, s32 *, 0x24) = 0;
        temp_2_5 = func_001AF358();
        switch (temp_2_5) { /* switch 2; irregular */
        case 0x24F000A:     /* switch 2 */
            FIELD(D_01B08FE0, f32 *, 0x38) = 50.0f;
            FIELD(D_01B08FE0, f32 *, 0x30) = -20.0f;
            FIELD(D_01B08FE0, f32 *, 0x34) = -50.0f;
            break;
        case 0x2370000: /* switch 2 */
            var_f0 = -20.0f;
            var_f2 = -100.0f;
            var_f1 = 200.0f;
        block_105:
            FIELD(D_01B08FE0, f32 *, 0x30) = var_f0;
            FIELD(D_01B08FE0, f32 *, 0x38) = var_f1;
            FIELD(D_01B08FE0, f32 *, 0x34) = var_f2;
            break;
        case 0x2380000: /* switch 2 */
            var_f0 = -200.0f;
            var_f2 = -100.0f;
            var_f1 = 200.0f;
            goto block_105;
        default: /* switch 2 */
            var_f0 = -20.0f;
            var_f2 = -50.0f;
            var_f1 = 100.0f;
            goto block_105;
        }
        if (func_001AF358() == 0x02380000) {
            *(void **)&frame[0x70] = D_01B07100;
            FIELD(&frame[0x70], u8 **, 4) = (u8 *)0x800;
            func_01B10EA0(&frame[0x70]);
        } else {
            *(void **)&frame[0x70] = D_01B07100;
            FIELD(&frame[0x70], u8 **, 4) = (u8 *)0x200;
            func_01B10EA0(&frame[0x70]);
        }
        goto block_109;
    case 0x2BD: /* switch 1 */
        goto block_112;
    case 0x2710: /* switch 1 */
        *(void **)&frame[0xA4] = D_01B08CC0;
        func_01B125C0(&frame[0xA4]);
        *(void **)&frame[0xA8] = D_01B08CC0;
        func_01B11FF0(&frame[0xA8]);
        *(void **)&frame[0xAC] = D_01B07100;
        func_01B11820(&frame[0xAC]);
        *(void **)&frame[0xB0] = D_01B07100;
        func_01B11220(&frame[0xB0]);
        *(u32 *)&frame[0xB4] = *(*((s32 **)&frame[0xB8]));
        func_01B1CFE0(&frame[0xB4]);
        goto block_112;
    }
    FIELD(object, s32 *, 0x38) = (s32)(var_3 + 1);
    FIELD(object, s32 *, 0x34) = (s32)(FIELD(object, s32 *, 0x34) + 1);
}