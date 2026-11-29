/* Group 11 effect 09114. State controller at 0x01B0D258.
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
extern void *func_001B4EA8(unsigned int, int);
extern int func_001CE050(int, int);
extern int func_001CE1A8(int);
extern void func_00282060(void *, int, int);
extern void func_00298F38(int);
extern void *func_002B49A0(int, int, int);
extern void func_002D02E8(int, int, int, int);
extern int func_002D0570(int);
extern int func_002DCE08(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_002DD0C0(void *, void *);
extern void func_01B0F810(void *);
extern void func_01B0F878(void);
extern void func_01B0F960(void *);
extern void func_01B0FEF8(void *);
extern void func_01B119D8(void *);
extern void func_01B11A98(void *);
extern void func_01B11C78(void *);
extern void func_01B11CE0(void *);
extern void func_01B11F30(void *);
extern void func_01B121B0(void *);
extern void func_01B121D0(void *);
extern void func_01B12258(void *);
extern void func_01B12828(void *);
extern void func_01B12890(void *);
extern void func_01B12918(void *);
extern void func_01B12B20(void *);
extern void func_01B12B70(void *);
extern void func_01B13648(void *);
extern void func_01B136B8(void *);
extern void func_01B13728(void *);
extern void func_01B137D0(void *);
extern void func_01B13808(void *);
extern void func_01B138B0(void *);
extern void func_01B13AA8(void *);
extern void func_01B13AE0(void *);
extern void func_01B13B50(void *);
extern void func_01B13BF8(void *);
extern void func_01B13CA0(void *);
extern void func_01B13D80(void *);
extern void func_01B13E28(void *);
extern void func_01B13FB0(void *);
extern void func_01B14050(void *);
extern void func_01B14158(void *);
extern void func_01B16D50(void *);
extern void func_01B16E80(void *);
extern void func_01B16F60(void *);
extern void func_01B17A08(void *);
extern void func_01B17ED8(void *);
extern void func_01B18468(void *);
extern void func_01B18B00(void *);
extern void func_01B197B8(void *);
extern void func_01B19840(void *);
extern void func_01B1B070(void *);
extern void func_01B1BEE8(void *);
extern void func_01B1BF20(void *);
extern void func_01B1C6B0(void *);
extern void func_01B1C6E8(void *);
extern void func_01B1C790(void *);
extern void func_01B1C7E0(void *);
extern void func_01B1C8E8(void *);
extern void func_01B1D7E8(void *);
extern int D_01B00044;
extern unsigned char D_01B04F70[];
extern unsigned char D_01B05600[];
extern unsigned char D_01B062D0[];
extern unsigned char D_01B04A30[];
extern int D_01B00960;
extern unsigned char D_01B00F70[];
extern unsigned char D_01B04C80[];
extern unsigned char D_01B00D30[];
extern unsigned char D_01B00CA0[];
extern unsigned char D_01B0AB50[];
extern unsigned char D_01B04970[];
extern unsigned char D_01B00FB0[];
extern unsigned char D_01B00B90;
extern unsigned char D_01B05750[];
extern unsigned char D_01B051B0[];
extern int D_01B00B84;
extern unsigned char D_01B04B90[];
extern unsigned char D_01B061D0[];
extern unsigned char D_01B04AF0[];
extern unsigned char D_01B00CC0[];
extern unsigned char D_01B05210[];
extern unsigned char D_01B05120[];
extern int D_01B1EB7C;
extern unsigned char D_01B1EB50[];
extern unsigned char D_01B04E20[];
extern unsigned char D_01B05360[];
extern int D_01B0ACC0;
extern unsigned char D_01B0AB88[];
extern unsigned char D_01B04DC0[];
extern unsigned char D_01B042B0[];
extern unsigned char D_01B00D00[];
extern unsigned char D_01B06080[];
extern unsigned char D_01B069D0[];
extern unsigned char D_01B04610[];
extern unsigned char D_01B04DF0[];
extern unsigned char D_01B054B0[];
extern unsigned char D_01B05180[];
extern unsigned char D_01B063D0[];
extern unsigned char D_01B059F0[];
extern unsigned char D_01B065D0[];
extern unsigned char D_01B04650[];
extern unsigned char D_01B044F0[];
extern unsigned char D_01B04EE0[];
extern unsigned char D_01B05150[];
extern unsigned char D_01B04F10[];
extern unsigned char D_01B058A0[];
extern unsigned char D_01B009C0[];
extern unsigned char D_01B00CD0[];
extern unsigned char D_01B046B0[];
extern unsigned char D_01B04570[];
extern unsigned char D_01B04510[];
extern unsigned char D_01B011D0[];
extern unsigned char D_01B00970[];
extern float D_01B04694;
extern unsigned char D_01B04810[];
extern unsigned char D_01B04CD0[];
extern unsigned char D_01B04C30[];
extern unsigned char D_01B00964;
extern unsigned char D_01B0ABC0[];
extern unsigned char D_01B068D0[];
extern unsigned char D_01B064D0[];
extern unsigned char D_01B00FF0[];
extern unsigned char D_01B06AD0[];
extern unsigned char D_01B0ABF8[];
extern unsigned char D_01B04F40[];
extern unsigned char D_01B00B78[];
extern unsigned char D_01B066D0[];
extern unsigned char D_01B05C90[];
extern unsigned char D_01B0AC68[];
extern unsigned char D_01B0AC30[];

extern unsigned char D_01B00000[];
extern unsigned char D_01B04630[];

void ovl_09114_d258(EffectUpdate *update)
{
    u8 frame[0x100] __attribute__((aligned(16)));
    f32 temp_f1;
    s32 var_23;
    s32 var_3;
    s32 var_4;
    s32 var_5;
    u32 state;
    u32 var_2;
    u32 var_2_2;
    u8 *temp_17;
    u8 *temp_18;
    u8 *temp_18_2;
    u8 *temp_19;
    u8 *temp_19_2;
    u8 *temp_19_3;
    u8 *temp_19_4;
    u8 *temp_20;
    u8 *temp_22;
    u8 *temp_23;
    u8 *temp_23_2;
    u8 *temp_23_3;
    u8 *var_17;
    u8 *var_18;
    u8 *var_19;
    u8 *var_21;
    u8 *var_22;
    u8 *var_3_2;
    u8 var_4_2;
    void *object;

    *(void **)&frame[0xF4] = update;
    if (D_01B00044 >= 4) {
        object = update->object;
        temp_23 = D_01B04F70 + 0x120;
        temp_18 = D_01B04F70 + 0x150;
        temp_19 = D_01B04F70 + 0x180;
        temp_22 = D_01B05600 + 0x930;
    loop_2:
        state = FIELD(object, u32 *, 0x18);
        switch (state) {
        default:
            var_4 = FIELD(object, s32 *, 0x30);
            break;
        case 0x0:
            func_0014D3F0(7, 0, func_002B49A0(D_01B00960, 5, 0));
            FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
            *(void **)&frame[0x68] = D_01B05600;
            *(void **)&frame[0x60] = D_01B04C80;
            func_01B18468(&frame[0x60]);
            FIELD(D_01B04C80, f32 *, 0x38) = 70.0f;
            FIELD(D_01B04C80, f32 *, 0x34) = -50.0f;
            FIELD(&frame[0x70], u8 **, 4) = D_01B00F70;
            FIELD(&frame[0x70], u8 **, 8) = D_01B00D30;
            FIELD(&frame[0x70], u8 **, 0xC) = D_01B00CA0;
            *(u32 *)&frame[0x80] = (u32)D_01B00960;
            FIELD(D_01B04C80, s32 *, 0x30) = 0;
            *(void **)&frame[0x70] = D_01B0AB50;
            *(void **)&frame[0x84] = NULL;
            func_01B1BF20(&frame[0x70]);
            *(void **)&frame[0x60] = D_01B0AB50;
            *(void **)&frame[0x64] = NULL;
            FIELD(D_01B0AB50, s32 *, 0x2C) = (s32)(FIELD(D_01B0AB50, s32 *, 0x2C) | 6);
            func_01B1BEE8(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B04970;
            FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
            func_01B16D50(&frame[0x60]);
            FIELD(object, u32 *, 0x18) = 0xAU;
        block_46:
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
            func_01B16E80(&frame[0x60]);
        block_122:
            var_4 = FIELD(object, s32 *, 0x30);
        block_123:
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
            break;
        case 0xA:
            goto block_46;
        case 0xB:
            var_2 = 0xC;
        block_125:
            var_4 = FIELD(object, s32 *, 0x30);
            FIELD(object, u32 *, 0x18) = var_2;
            break;
        case 0xC:
            if (func_001CE1A8((s32)D_01B00B90) != 0) {
                func_001CE050((s32)D_01B00B90, 0xD9);
                *(void **)&frame[0x70] = D_01B04F70;
                FIELD(&frame[0x70], u8 **, 4) = D_01B00F70;
                func_01B17A08(&frame[0x70]);
                FIELD(D_01B04F70, f32 *, 0x2C) = 1.0f;
                FIELD(D_01B04F70, s32 *, 0x20) = (s32)FIELD(D_01B04C80, s32 *, 0x30);
                temp_23_2 = D_01B04F70 + 0x30;
                FIELD(D_01B04F70, f32 *, 0x24) = (f32)(FIELD(D_01B04C80, f32 *, 0x34) + 5.0f);
                temp_20 = D_01B04F70 - 0x1B0;
                FIELD(D_01B04F70, f32 *, 0x28) = (f32)(FIELD(D_01B04C80, f32 *, 0x38) + 45.0f);
                temp_17 = D_01B04F70 - 0x180;
                *(void **)&frame[0x70] = D_01B051B0;
                FIELD(&frame[0x70], u8 **, 4) = D_01B00F70;
                func_01B18B00(&frame[0x70]);
                FIELD(D_01B051B0, s32 *, 0x24) = 0;
                FIELD(D_01B051B0, s32 *, 0x20) = -0x1800;
                FIELD(D_01B051B0, s32 *, 0x28) = 0;
                *(void **)&frame[0x70] = temp_23_2;
                FIELD(&frame[0x70], u8 **, 4) = D_01B00F70;
                func_01B17A08(&frame[0x70]);
                *(void **)&frame[0x80] = D_01B051B0;
                *(void **)&frame[0x84] = temp_23_2;
                *(void **)&frame[0x70] = D_01B05750;
                FIELD(&frame[0x70], u8 **, 4) = D_01B00F70;
                *(void **)&frame[0x7C] = D_01B04F70;
                *(void **)&frame[0x78] = D_01B05600;
                func_01B197B8(&frame[0x70]);
                FIELD(&frame[0x70], u8 **, 4) = D_01B00F70;
                *(void **)&frame[0x70] = D_01B04B90;
                *(u32 *)&frame[0x78] = (u32)D_01B00B84;
                *(u8 *)&frame[0x7C] = 0;
                func_01B13FB0(&frame[0x70]);
                *(void **)&frame[0x74] = D_01B05750;
                *(void **)&frame[0x70] = D_01B04B90;
                func_01B138B0(&frame[0x70]);
                *(void **)&frame[0x70] = D_01B04B90;
                *(u8 *)&frame[0x74] = 0xFF;
                func_01B137D0(&frame[0x70]);
                *(void **)&frame[0x74] = NULL;
                *(void **)&frame[0x70] = D_01B04B90;
                func_01B13728(&frame[0x70]);
                *(void **)&frame[0x70] = D_01B04B90;
                FIELD(&frame[0x70], u8 **, 4) = (u8 *)0xB0;
                func_01B13B50(&frame[0x70]);
                *(void **)&frame[0x70] = D_01B04B90;
                *(void **)&frame[0x74] = D_01B04F70 + 0x50;
                func_01B136B8(&frame[0x70]);
                *(void **)&frame[0x60] = temp_20;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B17A08(&frame[0x60]);
                *(void **)&frame[0x64] = D_01B04F70 - 0x190;
                *(void **)&frame[0x60] = D_01B04AF0;
                func_01B13CA0(&frame[0x60]);
                FIELD(temp_20, f32 *, 0x2C) = 1.0f;
                *(float *)&frame[0x40] = -0.5f;
                *(u32 *)&frame[0x44] = 0;
                FIELD(temp_20, f32 *, 0x24) = (f32)(FIELD(temp_20, f32 *, 0x24) - 5.0f);
                *(float *)&frame[0x48] = 0.0f;
                *(float *)&frame[0x4C] = 1.0f;
                func_002DD0C0(frame, D_01B05600 + 0xA0);
                func_002DD0B0(&frame[0x30], D_01B00CC0);
                func_002DCE08(&frame[0x40], frame, &frame[0x40]);
                *(void **)&frame[0x60] = temp_17;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                FIELD(temp_20, f32 *, 0x20) =
                    (f32)(FIELD(temp_20, f32 *, 0x20) + (*((f32 *)&frame[0x40])));
                FIELD(temp_20, f32 *, 0x28) =
                    (f32)(FIELD(temp_20, f32 *, 0x28) + (*((f32 *)&frame[0x48])));
                func_01B17A08(&frame[0x60]);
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
                func_01B197B8(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B061D0;
                FIELD(D_01B05210, s8 *, 0x14C) = 1;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                *(void **)&frame[0x68] = D_01B05210;
                *(u32 *)&frame[0x6C] = (u32)D_01B1EB7C;
                FIELD(&frame[0x60], u8 **, 0x10) = D_01B1EB50;
                *(void **)&frame[0x74] = NULL;
                func_01B1C790(&frame[0x60]);
                var_2_2 = 0x1E;
            block_89:
                FIELD(object, s32 *, 0x30) = 0;
                FIELD(object, u32 *, 0x18) = var_2_2;
                var_4 = 0;
            } else {
            block_126:
                var_4 = FIELD(object, s32 *, 0x30);
            }
            break;
        case 0x14:
            *(void **)&frame[0x60] = D_01B04AF0;
            FIELD(&frame[0x60], u8 **, 4) = (u8 *)0xDE;
            func_01B13B50(&frame[0x60]);
            D_01B0ACC0 = 0xAA;
            var_4 = 0;
            FIELD(object, s32 *, 0x30) = 0;
            goto block_123;
        case 0x15:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 2) {
                *(void **)&frame[0x60] = D_01B062D0;
                *(void **)&frame[0x64] = NULL;
                func_01B1C6E8(&frame[0x60]);
                *(void **)&frame[0x64] = NULL;
                *(void **)&frame[0x60] = D_01B064D0;
                func_01B1C6E8(&frame[0x60]);
                goto block_122;
            }
            break;
        case 0x16:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x59) {
                D_01B0ACC0 = 0x3E8;
                FIELD(object, u32 *, 0x18) = 0x64U;
                goto block_126;
            }
            break;
        case 0x1E:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x50) {
                *(void **)&frame[0x60] = D_01B04E20;
                D_01B0ACC0 = 0xA0;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B17A08(&frame[0x60]);
                *(void **)&frame[0x64] = D_01B04E20 + 0x20;
                *(void **)&frame[0x60] = D_01B04AF0;
                func_01B13BF8(&frame[0x60]);
                temp_18_2 = D_01B04E20 + 0x30;
                FIELD(D_01B04E20, f32 *, 0x2C) = 1.0f;
                *(void **)&frame[0x60] = temp_18_2;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                FIELD(D_01B04E20, f32 *, 0x24) = (f32)(FIELD(D_01B04E20, f32 *, 0x24) - 3.0f);
                func_01B17A08(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B05360;
                FIELD(temp_18_2, f32 *, 0x20) = 1.0f;
                FIELD(temp_18_2, f32 *, 0x2C) = 0.35f;
                FIELD(&frame[0x60], u8 **, 8) = D_01B00D30;
                *(void **)&frame[0x6C] = D_01B04E20;
                *(void **)&frame[0x70] = D_01B05120;
                *(void **)&frame[0x74] = temp_18_2;
                FIELD(temp_18_2, f32 *, 0x28) = 1.0f;
                FIELD(temp_18_2, f32 *, 0x24) = 1.0f;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B197B8(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B062D0;
                FIELD(D_01B05360, s8 *, 0x14C) = 1;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                *(u32 *)&frame[0x6C] = (u32)D_01B1EB7C;
                FIELD(&frame[0x60], u8 **, 0x10) = D_01B1EB50;
                *(void **)&frame[0x68] = D_01B05360;
                FIELD(&frame[0x60], s32 *, 0x14) = 1;
                func_01B1C790(&frame[0x60]);
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                *(void **)&frame[0x68] = D_01B05360;
                FIELD(&frame[0x60], u8 **, 0xC) = D_01B00CA0;
                *(u32 *)&frame[0x70] = (u32)D_01B00960;
                FIELD(&frame[0x60], s32 *, 0x14) = 1;
                *(void **)&frame[0x60] = D_01B0AB88;
                func_01B1BF20(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B0AB88;
                *(void **)&frame[0x64] = NULL;
                func_01B1BEE8(&frame[0x60]);
                var_4 = 0;
                FIELD(object, s32 *, 0x30) = 0;
                goto block_123;
            }
            break;
        case 0x1F:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x50) {
                var_5 = 0xDA;
                var_4_2 = D_01B00B90;
            block_92:
                func_001CE050((s32)var_4_2, var_5);
                var_4 = FIELD(object, s32 *, 0x30);
            block_93:
                FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
            }
            break;
        case 0x20:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x5A) {
                *(void **)&frame[0x68] = D_01B04DC0;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                FIELD(&frame[0x60], u8 **, 0xC) = D_01B00D30;
                *(void **)&frame[0x60] = D_01B042B0;
                func_01B121D0(&frame[0x60]);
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
                func_01B12890(&frame[0x60]);
                var_2 = 0x3C;
                goto block_125;
            }
            break;
        case 0x28:
            if (func_002D0570(2) == 0) {
                if (D_01B04694 >= 1.0f) {
                    *(void **)&frame[0x9C] = D_01B061D0;
                    func_01B1C8E8(&frame[0x9C]);
                    *(void **)&frame[0xA0] = D_01B061D0;
                    func_01B1C7E0(&frame[0xA0]);
                    *(void **)&frame[0x60] = D_01B04810;
                    FIELD(&frame[0x60], u8 **, 8) = D_01B00CA0;
                    FIELD(&frame[0x60], u8 **, 0xC) = D_01B00D00;
                    FIELD(&frame[0x60], u8 **, 0x10) = D_01B00CD0;
                    FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                    func_01B1B070(&frame[0x60]);
                    FIELD(D_01B04810, s32 *, 0x154) = 0x72;
                    FIELD(D_01B04810, s32 *, 0x150) = (s32)FIELD(D_01B04B90, s32 *, 0x58);
                    *(void **)&frame[0x60] = D_01B04CD0;
                    FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                    *(void **)&frame[0x68] = D_01B04810;
                    func_01B18468(&frame[0x60]);
                    FIELD(D_01B04CD0, f32 *, 0x34) = 5.0f;
                    *(void **)&frame[0x68] = D_01B04810 - 0x160;
                    FIELD(D_01B04CD0, f32 *, 0x30) = 0.5f;
                    FIELD(D_01B04CD0, s32 *, 0x38) = 0;
                    *(void **)&frame[0x60] = D_01B04C30;
                    FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                    temp_19_2 = D_01B04570 + 0x50;
                    func_01B18468(&frame[0x60]);
                    FIELD(D_01B04C30, s32 *, 0x34) = 0;
                    FIELD(D_01B04C30, f32 *, 0x30) = 50.0f;
                    FIELD(D_01B04C30, s32 *, 0x38) = 0;
                    FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                    *(void **)&frame[0x68] = D_01B04C30;
                    *(void **)&frame[0x60] = temp_19_2;
                    *(void **)&frame[0x6C] = D_01B04570;
                    func_01B11CE0(&frame[0x60]);
                    FIELD(temp_19_2, f32 *, 0x30) = 120.0f;
                    FIELD(temp_19_2, f32 *, 0x34) = 0.5f;
                    FIELD(temp_19_2, f32 *, 0x38) = 60.0f;
                    FIELD(FIELD(D_01B05360, void **, 0x144), f32 *, 0x2C) = 0.126f;
                    FIELD(D_01B04510, u8 **, 0x4C) = temp_19_2;
                    FIELD(D_01B05360, u8 **, 0x140) = (u8 *)(D_01B04C30 + 0x50);
                    FIELD(D_01B05360, u8 **, 0x148) = D_01B05120;
                    FIELD(D_01B04570, u8 **, 0x40) = D_01B04CD0;
                    *(u8 *)&frame[0x65] = D_01B00964;
                    *(void **)&frame[0x60] = D_01B05360;
                    func_01B19840(&frame[0x60]);
                    *(void **)&frame[0x60] = D_01B061D0 + 0x100;
                    FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                    *(void **)&frame[0x68] = D_01B05360;
                    *(u32 *)&frame[0x6C] = (u32)D_01B1EB7C;
                    FIELD(&frame[0x60], u8 **, 0x10) = D_01B1EB50;
                    FIELD(&frame[0x60], s32 *, 0x14) = 4;
                    func_01B1C790(&frame[0x60]);
                    goto block_122;
                }
                goto block_126;
            }
            goto block_126;
        case 0x29:
            if (func_001CE1A8((s32)D_01B00B90) != 0) {
                func_001CE050((s32)D_01B00B90, 0xDD);
                FIELD(object, s32 *, 0x30) = 0;
                FIELD(object, u32 *, 0x18) = 0x46U;
                var_4 = 0;
            } else {
                goto block_126;
            }
            break;
        case 0x32:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x14) {
                var_3 = 0x19A;
            block_121:
                D_01B0ACC0 = var_3;
                goto block_122;
            }
            break;
        case 0x33:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x1E) {
                func_002D02E8(D_01B00960, 0xA, 0xB, 2);
                func_001CE050((s32)D_01B00B90, 0xDC);
                var_4 = 0;
                FIELD(object, s32 *, 0x30) = 0;
                goto block_93;
            }
            break;
        case 0x34:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x21) {
                temp_19_3 = D_01B04DC0 + 0xC0;
                func_002DD0B0(D_01B04DC0 + 0x20, (void *)D_01B04630);
                *(void **)&frame[0x60] = temp_19_3;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                temp_23_3 = D_01B04DC0 + 0x210;
                func_01B17A08(&frame[0x60]);
                FIELD(temp_19_3, f32 *, 0x20) = 1.0f;
                FIELD(temp_19_3, f32 *, 0x24) = 1.0f;
                FIELD(temp_19_3, f32 *, 0x28) = 1.0f;
                FIELD(temp_19_3, f32 *, 0x2C) = 0.06f;
                *(void **)&frame[0x60] = D_01B05180;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B18B00(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B054B0;
                FIELD(D_01B05180, s32 *, 0x20) = (s32)FIELD(D_01B05120, s32 *, 0x20);
                FIELD(D_01B05180, s32 *, 0x24) = (s32)(FIELD(D_01B05120, s32 *, 0x24) + 0x8000);
                FIELD(D_01B05180, s32 *, 0x28) = (s32)FIELD(D_01B05120, s32 *, 0x28);
                *(void **)&frame[0x74] = temp_19_3;
                FIELD(&frame[0x60], u8 **, 8) = D_01B00D30;
                temp_19_4 = D_01B063D0 + 0x100;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                *(void **)&frame[0x6C] = D_01B04DC0;
                *(void **)&frame[0x70] = D_01B05180;
                func_01B197B8(&frame[0x60]);
                *(u32 *)&frame[0x6C] = (u32)D_01B1EB7C;
                FIELD(&frame[0x60], s32 *, 0x14) = 6;
                FIELD(D_01B054B0, s8 *, 0x14C) = 1;
                *(void **)&frame[0x60] = D_01B063D0;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                *(void **)&frame[0x68] = D_01B054B0;
                FIELD(&frame[0x60], u8 **, 0x10) = D_01B1EB50;
                func_01B1C790(&frame[0x60]);
                *(void **)&frame[0x60] = temp_23_3;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B17A08(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B059F0;
                FIELD(temp_23_3, f32 *, 0x2C) = 0.06f;
                FIELD(&frame[0x60], u8 **, 8) = D_01B00D30;
                *(void **)&frame[0x74] = temp_23_3;
                FIELD(temp_23_3, f32 *, 0x20) = 1.0f;
                FIELD(temp_23_3, f32 *, 0x24) = 1.0f;
                FIELD(temp_23_3, f32 *, 0x28) = 1.0f;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                *(void **)&frame[0x6C] = D_01B04610;
                FIELD(&frame[0x60], u8 **, 0x10) = (u8 *)D_01B00D00;
                func_01B197B8(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B065D0;
                *(u32 *)&frame[0x6C] = (u32)D_01B1EB7C;
                *(void **)&frame[0x68] = D_01B059F0;
                FIELD(&frame[0x60], s32 *, 0x14) = 3;
                FIELD(D_01B059F0, s8 *, 0x14C) = 1;
                FIELD(&frame[0x60], u8 **, 0x10) = D_01B1EB50;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                func_01B1C790(&frame[0x60]);
                *(void **)&frame[0x68] = D_01B04C80;
                *(void **)&frame[0x60] = D_01B04650;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B11F30(&frame[0x60]);
                func_002DD0B0(D_01B04650 + 0x30, D_01B054B0 - 0x1D0);
                FIELD(D_01B05210, u8 **, 0x140) = D_01B04650;
                FIELD(D_01B04650, f32 *, 0x48) = 0.35f;
                *(void **)&frame[0x60] = D_01B044F0;
                FIELD(&frame[0x60], u8 **, 8) = (u8 *)0xFF;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                func_01B0F810(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B04EE0;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B17A08(&frame[0x60]);
                FIELD(D_01B04EE0, s32 *, 0x20) = 0;
                FIELD(D_01B04EE0, f32 *, 0x28) = 5.0f;
                FIELD(D_01B04EE0, s32 *, 0x24) = 0;
                FIELD(D_01B04EE0, f32 *, 0x2C) = 1.0f;
                *(void **)&frame[0x60] = D_01B05150;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B18B00(&frame[0x60]);
                FIELD(D_01B05150, s32 *, 0x20) = 0x4000;
                FIELD(D_01B05150, s32 *, 0x24) = 0;
                FIELD(D_01B05150, s32 *, 0x28) = 0;
                *(void **)&frame[0x60] = D_01B04F10;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B17A08(&frame[0x60]);
                *(void **)&frame[0x68] = D_01B05360;
                FIELD(D_01B04F10, f32 *, 0x2C) = 1.08f;
                *(void **)&frame[0x6C] = D_01B04EE0;
                *(void **)&frame[0x70] = D_01B05150;
                *(void **)&frame[0x74] = D_01B04F10;
                FIELD(D_01B04F10, f32 *, 0x20) = 1.0f;
                FIELD(D_01B04F10, f32 *, 0x24) = 1.0f;
                FIELD(D_01B04F10, f32 *, 0x28) = 1.0f;
                *(void **)&frame[0x60] = D_01B058A0;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B197B8(&frame[0x60]);
                FIELD(D_01B058A0, s8 *, 0x14C) = 1;
                *(u32 *)&frame[0x6C] = (u32)D_01B1EB7C;
                *(void **)&frame[0x68] = D_01B058A0;
                FIELD(&frame[0x60], u8 **, 0x10) = D_01B1EB50;
                FIELD(&frame[0x60], s32 *, 0x14) = 7;
                *(void **)&frame[0x60] = temp_19_4;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                func_01B1C790(&frame[0x60]);
                *(void **)&frame[0x60] = temp_19_4;
                FIELD(temp_19_4, u8 **, 0xE0) = D_01B009C0;
                FIELD(&frame[0x60], u8 **, 4) = (u8 *)0x21;
                func_01B1C6B0(&frame[0x60]);
                FIELD(&frame[0x60], u8 **, 8) = D_01B00CA0;
                FIELD(&frame[0x60], u8 **, 0xC) = D_01B00D00;
                FIELD(&frame[0x60], u8 **, 0x10) = D_01B00CD0;
                *(void **)&frame[0x60] = D_01B046B0;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B1B070(&frame[0x60]);
                FIELD(D_01B046B0, void **, 0x150) = func_001B4EA8((u32)D_01B00B90, 0);
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                *(void **)&frame[0x68] = D_01B04650;
                FIELD(D_01B046B0, s32 *, 0x154) = 0;
                *(void **)&frame[0x60] = D_01B04570;
                *(void **)&frame[0x6C] = NULL;
                func_01B11CE0(&frame[0x60]);
                FIELD(D_01B04570, f32 *, 0x30) = 30.0f;
                FIELD(D_01B04570, f32 *, 0x34) = 1.0f;
                FIELD(D_01B04570, f32 *, 0x38) = 2.0f;
                func_00282060(D_01B011D0, 2, 0x80);
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                *(void **)&frame[0x68] = D_01B04570;
                *(void **)&frame[0x6C] = D_01B04610;
                *(void **)&frame[0x70] = D_01B011D0;
                *(void **)&frame[0x74] = D_01B00970;
                *(void **)&frame[0x78] = D_01B046B0;
                *(void **)&frame[0x60] = D_01B04510;
                func_01B119D8(&frame[0x60]);
                D_01B0ACC0 = 0x190;
                FIELD(D_01B04510, u8 *, 0x34) = (u8)(FIELD(D_01B04510, u8 *, 0x34) | 0x18);
                FIELD(D_01B04510, u8 *, 0x54) = (u8)(FIELD(D_01B04510, u8 *, 0x54) | 1);
                FIELD(object, u32 *, 0x18) = 0x28U;
                goto block_126;
            }
            break;
        case 0x3C:
            if (FIELD(object, s32 *, 0x30) >= 0x75) {
                *(void **)&frame[0x60] = D_01B04A30;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                func_01B12918(&frame[0x60]);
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
                func_01B12B20(&frame[0x60]);
                FIELD(object, s32 *, 0x30) = 0;
                FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
            block_58:
            }
            var_4_2 = D_01B00B90;
            if (func_001CE1A8((s32)D_01B00B90) != 0) {
                var_5 = 0xDB;
                goto block_92;
            }
            goto block_126;
        case 0x3D:
            goto block_58;
        case 0x3E:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 8) {
                FIELD(D_01B04A30, f32 *, 0x20) = 255.0f;
                FIELD(D_01B04A30, f32 *, 0x3C) = 128.0f;
                *(void **)&frame[0x60] = D_01B04A30;
                FIELD(&frame[0x60], u8 **, 4) = (u8 *)0x3D638E39;
                D_01B0ACC0 = 0xB4;
                FIELD(D_01B04A30, f32 *, 0x28) = 255.0f;
                FIELD(D_01B04A30, f32 *, 0x24) = 255.0f;
                FIELD(D_01B04A30, f32 *, 0x2C) = 128.0f;
                FIELD(D_01B04A30, f32 *, 0x38) = 0.0f;
                FIELD(D_01B04A30, f32 *, 0x34) = 0.0f;
                FIELD(D_01B04A30, f32 *, 0x30) = 0.0f;
                FIELD(&frame[0x60], u8 **, 8) = (u8 *)1;
                func_01B12B20(&frame[0x60]);
                *(void **)&frame[0x90] = D_01B042B0;
                func_01B121B0(&frame[0x90]);
                *(void **)&frame[0x60] = temp_18;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B17A08(&frame[0x60]);
                FIELD(temp_18, f32 *, 0x24) = 0.0f;
                FIELD(temp_18, f32 *, 0x28) = -5.0f;
                FIELD(temp_18, f32 *, 0x20) = 0.0f;
                FIELD(temp_18, f32 *, 0x2C) = 1.0f;
                *(void **)&frame[0x60] = temp_19;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B17A08(&frame[0x60]);
                FIELD(temp_19, f32 *, 0x28) = 1.0f;
                FIELD(temp_19, f32 *, 0x2C) = 0.05f;
                *(void **)&frame[0x6C] = temp_18;
                *(void **)&frame[0x68] = D_01B05600;
                FIELD(&frame[0x60], u8 **, 0x10) = D_01B00D00;
                *(void **)&frame[0x74] = temp_19;
                FIELD(temp_19, f32 *, 0x20) = 1.0f;
                FIELD(temp_19, f32 *, 0x24) = 1.0f;
                *(void **)&frame[0x60] = D_01B06080;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B197B8(&frame[0x60]);
                FIELD(D_01B06080, s8 *, 0x14C) = 1;
                *(void **)&frame[0x60] = D_01B069D0;
                *(void **)&frame[0x68] = D_01B06080;
                *(u32 *)&frame[0x6C] = (u32)D_01B1EB7C;
                FIELD(&frame[0x60], s32 *, 0x14) = 0xA;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                FIELD(&frame[0x60], u8 **, 0x10) = D_01B1EB50;
                func_01B1C790(&frame[0x60]);
                *(void **)&frame[0x68] = func_001B4EA8((u32)D_01B00B90, 0);
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                FIELD(&frame[0x60], u8 **, 0xC) = (u8 *)0xE;
                *(void **)&frame[0x60] = D_01B04610;
                func_01B17ED8(&frame[0x60]);
                *(void **)&frame[0x94] = D_01B061D0;
                func_01B1C8E8(&frame[0x94]);
                *(void **)&frame[0x98] = D_01B061D0;
                func_01B1C7E0(&frame[0x98]);
                FIELD(D_01B05210, u8 **, 0x140) = D_01B04610;
                FIELD(D_01B04DF0, f32 *, 0x2C) = 0.025f;
                *(void **)&frame[0x60] = D_01B061D0;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                *(void **)&frame[0x68] = D_01B05210;
                *(u32 *)&frame[0x6C] = (u32)D_01B1EB7C;
                FIELD(&frame[0x60], u8 **, 0x10) = D_01B1EB50;
                FIELD(&frame[0x60], s32 *, 0x14) = 2;
                func_01B1C790(&frame[0x60]);
                var_2_2 = 0x32;
                goto block_89;
            }
            break;
        case 0x46:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x28) {
                D_01B0ACC0 = 0x2BC;
                func_00298F38(FIELD(D_01B04B90, s32 *, 0x58));
                func_0014D3F0(7, 1, func_002B49A0(D_01B00960, 5, 0));
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                FIELD(&frame[0x60], u8 **, 8) = D_01B00D30;
                *(void **)&frame[0x6C] = D_01B04C80;
                *(u32 *)&frame[0x70] = (u32)D_01B00960;
                FIELD(&frame[0x60], s32 *, 0x14) = 2;
                *(void **)&frame[0x60] = D_01B0ABC0;
                func_01B1BF20(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B0ABC0;
                *(void **)&frame[0x64] = NULL;
                func_01B1BEE8(&frame[0x60]);
                goto block_122;
            }
            break;
        case 0x47:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x36) {
                *(void **)&frame[0x64] = NULL;
                *(void **)&frame[0x60] = D_01B04B90;
                func_01B13808(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B04B90;
                FIELD(&frame[0x60], u8 **, 4) = (u8 *)1;
                func_01B13728(&frame[0x60]);
                *(void **)&frame[0x60] = temp_23;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B17A08(&frame[0x60]);
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                FIELD(temp_23, f32 *, 0x2C) = 0.060000002f;
                FIELD(&frame[0x60], u8 **, 8) = D_01B00D30;
                *(void **)&frame[0x6C] = D_01B04CD0;
                *(void **)&frame[0x70] = D_01B05120;
                *(void **)&frame[0x74] = temp_23;
                FIELD(temp_23, f32 *, 0x20) = 1.0f;
                FIELD(temp_23, f32 *, 0x24) = 1.0f;
                FIELD(temp_23, f32 *, 0x28) = 1.0f;
                *(void **)&frame[0x60] = temp_22;
                func_01B197B8(&frame[0x60]);
                FIELD(temp_22, s8 *, 0x14C) = 1;
                *(void **)&frame[0x60] = D_01B068D0;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                *(void **)&frame[0x68] = temp_22;
                *(u32 *)&frame[0x6C] = (u32)D_01B1EB7C;
                FIELD(&frame[0x60], u8 **, 0x10) = D_01B1EB50;
                FIELD(&frame[0x60], s32 *, 0x14) = 9;
                func_01B1C790(&frame[0x60]);
                FIELD(object, f32 *, 0x20) = 1.0f;
                FIELD(object, f32 *, 0x24) = 0.01f;
                FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
                goto block_126;
            }
            break;
        case 0x48:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x70) {
                FIELD(object, u32 *, 0x18) = (u32)(state + 1);
            }
        block_81:
            temp_f1 = FIELD(object, f32 *, 0x20) * 0.95f;
            FIELD(object, f32 *, 0x20) = temp_f1;
            FIELD(D_01B04F70, f32 *, 0x28) = (f32)(FIELD(D_01B04F70, f32 *, 0x28) - temp_f1);
            if (var_4 >= 0x74) {
                var_2_2 = 0x14;
                goto block_89;
            }
            break;
        case 0x49:
            var_4 = FIELD(object, s32 *, 0x30);
            goto block_81;
        case 0x50:
            *(void **)&frame[0x64] = D_01B04F70 + 0x20;
            *(void **)&frame[0x60] = D_01B04AF0;
            func_01B13E28(&frame[0x60]);
            D_01B0ACC0 = 0x320;
            FIELD(D_01B051B0, s32 *, 0x20) = 0;
            var_4 = 0;
            FIELD(object, s32 *, 0x30) = 0;
            FIELD(D_01B04F70, f32 *, 0x24) = (f32)(FIELD(D_01B04F70, f32 *, 0x24) - 60.0f);
            FIELD(D_01B04F70, f32 *, 0x28) = (f32)(FIELD(D_01B04F70, f32 *, 0x28) + 160.0f);
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
            break;
        case 0x51:
            FIELD(D_01B04F70, f32 *, 0x28) = (f32)(FIELD(D_01B04F70, f32 *, 0x28) - 6.0f);
            if (func_001CE1A8((s32)D_01B00B90) != 0) {
                FIELD(object, u32 *, 0x18) = 0x5AU;
            }
            goto block_126;
        case 0x5A:
            D_01B0ACC0 = 0x384;
            func_0014D3F0(7, 2, func_002B49A0(D_01B00960, 5, 0));
            goto block_122;
        case 0x5B:
            *(void **)&frame[0xA4] = D_01B062D0;
            func_01B1C8E8(&frame[0xA4]);
            *(void **)&frame[0xA8] = D_01B062D0;
            func_01B1C7E0(&frame[0xA8]);
            *(void **)&frame[0xAC] = D_01B068D0;
            func_01B1C8E8(&frame[0xAC]);
            *(void **)&frame[0xB0] = D_01B068D0;
            func_01B1C7E0(&frame[0xB0]);
            *(void **)&frame[0xB4] = D_01B065D0;
            func_01B1C8E8(&frame[0xB4]);
            *(void **)&frame[0xB8] = D_01B065D0;
            func_01B1C7E0(&frame[0xB8]);
            *(void **)&frame[0xBC] = D_01B04510;
            func_01B11C78(&frame[0xBC]);
            *(void **)&frame[0xC0] = D_01B04510;
            func_01B11A98(&frame[0xC0]);
            FIELD(D_01B00FF0, f32 *, 0x28) = 30.0f;
            FIELD(D_01B00FF0, s32 *, 0x20) = 0;
            FIELD(D_01B00FF0, s32 *, 0x24) = 0;
            func_001CE050((s32)D_01B00B90, 0xDF);
            func_00110A88(FIELD(D_01B04AF0, s32 *, 0x58), 0);
            *(void **)&frame[0xC4] = D_01B04AF0;
            func_01B13648(&frame[0xC4]);
            FIELD(D_01B04F70, f32 *, 0x2C) = 1.0f;
            FIELD(D_01B04F70, s32 *, 0x20) = 0xC1200000;
            FIELD(D_01B04F70, f32 *, 0x28) = -60.0f;
            FIELD(D_01B051B0, s32 *, 0x20) = 0;
            FIELD(D_01B04F70, f32 *, 0x24) = 0.0f;
            func_001CE050(D_01B00B84, 0xB3);
            func_00110A88(FIELD(D_01B04B90, s32 *, 0x58), 0);
            var_4 = 0;
            FIELD(object, s32 *, 0x30) = 0;
            goto block_123;
        case 0x5C:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x20) {
                *(void **)&frame[0x60] = D_01B04F40;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                func_01B17A08(&frame[0x60]);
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
                var_3_2 = D_01B00F70;
                do {
                    *(void **)&frame[0x60] = var_18;
                    FIELD(&frame[0x60], u8 **, 4) = var_3_2;
                    var_23 += 1;
                    func_01B17A08(&frame[0x60]);
                    *(void **)&frame[0x68] = var_19;
                    *(u32 *)&frame[0x64] = *var_22;
                    *(void **)&frame[0x60] = D_01B04B90;
                    var_22 += 4;
                    func_01B13AA8(&frame[0x60]);
                    FIELD(var_19, f32 *, 0xC) = 1.0f;
                    *(void **)&frame[0x60] = var_17;
                    *(void **)&frame[0x6C] = var_18;
                    FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                    FIELD(&frame[0x60], u8 **, 8) = D_01B00D30;
                    FIELD(&frame[0x60], u8 **, 0x10) = D_01B00D00;
                    var_19 += 0x30;
                    *(void **)&frame[0x74] = D_01B04F40;
                    var_18 += 0x30;
                    func_01B197B8(&frame[0x60]);
                    FIELD(var_17, s8 *, 0x14C) = 1;
                    *(void **)&frame[0x60] = var_21;
                    *(void **)&frame[0x68] = var_17;
                    *(u32 *)&frame[0x6C] = (u32)D_01B1EB7C;
                    FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                    FIELD(&frame[0x60], u8 **, 0x10) = D_01B1EB50;
                    var_21 += 0x100;
                    FIELD(&frame[0x60], s32 *, 0x14) = 5;
                    var_17 += 0x150;
                    func_01B1C790(&frame[0x60]);
                    var_3_2 = (u8 *)D_01B00000;
                } while (var_23 < 2);
                var_4 = 0;
                FIELD(object, s32 *, 0x30) = 0;
                goto block_123;
            }
            break;
        case 0x5D:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x35) {
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                *(void **)&frame[0x68] = D_01B05210;
                FIELD(&frame[0x60], u8 **, 0xC) = D_01B00CA0;
                *(u32 *)&frame[0x70] = (u32)D_01B00960;
                FIELD(&frame[0x60], s32 *, 0x14) = 5;
                *(void **)&frame[0x60] = D_01B0AC68;
                func_01B1BF20(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B0AC68;
                *(void **)&frame[0x64] = NULL;
                func_01B1BEE8(&frame[0x60]);
                goto block_122;
            }
            break;
        case 0x5E:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x3C) {
                FIELD(D_01B04CD0, f32 *, 0x34) = 2.5f;
                FIELD(D_01B04DF0, f32 *, 0x2C) = 0.122499995f;
                FIELD(D_01B04DF0, f32 *, 0x28) = 1.0f;
                *(void **)&frame[0x60] = D_01B061D0;
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                *(u32 *)&frame[0x6C] = (u32)D_01B1EB7C;
                FIELD(&frame[0x60], u8 **, 0x10) = D_01B1EB50;
                FIELD(&frame[0x60], s32 *, 0x14) = 8;
                FIELD(D_01B05210, u8 **, 0x140) = D_01B04CD0;
                FIELD(D_01B04DF0, f32 *, 0x20) = 1.0f;
                FIELD(D_01B04DF0, f32 *, 0x24) = 1.0f;
                *(void **)&frame[0x68] = D_01B05210;
                func_01B1C790(&frame[0x60]);
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                *(void **)&frame[0x68] = D_01B05210;
                FIELD(&frame[0x60], u8 **, 0xC) = D_01B00CA0;
                *(u32 *)&frame[0x70] = (u32)D_01B00960;
                FIELD(&frame[0x60], s32 *, 0x14) = 4;
                *(void **)&frame[0x60] = D_01B0AC30;
                func_01B1BF20(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B0AC30;
                *(void **)&frame[0x64] = NULL;
                func_01B1BEE8(&frame[0x60]);
                goto block_122;
            }
            break;
        case 0x5F:
            var_4 = FIELD(object, s32 *, 0x30);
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
                func_01B16F60(&frame[0x60]);
                goto block_122;
            }
            break;
        case 0x60:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0x7D) {
                FIELD(object, u32 *, 0x18) = 0x2710U;
                goto loop_2;
            }
            break;
        case 0x64:
            var_2_2 = 0x65;
            goto block_89;
        case 0x65:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 > 0) {
                FIELD(D_01B00FF0, f32 *, 0x28) = -50.0f;
                FIELD(D_01B00FF0, s32 *, 0x20) = 0;
                FIELD(D_01B00FF0, s32 *, 0x24) = 0xC2480000;
                func_001CE050((s32)D_01B00B90, 0xDF);
                *(void **)&frame[0x60] = D_01B062D0;
                FIELD(&frame[0x60], u8 **, 4) = (u8 *)1;
                func_01B1C6E8(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B064D0;
                FIELD(&frame[0x60], u8 **, 4) = (u8 *)1;
                func_01B1C6E8(&frame[0x60]);
                var_5 = 0xB1;
                var_4_2 = (u8)D_01B00B84;
                goto block_92;
            }
            break;
        case 0x66:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0xC) {
                FIELD(&frame[0x60], u8 **, 4) = D_01B00FB0;
                *(void **)&frame[0x60] = D_01B06AD0;
                *(void **)&frame[0x70] = D_01B04C80 + 0x20;
                *(void **)&frame[0x74] = D_01B05600 + 0xC0;
                *(void **)&frame[0x68] = NULL;
                *(u16 *)&frame[0x6C] = 0;
                *(u16 *)&frame[0x6E] = 0;
                func_01B0FEF8(&frame[0x60]);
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
                func_01B12B70(&frame[0x60]);
                FIELD(&frame[0x60], u8 **, 4) = D_01B00F70;
                FIELD(&frame[0x60], u8 **, 8) = D_01B00D30;
                *(void **)&frame[0x6C] = D_01B04C80;
                *(u32 *)&frame[0x70] = (u32)D_01B00960;
                FIELD(&frame[0x60], s32 *, 0x14) = 3;
                *(void **)&frame[0x60] = D_01B0ABF8;
                func_01B1BF20(&frame[0x60]);
                *(void **)&frame[0x60] = D_01B0ABF8;
                *(void **)&frame[0x64] = NULL;
                func_01B1BEE8(&frame[0x60]);
                goto block_122;
            }
            break;
        case 0x67:
            var_4 = FIELD(object, s32 *, 0x30);
            if (var_4 >= 0xC) {
                var_4 = 0;
                FIELD(object, f32 *, 0x20) = 2.0f;
                FIELD(object, f32 *, 0x24) = -0.5f;
                FIELD(object, u32 *, 0x18) = 0x68U;
                FIELD(object, s32 *, 0x30) = 0;
            }
            break;
        case 0x68:
            var_4 = FIELD(object, s32 *, 0x30);
            FIELD(D_01B04F70, f32 *, 0x24) =
                (f32)(FIELD(D_01B04F70, f32 *, 0x24) + FIELD(object, f32 *, 0x24));
            FIELD(D_01B04F70, f32 *, 0x28) =
                (f32)(FIELD(D_01B04F70, f32 *, 0x28) - FIELD(object, f32 *, 0x20));
            if (var_4 >= 0x1E) {
                FIELD(object, u32 *, 0x18) = 0x5AU;
                goto loop_2;
            }
            break;
        case 0x2710:
            FIELD(object, s32 *, 0x30) = 0;
            FIELD(object, u32 *, 0x18) = 0x2711U;
        block_120:
            var_3 = 0x2710;
            goto block_121;
        case 0x2711:
            goto block_120;
        case 0x2712:
            *(void **)&frame[0xC8] = D_01B061D0;
            func_01B1C8E8(&frame[0xC8]);
            *(void **)&frame[0xCC] = D_01B061D0;
            func_01B1C7E0(&frame[0xCC]);
            *(void **)&frame[0xD0] = D_01B044F0;
            func_01B0F960(&frame[0xD0]);
            *(void **)&frame[0xD4] = D_01B044F0;
            func_01B0F878();
            *(void **)&frame[0xD8] = D_01B042B0;
            func_01B12828(&frame[0xD8]);
            *(void **)&frame[0xDC] = D_01B042B0;
            func_01B12258(&frame[0xDC]);
            *(void **)&frame[0x60] = D_01B04AF0;
            FIELD(&frame[0x60], u8 **, 4) = (u8 *)&frame[0x40];
            func_01B13D80(&frame[0x60]);
            *(void **)&frame[0x60] = D_01B04AF0;
            FIELD(&frame[0x60], u8 **, 4) = (u8 *)&frame[0x40];
            func_01B13AE0(&frame[0x60]);
            *(void **)&frame[0xE0] = D_01B04AF0;
            func_01B14158(&frame[0xE0]);
            *(void **)&frame[0xE4] = D_01B04AF0;
            func_01B14050(&frame[0xE4]);
            *(void **)&frame[0x60] = D_01B04B90;
            FIELD(&frame[0x60], u8 **, 4) = (u8 *)&frame[0x40];
            func_01B13D80(&frame[0x60]);
            FIELD(&frame[0x60], u8 **, 4) = (u8 *)&frame[0x40];
            *(void **)&frame[0x60] = D_01B04B90;
            func_01B13AE0(&frame[0x60]);
            FIELD(D_01B04B90, s32 *, 0x6C) = 0;
            *(void **)&frame[0xE8] = D_01B04B90;
            func_01B14158(&frame[0xE8]);
            *(void **)&frame[0xEC] = D_01B04B90;
            func_01B14050(&frame[0xEC]);
            *(u32 *)&frame[0xF0] = *(*((s32 **)&frame[0xF4]));
            func_01B1D7E8(&frame[0xF0]);
            var_2 = 0x4E20;
            goto block_125;
        }
        FIELD(object, s32 *, 0x30) = (s32)(var_4 + 1);
        FIELD(object, s32 *, 0x2C) = (s32)(FIELD(object, s32 *, 0x2C) + 1);
    }
}