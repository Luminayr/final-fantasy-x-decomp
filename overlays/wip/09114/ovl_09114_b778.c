/* Group 11 effect 09114. State controller at 0x01B0B778.
 * WIP: the outer dispatch has 41 explicit state values. Call signatures,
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
extern void func_001AF2E8(void *);
extern int func_001AF358(void);
extern void func_001B5810(int, int);
extern int func_001CE050(int, int);
extern void *func_001E4F58(int, void *);
extern int func_002DCE08(void *, void *, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_01B10838(void *);
extern void func_01B10C80(void *);
extern void func_01B10CE8(void *);
extern void func_01B10D08(void *);
extern void func_01B10D28(void *);
extern void func_01B10D48(void *);
extern void func_01B10D68(void *);
extern void func_01B10D88(void *);
extern void func_01B10DA0(void *);
extern void func_01B10DB8(void *);
extern void func_01B10F48(void *);
extern void func_01B10F88(void *);
extern void func_01B10FB8(void *);
extern void func_01B11078(void *);
extern void func_01B110D8(void *);
extern void func_01B11120(void *);
extern void func_01B11168(void *);
extern void func_01B11278(void *);
extern void func_01B11280(void *);
extern void func_01B11878(void *);
extern void func_01B121D0(void *);
extern void func_01B12828(void *);
extern void func_01B12890(void *);
extern void func_01B12918(void *);
extern void func_01B12B70(void *);
extern void func_01B13648(void *);
extern void func_01B136B8(void *);
extern void func_01B138B0(void *);
extern void func_01B13AE0(void *);
extern void func_01B13E28(void *);
extern void func_01B13F08(void *);
extern void func_01B13F40(void *);
extern void func_01B13FB0(void *);
extern void func_01B14088(void *);
extern void func_01B17A08(void *);
extern void func_01B18468(void *);
extern void func_01B18B00(void *);
extern void func_01B197B8(void *);
extern void func_01B19840(void *);
extern void func_01B1D7E8(void *);
extern unsigned char D_01B04D70[];
extern unsigned char D_01B051E0[];
extern unsigned char D_01B05B40[];
extern unsigned char D_01B04A90[];
extern unsigned char D_01B05060[];
extern unsigned char D_01B04330[];
extern unsigned char D_01B00B90;
extern unsigned char D_01B00F90[];
extern unsigned char D_01B04AF0[];
extern unsigned char D_01B00964;
extern unsigned char D_01B05600[];
extern unsigned char D_01B00D30[];
extern unsigned char D_01B00CD0[];
extern unsigned char D_01B043B0[];
extern unsigned char D_01B00FF0[];
extern unsigned char D_01B01020[];
extern unsigned char D_01B01050[];
extern unsigned char D_01B01080[];
extern unsigned char D_01B04D20[];
extern int D_01B00B84;
extern unsigned char D_01B00FB0[];
extern unsigned char D_01B04280[];
extern unsigned char D_01B00CA0[];
extern unsigned char D_01B04C80[];

void ovl_09114_b778(EffectUpdate *update)
{
    u8 frame[0xD0] __attribute__((aligned(16)));
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 var_f0;
    s32 temp_2;
    s32 temp_3;
    s32 temp_4_2;
    s32 temp_f1;
    s32 var_17;
    s32 var_3_2;
    u32 temp_2_2;
    u32 var_2;
    u32 var_2_2;
    u32 state;
    u8 *temp_17;
    u8 *temp_18;
    u8 *temp_18_2;
    u8 *temp_18_3;
    u8 *var_16;
    u8 *var_18;
    u8 temp_4;
    void *object;

    object = update->object;
    state = FIELD(object, u32 *, 0x18);
    switch (state) { /* switch 1 */
    default:         /* switch 1 */
        var_3_2 = FIELD(object, s32 *, 0x38);
        break;
    case 0x0: /* switch 1 */
        var_2 = state + 1;
    block_116:
        var_3_2 = FIELD(object, s32 *, 0x38);
        FIELD(object, u32 *, 0x18) = var_2;
        break;
    case 0x1: /* switch 1 */
        var_3_2 = FIELD(object, s32 *, 0x38);
        break;
    case 0x96: /* switch 1 */
        FIELD(&frame[0x70], u8 **, 4) = D_01B00F90;
        *(u32 *)&frame[0x78] = (u32)D_01B00B90;
        temp_18 = D_01B05060 - 0x1B0;
        *(void **)&frame[0x70] = (u8 *)D_01B04AF0;
        *(u8 *)&frame[0x7C] = 0;
        temp_17 = D_01B051E0 - 0xC0;
        func_01B13FB0(&frame[0x70]);
        *(void **)&frame[0xBC] = &frame[0x40];
        func_001AF2E8(&frame[0x40]);
        temp_2 = func_001AF358();
        switch (temp_2) { /* switch 2; irregular */
        case 0x2360000:   /* switch 2 */
        case 0x2350000:   /* switch 2 */
            (*((f32 *)&frame[0x40])) -= 40.0f;
            (*((f32 *)&frame[0x48])) += 60.0f;
            break;
        case 0x2370000: /* switch 2 */
            (*((f32 *)&frame[0x48])) -= 135.0f;
            break;
        case 0x2380000: /* switch 2 */
        case 0x18B0046: /* switch 2 */
            (*((f32 *)&frame[0x40])) -= 40.0f;
            break;
        }
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)&frame[0x40];
        *(void **)&frame[0x70] = D_01B04AF0;
        func_01B13AE0(&frame[0x70]);
        *(void **)&frame[0x74] = NULL;
        *(void **)&frame[0x70] = D_01B04AF0;
        func_01B13F08(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B04AF0;
        *(u8 *)&frame[0x75] = D_01B00964;
        func_01B14088(&frame[0x70]);
        *(void **)&frame[0x70] = temp_18;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00F90;
        func_01B17A08(&frame[0x70]);
        *(void **)&frame[0x74] = temp_18 + 0x20;
        *(void **)&frame[0x70] = D_01B04AF0;
        func_01B13E28(&frame[0x70]);
        FIELD(temp_18, f32 *, 0x2C) = 1.0f;
        *(void **)&frame[0x70] = temp_17;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00F90;
        func_01B18B00(&frame[0x70]);
        *(void **)&frame[0x74] = temp_17 + 0x20;
        *(void **)&frame[0x70] = D_01B04AF0;
        func_01B13F40(&frame[0x70]);
        if (func_001AF358() == 0x02370000) {
            FIELD(temp_17, s32 *, 0x24) = (s32)(FIELD(temp_17, s32 *, 0x24) - 0x4000);
        }
        *(void **)&frame[0x8C] = temp_18;
        *(void **)&frame[0x80] = D_01B05600;
        FIELD(&frame[0x80], u8 **, 4) = D_01B00F90;
        FIELD(&frame[0x80], u8 **, 8) = D_01B00D30;
        *(void **)&frame[0x90] = temp_17;
        FIELD(&frame[0x80], u8 **, 0x14) = D_01B00CD0;
        func_01B197B8(&frame[0x80]);
        *(void **)&frame[0x70] = D_01B05600;
        *(u8 *)&frame[0x75] = D_01B00964;
        func_01B19840(&frame[0x70]);
        FIELD(&frame[0x70], u8 **, 4) = D_01B00F90;
        *(void **)&frame[0x70] = D_01B00FF0;
        func_01B17A08(&frame[0x70]);
        FIELD(D_01B00FF0, s32 *, 0x20) = 0;
        FIELD(D_01B00FF0, s32 *, 0x24) = 0;
        FIELD(D_01B00FF0, s32 *, 0x28) = 0;
        FIELD(D_01B00FF0, f32 *, 0x2C) = 1.0f;
        *(void **)&frame[0x70] = D_01B01020;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00F90;
        func_01B17A08(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B04AF0;
        FIELD(&frame[0x70], u8 **, 4) = (u8 *)(D_01B01020 + 0x20);
        func_01B136B8(&frame[0x70]);
        FIELD(&frame[0x70], u8 **, 4) = D_01B00F90;
        *(void **)&frame[0x70] = D_01B01050;
        func_01B18B00(&frame[0x70]);
        FIELD(&frame[0x70], u8 **, 0xC) = D_01B00FF0;
        FIELD(&frame[0x70], u8 **, 0x10) = D_01B01050;
        FIELD(D_01B01050, s32 *, 0x20) = 0;
        FIELD(D_01B01050, s32 *, 0x24) = 0;
        FIELD(D_01B01050, s32 *, 0x28) = 0;
        FIELD(&frame[0x70], u8 **, 0x14) = D_01B01020;
        *(void **)&frame[0x70] = D_01B01080;
        FIELD(&frame[0x70], u8 **, 4) = D_01B00F90;
        *(void **)&frame[0x78] = D_01B05600;
        func_01B197B8(&frame[0x70]);
        *(void **)&frame[0x70] = D_01B01080;
        *(u8 *)&frame[0x75] = D_01B00964;
        func_01B19840(&frame[0x70]);
        FIELD(&frame[0x70], u8 **, 4) = D_01B01080;
        *(void **)&frame[0x70] = D_01B04AF0;
        func_01B138B0(&frame[0x70]);
        *(void **)&frame[0xA0] = D_01B04AF0;
        func_01B13648(&frame[0xA0]);
        func_001CE050((s32)D_01B00B90, 0xD8);
        func_00110A88(FIELD(D_01B04AF0, s32 *, 0x58), 0);
        FIELD(&frame[0x80], u8 **, 4) = D_01B00F90;
        FIELD(&frame[0x80], u8 **, 8) = D_01B05600;
        *(void **)&frame[0x80] = D_01B04D20;
        func_01B18468(&frame[0x80]);
        FIELD(D_01B04D20, f32 *, 0x34) = -14.0f;
        FIELD(&frame[0x80], u8 **, 4) = D_01B00F90;
        FIELD(&frame[0x80], u8 **, 8) = (u8 *)0x442F0000;
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B11168(&frame[0x80]);
        *(void **)&frame[0x80] = D_01B043B0;
        *(void **)&frame[0x84] = NULL;
        func_01B10DA0(&frame[0x80]);
        *(void **)&frame[0x84] = D_01B04D20;
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B10CE8(&frame[0x80]);
        *(float *)&frame[0x74] = -16.0f;
        *(float *)&frame[0x78] = -4.0f;
        *(float *)&frame[0x7C] = 1.0f;
        *(void **)&frame[0x70] = NULL;
        func_002DCE08(&frame[0x70], D_01B05600 + 0xA0, &frame[0x70]);
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x70];
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B10D28(&frame[0x80]);
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x70];
        *(float *)&frame[0x70] = 10.0f;
        *(void **)&frame[0x80] = D_01B043B0;
        *(void **)&frame[0x74] = NULL;
        *(void **)&frame[0x78] = NULL;
        func_01B10F88(&frame[0x80]);
        if (func_001AF358() != 0x02370000) {
            var_17 = 0;
            var_16 = func_001E4F58(0x10, &frame[0xA4]);
            if ((*((s32 *)&frame[0xA4])) > 0) {
                var_18 = D_01B05600 + 0xA0;
                do {
                    if (*var_16 != D_01B00B90) {
                        temp_4 = *var_16;
                        if (temp_4 != D_01B00B84) {
                            if (temp_4 != 0xFF) {
                                func_001B5810((s32)temp_4, 0);
                            }
                        }
                    }
                    var_17 += 1;
                    var_16 += 1;
                } while (var_17 < (*((s32 *)&frame[0xA4])));
            } else {
                var_18 = D_01B05600 + 0xA0;
            }
        } else {
            var_18 = D_01B05600 + 0xA0;
        }
        FIELD(object, s32 *, 0x38) = 0;
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
    block_72:
        *(float *)&frame[0x44] = -1.0f;
        *(float *)&frame[0x48] = -50.0f;
        *(u32 *)&frame[0x40] = 0.0f;
        *(float *)&frame[0x4C] = 0x3F800000;
        func_002DCE08((*((f32 **)&frame[0xBC])), var_18, (*((f32 **)&frame[0xBC])));
        FIELD(&frame[0x80], f32 **, 4) = (*((f32 **)&frame[0xBC]));
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B10D48(&frame[0x80]);
        *(void **)&frame[0x80] = D_01B043B0;
        FIELD(&frame[0x80], f32 **, 4) = (f32 *)0x3F7C28F6;
        func_01B10DA0(&frame[0x80]);
        *(void **)&frame[0x80] = D_01B04280;
        FIELD(&frame[0x80], f32 **, 4) = (f32 *)D_01B00FB0;
        func_01B10838(&frame[0x80]);
        FIELD(D_01B04280, f32 *, 0x20) = 1.0f;
        FIELD(D_01B04280, s8 *, 0x1C) = 0;
        *(void **)&frame[0x80] = D_01B043B0;
        *(u8 *)&frame[0x85] = D_01B00964;
        FIELD(D_01B04280, s32 *, 0x24) = 0;
        func_01B11280(&frame[0x80]);
        var_3_2 = 0;
        FIELD(object, s32 *, 0x38) = 0;
    block_125:
        FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        break;
    case 0x97: /* switch 1 */
        *(void **)&frame[0xBC] = &frame[0x40];
        var_18 = D_01B05600 + 0xA0;
        goto block_72;
    case 0x98: /* switch 1 */
        temp_f1 = (s32)(((f32)(0x46 - FIELD(object, s32 *, 0x38)) / 70.0f) * 110.0f);
        FIELD(D_01B04280, s8 *, 0x1C) = (s8)temp_f1;
        if (!(temp_f1 & 0xFF)) {
        block_124:
            var_3_2 = FIELD(object, s32 *, 0x38);
            goto block_125;
        }
    block_127:
        var_3_2 = FIELD(object, s32 *, 0x38);
        break;
    case 0x99: /* switch 1 */
        goto block_127;
    case 0xA0: /* switch 1 */
        FIELD(object, u32 *, 0x18) = 0xA1U;
        var_3_2 = 0;
        FIELD(object, s32 *, 0x38) = 0;
        break;
    case 0xA1: /* switch 1 */
        var_3_2 = FIELD(object, s32 *, 0x38);
        if (var_3_2 >= 0x19) {
            *(void **)&frame[0x80] = D_01B04A90;
            FIELD(&frame[0x80], u8 **, 4) = D_01B00FB0;
            func_01B12918(&frame[0x80]);
            FIELD(D_01B04A90, f32 *, 0x30) = 255.0f;
            FIELD(D_01B04A90, f32 *, 0x2C) = 128.0f;
            *(void **)&frame[0x80] = D_01B04A90;
            FIELD(&frame[0x80], u8 **, 4) = (u8 *)0x3D088889;
            FIELD(D_01B04A90, f32 *, 0x28) = 255.0f;
            FIELD(D_01B04A90, f32 *, 0x24) = 255.0f;
            FIELD(D_01B04A90, f32 *, 0x20) = 255.0f;
            FIELD(D_01B04A90, f32 *, 0x38) = 255.0f;
            FIELD(D_01B04A90, f32 *, 0x34) = 255.0f;
            FIELD(D_01B04A90, s32 *, 0x3C) = 0;
            FIELD(&frame[0x80], u8 **, 8) = (u8 *)1;
            func_01B12B70(&frame[0x80]);
            *(float *)&frame[0x40] = -45.0f;
            *(float *)&frame[0x44] = -30.0f;
            *(float *)&frame[0x48] = -43.0f;
            *(u32 *)&frame[0x4C] = 0x3F800000;
            func_002DCE08(&frame[0x40], D_01B05B40 - 0x4A0, &frame[0x40]);
            FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
            *(void **)&frame[0x80] = D_01B043B0;
            func_01B10D48(&frame[0x80]);
            *(void **)&frame[0x84] = NULL;
            *(void **)&frame[0x80] = D_01B043B0;
            func_01B10DA0(&frame[0x80]);
            var_2 = 0xC8;
            goto block_116;
        }
        break;
    case 0xA2: /* switch 1 */
        goto block_127;
    case 0xAA: /* switch 1 */
        *(void **)&frame[0xBC] = &frame[0x40];
        *(u32 *)&frame[0x40] = 0.0f;
        *(float *)&frame[0x44] = -14.0f;
        *(u32 *)&frame[0x48] = 0.0f;
        *(float *)&frame[0x4C] = 0x3F800000;
        func_002DCE08(&frame[0x40], D_01B05B40 - 0x4A0, &frame[0x40]);
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)(*((f32 **)&frame[0xBC]));
        FIELD(&frame[0x80], u8 **, 8) = (u8 *)0x3C23D70A;
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B11078(&frame[0x80]);
        FIELD(D_01B05B40, s8 *, 0x14C) = 3;
        FIELD(D_01B05060, s32 *, 0x24) = 0xC1600000;
        FIELD(D_01B05060, s32 *, 0x28) = 0;
        FIELD(D_01B04D70, f32 *, 0x38) = 50.0f;
        FIELD(D_01B04D70, f32 *, 0x3C) = 1.0f;
        FIELD(D_01B05060, s32 *, 0x20) = 0;
        FIELD(D_01B051E0, s32 *, 0x20) = 0x1400;
        FIELD(D_01B051E0, s32 *, 0x24) = 0x1000;
        FIELD(D_01B051E0, s32 *, 0x28) = 0;
        FIELD(D_01B04D70, f32 *, 0x30) = 0.0f;
        FIELD(D_01B04D70, f32 *, 0x34) = 0.0f;
        *(void **)&frame[0x80] = D_01B043B0;
        *(void **)&frame[0x84] = NULL;
        func_01B10DA0(&frame[0x80]);
        *(void **)&frame[0x84] = D_01B04D70;
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B10D08(&frame[0x80]);
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)(*((f32 **)&frame[0xBC]));
        *(float *)&frame[0x40] = -2000.0f;
        *(u32 *)&frame[0x44] = 0.0f;
        *(u32 *)&frame[0x48] = 0.0f;
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B10F88(&frame[0x80]);
        temp_2_2 = FIELD(object, u32 *, 0x18) + 1;
        FIELD(object, f32 *, 0x1C) = -100.0f;
        state = temp_2_2;
        FIELD(object, u32 *, 0x18) = temp_2_2;
    block_103:
        FIELD(object, u32 *, 0x18) = (u32)(state + 1);
    block_105:
        FIELD(&frame[0x80], f32 **, 4) = (*((f32 **)&frame[0xBC]));
        FIELD(D_01B051E0, s32 *, 0x24) = (s32)(FIELD(D_01B051E0, s32 *, 0x24) + 0x60);
        *(float *)&frame[0x40] = FIELD(object, f32 *, 0x1C);
        *(void **)&frame[0x80] = D_01B043B0;
        *(u32 *)&frame[0x44] = 0.0f;
        *(u32 *)&frame[0x48] = 0.0f;
        func_01B10F88(&frame[0x80]);
        var_3_2 = FIELD(object, s32 *, 0x38);
        FIELD(object, f32 *, 0x1C) = (f32)((FIELD(object, f32 *, 0x1C) + 3.0f) - 1.0f);
        FIELD(D_01B04D70, f32 *, 0x38) = (f32)(FIELD(D_01B04D70, f32 *, 0x38) - 0.45f);
        break;
    case 0xAB: /* switch 1 */
        *(void **)&frame[0xBC] = &frame[0x40];
        goto block_103;
    case 0xAC: /* switch 1 */
        *(void **)&frame[0xBC] = &frame[0x40];
        goto block_105;
    case 0xB4: /* switch 1 */
        var_2 = 0xB5;
        goto block_116;
    case 0xB5: /* switch 1 */
        goto block_127;
    case 0xC8: /* switch 1 */
        *(void **)&frame[0x80] = D_01B051E0;
        FIELD(&frame[0x80], u8 **, 4) = D_01B00F90;
        func_01B18B00(&frame[0x80]);
        FIELD(D_01B051E0, s32 *, 0x20) = 0;
        FIELD(D_01B051E0, s32 *, 0x24) = 0x6000;
        FIELD(D_01B051E0, s32 *, 0x28) = 0;
        *(void **)&frame[0x80] = D_01B05060;
        FIELD(&frame[0x80], u8 **, 4) = D_01B00F90;
        func_01B17A08(&frame[0x80]);
        *(void **)&frame[0x8C] = D_01B05060;
        *(void **)&frame[0x88] = D_01B05600;
        *(void **)&frame[0x90] = D_01B051E0;
        FIELD(&frame[0x80], u8 **, 0x14) = D_01B00CD0;
        FIELD(D_01B05060, s32 *, 0x20) = 0;
        FIELD(D_01B05060, s32 *, 0x24) = 0;
        FIELD(D_01B05060, s32 *, 0x28) = 0;
        FIELD(D_01B05060, f32 *, 0x2C) = 1.0f;
        *(void **)&frame[0x80] = D_01B05B40;
        FIELD(&frame[0x80], u8 **, 4) = D_01B00F90;
        func_01B197B8(&frame[0x80]);
        FIELD(&frame[0x80], u8 **, 4) = D_01B00F90;
        FIELD(D_01B05B40, s8 *, 0x14C) = 2;
        *(void **)&frame[0x88] = D_01B05B40;
        *(void **)&frame[0x80] = D_01B04D70;
        func_01B18468(&frame[0x80]);
        FIELD(D_01B04D70, f32 *, 0x34) = -10.0f;
        FIELD(D_01B04D70, f32 *, 0x38) = 120.0f;
        FIELD(D_01B04D70, f32 *, 0x3C) = 1.0f;
        *(void **)&frame[0x84] = D_01B04D70;
        FIELD(D_01B04D70, f32 *, 0x30) = 0.0f;
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B10D08(&frame[0x80]);
        FIELD(&frame[0x80], u8 **, 4) = &frame[0x60];
        *(u32 *)&frame[0x68] = 0xE000;
        *(u32 *)&frame[0x60] = 0;
        *(u32 *)&frame[0x40] = 0.0f;
        *(u32 *)&frame[0x64] = 0;
        *(u32 *)&frame[0x44] = 0.0f;
        *(float *)&frame[0x48] = 0.98f;
        *(void **)&frame[0x80] = D_01B043B0;
        FIELD(&frame[0x80], u8 **, 8) = (u8 *)&frame[0x40];
        *(void **)&frame[0x8C] = NULL;
        func_01B10DB8(&frame[0x80]);
        *(u32 *)&frame[0x50] = 0x3F7AE148;
        *(float *)&frame[0x40] = 160.0f;
        *(void **)&frame[0x80] = D_01B043B0;
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
        FIELD(&frame[0x80], u8 **, 8) = (u8 *)&frame[0x50];
        *(u32 *)&frame[0x44] = 0.0f;
        *(u32 *)&frame[0x54] = 0;
        *(void **)&frame[0x8C] = NULL;
        func_01B10FB8(&frame[0x80]);
        var_f0 = 3.0f;
        var_2_2 = FIELD(object, u32 *, 0x18) + 1;
        var_3_2 = FIELD(object, s32 *, 0x38);
    block_107:
        FIELD(object, f32 *, 0x1C) = var_f0;
        FIELD(object, u32 *, 0x18) = var_2_2;
        break;
    case 0xC9: /* switch 1 */
        FIELD(D_01B04D70, f32 *, 0x38) =
            (f32)(FIELD(D_01B04D70, f32 *, 0x38) - FIELD(object, f32 *, 0x1C));
        FIELD(object, f32 *, 0x1C) = (f32)(FIELD(object, f32 *, 0x1C) * 0.975f);
        if (FIELD(D_01B04D70, f32 *, 0x38) <= 23.0f) {
            FIELD(D_01B04D70, f32 *, 0x38) = 23.0f;
            FIELD(object, u32 *, 0x18) = 0xCAU;
        }
        goto block_127;
    case 0xCA: /* switch 1 */
        goto block_127;
    case 0x190: /* switch 1 */
        FIELD(object, u32 *, 0x18) = 0x191U;
        FIELD(object, s32 *, 0x38) = 0;
    block_91:
        if (FIELD(object, s32 *, 0x38) >= 4) {
            *(void **)&frame[0x80] = D_01B04330;
            FIELD(&frame[0x80], u8 **, 8) = (u8 *)0x3D4CCCCD;
            FIELD(&frame[0x80], u8 **, 0xC) = (u8 *)0x3F800000;
            FIELD(D_01B04330, s32 *, 0x3C) = 0;
            *(void **)&frame[0x84] = NULL;
            func_01B12890(&frame[0x80]);
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        }
    block_93:
        temp_f1_2 = FIELD(object, f32 *, 0x1C) + 0.05f;
        FIELD(object, f32 *, 0x1C) = temp_f1_2;
        if (FIELD(D_01B04D70, f32 *, 0x38) < 30.0f) {
            FIELD(D_01B04D70, f32 *, 0x38) = (f32)(FIELD(D_01B04D70, f32 *, 0x38) + temp_f1_2);
        }
        temp_4_2 = FIELD(object, s32 *, 0x3C) + 8;
        FIELD(object, s32 *, 0x3C) = temp_4_2;
        if (FIELD(D_01B051E0, s32 *, 0x20) >= -0x7FF) {
            FIELD(D_01B051E0, s32 *, 0x20) = (s32)(FIELD(D_01B051E0, s32 *, 0x20) - temp_4_2);
        }
        if (FIELD(D_01B051E0, s32 *, 0x24) < 0x5800) {
            FIELD(D_01B051E0, s32 *, 0x24) =
                (s32)(FIELD(D_01B051E0, s32 *, 0x24) + FIELD(object, s32 *, 0x3C));
        }
        goto block_127;
    case 0x191: /* switch 1 */
        goto block_91;
    case 0x192: /* switch 1 */
        goto block_93;
    case 0x19A: /* switch 1 */
        *(void **)&frame[0x80] = D_01B04330;
        FIELD(&frame[0x80], u8 **, 4) = D_01B00FB0;
        FIELD(&frame[0x80], u8 **, 8) = D_01B00CA0;
        FIELD(&frame[0x80], u8 **, 0xC) = D_01B00D30;
        func_01B121D0(&frame[0x80]);
        FIELD(D_01B04330, f32 *, 0x30) = 128.0f;
        FIELD(D_01B04330, s32 *, 0x3C) = 0x42B40000;
        *(void **)&frame[0x80] = D_01B04330;
        FIELD(&frame[0x80], u8 **, 8) = (u8 *)0x3DCCCCCD;
        FIELD(&frame[0x80], u8 **, 0xC) = (u8 *)0x3F800000;
        FIELD(D_01B04330, f32 *, 0x28) = 128.0f;
        FIELD(D_01B04330, f32 *, 0x24) = 128.0f;
        FIELD(D_01B04330, f32 *, 0x20) = 128.0f;
        FIELD(D_01B04330, s32 *, 0x2C) = 0;
        FIELD(D_01B04330, f32 *, 0x38) = 128.0f;
        FIELD(D_01B04330, f32 *, 0x34) = 128.0f;
        FIELD(D_01B04330, f32 *, 0x60) = 1.0f;
        FIELD(D_01B04330, f32 *, 0x64) = 1.0f;
        *(void **)&frame[0x84] = NULL;
        func_01B12890(&frame[0x80]);
        var_3_2 = 0;
        FIELD(object, s32 *, 0x38) = 0;
        goto block_125;
    case 0x19B: /* switch 1 */
        var_3_2 = FIELD(object, s32 *, 0x38);
        if (var_3_2 >= 0xA) {
            *(float *)&frame[0x40] = -200.0f;
            *(float *)&frame[0x44] = -20.0f;
            *(float *)&frame[0x54] = 0x3F7AE148;
            FIELD(&frame[0x80], u8 **, 8) = (u8 *)&frame[0x50];
            *(float *)&frame[0x50] = 0x3F7AE148;
            *(void **)&frame[0x80] = D_01B043B0;
            FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
            *(void **)&frame[0x8C] = NULL;
            func_01B10FB8(&frame[0x80]);
            *(u32 *)&frame[0x68] = 0x2000;
            *(float *)&frame[0x48] = 0.025f;
            FIELD(&frame[0x80], u8 **, 4) = &frame[0x60];
            FIELD(&frame[0x80], u8 **, 8) = (u8 *)&frame[0x40];
            FIELD(&frame[0x80], u8 **, 0xC) = (u8 *)1;
            *(u32 *)&frame[0x60] = 0;
            *(u32 *)&frame[0x40] = 0.0f;
            *(u32 *)&frame[0x64] = 0;
            *(u32 *)&frame[0x44] = 0.0f;
            *(void **)&frame[0x80] = D_01B043B0;
            func_01B10DB8(&frame[0x80]);
            *(void **)&frame[0x84] = NULL;
            *(void **)&frame[0x80] = D_01B043B0;
            func_01B10DA0(&frame[0x80]);
            goto block_124;
        }
        break;
    case 0x19C: /* switch 1 */
        if (FIELD(object, s32 *, 0x38) >= 0x19) {
            FIELD(object, s32 *, 0x3C) = 0x10;
            FIELD(object, u32 *, 0x18) = (u32)(state + 1);
            FIELD(object, f32 *, 0x1C) = 0.0f;
        }
    block_87:
        temp_f1_3 = FIELD(object, f32 *, 0x1C) + 0.05f;
        FIELD(object, f32 *, 0x1C) = temp_f1_3;
        if (FIELD(D_01B04D70, f32 *, 0x38) < 30.0f) {
            FIELD(D_01B04D70, f32 *, 0x38) = (f32)(FIELD(D_01B04D70, f32 *, 0x38) + temp_f1_3);
        }
        temp_3 = FIELD(object, s32 *, 0x3C) + 8;
        FIELD(object, s32 *, 0x3C) = temp_3;
        FIELD(D_01B051E0, s32 *, 0x24) = (s32)(FIELD(D_01B051E0, s32 *, 0x24) + temp_3);
        goto block_127;
    case 0x19D: /* switch 1 */
        goto block_87;
    case 0x2BC: /* switch 1 */
        *(void **)&frame[0x84] = NULL;
        FIELD(D_01B04280, f32 *, 0x20) = 1.0f;
        FIELD(D_01B04280, s8 *, 0x1C) = 0;
        *(void **)&frame[0x80] = D_01B043B0;
        FIELD(&frame[0x80], u8 **, 8) = (u8 *)1;
        temp_18_2 = D_01B05B40 - 0x4A0;
        func_01B11120(&frame[0x80]);
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)1;
        *(void **)&frame[0x80] = D_01B043B0;
        *(void **)&frame[0x88] = NULL;
        func_01B11120(&frame[0x80]);
        FIELD(D_01B043B0, s32 *, 0x130) = (s32)(FIELD(D_01B043B0, s32 *, 0x130) & ~8);
        *(float *)&frame[0x40] = 30.0f;
        *(float *)&frame[0x44] = -9.0f;
        *(float *)&frame[0x48] = -25.0f;
        *(u32 *)&frame[0x4C] = 0;
        func_002DCE08(&frame[0x40], temp_18_2, &frame[0x40]);
        func_002DD020(&frame[0x40], D_01B04D70 - 0xD0, &frame[0x40]);
        *(void **)&frame[0x80] = D_01B043B0;
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
        func_01B10D48(&frame[0x80]);
        *(void **)&frame[0x84] = NULL;
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B10DA0(&frame[0x80]);
        *(void **)&frame[0x84] = NULL;
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B10D08(&frame[0x80]);
        *(void **)&frame[0x84] = NULL;
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B10CE8(&frame[0x80]);
        *(u32 *)&frame[0x40] = 0.0f;
        *(float *)&frame[0x44] = 2.5f;
        *(u32 *)&frame[0x48] = 0.0f;
        *(u32 *)&frame[0x4C] = 0;
        func_002DCE08(&frame[0x40], temp_18_2, &frame[0x40]);
        func_002DD020(&frame[0x40], D_01B04D70 - 0x80, &frame[0x40]);
        *(void **)&frame[0x80] = D_01B043B0;
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
        func_01B10D68(&frame[0x80]);
        *(float *)&frame[0x40] = 60.0f;
        *(float *)&frame[0x44] = -10.0f;
        *(void **)&frame[0x80] = D_01B043B0;
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
        *(u32 *)&frame[0x48] = 0.0f;
        func_01B10F88(&frame[0x80]);
        goto block_124;
    case 0x2BD: /* switch 1 */
        var_3_2 = FIELD(object, s32 *, 0x38);
        break;
    case 0x2BE: /* switch 1 */
        *(float *)&frame[0x40] = 10.0f;
        *(float *)&frame[0x48] = -70.0f;
        *(u32 *)&frame[0x44] = 0.0f;
        *(u32 *)&frame[0x4C] = 0;
        func_002DCE08(&frame[0x40], D_01B05B40 - 0x4A0, &frame[0x40]);
        func_002DD020(&frame[0x40], D_01B04D70 - 0xD0, &frame[0x40]);
        *(void **)&frame[0x80] = D_01B043B0;
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
        func_01B10D48(&frame[0x80]);
        *(void **)&frame[0x80] = D_01B043B0;
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)0x3F733333;
        func_01B10DA0(&frame[0x80]);
        *(void **)&frame[0x80] = D_01B043B0;
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)0x43C80000;
        FIELD(&frame[0x80], u8 **, 8) = (u8 *)0x3F733333;
        *(void **)&frame[0x8C] = NULL;
        func_01B110D8(&frame[0x80]);
        goto block_124;
    case 0x2BF: /* switch 1 */
        goto block_127;
    case 0x2C0: /* switch 1 */
        FIELD(object, u32 *, 0x18) = 0x2C1U;
        goto block_127;
    case 0x2C1: /* switch 1 */
        goto block_127;
    case 0x320: /* switch 1 */
        var_2 = 0x321;
        goto block_116;
    case 0x384: /* switch 1 */
        *(void **)&frame[0x80] = D_01B04330;
        FIELD(D_01B04330, s32 *, 0x3C) = 0;
        *(void **)&frame[0x84] = NULL;
        FIELD(&frame[0x80], u8 **, 8) = (u8 *)0x3F800000;
        FIELD(&frame[0x80], u8 **, 0xC) = (u8 *)0x3F800000;
        func_01B12890(&frame[0x80]);
        *(float *)&frame[0x40] = -2.0f;
        *(float *)&frame[0x44] = -20.0f;
        *(float *)&frame[0x48] = -70.0f;
        *(float *)&frame[0x4C] = 0x3F800000;
        func_002DCE08(&frame[0x40], D_01B05B40 - 0x4A0, &frame[0x40]);
        *(void **)&frame[0x80] = D_01B043B0;
        FIELD(&frame[0x80], u8 **, 8) = (u8 *)0x3C23D70A;
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
        func_01B11078(&frame[0x80]);
        FIELD(D_01B05060, s32 *, 0x28) = 0xC28C0000;
        FIELD(D_01B05060, s32 *, 0x20) = 0xC0E00000;
        FIELD(D_01B05060, s32 *, 0x24) = 0xC1200000;
        FIELD(D_01B051E0, s32 *, 0x28) = 0;
        FIELD(D_01B04D70, f32 *, 0x38) = 130.0f;
        FIELD(D_01B04D70, f32 *, 0x3C) = 1.0f;
        FIELD(D_01B051E0, s32 *, 0x20) = 0;
        FIELD(D_01B051E0, s32 *, 0x24) = 0;
        FIELD(D_01B04D70, f32 *, 0x30) = 0.0f;
        FIELD(D_01B04D70, f32 *, 0x34) = 0.0f;
        *(void **)&frame[0x80] = D_01B043B0;
        *(void **)&frame[0x84] = NULL;
        func_01B10DA0(&frame[0x80]);
        *(void **)&frame[0x84] = D_01B04D70;
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B10D08(&frame[0x80]);
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
        FIELD(&frame[0x80], u8 **, 8) = (u8 *)&frame[0x50];
        *(u32 *)&frame[0x40] = 0.0f;
        *(u32 *)&frame[0x44] = 0.0f;
        *(u32 *)&frame[0x50] = 0;
        *(u32 *)&frame[0x54] = 0;
        *(void **)&frame[0x80] = D_01B043B0;
        *(void **)&frame[0x8C] = NULL;
        func_01B10FB8(&frame[0x80]);
        *(void **)&frame[0x80] = D_01B043B0;
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)0x43C80000;
        *(void **)&frame[0x88] = NULL;
        *(void **)&frame[0x8C] = NULL;
        func_01B110D8(&frame[0x80]);
        var_3_2 = 0;
        FIELD(object, s32 *, 0x38) = 0;
        goto block_125;
    case 0x385: /* switch 1 */
        var_3_2 = FIELD(object, s32 *, 0x38);
        FIELD(D_01B04D70, f32 *, 0x38) = (f32)(FIELD(D_01B04D70, f32 *, 0x38) - 1.2f);
        if (var_3_2 >= 0x46) {
            *(float *)&frame[0x40] = -12.0f;
            *(float *)&frame[0x44] = -25.0f;
            *(float *)&frame[0x48] = -70.0f;
            *(float *)&frame[0x4C] = 0x3F800000;
            func_002DCE08(&frame[0x40], D_01B05B40 - 0x4A0, &frame[0x40]);
            FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
            FIELD(&frame[0x80], u8 **, 8) = (u8 *)0x3C23D70A;
            *(void **)&frame[0x80] = D_01B043B0;
            func_01B11078(&frame[0x80]);
            FIELD(&frame[0x80], u8 **, 4) = (u8 *)0x44480000;
            FIELD(D_01B05060, s32 *, 0x28) = 0xC28C0000;
            FIELD(D_01B05060, s32 *, 0x24) = 0xC0A00000;
            FIELD(D_01B051E0, s32 *, 0x24) = 0x4400;
            FIELD(D_01B04D70, f32 *, 0x38) = 35.0f;
            FIELD(D_01B04D70, f32 *, 0x3C) = 1.0f;
            FIELD(D_01B05060, s32 *, 0x20) = 0;
            FIELD(D_01B051E0, s32 *, 0x28) = 0;
            FIELD(D_01B051E0, s32 *, 0x20) = 0;
            FIELD(D_01B04D70, f32 *, 0x30) = 0.0f;
            FIELD(D_01B04D70, f32 *, 0x34) = 0.0f;
            *(void **)&frame[0x80] = D_01B043B0;
            *(void **)&frame[0x88] = NULL;
            *(void **)&frame[0x8C] = NULL;
            func_01B110D8(&frame[0x80]);
            *(void **)&frame[0x80] = D_01B043B0;
            FIELD(&frame[0x80], u8 **, 4) = (u8 *)-0x800;
            func_01B10F48(&frame[0x80]);
            FIELD(D_01B04330, s32 *, 0x3C) = 0x42A00000;
            FIELD(D_01B04330, f32 *, 0x64) = 0.95f;
            FIELD(D_01B04330, u8 **, 0x70) = (u8 *)(D_01B04D70 - 0xA0);
            *(void **)&frame[0x80] = D_01B04330;
            FIELD(&frame[0x80], u8 **, 8) = (u8 *)0x3CB60B61;
            FIELD(&frame[0x80], u8 **, 0xC) = (u8 *)0x3F800000;
            FIELD(D_01B04330, s32 *, 0x2C) = 0;
            FIELD(D_01B04330, f32 *, 0x60) = 1.0f;
            *(void **)&frame[0x84] = NULL;
            func_01B12890(&frame[0x80]);
            var_3_2 = 0;
            FIELD(object, f32 *, 0x1C) = 0.0f;
            FIELD(object, s32 *, 0x38) = 0;
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        }
        break;
    case 0x386: /* switch 1 */
        var_3_2 = FIELD(object, s32 *, 0x38);
        FIELD(D_01B04D70, f32 *, 0x38) =
            (f32)(FIELD(D_01B04D70, f32 *, 0x38) + FIELD(object, f32 *, 0x1C));
        FIELD(object, f32 *, 0x1C) = (f32)(FIELD(object, f32 *, 0x1C) + 0.1f);
        if (var_3_2 >= 0x14) {
            *(float *)&frame[0x40] = -7.0f;
            *(float *)&frame[0x44] = -40.0f;
            *(float *)&frame[0x48] = -70.0f;
            *(float *)&frame[0x4C] = 0x3F800000;
            func_002DCE08(&frame[0x40], D_01B05B40 - 0x4A0, &frame[0x40]);
            *(void **)&frame[0x80] = D_01B043B0;
            FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
            FIELD(&frame[0x80], u8 **, 8) = (u8 *)0x3F800000;
            func_01B11078(&frame[0x80]);
            goto block_124;
        }
        break;
    case 0x387: /* switch 1 */
        var_3_2 = FIELD(object, s32 *, 0x38);
        if (var_3_2 >= 0x41) {
            *(float *)&frame[0x40] = -7.0f;
            *(float *)&frame[0x44] = -20.0f;
            *(float *)&frame[0x48] = -70.0f;
            *(float *)&frame[0x4C] = 0x3F800000;
            func_002DCE08(&frame[0x40], D_01B05B40 - 0x4A0, &frame[0x40]);
            *(void **)&frame[0x80] = D_01B043B0;
            FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
            FIELD(&frame[0x80], u8 **, 8) = (u8 *)0x3ECCCCCD;
            func_01B11078(&frame[0x80]);
            *(void **)&frame[0x80] = D_01B04330;
            FIELD(&frame[0x80], u8 **, 8) = (u8 *)0x3D4CCCCD;
            FIELD(&frame[0x80], u8 **, 0xC) = (u8 *)0x3F800000;
            FIELD(D_01B04330, s32 *, 0x3C) = 0;
            *(void **)&frame[0x84] = NULL;
            func_01B12890(&frame[0x80]);
            goto block_124;
        }
        break;
    case 0x3E8: /* switch 1 */
        *(void **)&frame[0x84] = NULL;
        *(void **)&frame[0x80] = D_01B043B0;
        temp_18_3 = D_01B04D70 - 0xC0;
        FIELD(&frame[0x80], u8 **, 8) = (u8 *)1;
        func_01B11120(&frame[0x80]);
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)1;
        *(void **)&frame[0x80] = D_01B043B0;
        *(void **)&frame[0x88] = NULL;
        func_01B11120(&frame[0x80]);
        *(void **)&frame[0x80] = D_01B043B0;
        *(void **)&frame[0x84] = NULL;
        FIELD(D_01B043B0, s32 *, 0x130) = (s32)(FIELD(D_01B043B0, s32 *, 0x130) & ~8);
        func_01B10CE8(&frame[0x80]);
        func_002DCE08(&frame[0x40], D_01B05B40 - 0x4A0, temp_18_3);
        *(void **)&frame[0x84] = NULL;
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B10D88(&frame[0x80]);
        *(void **)&frame[0x80] = D_01B043B0;
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
        func_01B10D68(&frame[0x80]);
        func_002DD0B0(D_01B05060 + 0x20, temp_18_3);
        FIELD(D_01B051E0, s32 *, 0x28) = 0;
        FIELD(D_01B04D70, f32 *, 0x30) = 15.0f;
        FIELD(D_01B04D70, f32 *, 0x34) = -7.5f;
        FIELD(D_01B04D70, f32 *, 0x38) = -22.5f;
        FIELD(D_01B04D70, f32 *, 0x3C) = 1.0f;
        FIELD(D_01B051E0, s32 *, 0x20) = 0;
        FIELD(D_01B051E0, s32 *, 0x24) = 0;
        *(void **)&frame[0x80] = D_01B043B0;
        *(void **)&frame[0x84] = NULL;
        func_01B10DA0(&frame[0x80]);
        *(void **)&frame[0x84] = D_01B04D70;
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B10D08(&frame[0x80]);
        *(void **)&frame[0x80] = D_01B043B0;
        *(float *)&frame[0x40] = 160.0f;
        FIELD(&frame[0x80], u8 **, 4) = (u8 *)&frame[0x40];
        *(u32 *)&frame[0x44] = 0.0f;
        *(u32 *)&frame[0x48] = 0.0f;
        func_01B10F88(&frame[0x80]);
        var_3_2 = 0;
        var_f0 = 0.05f;
        var_2_2 = FIELD(object, u32 *, 0x18) + 1;
        FIELD(object, s32 *, 0x38) = 0;
        goto block_107;
    case 0x3E9: /* switch 1 */
        FIELD(object, u32 *, 0x18) = 0x3EAU;
    block_109:
        if (FIELD(object, s32 *, 0x38) >= 0xA) {
            FIELD(D_01B04330, s32 *, 0x2C) = 0;
            FIELD(D_01B04330, s32 *, 0x3C) = 0x42A00000;
            *(void **)&frame[0x80] = D_01B04330;
            FIELD(&frame[0x80], u8 **, 8) = (u8 *)0x3D4CCCCD;
            FIELD(&frame[0x80], u8 **, 0xC) = (u8 *)0x3F800000;
            *(void **)&frame[0x84] = NULL;
            func_01B12890(&frame[0x80]);
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        }
    block_112:
        FIELD(object, f32 *, 0x1C) = (f32)(FIELD(object, f32 *, 0x1C) + 1.0f);
        FIELD(D_01B04D70, f32 *, 0x30) = (f32)(FIELD(D_01B04D70, f32 *, 0x30) + 2.0f);
        FIELD(D_01B04D70, f32 *, 0x34) = (f32)(FIELD(D_01B04D70, f32 *, 0x34) + 1.5f);
        FIELD(D_01B04D70, f32 *, 0x38) = (f32)(FIELD(D_01B04D70, f32 *, 0x38) - 2.5f);
        if (FIELD(object, s32 *, 0x38) >= 0x1E) {
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        }
    block_115:
        func_002DD0B0(&frame[0x40], D_01B04C80 + 0x30);
        (*((f32 *)&frame[0x48])) += 2.0f;
        (*((f32 *)&frame[0x44])) -= FIELD(object, f32 *, 0x1C);
        func_002DCE08(&frame[0x40], D_01B05600 + 0xA0, &frame[0x40]);
        FIELD(&frame[0x80], f32 **, 4) = (float *)&frame[0x40];
        *(void **)&frame[0x80] = D_01B043B0;
        func_01B10D68(&frame[0x80]);
        goto block_127;
    case 0x3EA: /* switch 1 */
        goto block_109;
    case 0x3EB: /* switch 1 */
        goto block_112;
    case 0x3EC: /* switch 1 */
        goto block_115;
    case 0x2710: /* switch 1 */
        *(void **)&frame[0xA8] = D_01B04330;
        func_01B12828(&frame[0xA8]);
        *(void **)&frame[0xAC] = D_01B04280;
        func_01B10C80(&frame[0xAC]);
        *(void **)&frame[0xB0] = D_01B043B0;
        func_01B11878(&frame[0xB0]);
        *(void **)&frame[0xB4] = D_01B043B0;
        func_01B11278(&frame[0xB4]);
        *(u32 *)&frame[0xB8] = FIELD(update, s32 *, 0);
        func_01B1D7E8(&frame[0xB8]);
        goto block_127;
    }
    FIELD(object, s32 *, 0x38) = (s32)(var_3_2 + 1);
    FIELD(object, s32 *, 0x34) = (s32)(FIELD(object, s32 *, 0x34) + 1);
}