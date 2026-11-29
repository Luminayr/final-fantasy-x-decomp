/* Group 11 effect 09199. State controller at 0x01B0B098.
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
extern void func_01B0A898(void *, int);
extern void func_01B0AD98(void *);
extern void func_01B0E198(void *);
extern void func_01B0EA28(void *);
extern void func_01B0EA48(void *);
extern void func_01B0EAC8(void *);
extern void func_01B0EAE0(void *);
extern void func_01B0EC88(void *);
extern void func_01B0ED18(void *);
extern void func_01B0EE68(void *);
extern void func_01B0EEF8(void *);
extern void func_01B0F008(void *);
extern void func_01B0F608(void *);
extern void func_01B0FD50(void *);
extern void func_01B0FDD8(void *);
extern void func_01B103A8(void *);
extern void func_01B10410(void *);
extern void func_01B116C0(void *);
extern void func_01B11998(void *);
extern void func_01B11AB0(void *);
extern void func_01B11B20(void *);
extern void func_01B15578(void *);
extern void func_01B15A48(void *);
extern void func_01B160E0(void *);
extern void func_01B16D98(void *);
extern void func_01B1ADC8(void *);
extern unsigned char D_01B071D0[];
extern unsigned char D_01B07750[];
extern unsigned char D_01B07090[];
extern unsigned char D_01B06EB0[];
extern unsigned char D_01B052C0[];
extern unsigned char D_01B07420[];
extern unsigned char D_01B00D10[];
extern int D_01B00904;
extern unsigned char D_01B09DC0[];
extern unsigned char D_01B07330[];
extern unsigned char D_01B07F90[];
extern unsigned char D_01B00AB0[];
extern unsigned char D_01B00A50[];
extern unsigned char D_01B05440[];
extern unsigned char D_01B00CF0[];
extern unsigned char D_01B09BC8[];
extern float D_01B1C128;
extern unsigned char D_01B080E0[];
extern unsigned char D_01B05300[];
extern unsigned char D_01B00D30[];
extern unsigned char D_01B00A20[];
extern unsigned char D_01B06DF0[];

extern unsigned char D_01B00000[];

void ovl_09199_b098(EffectUpdate *update)
{
    u8 frame[0xC0] __attribute__((aligned(16)));
    f32 temp_f0;
    f32 temp_f3;
    f32 var_f0;
    s32 temp_2;
    s32 temp_2_3;
    s32 var_20;
    s32 var_2;
    s32 var_2_2;
    s32 var_3;
    s32 var_3_2;
    s32 var_5;
    u32 var_2_3;
    u32 state;
    u8 *temp_16;
    u8 *temp_21;
    u8 *temp_2_2;
    u8 *temp_30;
    u8 *var_16;
    u8 *var_19;
    u8 *var_3_3;
    u8 temp_4;
    void *object;

    temp_21 = D_01B07750 + 0x30;
    object = update->object;
    state = FIELD(object, u32 *, 0x18);
    temp_30 = D_01B071D0 + 0x50;
    switch (state) {
    default:
        var_3 = FIELD(object, s32 *, 0x38);
        break;
    case 0x0:
    block_66:
        var_3 = FIELD(object, s32 *, 0x38);
        FIELD(object, u32 *, 0x18) = (u32)(state + 1);
        break;
    case 0x1:
        var_3 = FIELD(object, s32 *, 0x38);
        break;
    case 0x64:
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        *(u32 *)&frame[0x78] = (u32)D_01B00904;
        *(void **)&frame[0x70] = D_01B07090;
        *(u8 *)&frame[0x7C] = 0;
        func_01B11B20(&frame[0x70]);
        func_01B0A898(D_01B09DC0, (s32)D_01B07090);
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        *(void **)&frame[0x70] = D_01B07330;
        func_01B15578(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B07090;
        *(void **)&frame[0x74] = D_01B07420 - 0xD0;
        func_01B11998(&frame[0x70]);
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        FIELD(D_01B07330, f32 *, 0x2C) = 1.0f;
        *(void **)&frame[0x70] = D_01B07750;
        func_01B160E0(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B07090;
        *(void **)&frame[0x74] = D_01B07750 + 0x20;
        func_01B11AB0(&frame[0x70]);
        *(void **)&frame[0x8C] = D_01B07330;
        *(void **)&frame[0x80] = D_01B07F90;
        FIELD(&frame[0x80], u8 **, 4) = D_01B00D10;
        FIELD(&frame[0x80], u8 **, 8) = D_01B00AB0;
        *(void **)&frame[0x90] = D_01B07750;
        FIELD(&frame[0x80], u8 **, 0x14) = D_01B00A50;
        func_01B16D98(&frame[0x80]);
        *(void **)&frame[0x70] = D_01B07090;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)0xB8;
        func_01B116C0(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B05440;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00CF0;
        *(u32 *)&frame[0x78] = (u32)D_01B00904;
        *(u32 *)&frame[0x7C] = 0;
        *(u8 *)&frame[0x80] = 0;
        func_01B0E198(&frame[0x70]);
        func_01B0AD98(D_01B09BC8);
        var_16 = func_001E4F58(0x10, &frame[0xA0]);
        var_3_2 = 0;
        if ((*((s32 *)&frame[0xA0])) > 0) {
            do {
                temp_4 = *var_16;
                if (temp_4 != D_01B00904) {
                    var_5 = 0;
                    if (FIELD(D_01B05440, s32 *, 0x1710) > 0) {
                        var_20 = var_3_2 + 1;
                        var_19 = var_16 + 1;
                        var_3_3 = D_01B05440;
                    loop_37:
                        var_5 += 1;
                        if (temp_4 != FIELD((var_3_3 + (var_5 * 0x290)), s32 *, 0x104)) {
                            var_3_3 = (u8 *)D_01B00000;
                            if (var_5 >= FIELD(D_01B05440, s32 *, 0x1710)) {
                                goto block_41;
                            }
                            goto loop_37;
                        }
                    } else {
                        var_20 = var_3_2 + 1;
                        var_19 = var_16 + 1;
                    block_41:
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
    block_51:
        *(void **)&frame[0x70] = D_01B07420;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        func_01B15578(&frame[0x70]);
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        FIELD(D_01B07420, f32 *, 0x20) = -10.0f;
        FIELD(D_01B07420, f32 *, 0x24) = -18.0f;
        FIELD(D_01B07420, f32 *, 0x28) = (f32)D_01B1C128;
        FIELD(D_01B07420, f32 *, 0x2C) = 1.0f;
        *(void **)&frame[0x70] = temp_21;
        func_01B160E0(&frame[0x70]);
        *(void **)&frame[0x7C] = D_01B07420;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        FIELD(temp_21, s32 *, 0x24) = -0x2000;
        *(void **)&frame[0x80] = temp_21;
        FIELD(&frame[0x70], u8 **, 0x14) = D_01B00A50;
        FIELD(temp_21, s32 *, 0x20) = 0;
        FIELD(temp_21, s32 *, 0x28) = 0;
        *(void **)&frame[0x70] = D_01B080E0;
        *(void **)&frame[0x78] = D_01B07F90;
        func_01B16D98(&frame[0x70]);
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        *(void **)&frame[0x78] = D_01B07F90;
        *(void **)&frame[0x70] = temp_30;
        func_01B15A48(&frame[0x70]);
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        FIELD(temp_30, f32 *, 0x30) = (f32)FIELD(D_01B07420, f32 *, 0x20);
        FIELD(temp_30, f32 *, 0x34) = (f32)FIELD(D_01B07420, f32 *, 0x24);
        FIELD(temp_30, f32 *, 0x38) = (f32)FIELD(D_01B07420, f32 *, 0x28);
        *(void **)&frame[0x78] = D_01B080E0;
        *(void **)&frame[0x70] = D_01B071D0;
        func_01B15A48(&frame[0x70]);
        FIELD(D_01B071D0, f32 *, 0x38) = -40.0f;
        FIELD(D_01B071D0, f32 *, 0x30) = 0.0f;
        FIELD(D_01B071D0, f32 *, 0x34) = 0.0f;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D10;
        FIELD(&frame[0x70], f32 *, 8) = 600.0f;
        *(void **)&frame[0x70] = D_01B05300;
        func_01B0EEF8(&frame[0x70]);
        *(void **)&frame[0x74] = NULL;
        *(void **)&frame[0x70] = D_01B05300;
        func_01B0EAC8(&frame[0x70]);
        *(void **)&frame[0x74] = temp_30;
        *(void **)&frame[0x70] = D_01B05300;
        func_01B0EA28(&frame[0x70]);
        *(void **)&frame[0x74] = D_01B071D0;
        *(void **)&frame[0x70] = D_01B05300;
        func_01B0EA48(&frame[0x70]);
        FIELD(object, s32 *, 0x38) = 0;
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        var_3 = FIELD(object, s32 *, 0x38);
        var_2_2 = var_3 < 0x10;
    block_52:
        if (var_2_2 == 0) {
            var_3 = 0;
            FIELD(object, f32 *, 0x1C) = (f32)FIELD(D_01B071D0, f32 *, 0x38);
            FIELD(object, f32 *, 0x20) = 10.0f;
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
            FIELD(object, f32 *, 0x24) = 10.0f;
            FIELD(object, s32 *, 0x38) = 0;
        }
        break;
    case 0x65:
        goto block_51;
    case 0x66:
        var_3 = FIELD(object, s32 *, 0x38);
        var_2_2 = var_3 < 0x10;
        goto block_52;
    case 0x67:
        var_3 = FIELD(object, s32 *, 0x38);
        FIELD(temp_30, f32 *, 0x34) = (f32)(FIELD(temp_30, f32 *, 0x34) - 1.0f);
        FIELD(D_01B071D0, f32 *, 0x38) =
            (f32)((FIELD(object, f32 *, 0x1C) - FIELD(object, f32 *, 0x20)) +
                  FIELD(object, f32 *, 0x24));
        FIELD(object, f32 *, 0x24) = (f32)(FIELD(object, f32 *, 0x24) * 0.9f);
        if (var_3 >= 0x14) {
            var_2_3 = 0x68;
        block_58:
            FIELD(object, s32 *, 0x38) = 0;
            FIELD(object, u32 *, 0x18) = var_2_3;
            var_3 = 0;
        }
        break;
    case 0x68:
        var_3 = FIELD(object, s32 *, 0x38);
        if (var_3 >= 0xA) {
            var_2_3 = state + 1;
            goto block_58;
        }
        break;
    case 0x69:
        *(void **)&frame[0x70] = D_01B06EB0;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00D30;
        FIELD(&frame[0x70], u8 **, 8) = D_01B00A20;
        FIELD(&frame[0x70], u8 **, 0xC) = D_01B00AB0;
        func_01B0FD50(&frame[0x70]);
        FIELD(D_01B06EB0, f32 *, 0x30) = 128.0f;
        FIELD(D_01B06EB0, f32 *, 0x2C) = 96.0f;
        *(void **)&frame[0x70] = D_01B06EB0;
        FIELD(&frame[0x70], u8 **, 0xC) = (u8 *)0x3D0D3DCB;
        FIELD(D_01B06EB0, f32 *, 0x28) = 128.0f;
        FIELD(D_01B06EB0, f32 *, 0x24) = 128.0f;
        FIELD(D_01B06EB0, f32 *, 0x20) = 128.0f;
        FIELD(D_01B06EB0, f32 *, 0x38) = 128.0f;
        FIELD(D_01B06EB0, f32 *, 0x34) = 128.0f;
        FIELD(D_01B06EB0, s32 *, 0x3C) = 0;
        FIELD(D_01B06EB0, f32 *, 0x60) = 1.0f;
        FIELD(D_01B06EB0, f32 *, 0x64) = 1.0f;
        *(void **)&frame[0x74] = NULL;
        FIELD(&frame[0x70], u8 **, 8) = (u8 *)0x3D0D3DCB;
        func_01B10410(&frame[0x70]);
        FIELD(D_01B07420, f32 *, 0x20) = 0.0f;
        FIELD(D_01B071D0, f32 *, 0x38) = -10.0f;
        FIELD(temp_30, f32 *, 0x34) = -1.0f;
        FIELD(temp_30, f32 *, 0x38) = -10.0f;
        FIELD(D_01B07420, f32 *, 0x24) = -1.0f;
        FIELD(D_01B07420, f32 *, 0x28) = -10.0f;
        FIELD(temp_30, f32 *, 0x30) = (f32)FIELD(D_01B07420, f32 *, 0x20);
        FIELD(D_01B071D0, f32 *, 0x30) = (f32)FIELD(D_01B07420, f32 *, 0x20);
        FIELD(D_01B071D0, f32 *, 0x34) = (f32)FIELD(D_01B07420, f32 *, 0x20);
        FIELD(object, f32 *, 0x1C) = 60.0f;
        FIELD(object, f32 *, 0x20) = 1.0f;
        *(float *)&frame[0x40] = FIELD(D_01B07420, f32 *, 0x20);
        FIELD(temp_21, s32 *, 0x24) = -0x1000;
        FIELD(temp_21, s32 *, 0x28) = 0;
        *(float *)&frame[0x44] = FIELD(object, f32 *, 0x1C);
        *(float *)&frame[0x48] = FIELD(D_01B07420, f32 *, 0x20);
        *(void **)&frame[0x70] = D_01B05300;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        FIELD(temp_21, s32 *, 0x20) = 0;
        func_01B0ED18(&frame[0x70]);
    block_84:
        var_3 = FIELD(object, s32 *, 0x38);
    block_85:
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        break;
    case 0x6A:
        *(u32 *)&frame[0x40] = 0.0f;
        temp_f0 = func_001ACED8() - 0.99f;
        *(void **)&frame[0x70] = D_01B05300;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        *(u32 *)&frame[0x48] = 0.0f;
        *(float *)&frame[0x44] =
            FIELD(object, f32 *, 0x1C) + (temp_f0 * 10.0f * FIELD(object, f32 *, 0x20));
        func_01B0ED18(&frame[0x70]);
        var_3 = FIELD(object, s32 *, 0x38);
        FIELD(object, f32 *, 0x20) = (f32)(FIELD(object, f32 *, 0x20) * 0.98f);
        break;
    case 0x96:
        FIELD(object, u32 *, 0x18) = 0x97U;
    block_62:
        FIELD(D_01B080E0, s8 *, 0x14C) = 1;
        FIELD(temp_30, f32 *, 0x34) = -20.0f;
        FIELD(temp_30, f32 *, 0x38) = 0.0f;
        FIELD(D_01B07420, f32 *, 0x20) = 15.0f;
        FIELD(D_01B07420, f32 *, 0x24) = -1.0f;
        FIELD(D_01B07420, f32 *, 0x28) = 0.0f;
        FIELD(D_01B071D0, f32 *, 0x38) = -50.0f;
        FIELD(temp_30, f32 *, 0x30) = 0.0f;
        FIELD(D_01B071D0, f32 *, 0x30) = 0.0f;
        FIELD(D_01B071D0, f32 *, 0x34) = 0.0f;
        FIELD(object, f32 *, 0x24) = 0.0f;
        *(u32 *)&frame[0x40] = 0.0f;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        FIELD(temp_21, s32 *, 0x24) = -0x800;
        *(float *)&frame[0x44] = FIELD(object, f32 *, 0x24);
        FIELD(temp_21, s32 *, 0x20) = 0;
        FIELD(temp_21, s32 *, 0x28) = 0;
        *(u32 *)&frame[0x48] = 0.0f;
        *(void **)&frame[0x70] = D_01B05300;
        func_01B0ED18(&frame[0x70]);
        FIELD(object, u8 **, 0x3C) = NULL;
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
    block_64:
        FIELD(temp_21, s32 *, 0x20) = (s32)(FIELD(temp_21, s32 *, 0x20) - 0x14);
        FIELD(temp_21, s32 *, 0x24) = (s32)(FIELD(temp_21, s32 *, 0x24) + 0x80);
        *(void **)&frame[0x70] = D_01B05300;
        temp_2_2 = FIELD(object, u8 **, 0x3C) - 0x10;
        FIELD(object, u8 **, 0x3C) = temp_2_2;
        FIELD(D_01B071D0, f32 *, 0x38) = (f32)(FIELD(D_01B071D0, f32 *, 0x38) - 0.3f);
        *(void **)&frame[0x74] = temp_2_2;
        func_01B0EC88(&frame[0x70]);
        *(u32 *)&frame[0x40] = 0.0f;
        FIELD(&frame[0x70], f32 **, 4) = (float *)&frame[0x40];
        *(void **)&frame[0x70] = D_01B05300;
        *(float *)&frame[0x44] = FIELD(object, f32 *, 0x24);
        *(u32 *)&frame[0x48] = 0.0f;
        func_01B0ED18(&frame[0x70]);
    block_88:
        var_3 = FIELD(object, s32 *, 0x38);
        break;
    case 0x97:
        goto block_62;
    case 0x98:
        goto block_64;
    case 0xA0:
        FIELD(object, u32 *, 0x18) = 0xA1U;
        state = 0xA1;
        goto block_66;
    case 0xA1:
        goto block_66;
    case 0xB4:
        FIELD(object, u32 *, 0x18) = 0xB5U;
    block_74:
        temp_f3 = FIELD(object, f32 *, 0x1C) + 1.5f;
        FIELD(object, f32 *, 0x1C) = temp_f3;
        FIELD(object, f32 *, 0x20) = (f32)(FIELD(object, f32 *, 0x20) - 1.0f);
        FIELD(object, u8 **, 0x3C) = (u8 *)(FIELD(object, u8 **, 0x3C) - 0x10);
        *(float *)&frame[0x40] = temp_f3;
        FIELD(temp_21, s32 *, 0x20) = (s32)(FIELD(temp_21, s32 *, 0x20) - 1);
        FIELD(temp_21, s32 *, 0x24) = (s32)(FIELD(temp_21, s32 *, 0x24) + 0x48);
        FIELD(temp_30, f32 *, 0x38) = (f32)(FIELD(temp_30, f32 *, 0x38) - 0.7f);
        *(float *)&frame[0x44] = FIELD(object, f32 *, 0x20);
        FIELD(temp_30, f32 *, 0x34) = (f32)(FIELD(temp_30, f32 *, 0x34) - 0.7f);
        *(u32 *)&frame[0x48] = 0.0f;
        goto block_88;
    case 0xB5:
        goto block_74;
    case 0xC8:
        FIELD(temp_30, f32 *, 0x38) = 0.0f;
        FIELD(D_01B07420, f32 *, 0x24) = -2.0f;
        FIELD(D_01B07420, f32 *, 0x28) = 0.0f;
        FIELD(temp_30, f32 *, 0x30) = 0.0f;
        FIELD(temp_30, f32 *, 0x34) = 0.0f;
        FIELD(temp_21, s32 *, 0x20) = 0x800;
        FIELD(temp_21, s32 *, 0x28) = 0;
        FIELD(temp_21, s32 *, 0x24) = 0;
        FIELD(D_01B07420, f32 *, 0x20) = 0.0f;
        temp_2_3 = func_001AF358();
        if (temp_2_3 <= 0x016B0003) {
            if (temp_2_3 >= 0x016B0000) {
                var_f0 = 65.0f;
            } else {
                goto block_70;
            }
        } else {
        block_70:
            var_f0 = 80.0f;
        }
        FIELD(D_01B071D0, f32 *, 0x30) = 0.0f;
        FIELD(D_01B071D0, f32 *, 0x38) = var_f0;
        FIELD(D_01B071D0, f32 *, 0x34) = 0.0f;
        FIELD(object, u8 **, 0x3C) = (u8 *)0x3E8;
        FIELD(object, f32 *, 0x1C) = 200.0f;
        FIELD(object, f32 *, 0x20) = 40.0f;
        *(float *)&frame[0x44] = 100.0f;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        *(u32 *)&frame[0x40] = 0.0f;
        *(u32 *)&frame[0x48] = 0.0f;
        *(void **)&frame[0x70] = D_01B05300;
        func_01B0ED18(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B05300;
        *(void **)&frame[0x74] = FIELD(object, u8 **, 0x3C);
        func_01B0EC88(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B05300;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)0x44448000;
        *(u32 *)&frame[0x78] = 0;
        *(u32 *)&frame[0x7C] = 0;
        func_01B0EE68(&frame[0x70]);
        var_3 = 0;
        FIELD(object, s32 *, 0x38) = 0;
        goto block_85;
    case 0xC9:
        FIELD(temp_21, s32 *, 0x20) = (s32)(FIELD(temp_21, s32 *, 0x20) - 1);
        FIELD(temp_21, s32 *, 0x24) = (s32)(FIELD(temp_21, s32 *, 0x24) + 0x48);
        goto block_88;
    case 0xCA:
        goto block_88;
    case 0x190:
        FIELD(D_01B071D0, f32 *, 0x38) = -80.0f;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        FIELD(D_01B07420, f32 *, 0x24) = -14.0f;
        FIELD(D_01B07420, f32 *, 0x28) = 0.0f;
        FIELD(D_01B07420, f32 *, 0x20) = 0.0f;
        FIELD(temp_21, s32 *, 0x20) = -0x3000;
        FIELD(temp_21, s32 *, 0x24) = 0x1000;
        FIELD(temp_21, s32 *, 0x28) = 0;
        FIELD(D_01B071D0, f32 *, 0x30) = 0.0f;
        FIELD(D_01B071D0, f32 *, 0x34) = 0.0f;
        *(u32 *)&frame[0x40] = 0.0f;
        *(u32 *)&frame[0x44] = 0.0f;
        *(u32 *)&frame[0x48] = 0.0f;
        *(void **)&frame[0x70] = D_01B05300;
        func_01B0ED18(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B05300;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)0x44448000;
        *(u32 *)&frame[0x78] = 0;
        *(u32 *)&frame[0x7C] = 0;
        func_01B0EE68(&frame[0x70]);
        *(void **)&frame[0x74] = NULL;
        *(void **)&frame[0x70] = D_01B05300;
        func_01B0EC88(&frame[0x70]);
        *(void **)&frame[0x74] = D_01B052C0;
        *(void **)&frame[0x70] = D_01B05300;
    block_83:
        func_01B0EA28(&frame[0x70]);
        goto block_84;
    case 0x191:
        *(void **)&frame[0x70] = D_01B05300;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)0x3F666666;
        func_01B0EAE0(&frame[0x70]);
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
    block_81:
        FIELD(D_01B052C0, f32 *, 0x34) = (f32)(FIELD(D_01B052C0, f32 *, 0x34) + 7.0f);
        if (FIELD(D_01B052C0, s32 *, 0x38) & 1) {
            FIELD(temp_30, u8 **, 0x40) = D_01B00AB0;
            func_002DD0B0(temp_30 + 0x30, D_01B052C0 + 0x20);
            *(void **)&frame[0x74] = temp_30;
            *(void **)&frame[0x70] = D_01B05300;
            goto block_83;
        }
        goto block_88;
    case 0x192:
        goto block_81;
    case 0x193:
        goto block_88;
    case 0x19A:
        FIELD(D_01B080E0, s8 *, 0x14C) = 0;
        FIELD(temp_30, u8 **, 0x40) = D_01B00AB0;
        func_002DD0B0(D_01B071D0 + 0x80, D_01B052C0 + 0x20);
        FIELD(D_01B071D0, f32 *, 0x38) = -40.0f;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        FIELD(D_01B07420, f32 *, 0x24) = -14.0f;
        FIELD(D_01B07420, f32 *, 0x28) = 0.0f;
        FIELD(D_01B07420, f32 *, 0x20) = 0.0f;
        FIELD(temp_21, s32 *, 0x20) = -0x3000;
        FIELD(temp_21, s32 *, 0x24) = 0x1000;
        FIELD(temp_21, s32 *, 0x28) = 0;
        FIELD(D_01B071D0, f32 *, 0x30) = 0.0f;
        FIELD(D_01B071D0, f32 *, 0x34) = 0.0f;
        *(u32 *)&frame[0x40] = 0.0f;
        *(u32 *)&frame[0x44] = 0.0f;
        *(u32 *)&frame[0x48] = 0.0f;
        *(void **)&frame[0x70] = D_01B05300;
        func_01B0ED18(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B05300;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)0x44448000;
        *(u32 *)&frame[0x78] = 0;
        *(u32 *)&frame[0x7C] = 0;
        func_01B0EE68(&frame[0x70]);
        *(void **)&frame[0x74] = NULL;
        *(void **)&frame[0x70] = D_01B05300;
        func_01B0EC88(&frame[0x70]);
        goto block_84;
    case 0x19B:
        FIELD(object, s32 *, 0x38) = 0;
        FIELD(object, u32 *, 0x18) = 0x19CU;
    block_77:
        var_3 = FIELD(object, s32 *, 0x38);
        FIELD(D_01B071D0, f32 *, 0x38) = (f32)(FIELD(D_01B071D0, f32 *, 0x38) - 1.0f);
        if (var_3 >= 0x28) {
            goto block_85;
        }
        break;
    case 0x19C:
        goto block_77;
    case 0x19D:
        goto block_88;
    case 0x2BC:
        *(void **)&frame[0x74] = NULL;
        *(void **)&frame[0x70] = D_01B05300;
        temp_16 = D_01B071D0 + 0x80;
        func_01B0EAE0(&frame[0x70]);
        func_002DD0B0(temp_16, D_01B06DF0 + 0x20);
        *(void **)&frame[0x70] = D_01B07090;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        func_01B11998(&frame[0x70]);
        FIELD(temp_30, f32 *, 0x34) = (f32)((*((f32 *)&frame[0x44])) - 20.0f);
        func_002DCF48(frame, D_01B080E0 - 0xB0);
        func_002DCE08(D_01B07420 + 0x20, frame, temp_16);
        FIELD(temp_21, s32 *, 0x20) = 0x2000;
        FIELD(temp_21, s32 *, 0x24) = -0x1000;
        FIELD(temp_21, s32 *, 0x28) = 0;
        FIELD(D_01B071D0, f32 *, 0x38) = 150.0f;
        FIELD(D_01B071D0, f32 *, 0x30) = 0.0f;
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        FIELD(D_01B071D0, f32 *, 0x34) = 0.0f;
        goto block_88;
    case 0x2BD:
        goto block_88;
    case 0x2710:
        *(void **)&frame[0xA4] = D_01B06EB0;
        func_01B103A8(&frame[0xA4]);
        *(void **)&frame[0xA8] = D_01B06EB0;
        func_01B0FDD8(&frame[0xA8]);
        *(void **)&frame[0xAC] = D_01B05300;
        func_01B0F608(&frame[0xAC]);
        *(void **)&frame[0xB0] = D_01B05300;
        func_01B0F008(&frame[0xB0]);
        *(u32 *)&frame[0xB4] = FIELD(update, s32 *, 0);
        func_01B1ADC8(&frame[0xB4]);
        goto block_88;
    }
    FIELD(object, s32 *, 0x38) = (s32)(var_3 + 1);
    FIELD(object, s32 *, 0x34) = (s32)(FIELD(object, s32 *, 0x34) + 1);
}