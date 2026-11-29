/* Group 11 effect 09199. State controller at 0x01B0C000.
 * WIP: the outer dispatch has 33 explicit state values. Call signatures,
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

extern void func_0014D3F0(int, int, void *);
extern int func_001CE940(void *);
extern void func_00282060(void *, int, int);
extern void *func_002B49A0(int, int, int);
extern void func_002DD0B0(void *, void *);
extern void func_01B0AFE8(void *, void *, void *, void *, void *, void *);
extern void func_01B0DC20(void *);
extern void func_01B0DCA0(void *);
extern void func_01B0DDC8(void *);
extern void func_01B0DE30(void *);
extern void func_01B0F7F8(void *);
extern void func_01B0F8B8(void *);
extern void func_01B0FAA0(void *);
extern void func_01B0FB08(void *);
extern void func_01B0FB78(void *);
extern void func_01B0FCC8(void *);
extern void func_01B0FD50(void *);
extern void func_01B0FDD8(void *);
extern void func_01B103A8(void *);
extern void func_01B10410(void *);
extern void func_01B10498(void *);
extern void func_01B10690(void *);
extern void func_01B106E0(void *);
extern void func_01B11618(void *);
extern void func_01B11B20(void *);
extern void func_01B11BC0(void *);
extern int func_01B11CC8(void *);
extern void func_01B148C0(void *);
extern void func_01B149F0(void *);
extern void func_01B14AD0(void *);
extern void func_01B15578(void *);
extern void func_01B15A48(void *);
extern void func_01B16D98(void *);
extern void func_01B16DE8(void *);
extern void func_01B16E90(void *);
extern void func_01B18650(void *);
extern void func_01B194C8(void *);
extern void func_01B19500(void *);
extern void func_01B19D70(void *);
extern void func_01B19DC0(void *);
extern void func_01B19EC8(void *);
extern void func_01B1ADC8(void *);
extern unsigned char D_01B07330[];
extern unsigned char D_01B06D30[];
extern unsigned char D_01B06E30[];
extern unsigned char D_01B06F30[];
extern int D_01B00904;
extern unsigned char D_01B00CF0[];
extern unsigned char D_01B06FF0[];
extern unsigned char D_01B00D30[];
extern unsigned char D_01B06DF0[];
extern unsigned char D_01B05440[];
extern unsigned char D_01B06BD0[];
extern unsigned char D_01B00A50[];
extern unsigned char D_01B00A20[];
extern unsigned char D_01B07750[];
extern unsigned char D_01B07090[];
extern unsigned char D_01B07130[];
extern unsigned char D_01B07180[];
extern unsigned char D_01B051E0[];
extern unsigned char D_01B05230[];
extern unsigned char D_01B00D70[];
extern unsigned char D_01B01FD0[];
extern unsigned char D_01B05120[];
extern unsigned char D_01B00860[];
extern unsigned char D_01B05180[];
extern unsigned char D_01B008B0[];
extern unsigned char D_01B05280[];
extern unsigned char D_01B052C0[];
extern unsigned char D_01B09DF8[];
extern int D_01B00848;
extern unsigned char D_01B00AB0[];
extern unsigned char D_01B09AB0[];
extern int D_01B09DD8;
extern unsigned char D_01B077B0[];
extern unsigned char D_01B08CB0[];
extern int D_01B1C15C;
extern unsigned char D_01B1C130[];
extern unsigned char D_01B07390[];
extern int D_01B00854;
extern unsigned char D_01B07CF0[];
extern unsigned char D_01B090B0[];
extern unsigned char D_01B07360[];
extern int D_01B00850;
extern unsigned char D_01B07BA0[];
extern unsigned char D_01B08FB0[];
extern int D_01B09E58;
extern unsigned char D_01B072A0[];
extern unsigned char D_01B07900[];
extern unsigned char D_01B08DB0[];
extern unsigned char D_01B072D0[];
extern unsigned char D_01B07300[];
extern unsigned char D_01B07A50[];
extern unsigned char D_01B08EB0[];
extern unsigned char D_01B09AE8[];
extern int D_01B09E10;
extern unsigned char D_01B073F0[];
extern unsigned char D_01B07E40[];
extern unsigned char D_01B091B0[];
extern int D_01B09BE0;
extern unsigned char D_01B09B20[];
extern unsigned char D_01B09B90[];
extern unsigned char D_01B09B58[];

void ovl_09199_c000(EffectUpdate *update)
{
    u8 frame[0x100] __attribute__((aligned(16)));
    s32 temp_2;
    s32 var_2;
    s32 var_4;
    u32 state;
    u8 *temp_22;
    u8 *temp_30;
    void *object;

    temp_30 = D_01B07330 + 0x90;
    temp_22 = D_01B07330 - 0xC0;
    *(void **)&frame[0xF4] = update;
    object = update->object;
loop_1:
    state = FIELD(object, u32 *, 0x18);
    switch (state) {
    default:
        var_4 = FIELD(object, s32 *, 0x2C);
        break;
    case 0x0:
        if (func_001CE940((void *)D_01B00904) == 0xFF) {
            FIELD(&frame[0x50], u8 **, 8) = (u8 *)1;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            *(void **)&frame[0x50] = D_01B06FF0;
            *(u8 *)&frame[0x5C] = 0;
            func_01B11B20(&frame[0x50]);
        } else {
            temp_2 = func_001CE940((void *)D_01B00904);
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            *(u32 *)&frame[0x58] = temp_2;
            *(void **)&frame[0x50] = D_01B06FF0;
            *(u8 *)&frame[0x5C] = 0;
            func_01B11B20(&frame[0x50]);
        }
        *(void **)&frame[0x50] = D_01B06D30;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        func_01B148C0(&frame[0x50]);
        FIELD(D_01B06D30, f32 *, 0x30) = 0.3f;
        FIELD(D_01B06D30, f32 *, 0x6C) = 0.3f;
        FIELD(D_01B06D30, f32 *, 0x68) = 0.3f;
        FIELD(D_01B06D30, f32 *, 0x64) = 0.3f;
        FIELD(D_01B06D30, f32 *, 0x60) = 0.3f;
        FIELD(D_01B06D30, f32 *, 0x38) = 0.3f;
        FIELD(D_01B06D30, f32 *, 0x34) = 0.3f;
        FIELD(&frame[0x50], u8 **, 8) = (u8 *)0x3CA3D70A;
        *(void **)&frame[0x50] = D_01B06D30;
        *(u32 *)&frame[0x54] = 0;
        func_01B149F0(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        *(void **)&frame[0x50] = D_01B06DF0;
        *(void **)&frame[0x58] = D_01B05440;
        func_01B0DE30(&frame[0x50]);
        *(void **)&frame[0x60] = D_01B06BD0;
        FIELD(&frame[0x60], u8 **, 0x10) = D_01B00A50;
        FIELD(&frame[0x60], u8 **, 8) = D_01B00A20;
        FIELD(&frame[0x60], u8 **, 4) = D_01B00CF0;
        *(void **)&frame[0x6C] = D_01B07750;
        func_01B18650(&frame[0x60]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        FIELD(D_01B06BD0, s32 *, 0x150) = (s32)FIELD(D_01B07090, s32 *, 0x58);
        FIELD(D_01B06BD0, s32 *, 0x154) = 0x72;
        *(void **)&frame[0x58] = D_01B06BD0;
        *(void **)&frame[0x50] = D_01B07130;
        func_01B15A48(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        FIELD(D_01B07130, f32 *, 0x30) = -0.05f;
        FIELD(D_01B07130, f32 *, 0x34) = 3.8f;
        FIELD(D_01B07130, f32 *, 0x38) = -0.1f;
        *(void **)&frame[0x50] = D_01B07180;
        *(void **)&frame[0x58] = D_01B06BD0;
        func_01B15A48(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        FIELD(D_01B07180, f32 *, 0x30) = -0.55f;
        FIELD(D_01B07180, f32 *, 0x34) = 15.0f;
        FIELD(D_01B07180, f32 *, 0x38) = -0.1f;
        *(void **)&frame[0x50] = D_01B051E0;
        *(void **)&frame[0x58] = D_01B06DF0;
        *(u32 *)&frame[0x5C] = 0;
        func_01B0FB08(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        *(void **)&frame[0x50] = D_01B05230;
        *(void **)&frame[0x58] = D_01B07180;
        *(void **)&frame[0x5C] = D_01B051E0;
        func_01B0FB08(&frame[0x50]);
        func_00282060(D_01B00D70, 1, 0x60);
        func_00282060(D_01B01FD0, 4, 0x40);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(void **)&frame[0x50] = D_01B05120;
        *(void **)&frame[0x58] = D_01B05230;
        *(void **)&frame[0x5C] = D_01B07130;
        *(void **)&frame[0x60] = D_01B00D70;
        *(void **)&frame[0x64] = D_01B00860;
        *(void **)&frame[0x68] = D_01B06BD0;
        func_01B0F7F8(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(void **)&frame[0x50] = D_01B05180;
        *(void **)&frame[0x58] = D_01B05230;
        *(void **)&frame[0x5C] = D_01B07130;
        *(void **)&frame[0x60] = D_01B01FD0;
        *(void **)&frame[0x64] = D_01B008B0;
        *(void **)&frame[0x68] = D_01B06BD0;
        func_01B0F7F8(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(void **)&frame[0x50] = D_01B05280;
        *(void **)&frame[0x58] = D_01B05120;
        func_01B0DC20(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(void **)&frame[0x50] = D_01B052C0;
        *(void **)&frame[0x58] = D_01B05120;
        func_01B0DC20(&frame[0x50]);
        func_01B0AFE8(D_01B09DF8, D_01B05120, D_01B05180, D_01B051E0, D_01B05230, D_01B05280);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
        *(u32 *)&frame[0x60] = (u32)D_01B00848;
        *(void **)&frame[0x50] = D_01B09AB0;
        *(void **)&frame[0x64] = NULL;
        *(void **)&frame[0x5C] = D_01B07330;
        func_01B19500(&frame[0x50]);
        *(void **)&frame[0x50] = D_01B09AB0;
        *(u32 *)&frame[0x54] = 0;
        func_01B194C8(&frame[0x50]);
        D_01B09DD8 = 0xA;
        FIELD(object, u32 *, 0x18) = 0xAU;
        FIELD(object, s32 *, 0x2C) = 0;
        goto loop_1;
    case 0xA:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0xF) {
            func_0014D3F0(7, 0, func_002B49A0(D_01B00848, 5, 0));
        block_96:
            var_4 = FIELD(object, s32 *, 0x2C);
        block_97:
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        }
        break;
    case 0xB:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x19) {
            *(void **)&frame[0x50] = temp_22;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B15578(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B077B0;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            FIELD(temp_22, f32 *, 0x28) = 1.0f;
            FIELD(temp_22, f32 *, 0x2C) = 0.080000006f;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            *(void **)&frame[0x5C] = D_01B07130;
            *(void **)&frame[0x60] = D_01B07750;
            *(void **)&frame[0x64] = temp_22;
            FIELD(temp_22, f32 *, 0x20) = 1.0f;
            FIELD(temp_22, f32 *, 0x24) = 1.0f;
            func_01B16D98(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B08CB0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            *(u32 *)&frame[0x5C] = (u32)D_01B1C15C;
            *(void **)&frame[0x58] = D_01B077B0;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1C130;
            FIELD(&frame[0x50], s32 *, 0x14) = 5;
            func_01B19D70(&frame[0x50]);
            goto block_96;
        }
        break;
    case 0xC:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x35) {
            *(void **)&frame[0x50] = temp_30;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B15578(&frame[0x50]);
            FIELD(temp_30, f32 *, 0x20) = 1.0f;
            FIELD(temp_30, f32 *, 0x2C) = 0.05f;
            FIELD(temp_30, f32 *, 0x24) = 1.0f;
            FIELD(temp_30, f32 *, 0x28) = 1.0f;
            *(void **)&frame[0x50] = D_01B07390;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B15578(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B07090;
            *(u32 *)&frame[0x54] = (u32)D_01B00854;
            *(void **)&frame[0x58] = D_01B07390 + 0x20;
            func_01B11618(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B07CF0;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            FIELD(D_01B07390, f32 *, 0x2C) = 1.0f;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            *(void **)&frame[0x5C] = D_01B07390;
            *(void **)&frame[0x60] = D_01B07750;
            *(void **)&frame[0x64] = temp_30;
            func_01B16D98(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B090B0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            *(u32 *)&frame[0x5C] = (u32)D_01B1C15C;
            *(void **)&frame[0x58] = D_01B07CF0;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1C130;
            FIELD(&frame[0x50], s32 *, 0x14) = 8;
            func_01B19D70(&frame[0x50]);
            goto block_96;
        }
        break;
    case 0xD:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x36) {
            *(void **)&frame[0x50] = D_01B07360;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B15578(&frame[0x50]);
            *(u32 *)&frame[0x54] = (u32)D_01B00850;
            *(void **)&frame[0x58] = D_01B07360 + 0x20;
            *(void **)&frame[0x50] = D_01B07090;
            func_01B11618(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B07BA0;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            FIELD(D_01B07360, f32 *, 0x2C) = 1.0f;
            *(void **)&frame[0x5C] = D_01B07360;
            *(void **)&frame[0x60] = D_01B07750;
            *(void **)&frame[0x64] = temp_30;
            func_01B16D98(&frame[0x50]);
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            *(u32 *)&frame[0x5C] = (u32)D_01B1C15C;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1C130;
            FIELD(&frame[0x50], s32 *, 0x14) = 8;
            *(void **)&frame[0x50] = D_01B08FB0;
            *(void **)&frame[0x58] = D_01B07BA0;
            func_01B19D70(&frame[0x50]);
            FIELD(object, u32 *, 0x18) = 0x14U;
            goto loop_1;
        }
        break;
    case 0x14:
        FIELD(object, s32 *, 0x2C) = 0;
        FIELD(object, u32 *, 0x18) = 0x15U;
    block_50:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0xF) {
            D_01B09E58 = 0x96;
            goto block_96;
        }
        break;
    case 0x15:
        goto block_50;
    case 0x16:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x14) {
            *(void **)&frame[0x50] = D_01B072A0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B15578(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B07900;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            FIELD(D_01B072A0, f32 *, 0x28) = 1.0f;
            FIELD(D_01B072A0, f32 *, 0x2C) = 0.03f;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            *(void **)&frame[0x5C] = D_01B07130;
            *(void **)&frame[0x60] = D_01B07750;
            *(void **)&frame[0x64] = D_01B072A0;
            FIELD(D_01B072A0, f32 *, 0x20) = 1.0f;
            FIELD(D_01B072A0, f32 *, 0x24) = 1.0f;
            func_01B16D98(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B08DB0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            *(u32 *)&frame[0x5C] = (u32)D_01B1C15C;
            *(void **)&frame[0x58] = D_01B07900;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1C130;
            FIELD(&frame[0x50], s32 *, 0x14) = 7;
            func_01B19D70(&frame[0x50]);
            var_4 = 0;
            FIELD(object, s32 *, 0x2C) = 0;
            goto block_97;
        }
        break;
    case 0x17:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x1E) {
            FIELD(object, u32 *, 0x18) = (u32)(state + 1);
        }
        break;
    case 0x18:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x49) {
            FIELD(object, u32 *, 0x18) = 0x1EU;
            goto loop_1;
        }
        break;
    case 0x1E:
        FIELD(object, u32 *, 0x18) = 0x1FU;
        FIELD(object, s32 *, 0x2C) = 0;
    block_59:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 5) {
            D_01B09DD8 = 0x1E;
            var_4 = 0;
            FIELD(object, s32 *, 0x2C) = 0;
            goto block_97;
        }
        break;
    case 0x1F:
        goto block_59;
    case 0x20:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 9) {
            *(void **)&frame[0x50] = D_01B06F30;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            func_01B10498(&frame[0x50]);
            FIELD(D_01B06F30, f32 *, 0x30) = 255.0f;
            FIELD(D_01B06F30, s32 *, 0x2C) = 0x43000000;
            *(void **)&frame[0x50] = D_01B06F30;
            FIELD(&frame[0x50], u8 **, 4) = (u8 *)0x3D2AAAAB;
            FIELD(D_01B06F30, f32 *, 0x28) = 255.0f;
            FIELD(D_01B06F30, f32 *, 0x24) = 255.0f;
            FIELD(D_01B06F30, f32 *, 0x20) = 255.0f;
            FIELD(D_01B06F30, f32 *, 0x38) = 255.0f;
            FIELD(D_01B06F30, f32 *, 0x34) = 255.0f;
            FIELD(D_01B06F30, s32 *, 0x3C) = 0;
            FIELD(&frame[0x50], u8 **, 8) = (u8 *)1;
            func_01B10690(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B072D0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B15578(&frame[0x50]);
            func_002DD0B0(D_01B072D0 + 0x20, D_01B07130 + 0x20);
            *(void **)&frame[0x50] = D_01B07300;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B15578(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B07A50;
            FIELD(D_01B07300, f32 *, 0x2C) = 0.048f;
            *(void **)&frame[0x60] = D_01B07750;
            *(void **)&frame[0x64] = D_01B07300;
            FIELD(D_01B07300, f32 *, 0x20) = 1.0f;
            FIELD(D_01B07300, f32 *, 0x24) = 1.0f;
            FIELD(D_01B07300, f32 *, 0x28) = 1.0f;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            *(void **)&frame[0x5C] = D_01B07130;
            func_01B16D98(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B08EB0;
            *(void **)&frame[0x58] = D_01B07A50;
            *(u32 *)&frame[0x5C] = (u32)D_01B1C15C;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1C130;
            FIELD(&frame[0x50], s32 *, 0x14) = 2;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            func_01B19D70(&frame[0x50]);
            FIELD(temp_30, f32 *, 0x28) = 1.0f;
            FIELD(temp_30, f32 *, 0x2C) = 0.4f;
            FIELD(temp_30, f32 *, 0x20) = 1.0f;
            FIELD(temp_30, f32 *, 0x24) = 1.0f;
            FIELD(D_01B07BA0, u8 **, 0x140) = D_01B07130;
            *(void **)&frame[0x80] = D_01B08FB0;
            func_01B19DC0(&frame[0x80]);
            *(void **)&frame[0x50] = D_01B08FB0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            *(void **)&frame[0x58] = D_01B07BA0;
            *(u32 *)&frame[0x5C] = (u32)D_01B1C15C;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1C130;
            FIELD(&frame[0x50], s32 *, 0x14) = 9;
            func_01B19D70(&frame[0x50]);
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            *(void **)&frame[0x5C] = D_01B07130;
            *(u32 *)&frame[0x60] = (u32)D_01B00848;
            FIELD(&frame[0x50], s32 *, 0x14) = 1;
            *(void **)&frame[0x50] = D_01B09AE8;
            func_01B19500(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B09AE8;
            *(u32 *)&frame[0x54] = 0;
            func_01B194C8(&frame[0x50]);
            D_01B09E10 = 0xA;
            var_4 = 0;
            FIELD(object, s32 *, 0x2C) = 0;
            goto block_97;
        }
        break;
    case 0x21:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0xF) {
            FIELD(object, u32 *, 0x18) = 0x28U;
            goto loop_1;
        }
        break;
    case 0x28:
        *(void **)&frame[0x50] = D_01B073F0;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        func_01B15578(&frame[0x50]);
        *(void **)&frame[0x50] = D_01B07E40;
        FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
        FIELD(D_01B073F0, f32 *, 0x28) = 1.0f;
        FIELD(D_01B073F0, f32 *, 0x2C) = 0.12f;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        *(void **)&frame[0x5C] = D_01B06DF0;
        *(void **)&frame[0x60] = D_01B07750;
        *(void **)&frame[0x64] = D_01B073F0;
        FIELD(D_01B073F0, f32 *, 0x20) = 1.0f;
        FIELD(D_01B073F0, f32 *, 0x24) = 1.0f;
        func_01B16D98(&frame[0x50]);
        *(void **)&frame[0x50] = D_01B091B0;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(u32 *)&frame[0x5C] = (u32)D_01B1C15C;
        *(void **)&frame[0x58] = D_01B07E40;
        FIELD(&frame[0x50], u8 **, 0x10) = D_01B1C130;
        FIELD(&frame[0x50], s32 *, 0x14) = 3;
        func_01B19D70(&frame[0x50]);
        D_01B09BE0 = 0x1E;
        var_4 = 0;
        FIELD(object, s32 *, 0x2C) = 0;
        goto block_97;
    case 0x29:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x1E) {
            D_01B09E58 = 0xC8;
            D_01B09BE0 = 0xA;
            goto block_96;
        }
        break;
    case 0x2A:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x32) {
            D_01B09DD8 = 0x32;
            goto block_96;
        }
        break;
    case 0x2B:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x46) {
            D_01B09E58 = 0xB4;
            var_4 = 0;
            FIELD(object, s32 *, 0x2C) = 0;
            goto block_97;
        }
        break;
    case 0x2C:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x78) {
            FIELD(object, u32 *, 0x18) = 0x32U;
            goto loop_1;
        }
        break;
    case 0x32:
        FIELD(object, u32 *, 0x18) = 0x33U;
    block_74:
        func_0014D3F0(7, 1, func_002B49A0(D_01B00848, 5, 0));
        D_01B09E58 = 0x19A;
        FIELD(temp_22, f32 *, 0x2C) = 0.0385f;
        FIELD(temp_22, f32 *, 0x28) = 1.0f;
        FIELD(temp_22, f32 *, 0x20) = 1.0f;
        FIELD(temp_22, f32 *, 0x24) = 1.0f;
        *(void **)&frame[0x84] = D_01B08CB0;
        func_01B19DC0(&frame[0x84]);
        *(void **)&frame[0x50] = D_01B08CB0;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(u32 *)&frame[0x5C] = (u32)D_01B1C15C;
        *(void **)&frame[0x58] = D_01B077B0;
        FIELD(&frame[0x50], u8 **, 0x10) = D_01B1C130;
        FIELD(&frame[0x50], s32 *, 0x14) = 4;
        func_01B19D70(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
        *(void **)&frame[0x5C] = D_01B07130;
        *(u32 *)&frame[0x60] = (u32)D_01B00848;
        FIELD(&frame[0x50], s32 *, 0x14) = 2;
        *(void **)&frame[0x50] = D_01B09B20;
        func_01B19500(&frame[0x50]);
        *(void **)&frame[0x50] = D_01B09B20;
        *(u32 *)&frame[0x54] = 0;
        func_01B194C8(&frame[0x50]);
        var_4 = 0;
        FIELD(object, s32 *, 0x2C) = 0;
        goto block_97;
    case 0x33:
        goto block_74;
    case 0x34:
        if (FIELD(D_01B07300, f32 *, 0x2C) > 0.03f) {
            FIELD(D_01B07300, f32 *, 0x2C) = (f32)(FIELD(D_01B07300, f32 *, 0x2C) - 0.001f);
        }
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x43) {
            D_01B09E10 = 0x1E;
            D_01B09E58 = 0x190;
            D_01B09DD8 = 0x3C;
            FIELD(temp_30, f32 *, 0x28) = 1.0f;
            FIELD(temp_30, f32 *, 0x2C) = 0.044999998f;
            FIELD(temp_30, f32 *, 0x20) = 1.0f;
            FIELD(temp_30, f32 *, 0x24) = 1.0f;
            FIELD(D_01B07CF0, u8 **, 0x140) = D_01B05280;
            *(void **)&frame[0x88] = D_01B090B0;
            func_01B19DC0(&frame[0x88]);
            *(void **)&frame[0x50] = D_01B090B0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            *(u32 *)&frame[0x5C] = (u32)D_01B1C15C;
            *(void **)&frame[0x58] = D_01B07CF0;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1C130;
            FIELD(&frame[0x50], s32 *, 0x14) = 6;
            func_01B19D70(&frame[0x50]);
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            *(void **)&frame[0x5C] = D_01B05280;
            *(u32 *)&frame[0x60] = (u32)D_01B00848;
            FIELD(&frame[0x50], s32 *, 0x14) = 5;
            *(void **)&frame[0x50] = D_01B09B90;
            func_01B19500(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B09B90;
            *(u32 *)&frame[0x54] = 0;
            func_01B194C8(&frame[0x50]);
            goto block_96;
        }
        break;
    case 0x35:
        if (FIELD(D_01B05280, s32 *, 0x38) & 1) {
            *(void **)&frame[0x8C] = D_01B090B0;
            func_01B19EC8(&frame[0x8C]);
            *(void **)&frame[0x90] = D_01B090B0;
            func_01B19DC0(&frame[0x90]);
            *(void **)&frame[0x94] = D_01B07CF0;
            func_01B16E90(&frame[0x94]);
            *(void **)&frame[0x98] = D_01B07CF0;
            func_01B16DE8(&frame[0x98]);
            FIELD(object, u32 *, 0x18) = 0x3CU;
            goto loop_1;
        }
    block_101:
        var_4 = FIELD(object, s32 *, 0x2C);
        break;
    case 0x3C:
        FIELD(object, u32 *, 0x18) = 0x3DU;
    block_81:
        FIELD(temp_30, f32 *, 0x28) = 1.0f;
        FIELD(temp_30, f32 *, 0x2C) = 0.28f;
        FIELD(temp_30, f32 *, 0x20) = 1.0f;
        FIELD(temp_30, f32 *, 0x24) = 1.0f;
        func_002DD0B0(D_01B07360 + 0x20, D_01B05280 + 0x20);
        FIELD(D_01B07BA0, u8 **, 0x140) = D_01B07360;
        *(void **)&frame[0x9C] = D_01B08FB0;
        func_01B19DC0(&frame[0x9C]);
        *(void **)&frame[0x50] = D_01B08FB0;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(u32 *)&frame[0x5C] = (u32)D_01B1C15C;
        FIELD(&frame[0x50], u8 **, 0x10) = D_01B1C130;
        *(void **)&frame[0x64] = NULL;
        *(void **)&frame[0x58] = D_01B07BA0;
        func_01B19D70(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        *(void **)&frame[0x58] = D_01B07BA0;
        FIELD(&frame[0x50], u8 **, 0xC) = D_01B00A20;
        *(u32 *)&frame[0x60] = (u32)D_01B00848;
        FIELD(&frame[0x50], s32 *, 0x14) = 3;
        *(void **)&frame[0x50] = D_01B09B58;
        func_01B19500(&frame[0x50]);
        *(void **)&frame[0x50] = D_01B09B58;
        *(u32 *)&frame[0x54] = 0;
        func_01B194C8(&frame[0x50]);
        var_4 = 0;
        FIELD(object, s32 *, 0x2C) = 0;
        goto block_97;
    case 0x3D:
        goto block_81;
    case 0x3E:
        var_4 = FIELD(object, s32 *, 0x2C);
        var_2 = var_4 < 0x1E;
        if (var_4 >= 8) {
            *(void **)&frame[0x58] = D_01B07360;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            FIELD(&frame[0x50], u8 **, 0xC) = D_01B00AB0;
            *(void **)&frame[0x50] = D_01B06E30;
            func_01B0FD50(&frame[0x50]);
            FIELD(D_01B06E30, f32 *, 0x30) = 128.0f;
            FIELD(D_01B06E30, f32 *, 0x3C) = 64.0f;
            FIELD(D_01B06E30, f32 *, 0x60) = 1.0f;
            FIELD(D_01B06E30, f32 *, 0x64) = 0.9f;
            *(void **)&frame[0x50] = D_01B06E30;
            FIELD(&frame[0x50], u8 **, 0xC) = (u8 *)0x3D0D3DCB;
            FIELD(D_01B06E30, f32 *, 0x28) = 64.0f;
            FIELD(D_01B06E30, f32 *, 0x24) = 64.0f;
            FIELD(D_01B06E30, f32 *, 0x20) = 64.0f;
            FIELD(D_01B06E30, s32 *, 0x2C) = 0;
            FIELD(D_01B06E30, f32 *, 0x38) = 128.0f;
            FIELD(D_01B06E30, f32 *, 0x34) = 128.0f;
            *(u32 *)&frame[0x54] = 0;
            FIELD(&frame[0x50], u8 **, 8) = (u8 *)0x3D0D3DCB;
            func_01B10410(&frame[0x50]);
            var_4 = 0;
            FIELD(object, s32 *, 0x2C) = 0;
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        block_85:
            var_2 = var_4 < 0x1E;
        }
        if (var_2 == 0) {
            FIELD(D_01B06F30, f32 *, 0x30) = 255.0f;
            FIELD(D_01B06F30, s32 *, 0x3C) = 0x43000000;
            *(void **)&frame[0x50] = D_01B06F30;
            FIELD(&frame[0x50], u8 **, 4) = (u8 *)0x3D088889;
            FIELD(&frame[0x50], u8 **, 8) = (u8 *)1;
            FIELD(D_01B06F30, f32 *, 0x28) = 255.0f;
            FIELD(D_01B06F30, f32 *, 0x24) = 255.0f;
            FIELD(D_01B06F30, f32 *, 0x20) = 255.0f;
            FIELD(D_01B06F30, s32 *, 0x2C) = 0;
            FIELD(D_01B06F30, f32 *, 0x38) = 255.0f;
            FIELD(D_01B06F30, f32 *, 0x34) = 255.0f;
        block_95:
            func_01B106E0(&frame[0x50]);
            goto block_96;
        }
        break;
    case 0x3F:
        var_4 = FIELD(object, s32 *, 0x2C);
        goto block_85;
    case 0x40:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x3A) {
            FIELD(object, u32 *, 0x18) = 0x46U;
            goto loop_1;
        }
        break;
    case 0x46:
        D_01B09BE0 = 0x14;
        D_01B09E58 = 0x2BC;
        var_4 = 0;
        FIELD(object, s32 *, 0x2C) = 0;
        goto block_97;
    case 0x47:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 > 0) {
            *(void **)&frame[0xA0] = D_01B06E30;
            func_01B103A8(&frame[0xA0]);
            *(void **)&frame[0xA4] = D_01B06E30;
            func_01B0FDD8(&frame[0xA4]);
            *(void **)&frame[0xA8] = D_01B091B0;
            func_01B19EC8(&frame[0xA8]);
            *(void **)&frame[0xAC] = D_01B091B0;
            func_01B19DC0(&frame[0xAC]);
            *(void **)&frame[0xB0] = D_01B08FB0;
            func_01B19EC8(&frame[0xB0]);
            *(void **)&frame[0xB4] = D_01B08FB0;
            func_01B19DC0(&frame[0xB4]);
            *(void **)&frame[0xB8] = D_01B05280;
            func_01B0DDC8(&frame[0xB8]);
            *(void **)&frame[0xBC] = D_01B05280;
            func_01B0DCA0(&frame[0xBC]);
            *(void **)&frame[0xC0] = D_01B052C0;
            func_01B0DDC8(&frame[0xC0]);
            *(void **)&frame[0xC4] = D_01B052C0;
            func_01B0DCA0(&frame[0xC4]);
            *(void **)&frame[0xC8] = D_01B05120;
            func_01B0FAA0(&frame[0xC8]);
            *(void **)&frame[0xCC] = D_01B05120;
            func_01B0F8B8(&frame[0xCC]);
            *(void **)&frame[0xD0] = D_01B05180;
            func_01B0FAA0(&frame[0xD0]);
            *(void **)&frame[0xD4] = D_01B05180;
            func_01B0F8B8(&frame[0xD4]);
            *(void **)&frame[0xD8] = D_01B051E0;
            func_01B0FCC8(&frame[0xD8]);
            *(void **)&frame[0xDC] = D_01B051E0;
            func_01B0FB78(&frame[0xDC]);
            *(void **)&frame[0xE0] = D_01B05230;
            func_01B0FCC8(&frame[0xE0]);
            *(void **)&frame[0xE4] = D_01B05230;
            func_01B0FB78(&frame[0xE4]);
            goto block_96;
        }
        break;
    case 0x48:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 2) {
            FIELD(D_01B06F30, f32 *, 0x30) = 255.0f;
            FIELD(D_01B06F30, s32 *, 0x2C) = 0x43000000;
            *(void **)&frame[0x50] = D_01B06F30;
            FIELD(&frame[0x50], u8 **, 4) = (u8 *)0x3DCCCCCD;
            FIELD(&frame[0x50], u8 **, 8) = (u8 *)1;
            FIELD(D_01B06F30, f32 *, 0x28) = 255.0f;
            FIELD(D_01B06F30, f32 *, 0x24) = 255.0f;
            FIELD(D_01B06F30, f32 *, 0x20) = 255.0f;
            FIELD(D_01B06F30, f32 *, 0x38) = 255.0f;
            FIELD(D_01B06F30, f32 *, 0x34) = 255.0f;
            FIELD(D_01B06F30, s32 *, 0x3C) = 0;
            goto block_95;
        }
        break;
    case 0x49:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x5A) {
            FIELD(object, u32 *, 0x18) = 0x2710U;
            goto loop_1;
        }
        break;
    case 0x2710:
        *(void **)&frame[0x50] = D_01B06D30;
        FIELD(&frame[0x50], u8 **, 8) = (u8 *)0x3DCCCCCD;
        FIELD(&frame[0x50], u8 **, 0xC) = (u8 *)0x3F800000;
        D_01B09DD8 = (s32)state;
        FIELD(D_01B06D30, f32 *, 0x6C) = 1.0f;
        FIELD(D_01B06D30, f32 *, 0x68) = 1.0f;
        FIELD(D_01B06D30, f32 *, 0x64) = 1.0f;
        FIELD(D_01B06D30, f32 *, 0x60) = 1.0f;
        FIELD(D_01B06D30, f32 *, 0x38) = 1.0f;
        FIELD(D_01B06D30, f32 *, 0x34) = 1.0f;
        FIELD(D_01B06D30, f32 *, 0x30) = 1.0f;
        D_01B09E58 = (s32)state;
        D_01B09BE0 = (s32)state;
        D_01B09E10 = (s32)state;
        *(u32 *)&frame[0x54] = 0;
        func_01B14AD0(&frame[0x50]);
        *(void **)&frame[0xE8] = D_01B06FF0;
        func_01B11CC8(&frame[0xE8]);
        *(void **)&frame[0xEC] = D_01B06FF0;
        func_01B11BC0(&frame[0xEC]);
        *(u32 *)&frame[0xF0] = *(*((s32 **)&frame[0xF4]));
        func_01B1ADC8(&frame[0xF0]);
        goto block_101;
    }
    FIELD(object, s32 *, 0x2C) = (s32)(var_4 + 1);
    FIELD(object, s32 *, 0x28) = (s32)(FIELD(object, s32 *, 0x28) + 1);
}