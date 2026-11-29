/* Group 11 effect 09614. State controller at 0x01B0D248.
 * WIP: the outer dispatch has 39 explicit state values. Call signatures,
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

extern void func_00110A88(int, int);
extern void func_0014D3F0(int, int, void *);
extern int func_001CE050(int, int);
extern int func_001CE1A8(int);
extern void func_00298F38(int);
extern void *func_002B49A0(int, int, int);
extern int func_002D0570(int);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_002DD0C0(void *, void *);
extern void func_01B0F038(void *);
extern void func_01B0F0A0(void *);
extern void func_01B0F188(void *);
extern void func_01B0F720(void *);
extern void func_01B111B8(void *);
extern void func_01B111D8(void *);
extern void func_01B11260(void *);
extern void func_01B11830(void *);
extern void func_01B11898(void *);
extern void func_01B11920(void *);
extern void func_01B11B28(void *);
extern void func_01B11B78(void *);
extern void func_01B126C0(void *);
extern void func_01B12730(void *);
extern void func_01B12768(void *);
extern void func_01B127D8(void *);
extern void func_01B12810(void *);
extern void func_01B128B8(void *);
extern void func_01B12AB0(void *);
extern void func_01B12AE8(void *);
extern void func_01B12B58(void *);
extern void func_01B12C00(void *);
extern void func_01B12CA8(void *);
extern void func_01B12D88(void *);
extern void func_01B12E30(void *);
extern void func_01B12FB8(void *);
extern void func_01B13058(void *);
extern void func_01B13160(void *);
extern void func_01B15D58(void *);
extern void func_01B15E88(void *);
extern void func_01B15F68(void *);
extern void func_01B16A10(void *);
extern void func_01B16EE0(void *);
extern void func_01B17578(void *);
extern void func_01B18230(void *);
extern void func_01B182B8(void *);
extern void func_01B19AE8(void *);
extern void func_01B1A960(void *);
extern void func_01B1A998(void *);
extern void func_01B1B128(void *);
extern void func_01B1B160(void *);
extern void func_01B1B208(void *);
extern void func_01B1B258(void *);
extern void func_01B1B360(void *);
extern void func_01B1C260(void *);
extern unsigned char D_01B062D0[];
extern unsigned char D_01B044F0[];
extern unsigned char D_01B04CD0[];
extern unsigned char D_01B04A30[];
extern unsigned char D_01B04F70[];
extern int D_01B00960;
extern unsigned char D_01B00F70[];
extern unsigned char D_01B04C80[];
extern unsigned char D_01B05600[];
extern unsigned char D_01B00D30[];
extern unsigned char D_01B00CA0[];
extern unsigned char D_01B0AB50[];
extern unsigned char D_01B04970[];
extern unsigned char D_01B00FB0[];
extern unsigned char D_01B051B0[];
extern unsigned char D_01B05750[];
extern int D_01B00B84;
extern unsigned char D_01B04B90[];
extern unsigned char D_01B061D0[];
extern unsigned char D_01B04AF0[];
extern unsigned char D_01B00CC0[];
extern unsigned char D_01B05210[];
extern unsigned char D_01B05120[];
extern int D_01B1D5EC;
extern unsigned char D_01B1D5C0[];
extern unsigned char D_01B04E20[];
extern int D_01B0ACC0;
extern unsigned char D_01B05360[];
extern unsigned char D_01B0AB88[];
extern unsigned char D_01B04DC0[];
extern unsigned char D_01B042B0[];
extern unsigned char D_01B04810[];
extern unsigned char D_01B00D00[];
extern unsigned char D_01B00CD0[];
extern unsigned char D_01B04EE0[];
extern unsigned char D_01B05150[];
extern unsigned char D_01B058A0[];
extern unsigned char D_01B064D0[];
extern unsigned char D_01B009C0[];
extern unsigned char D_01B00F6C;
extern unsigned char D_01B069D0[];
extern unsigned char D_01B0ABC0[];
extern unsigned char D_01B06AD0[];
extern unsigned char D_01B0ABF8[];
extern unsigned char D_01B00B90;
extern unsigned char D_01B068D0[];
extern unsigned char D_01B065D0[];
extern unsigned char D_01B04F40[];
extern unsigned char D_01B00B78[];
extern unsigned char D_01B066D0[];
extern unsigned char D_01B05C90[];
extern unsigned char D_01B0AC68[];
extern unsigned char D_01B04DF0[];
extern unsigned char D_01B0AC30[];

extern unsigned char D_01B00000[];

void ovl_09614_d248(EffectUpdate *update)
{
    u8 frame[0xF0] __attribute__((aligned(16)));
    f32 temp_f1;
    s32 var_23;
    s32 var_3;
    s32 var_4;
    u32 state;
    u32 var_2;
    u32 var_2_2;
    u32 var_2_3;
    u8 *temp_17;
    u8 *temp_18;
    u8 *temp_19;
    u8 *temp_20;
    u8 *temp_23;
    u8 *temp_23_2;
    u8 *var_17;
    u8 *var_18;
    u8 *var_19;
    u8 *var_21;
    u8 *var_22;
    u8 *var_2_4;
    void *object;

    *(void **)&frame[0xDC] = update;
    object = update->object;
loop_1:
    state = FIELD(object, u32 *, 0x18);
    switch (state) {
    default:
        var_4 = FIELD(object, s32 *, 0x2C);
        break;
    case 0x0:
        func_0014D3F0(7, 0, func_002B49A0(D_01B00960, 5, 0));
        FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
        *(void **)&frame[0x68] = D_01B05600;
        *(void **)&frame[0x60] = D_01B04C80;
        func_01B16EE0(&frame[0x60]);
        FIELD(D_01B04C80, f32 *, 0x38) = 70.0f;
        FIELD(D_01B04C80, f32 *, 0x34) = -50.0f;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00F70;
        FIELD(&frame[0x70], u8 **, 8) = D_01B00D30;
        FIELD(&frame[0x70], u8 **, 0xC) = D_01B00CA0;
        *(u32 *)&frame[0x80] = (u32)D_01B00960;
        FIELD(D_01B04C80, s32 *, 0x30) = 0;
        *(void **)&frame[0x70] = D_01B0AB50;
        *(void **)&frame[0x84] = NULL;
        func_01B1A998(&frame[0x70]);
        *(void **)&frame[0x60] = D_01B0AB50;
        *(void **)&frame[0x64] = NULL;
        FIELD(D_01B0AB50, s32 *, 0x2C) = (s32)(FIELD(D_01B0AB50, s32 *, 0x2C) | 6);
        func_01B1A960(&frame[0x60]);
        *(void **)&frame[0x60] = D_01B04970;
        FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
        func_01B15D58(&frame[0x60]);
        FIELD(object, u32 *, 0x18) = 0xAU;
    block_45:
        FIELD(D_01B04970, f32 *, 0x30) = 0.5f;
        FIELD(D_01B04970, f32 *, 0x6C) = 0.5f;
        FIELD(D_01B04970, f32 *, 0x68) = 0.5f;
        FIELD(D_01B04970, f32 *, 0x64) = 0.5f;
        FIELD(D_01B04970, f32 *, 0x60) = 0.5f;
        FIELD(D_01B04970, f32 *, 0x38) = 0.5f;
        FIELD(D_01B04970, f32 *, 0x34) = 0.5f;
        *(void **)&frame[0x60] = D_01B04970;
        FIELD(&frame[0x60], f32 *, 8) = 0.02f;
        *(void **)&frame[0x64] = NULL;
        func_01B15E88(&frame[0x60]);
    block_111:
        var_4 = FIELD(object, s32 *, 0x2C);
    block_112:
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        break;
    case 0xA:
        goto block_45;
    case 0xB:
        var_2 = 0xC;
    block_74:
        FIELD(object, s32 *, 0x2C) = 0;
        FIELD(object, u32 *, 0x18) = var_2;
        var_4 = 0;
        break;
    case 0xC:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0xA) {
            *(void **)&frame[0x70] = D_01B04F70;
            FIELD(&frame[0x70], u8 **, 4) = D_01B00F70;
            temp_23 = D_01B04F70 + 0x30;
            func_01B16A10(&frame[0x70]);
            temp_20 = D_01B04F70 - 0x1B0;
            FIELD(D_01B04F70, s32 *, 0x20) = (s32)FIELD(D_01B04C80, s32 *, 0x30);
            temp_17 = D_01B04F70 - 0x180;
            FIELD(D_01B04F70, f32 *, 0x2C) = 1.0f;
            FIELD(D_01B04F70, f32 *, 0x24) = (f32)(FIELD(D_01B04C80, f32 *, 0x34) + 5.0f);
            FIELD(D_01B04F70, f32 *, 0x28) = (f32)(FIELD(D_01B04C80, f32 *, 0x38) + 45.0f);
            *(void **)&frame[0x70] = D_01B051B0;
            FIELD(&frame[0x70], u8 **, 4) = D_01B00F70;
            func_01B17578(&frame[0x70]);
            FIELD(D_01B051B0, s32 *, 0x24) = 0;
            FIELD(D_01B051B0, s32 *, 0x20) = -0x1800;
            FIELD(D_01B051B0, s32 *, 0x28) = 0;
            *(void **)&frame[0x70] = temp_23;
            FIELD(&frame[0x70], u8 **, 4) = D_01B00F70;
            func_01B16A10(&frame[0x70]);
            *(void **)&frame[0x80] = D_01B051B0;
            *(void **)&frame[0x84] = temp_23;
            *(void **)&frame[0x70] = D_01B05750;
            FIELD(&frame[0x70], u8 **, 4) = D_01B00F70;
            *(void **)&frame[0x7C] = D_01B04F70;
            *(void **)&frame[0x78] = D_01B05600;
            func_01B18230(&frame[0x70]);
            FIELD(&frame[0x70], u8 **, 4) = D_01B00F70;
            *(void **)&frame[0x70] = D_01B04B90;
            *(u32 *)&frame[0x78] = (u32)D_01B00B84;
            *(u8 *)&frame[0x7C] = 0;
            func_01B12FB8(&frame[0x70]);
            *(void **)&frame[0x74] = D_01B05750;
            *(void **)&frame[0x70] = D_01B04B90;
            func_01B128B8(&frame[0x70]);
            *(void **)&frame[0x70] = D_01B04B90;
            FIELD(&frame[0x70], u8 **, 4) = (u8 *)0xB0;
            func_01B12B58(&frame[0x70]);
            *(u8 *)&frame[0x74] = 0xFF;
            *(void **)&frame[0x70] = D_01B04B90;
            func_01B127D8(&frame[0x70]);
            *(void **)&frame[0x74] = NULL;
            *(void **)&frame[0x70] = D_01B04B90;
            func_01B12730(&frame[0x70]);
            *(void **)&frame[0x70] = D_01B04B90;
            *(void **)&frame[0x74] = D_01B04F70 + 0x50;
            func_01B126C0(&frame[0x70]);
            *(void **)&frame[0x60] = temp_20;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            func_01B16A10(&frame[0x60]);
            *(void **)&frame[0x64] = D_01B04F70 - 0x190;
            *(void **)&frame[0x60] = D_01B04AF0;
            func_01B12CA8(&frame[0x60]);
            FIELD(temp_20, f32 *, 0x2C) = 1.0f;
            *(float *)&frame[0x40] = 0.0f;
            *(float *)&frame[0x44] = 0.0f;
            *(float *)&frame[0x48] = 0.0f;
            FIELD(temp_20, f32 *, 0x24) = (f32)(FIELD(temp_20, f32 *, 0x24) - 5.0f);
            *(float *)&frame[0x4C] = 1.0f;
            func_002DD0C0(frame, D_01B05600 + 0xA0);
            func_002DD0B0(&frame[0x30], D_01B00CC0);
            func_002DCE08(&frame[0x40], frame, &frame[0x40]);
            *(void **)&frame[0x60] = temp_17;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            FIELD(temp_20, f32 *, 0x20) = (f32)(FIELD(temp_20, f32 *, 0x20) + (*((f32 *)&frame[0x40])));
            FIELD(temp_20, f32 *, 0x28) = (f32)(FIELD(temp_20, f32 *, 0x28) + (*((f32 *)&frame[0x48])));
            func_01B16A10(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B05210;
            FIELD(temp_17, f32 *, 0x28) = 1.0f;
            FIELD(temp_17, f32 *, 0x2C) = 0.175f;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            FIELD(&frame[0x60], u8 **, 8) = D_01B00D30;
            *(void **)&frame[0x6C] = temp_20;
            *(void **)&frame[0x70] = D_01B05120;
            *(void **)&frame[0x74] = temp_17;
            FIELD(temp_17, f32 *, 0x20) = 1.0f;
            FIELD(temp_17, f32 *, 0x24) = 1.0f;
            func_01B18230(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B061D0;
            FIELD(D_01B05210, s8 *, 0x14C) = 1;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
            *(void **)&frame[0x68] = D_01B05210;
            *(u32 *)&frame[0x6C] = (u32)D_01B1D5EC;
            FIELD(&frame[0x60], u8 **, 0x10) = D_01B1D5C0;
            *(void **)&frame[0x74] = NULL;
            func_01B1B208(&frame[0x60]);
            var_2 = 0x1E;
            goto block_74;
        }
        break;
    case 0x14:
        *(void **)&frame[0x60] = D_01B04AF0;
        FIELD(&frame[0x60], u8 **, 4) = (u8 *)0xDE;
        func_01B12B58(&frame[0x60]);
        D_01B0ACC0 = 0xAA;
        var_4 = 0;
        FIELD(object, s32 *, 0x2C) = 0;
        goto block_112;
    case 0x15:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 2) {
            *(void **)&frame[0x60] = D_01B062D0;
            *(void **)&frame[0x64] = NULL;
            func_01B1B160(&frame[0x60]);
            *(void **)&frame[0x64] = NULL;
            *(void **)&frame[0x60] = D_01B064D0;
            func_01B1B160(&frame[0x60]);
            goto block_111;
        }
        break;
    case 0x16:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x59) {
            D_01B0ACC0 = 0x3E8;
            FIELD(object, u32 *, 0x18) = 0x64U;
        block_114:
            var_4 = FIELD(object, s32 *, 0x2C);
        }
        break;
    case 0x1E:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x50) {
            *(void **)&frame[0x60] = D_01B04E20;
            D_01B0ACC0 = 0xA0;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            temp_18 = D_01B04E20 + 0x30;
            func_01B16A10(&frame[0x60]);
            *(void **)&frame[0x64] = D_01B04E20 + 0x20;
            *(void **)&frame[0x60] = D_01B04AF0;
            func_01B12C00(&frame[0x60]);
            FIELD(D_01B04E20, f32 *, 0x2C) = 1.0f;
            *(void **)&frame[0x60] = temp_18;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            FIELD(D_01B04E20, f32 *, 0x24) = (f32)(FIELD(D_01B04E20, f32 *, 0x24) - 3.0f);
            func_01B16A10(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B05360;
            FIELD(temp_18, f32 *, 0x20) = 1.0f;
            FIELD(temp_18, f32 *, 0x2C) = 0.35f;
            FIELD(&frame[0x60], u8 **, 8) = D_01B00D30;
            *(void **)&frame[0x6C] = D_01B04E20;
            *(void **)&frame[0x70] = D_01B05120;
            *(void **)&frame[0x74] = temp_18;
            FIELD(temp_18, f32 *, 0x28) = 1.0f;
            FIELD(temp_18, f32 *, 0x24) = 1.0f;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            func_01B18230(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B062D0;
            FIELD(D_01B05360, s8 *, 0x14C) = 1;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
            *(u32 *)&frame[0x6C] = (u32)D_01B1D5EC;
            FIELD(&frame[0x60], u8 **, 0x10) = D_01B1D5C0;
            *(void **)&frame[0x68] = D_01B05360;
            FIELD(&frame[0x60], s32 *, 0x14) = 1;
            func_01B1B208(&frame[0x60]);
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            *(void **)&frame[0x68] = D_01B05360;
            FIELD(&frame[0x60], u8 **, 0xC) = D_01B00CA0;
            *(u32 *)&frame[0x70] = (u32)D_01B00960;
            FIELD(&frame[0x60], s32 *, 0x14) = 1;
            *(void **)&frame[0x60] = D_01B0AB88;
            func_01B1A998(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B0AB88;
            *(void **)&frame[0x64] = NULL;
            func_01B1A960(&frame[0x60]);
            var_4 = 0;
            FIELD(object, s32 *, 0x2C) = 0;
            goto block_112;
        }
        break;
    case 0x1F:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x50) {
            FIELD(object, u32 *, 0x18) = 0x20U;
        }
        break;
    case 0x20:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x5A) {
            *(void **)&frame[0x68] = D_01B04DC0;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
            FIELD(&frame[0x60], u8 **, 0xC) = D_01B00D30;
            *(void **)&frame[0x60] = D_01B042B0;
            func_01B111D8(&frame[0x60]);
            FIELD(D_01B042B0, f32 *, 0x30) = 128.0f;
            FIELD(D_01B042B0, f32 *, 0x3C) = 64.0f;
            FIELD(D_01B042B0, f32 *, 0x60) = 1.0f;
            FIELD(D_01B042B0, f32 *, 0x64) = 0.9f;
            *(void **)&frame[0x60] = D_01B042B0;
            FIELD(&frame[0x60], u8 **, 0xC) = (u8 *)0x3D4CCCCD;
            FIELD(D_01B042B0, f32 *, 0x28) = 64.0f;
            FIELD(D_01B042B0, f32 *, 0x24) = 64.0f;
            FIELD(D_01B042B0, f32 *, 0x20) = 64.0f;
            FIELD(D_01B042B0, s32 *, 0x2C) = 0;
            FIELD(D_01B042B0, f32 *, 0x38) = 128.0f;
            FIELD(D_01B042B0, f32 *, 0x34) = 128.0f;
            *(void **)&frame[0x64] = NULL;
            FIELD(&frame[0x60], u8 **, 8) = (u8 *)0x3D4CCCCD;
            func_01B11898(&frame[0x60]);
            var_4 = FIELD(object, s32 *, 0x2C);
            FIELD(object, u32 *, 0x18) = 0x3CU;
        }
        break;
    case 0x28:
        if (func_002D0570(2) == 0) {
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
            goto loop_1;
        }
        goto block_114;
    case 0x29:
        var_2_2 = 0x46;
    block_67:
        FIELD(object, s32 *, 0x2C) = 0;
        FIELD(object, u32 *, 0x18) = var_2_2;
        goto loop_1;
    case 0x32:
        FIELD(object, u32 *, 0x18) = 0x33U;
        var_2_3 = 0x34;
    block_62:
        FIELD(object, s32 *, 0x2C) = 0;
        FIELD(object, u32 *, 0x18) = var_2_3;
    block_63:
        FIELD(object, u32 *, 0x18) = 0x28U;
        goto loop_1;
    case 0x33:
        var_2_3 = state + 1;
        goto block_62;
    case 0x34:
        goto block_63;
    case 0x3C:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x75) {
            *(void **)&frame[0x60] = D_01B04A30;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
            func_01B11920(&frame[0x60]);
            FIELD(D_01B04A30, f32 *, 0x20) = 0.0f;
            FIELD(D_01B04A30, f32 *, 0x30) = 255.0f;
            FIELD(D_01B04A30, f32 *, 0x3C) = 128.0f;
            *(void **)&frame[0x60] = D_01B04A30;
            FIELD(&frame[0x60], u8 **, 4) = (u8 *)0x3E000000;
            FIELD(&frame[0x60], u8 **, 8) = (u8 *)1;
            FIELD(D_01B04A30, f32 *, 0x28) = 0.0f;
            FIELD(D_01B04A30, f32 *, 0x24) = 0.0f;
            FIELD(D_01B04A30, f32 *, 0x2C) = 128.0f;
            FIELD(D_01B04A30, f32 *, 0x38) = 255.0f;
            FIELD(D_01B04A30, f32 *, 0x34) = 255.0f;
            func_01B11B28(&frame[0x60]);
            var_4 = 0;
            FIELD(object, s32 *, 0x2C) = 0;
            goto block_112;
        }
        break;
    case 0x3D:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 7) {
            *(void **)&frame[0x60] = D_01B04810;
            FIELD(&frame[0x60], u8 **, 8) = D_01B00CA0;
            FIELD(&frame[0x60], u8 **, 0xC) = D_01B00D00;
            FIELD(&frame[0x60], u8 **, 0x10) = D_01B00CD0;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            func_01B19AE8(&frame[0x60]);
            FIELD(D_01B04810, s32 *, 0x154) = 0x72;
            FIELD(D_01B04810, s32 *, 0x150) = (s32)FIELD(D_01B04B90, s32 *, 0x58);
            *(void **)&frame[0x68] = D_01B04810;
            *(void **)&frame[0x60] = D_01B04CD0;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            func_01B16EE0(&frame[0x60]);
            FIELD(D_01B04CD0, s32 *, 0x38) = 0;
            FIELD(D_01B04CD0, f32 *, 0x30) = 0.5f;
            *(void **)&frame[0x60] = D_01B044F0;
            FIELD(D_01B04CD0, f32 *, 0x34) = 5.0f;
            FIELD(&frame[0x60], u8 **, 8) = (u8 *)0xFF;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
            func_01B0F038(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B04EE0;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            temp_19 = D_01B04EE0 + 0x30;
            func_01B16A10(&frame[0x60]);
            temp_23_2 = D_01B058A0 - 0x540;
            FIELD(D_01B04EE0, f32 *, 0x28) = 5.0f;
            FIELD(D_01B04EE0, s32 *, 0x20) = 0;
            FIELD(D_01B04EE0, s32 *, 0x24) = 0;
            FIELD(D_01B04EE0, f32 *, 0x2C) = 1.0f;
            *(void **)&frame[0x60] = D_01B05150;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            func_01B17578(&frame[0x60]);
            FIELD(D_01B05150, s32 *, 0x24) = 0;
            FIELD(D_01B05150, s32 *, 0x20) = 0x4000;
            FIELD(D_01B05150, s32 *, 0x28) = 0;
            *(void **)&frame[0x60] = temp_19;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            func_01B16A10(&frame[0x60]);
            FIELD(temp_19, f32 *, 0x28) = 1.0f;
            FIELD(temp_19, f32 *, 0x2C) = 1.08f;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            *(void **)&frame[0x6C] = D_01B04EE0;
            *(void **)&frame[0x70] = D_01B05150;
            *(void **)&frame[0x74] = temp_19;
            FIELD(temp_19, f32 *, 0x20) = 1.0f;
            FIELD(temp_19, f32 *, 0x24) = 1.0f;
            *(void **)&frame[0x60] = D_01B058A0;
            *(void **)&frame[0x68] = temp_23_2;
            func_01B18230(&frame[0x60]);
            FIELD(D_01B058A0, s8 *, 0x14C) = 1;
            *(u32 *)&frame[0x6C] = (u32)D_01B1D5EC;
            *(void **)&frame[0x68] = D_01B058A0;
            FIELD(&frame[0x60], s32 *, 0x14) = 7;
            *(void **)&frame[0x60] = D_01B064D0;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
            FIELD(&frame[0x60], u8 **, 0x10) = D_01B1D5C0;
            func_01B1B208(&frame[0x60]);
            FIELD(&frame[0x60], u8 **, 4) = (u8 *)0x21;
            FIELD(D_01B064D0, u8 **, 0xE0) = D_01B009C0;
            *(void **)&frame[0x60] = D_01B064D0;
            func_01B1B128(&frame[0x60]);
            FIELD(temp_23_2, u8 **, 0x148) = D_01B05120;
            FIELD(FIELD(temp_23_2, void **, 0x144), f32 *, 0x2C) = 0.126f;
            FIELD(temp_23_2, u8 **, 0x140) = D_01B04C80;
            *(void **)&frame[0x60] = temp_23_2;
            *(u8 *)&frame[0x65] = D_01B00F6C;
            func_01B182B8(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B069D0;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
            *(void **)&frame[0x68] = temp_23_2;
            *(u32 *)&frame[0x6C] = (u32)D_01B1D5EC;
            FIELD(&frame[0x60], u8 **, 0x10) = D_01B1D5C0;
            FIELD(&frame[0x60], s32 *, 0x14) = 4;
            func_01B1B208(&frame[0x60]);
            var_3 = 0x2BC;
        block_110:
            D_01B0ACC0 = var_3;
            goto block_111;
        }
        break;
    case 0x3E:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 8) {
            FIELD(D_01B04A30, f32 *, 0x20) = 255.0f;
            FIELD(D_01B04A30, f32 *, 0x30) = 0.0f;
            FIELD(D_01B04A30, f32 *, 0x3C) = 128.0f;
            FIELD(D_01B04A30, f32 *, 0x28) = 255.0f;
            FIELD(D_01B04A30, f32 *, 0x24) = 255.0f;
            FIELD(D_01B04A30, f32 *, 0x2C) = 128.0f;
            FIELD(D_01B04A30, f32 *, 0x38) = 0.0f;
            FIELD(D_01B04A30, f32 *, 0x34) = 0.0f;
            FIELD(&frame[0x60], u8 **, 4) = (u8 *)0x3D4CCCCD;
            FIELD(&frame[0x60], u8 **, 8) = (u8 *)1;
            *(void **)&frame[0x60] = D_01B04A30;
            func_01B11B28(&frame[0x60]);
            *(void **)&frame[0x90] = D_01B042B0;
            func_01B111B8(&frame[0x90]);
            FIELD(&frame[0x60], u8 **, 8) = D_01B00D30;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            *(void **)&frame[0x6C] = D_01B04C80;
            *(u32 *)&frame[0x70] = (u32)D_01B00960;
            FIELD(&frame[0x60], s32 *, 0x14) = 2;
            *(void **)&frame[0x60] = D_01B0ABC0;
            func_01B1A998(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B0ABC0;
            *(void **)&frame[0x64] = NULL;
            func_01B1A960(&frame[0x60]);
            *(void **)&frame[0x94] = D_01B061D0;
            func_01B1B360(&frame[0x94]);
            var_2_2 = 0x32;
            goto block_67;
        }
        break;
    case 0x46:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x22) {
            func_00298F38(FIELD(D_01B04B90, s32 *, 0x58));
            goto block_111;
        }
        break;
    case 0x47:
        *(void **)&frame[0x64] = NULL;
        *(void **)&frame[0x60] = D_01B04B90;
        func_01B12810(&frame[0x60]);
        *(void **)&frame[0x60] = D_01B04B90;
        FIELD(&frame[0x60], u8 **, 4) = (u8 *)1;
        func_01B12730(&frame[0x60]);
        FIELD(object, f32 *, 0x1C) = 1.0f;
        FIELD(object, f32 *, 0x20) = 0.01f;
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        goto block_114;
    case 0x48:
        FIELD(object, u32 *, 0x18) = (u32)(state + 1);
    block_72:
        var_4 = FIELD(object, s32 *, 0x2C);
        temp_f1 = FIELD(object, f32 *, 0x1C) * 0.95f;
        FIELD(object, f32 *, 0x1C) = temp_f1;
        FIELD(D_01B04F70, f32 *, 0x28) = (f32)(FIELD(D_01B04F70, f32 *, 0x28) - temp_f1);
        if (var_4 >= 0x74) {
            var_2 = 0x64;
            goto block_74;
        }
        break;
    case 0x49:
        goto block_72;
    case 0x50:
        *(void **)&frame[0x64] = D_01B04F70 + 0x20;
        *(void **)&frame[0x60] = D_01B04AF0;
        func_01B12E30(&frame[0x60]);
        D_01B0ACC0 = 0x320;
        var_4 = 0;
        FIELD(D_01B051B0, s32 *, 0x20) = 0;
        FIELD(object, s32 *, 0x2C) = 0;
        FIELD(D_01B04F70, f32 *, 0x24) = (f32)(FIELD(D_01B04F70, f32 *, 0x24) - 60.0f);
        FIELD(D_01B04F70, f32 *, 0x28) = (f32)(FIELD(D_01B04F70, f32 *, 0x28) + 160.0f);
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        break;
    case 0x51:
        FIELD(D_01B04F70, f32 *, 0x28) = (f32)(FIELD(D_01B04F70, f32 *, 0x28) - 6.0f);
        if (func_001CE1A8((s32)D_01B00B90) != 0) {
            FIELD(object, u32 *, 0x18) = 0x5AU;
        }
        goto block_114;
    case 0x5A:
        func_0014D3F0(7, 1, func_002B49A0(D_01B00960, 5, 0));
        var_3 = 0x384;
        goto block_110;
    case 0x5B:
        *(void **)&frame[0x98] = D_01B062D0;
        func_01B1B360(&frame[0x98]);
        *(void **)&frame[0x9C] = D_01B062D0;
        func_01B1B258(&frame[0x9C]);
        *(void **)&frame[0xA0] = D_01B068D0;
        func_01B1B360(&frame[0xA0]);
        *(void **)&frame[0xA4] = D_01B068D0;
        func_01B1B258(&frame[0xA4]);
        *(void **)&frame[0xA8] = D_01B065D0;
        func_01B1B360(&frame[0xA8]);
        *(void **)&frame[0xAC] = D_01B065D0;
        func_01B1B258(&frame[0xAC]);
        *(u32 *)&frame[0x40] = 0.0f;
        *(float *)&frame[0x48] = 30.0f;
        *(u32 *)&frame[0x44] = 0.0f;
        *(float *)&frame[0x4C] = 1.0f;
        func_002DCE08(&frame[0x40], D_01B05600 + 0xA0, &frame[0x40]);
        *(void **)&frame[0x60] = D_01B04AF0;
        FIELD(&frame[0x60], u8 **, 4) = (u8 *)&frame[0x40];
        func_01B12AE8(&frame[0x60]);
        func_00110A88(FIELD(D_01B04AF0, s32 *, 0x58), 0);
        FIELD(D_01B04F70, f32 *, 0x2C) = 1.0f;
        FIELD(D_01B04F70, s32 *, 0x20) = 0xC1200000;
        FIELD(D_01B04F70, f32 *, 0x28) = -60.0f;
        FIELD(D_01B051B0, s32 *, 0x20) = 0;
        FIELD(D_01B04F70, f32 *, 0x24) = 0.0f;
        func_001CE050(D_01B00B84, 0xB3);
        func_00110A88(FIELD(D_01B04B90, s32 *, 0x58), 0);
        var_4 = 0;
        FIELD(object, s32 *, 0x2C) = 0;
        goto block_112;
    case 0x5C:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x20) {
            *(void **)&frame[0x60] = D_01B04F40;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            func_01B16A10(&frame[0x60]);
            var_23 = 0;
            FIELD(D_01B04F40, f32 *, 0x28) = 1.0f;
            FIELD(D_01B04F40, f32 *, 0x2C) = 0.05f;
            FIELD(D_01B04F40, f32 *, 0x24) = 1.0f;
            var_22 = D_01B00B78;
            FIELD(D_01B04F40, f32 *, 0x20) = 1.0f;
            var_21 = D_01B066D0;
            var_17 = D_01B05C90;
            var_19 = D_01B04F40 + 0xE0;
            var_18 = D_01B04F40 + 0xC0;
            var_2_4 = D_01B00F70;
            do {
                *(void **)&frame[0x60] = var_18;
                FIELD(&frame[0x60], u8 **, 4) = var_2_4;
                var_23 += 1;
                func_01B16A10(&frame[0x60]);
                *(void **)&frame[0x68] = var_19;
                *(u32 *)&frame[0x64] = *var_22;
                *(void **)&frame[0x60] = D_01B04B90;
                var_22 += 4;
                func_01B12AB0(&frame[0x60]);
                FIELD(var_19, f32 *, 0xC) = 1.0f;
                *(void **)&frame[0x60] = var_17;
                *(void **)&frame[0x6C] = var_18;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                FIELD(&frame[0x60], u8 **, 8) = D_01B00D30;
                FIELD(&frame[0x60], u8 **, 0x10) = D_01B00D00;
                var_19 += 0x30;
                *(void **)&frame[0x74] = D_01B04F40;
                var_18 += 0x30;
                func_01B18230(&frame[0x60]);
                FIELD(var_17, s8 *, 0x14C) = 1;
                *(u32 *)&frame[0x6C] = (u32)D_01B1D5EC;
                *(void **)&frame[0x60] = var_21;
                *(void **)&frame[0x68] = var_17;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                FIELD(&frame[0x60], u8 **, 0x10) = D_01B1D5C0;
                var_21 += 0x100;
                FIELD(&frame[0x60], s32 *, 0x14) = 5;
                var_17 += 0x150;
                func_01B1B208(&frame[0x60]);
                var_2_4 = (u8 *)D_01B00000;
            } while (var_23 < 2);
            var_4 = 0;
            FIELD(object, s32 *, 0x2C) = 0;
            goto block_112;
        }
        break;
    case 0x5D:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x35) {
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            *(void **)&frame[0x68] = D_01B05210;
            FIELD(&frame[0x60], u8 **, 0xC) = D_01B00CA0;
            *(u32 *)&frame[0x70] = (u32)D_01B00960;
            FIELD(&frame[0x60], s32 *, 0x14) = 5;
            *(void **)&frame[0x60] = D_01B0AC68;
            func_01B1A998(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B0AC68;
            *(void **)&frame[0x64] = NULL;
            func_01B1A960(&frame[0x60]);
            goto block_111;
        }
        break;
    case 0x5E:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x3C) {
            FIELD(D_01B04CD0, f32 *, 0x34) = 2.5f;
            FIELD(D_01B04DF0, f32 *, 0x2C) = 0.122499995f;
            FIELD(D_01B04DF0, f32 *, 0x28) = 1.0f;
            *(void **)&frame[0x60] = D_01B061D0;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
            *(u32 *)&frame[0x6C] = (u32)D_01B1D5EC;
            FIELD(&frame[0x60], u8 **, 0x10) = D_01B1D5C0;
            FIELD(&frame[0x60], s32 *, 0x14) = 8;
            FIELD(D_01B05210, u8 **, 0x140) = D_01B04CD0;
            FIELD(D_01B04DF0, f32 *, 0x20) = 1.0f;
            FIELD(D_01B04DF0, f32 *, 0x24) = 1.0f;
            *(void **)&frame[0x68] = D_01B05210;
            func_01B1B208(&frame[0x60]);
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            *(void **)&frame[0x68] = D_01B05210;
            FIELD(&frame[0x60], u8 **, 0xC) = D_01B00CA0;
            *(u32 *)&frame[0x70] = (u32)D_01B00960;
            FIELD(&frame[0x60], s32 *, 0x14) = 4;
            *(void **)&frame[0x60] = D_01B0AC30;
            func_01B1A998(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B0AC30;
            *(void **)&frame[0x64] = NULL;
            func_01B1A960(&frame[0x60]);
            goto block_111;
        }
        break;
    case 0x5F:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x64) {
            *(void **)&frame[0x60] = D_01B04970;
            FIELD(&frame[0x60], u8 **, 8) = (u8 *)0x3D4CCCCD;
            FIELD(&frame[0x60], u8 **, 0xC) = (u8 *)0x3F800000;
            FIELD(D_01B04970, f32 *, 0x6C) = 1.0f;
            FIELD(D_01B04970, f32 *, 0x68) = 1.0f;
            FIELD(D_01B04970, f32 *, 0x64) = 1.0f;
            FIELD(D_01B04970, f32 *, 0x60) = 1.0f;
            FIELD(D_01B04970, f32 *, 0x38) = 1.0f;
            FIELD(D_01B04970, f32 *, 0x34) = 1.0f;
            FIELD(D_01B04970, f32 *, 0x30) = 1.0f;
            *(void **)&frame[0x64] = NULL;
            func_01B15F68(&frame[0x60]);
            goto block_111;
        }
        break;
    case 0x60:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x7D) {
            FIELD(object, u32 *, 0x18) = 0x2710U;
            goto loop_1;
        }
        break;
    case 0x64:
        D_01B0ACC0 = 0x3E8;
        var_4 = 0;
        FIELD(object, s32 *, 0x2C) = 0;
        goto block_112;
    case 0x65:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 > 0) {
            *(float *)&frame[0x48] = -50.0f;
            *(float *)&frame[0x4C] = 1.0f;
            *(u32 *)&frame[0x40] = 0.0f;
            func_002DCE08(&frame[0x40], D_01B05600 + 0xA0, &frame[0x40]);
            *(void **)&frame[0x60] = D_01B04AF0;
            *(void **)&frame[0x64] = NULL;
            (*((f32 *)&frame[0x44])) -= 50.0f;
            func_01B12768(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B04AF0;
            FIELD(&frame[0x60], u8 **, 4) = (u8 *)&frame[0x40];
            func_01B12AE8(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B062D0;
            FIELD(&frame[0x60], u8 **, 4) = (u8 *)1;
            func_01B1B160(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B064D0;
            FIELD(&frame[0x60], u8 **, 4) = (u8 *)1;
            func_01B1B160(&frame[0x60]);
            func_001CE050(D_01B00B84, 0xB1);
            var_4 = FIELD(object, s32 *, 0x2C);
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        }
        break;
    case 0x66:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0xC) {
            FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
            *(void **)&frame[0x60] = D_01B06AD0;
            *(void **)&frame[0x70] = D_01B04C80 + 0x20;
            *(void **)&frame[0x74] = D_01B05600 + 0xC0;
            *(void **)&frame[0x68] = NULL;
            *(u16 *)&frame[0x6C] = 0;
            *(u16 *)&frame[0x6E] = 0;
            func_01B0F720(&frame[0x60]);
            FIELD(D_01B06AD0, void **, 0x60) = func_002B49A0(D_01B00960, 9, 0);
            FIELD(D_01B06AD0, void **, 0x64) = func_002B49A0(D_01B00960, 9, 0);
            FIELD(D_01B04A30, f32 *, 0x20) = 180.0f;
            FIELD(D_01B04A30, f32 *, 0x30) = 0.0f;
            FIELD(D_01B04A30, f32 *, 0x3C) = 128.0f;
            *(void **)&frame[0x60] = D_01B04A30;
            FIELD(&frame[0x60], u8 **, 4) = (u8 *)0x3D088889;
            FIELD(&frame[0x60], u8 **, 8) = (u8 *)1;
            FIELD(D_01B04A30, f32 *, 0x28) = 180.0f;
            FIELD(D_01B04A30, f32 *, 0x24) = 180.0f;
            FIELD(D_01B04A30, f32 *, 0x2C) = 128.0f;
            FIELD(D_01B04A30, f32 *, 0x38) = 0.0f;
            FIELD(D_01B04A30, f32 *, 0x34) = 0.0f;
            func_01B11B78(&frame[0x60]);
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            FIELD(&frame[0x60], u8 **, 8) = D_01B00D30;
            *(void **)&frame[0x6C] = D_01B04C80;
            *(u32 *)&frame[0x70] = (u32)D_01B00960;
            FIELD(&frame[0x60], s32 *, 0x14) = 3;
            *(void **)&frame[0x60] = D_01B0ABF8;
            func_01B1A998(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B0ABF8;
            *(void **)&frame[0x64] = NULL;
            func_01B1A960(&frame[0x60]);
            goto block_111;
        }
        break;
    case 0x67:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0xC) {
            var_4 = 0;
            FIELD(object, f32 *, 0x1C) = 2.0f;
            FIELD(object, f32 *, 0x20) = -0.5f;
            FIELD(object, u32 *, 0x18) = 0x68U;
            FIELD(object, s32 *, 0x2C) = 0;
        }
        break;
    case 0x68:
        var_4 = FIELD(object, s32 *, 0x2C);
        FIELD(D_01B04F70, f32 *, 0x24) =
            (f32)(FIELD(D_01B04F70, f32 *, 0x24) + FIELD(object, f32 *, 0x20));
        FIELD(D_01B04F70, f32 *, 0x28) =
            (f32)(FIELD(D_01B04F70, f32 *, 0x28) - FIELD(object, f32 *, 0x1C));
        if (var_4 >= 0x1E) {
            FIELD(object, u32 *, 0x18) = 0x5AU;
            goto loop_1;
        }
        break;
    case 0x2710:
        FIELD(object, s32 *, 0x2C) = 0;
        FIELD(object, u32 *, 0x18) = 0x2711U;
    block_109:
        var_3 = 0x2710;
        goto block_110;
    case 0x2711:
        goto block_109;
    case 0x2712:
        *(void **)&frame[0xB0] = D_01B061D0;
        func_01B1B360(&frame[0xB0]);
        *(void **)&frame[0xB4] = D_01B061D0;
        func_01B1B258(&frame[0xB4]);
        *(void **)&frame[0xB8] = D_01B044F0;
        func_01B0F188(&frame[0xB8]);
        *(void **)&frame[0xBC] = D_01B044F0;
        func_01B0F0A0(&frame[0xBC]);
        *(void **)&frame[0xC0] = D_01B042B0;
        func_01B11830(&frame[0xC0]);
        *(void **)&frame[0xC4] = D_01B042B0;
        func_01B11260(&frame[0xC4]);
        *(void **)&frame[0x60] = D_01B04AF0;
        FIELD(&frame[0x60], u8 **, 4) = (u8 *)&frame[0x40];
        func_01B12D88(&frame[0x60]);
        *(void **)&frame[0x60] = D_01B04AF0;
        FIELD(&frame[0x60], u8 **, 4) = (u8 *)&frame[0x40];
        func_01B12AE8(&frame[0x60]);
        *(void **)&frame[0xC8] = D_01B04AF0;
        func_01B13160(&frame[0xC8]);
        *(void **)&frame[0xCC] = D_01B04AF0;
        func_01B13058(&frame[0xCC]);
        *(void **)&frame[0x60] = D_01B04B90;
        FIELD(&frame[0x60], u8 **, 4) = (u8 *)&frame[0x40];
        func_01B12D88(&frame[0x60]);
        FIELD(&frame[0x60], u8 **, 4) = (u8 *)&frame[0x40];
        *(void **)&frame[0x60] = D_01B04B90;
        func_01B12AE8(&frame[0x60]);
        FIELD(D_01B04B90, s32 *, 0x6C) = 0;
        *(void **)&frame[0xD0] = D_01B04B90;
        func_01B13160(&frame[0xD0]);
        *(void **)&frame[0xD4] = D_01B04B90;
        func_01B13058(&frame[0xD4]);
        *(u32 *)&frame[0xD8] = *(*((s32 **)&frame[0xDC]));
        func_01B1C260(&frame[0xD8]);
        goto block_114;
    }
    FIELD(object, s32 *, 0x2C) = (s32)(var_4 + 1);
    FIELD(object, s32 *, 0x28) = (s32)(FIELD(object, s32 *, 0x28) + 1);
}