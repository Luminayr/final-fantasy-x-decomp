/* Group 11 effect 09208. State controller at 0x01B0DFA0.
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
extern int func_001AF358(void);
extern void func_001B6790(int, void *);
extern void func_001B6BB0(void *, void *);
extern void func_001C5E90(void *, int, int);
extern void func_001CE2F0(int, int);
extern int func_001CE940(void *);
extern void func_00282060(void *, int, int);
extern void *func_002B49A0(int, int, int);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_01B0CD88(void *);
extern void func_01B0FCC8(void *);
extern void func_01B0FD48(void *);
extern void func_01B0FE70(void *);
extern void func_01B0FED8(void *);
extern void func_01B11A10(void *);
extern void func_01B11AD0(void *);
extern void func_01B11CB8(void *);
extern void func_01B11D20(void *);
extern void func_01B11D90(void *);
extern void func_01B11EE0(void *);
extern void func_01B11F68(void *);
extern void func_01B11FF0(void *);
extern void func_01B125C0(void *);
extern void func_01B12628(void *);
extern void func_01B126B0(void *);
extern void func_01B128A8(void *);
extern void func_01B128F8(void *);
extern void func_01B13830(void *);
extern void func_01B13D38(void *);
extern void func_01B13DD8(void *);
extern int func_01B13EE0(void *);
extern void func_01B16AD8(void *);
extern void func_01B16C08(void *);
extern void func_01B16CE8(void *);
extern int func_01B17790(void *);
extern void func_01B17C60(void *);
extern void func_01B18FB0(void *);
extern void func_01B19000(void *);
extern void func_01B190A8(void *);
extern void func_01B1A868(void *);
extern void func_01B1B6E0(void *);
extern void func_01B1B718(void *);
extern void func_01B1BF88(void *);
extern void func_01B1BFD8(void *);
extern void func_01B1C0E0(void *);
extern void func_01B1CFE0(void *);
extern unsigned char D_01B09140[];
extern unsigned char D_01B08B40[];
extern unsigned char D_01B08D40[];
extern int D_01B00904;
extern unsigned char D_01B00CF0[];
extern unsigned char D_01B08E00[];
extern unsigned char D_01B00D30[];
extern unsigned char D_01B07240[];
extern unsigned char D_01B00910;
extern unsigned char D_01B08C00[];
extern unsigned char D_01B00A50[];
extern unsigned char D_01B00A20[];
extern unsigned char D_01B089E0[];
extern unsigned char D_01B09560[];
extern unsigned char D_01B08EA0[];
extern unsigned char D_01B08F40[];
extern unsigned char D_01B08F90[];
extern unsigned char D_01B06FE0[];
extern unsigned char D_01B07030[];
extern unsigned char D_01B00D70[];
extern unsigned char D_01B025D0[];
extern unsigned char D_01B06F20[];
extern unsigned char D_01B00860[];
extern unsigned char D_01B06F80[];
extern unsigned char D_01B008B0[];
extern unsigned char D_01B07080[];
extern unsigned char D_01B070C0[];
extern unsigned char D_01B0BC08[];
extern int D_01B00848;
extern unsigned char D_01B00AB0[];
extern unsigned char D_01B0B8C0[];
extern int D_01B0B9F0;
extern unsigned char D_01B09080[];
extern unsigned char D_01B095C0[];
extern unsigned char D_01B0AAC0[];
extern int D_01B1E36C;
extern unsigned char D_01B1E340[];
extern unsigned char D_01B091A0[];
extern int D_01B00854;
extern unsigned char D_01B09B00[];
extern unsigned char D_01B0AEC0[];
extern unsigned char D_01B09170[];
extern int D_01B00850;
extern unsigned char D_01B099B0[];
extern unsigned char D_01B0ADC0[];
extern int D_01B0BC68;
extern unsigned char D_01B090B0[];
extern unsigned char D_01B09710[];
extern unsigned char D_01B0ABC0[];
extern unsigned char D_01B090E0[];
extern unsigned char D_01B09110[];
extern unsigned char D_01B09860[];
extern unsigned char D_01B0ACC0[];
extern unsigned char D_01B0B8F8[];
extern int D_01B0BC20;
extern unsigned char D_01B09200[];
extern unsigned char D_01B09C50[];
extern unsigned char D_01B0AFC0[];
extern int D_01B0BA28;
extern unsigned char D_01B0B930[];
extern unsigned char D_01B0B9A0[];
extern unsigned char D_01B0B968[];
extern unsigned char D_01B08C40[];

void ovl_09208_dfa0(EffectUpdate *update)
{
    u8 frame[0xF0] __attribute__((aligned(16)));
    s32 temp_2;
    s32 var_2;
    s32 var_4;
    u32 state;
    u8 *temp_22;
    u8 *temp_30;
    void *temp_21;
    void *object;

    temp_30 = D_01B09140 + 0x90;
    *(void **)&frame[0xE4] = update;
    object = update->object;
loop_1:
    state = FIELD(object, u32 *, 0x18);
    switch (state) {
    default:
        var_4 = FIELD(object, s32 *, 0x2C);
        break;
    case 0x0:
        if (func_001CE940((void *)D_01B00904) == 0xFF) {
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            FIELD(&frame[0x50], u8 **, 8) = (u8 *)1;
            *(void **)&frame[0x50] = D_01B08E00;
            *(u8 *)&frame[0x5C] = 0;
            func_01B13D38(&frame[0x50]);
        } else {
            temp_2 = func_001CE940((void *)D_01B00904);
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            *(u32 *)&frame[0x58] = temp_2;
            *(void **)&frame[0x50] = D_01B08E00;
            *(u8 *)&frame[0x5C] = 0;
            func_01B13D38(&frame[0x50]);
        }
        *(void **)&frame[0x50] = D_01B08B40;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        temp_22 = D_01B07240 + 0x16B0;
        func_01B16AD8(&frame[0x50]);
        temp_21 = object + 0x30;
        FIELD(D_01B08B40, f32 *, 0x30) = 0.3f;
        FIELD(D_01B08B40, f32 *, 0x6C) = 0.3f;
        FIELD(D_01B08B40, f32 *, 0x68) = 0.3f;
        FIELD(D_01B08B40, f32 *, 0x64) = 0.3f;
        FIELD(D_01B08B40, f32 *, 0x60) = 0.3f;
        FIELD(D_01B08B40, f32 *, 0x38) = 0.3f;
        FIELD(D_01B08B40, f32 *, 0x34) = 0.3f;
        FIELD(&frame[0x50], u8 **, 8) = (u8 *)0x3CA3D70A;
        *(void **)&frame[0x50] = D_01B08B40;
        *(u32 *)&frame[0x54] = 0;
        func_01B16C08(&frame[0x50]);
        *(void **)&frame[0x60] = NULL;
        *(void **)&frame[0x64] = NULL;
        *(float *)&frame[0x68] = 0.0f;
        *(u32 *)&frame[0x6C] = 0;
        func_001B6790((s32)D_01B00910, temp_21);
        func_002DD0B0(object + 0x40, temp_22);
        if (func_001AF358() == 0x01590000) {
            (*((f32 *)&frame[0x68])) += 80.0f;
            func_002DD020(&frame[0x50], temp_21, &frame[0x60]);
            func_001B6BB0((void *)(u32)D_01B00910, &frame[0x50]);
            func_002DD020(temp_22, temp_22, &frame[0x60]);
        }
        *(void **)&frame[0x50] = D_01B08C00;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        *(void **)&frame[0x58] = D_01B07240;
        func_01B0FED8(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 0x10) = D_01B00A50;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        FIELD(&frame[0x50], u8 **, 8) = D_01B00A20;
        *(void **)&frame[0x50] = D_01B089E0;
        *(void **)&frame[0x5C] = D_01B09560;
        func_01B1A868(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        FIELD(D_01B089E0, s32 *, 0x150) = (s32)FIELD(D_01B08EA0, s32 *, 0x58);
        FIELD(D_01B089E0, s32 *, 0x154) = 0x72;
        *(void **)&frame[0x58] = D_01B089E0;
        *(void **)&frame[0x50] = D_01B08F40;
        func_01B17C60(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        FIELD(D_01B08F40, f32 *, 0x30) = -0.05f;
        FIELD(D_01B08F40, f32 *, 0x34) = 3.8f;
        FIELD(D_01B08F40, f32 *, 0x38) = -0.1f;
        *(void **)&frame[0x50] = D_01B08F90;
        *(void **)&frame[0x58] = D_01B089E0;
        func_01B17C60(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        FIELD(D_01B08F90, f32 *, 0x30) = -0.55f;
        FIELD(D_01B08F90, f32 *, 0x34) = 15.0f;
        FIELD(D_01B08F90, f32 *, 0x38) = -0.1f;
        *(void **)&frame[0x50] = D_01B06FE0;
        *(void **)&frame[0x58] = D_01B08C00;
        *(u32 *)&frame[0x5C] = 0;
        func_01B11D20(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        *(void **)&frame[0x50] = D_01B07030;
        *(void **)&frame[0x58] = D_01B08F90;
        *(void **)&frame[0x5C] = D_01B06FE0;
        func_01B11D20(&frame[0x50]);
        func_00282060(D_01B00D70, 1, 0x80);
        func_00282060(D_01B025D0, 4, 0x60);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(void **)&frame[0x50] = D_01B06F20;
        *(void **)&frame[0x58] = D_01B07030;
        *(void **)&frame[0x5C] = D_01B08F40;
        *(void **)&frame[0x60] = D_01B00D70;
        *(void **)&frame[0x64] = D_01B00860;
        *(void **)&frame[0x68] = D_01B089E0;
        func_01B11A10(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(void **)&frame[0x50] = D_01B06F80;
        *(void **)&frame[0x58] = D_01B07030;
        *(void **)&frame[0x5C] = D_01B08F40;
        *(void **)&frame[0x60] = D_01B025D0;
        *(void **)&frame[0x64] = D_01B008B0;
        *(void **)&frame[0x68] = D_01B089E0;
        func_01B11A10(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(void **)&frame[0x50] = D_01B07080;
        *(void **)&frame[0x58] = D_01B06F20;
        func_01B0FCC8(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(void **)&frame[0x50] = D_01B070C0;
        *(void **)&frame[0x58] = D_01B06F20;
        func_01B0FCC8(&frame[0x50]);
        func_01B0CD88(D_01B0BC08);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
        *(u32 *)&frame[0x60] = (u32)D_01B00848;
        *(void **)&frame[0x50] = D_01B0B8C0;
        *(void **)&frame[0x5C] = D_01B09140;
        *(void **)&frame[0x64] = NULL;
        func_01B1B718(&frame[0x50]);
        *(void **)&frame[0x50] = D_01B0B8C0;
        *(u32 *)&frame[0x54] = 0;
        func_01B1B6E0(&frame[0x50]);
        D_01B0B9F0 = 0xA;
        FIELD(object, u32 *, 0x18) = 0xAU;
        FIELD(object, s32 *, 0x2C) = 0;
        goto loop_1;
    case 0xA:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0xF) {
            func_0014D3F0(7, 0, func_002B49A0(D_01B00848, 5, 0));
        block_97:
            var_4 = FIELD(object, s32 *, 0x2C);
        block_98:
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        }
        break;
    case 0xB:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x19) {
            *(void **)&frame[0x50] = D_01B09080;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B17790(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B095C0;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            FIELD(D_01B09080, f32 *, 0x28) = 1.0f;
            FIELD(D_01B09080, f32 *, 0x2C) = 0.080000006f;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            *(void **)&frame[0x5C] = D_01B08F40;
            *(void **)&frame[0x60] = D_01B09560;
            *(void **)&frame[0x64] = D_01B09080;
            FIELD(D_01B09080, f32 *, 0x20) = 1.0f;
            FIELD(D_01B09080, f32 *, 0x24) = 1.0f;
            func_01B18FB0(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B0AAC0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            *(u32 *)&frame[0x5C] = (u32)D_01B1E36C;
            *(void **)&frame[0x58] = D_01B095C0;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1E340;
            FIELD(&frame[0x50], s32 *, 0x14) = 5;
            func_01B1BF88(&frame[0x50]);
            goto block_97;
        }
        break;
    case 0xC:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x35) {
            *(void **)&frame[0x50] = temp_30;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B17790(&frame[0x50]);
            FIELD(temp_30, f32 *, 0x20) = 1.0f;
            FIELD(temp_30, f32 *, 0x2C) = 0.05f;
            FIELD(temp_30, f32 *, 0x24) = 1.0f;
            FIELD(temp_30, f32 *, 0x28) = 1.0f;
            *(void **)&frame[0x50] = D_01B091A0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B17790(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B08EA0;
            *(u32 *)&frame[0x54] = (u32)D_01B00854;
            *(void **)&frame[0x58] = D_01B091A0 + 0x20;
            func_01B13830(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B09B00;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            FIELD(D_01B091A0, f32 *, 0x2C) = 1.0f;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            *(void **)&frame[0x5C] = D_01B091A0;
            *(void **)&frame[0x60] = D_01B09560;
            *(void **)&frame[0x64] = temp_30;
            func_01B18FB0(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B0AEC0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            *(u32 *)&frame[0x5C] = (u32)D_01B1E36C;
            *(void **)&frame[0x58] = D_01B09B00;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1E340;
            FIELD(&frame[0x50], s32 *, 0x14) = 8;
            func_01B1BF88(&frame[0x50]);
            goto block_97;
        }
        break;
    case 0xD:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x36) {
            *(void **)&frame[0x50] = D_01B09170;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B17790(&frame[0x50]);
            *(u32 *)&frame[0x54] = (u32)D_01B00850;
            *(void **)&frame[0x58] = D_01B09170 + 0x20;
            *(void **)&frame[0x50] = D_01B08EA0;
            func_01B13830(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B099B0;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            FIELD(D_01B09170, f32 *, 0x2C) = 1.0f;
            *(void **)&frame[0x5C] = D_01B09170;
            *(void **)&frame[0x60] = D_01B09560;
            *(void **)&frame[0x64] = temp_30;
            func_01B18FB0(&frame[0x50]);
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            *(u32 *)&frame[0x5C] = (u32)D_01B1E36C;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1E340;
            FIELD(&frame[0x50], s32 *, 0x14) = 8;
            *(void **)&frame[0x50] = D_01B0ADC0;
            *(void **)&frame[0x58] = D_01B099B0;
            func_01B1BF88(&frame[0x50]);
            FIELD(object, u32 *, 0x18) = 0x14U;
            goto loop_1;
        }
        break;
    case 0x14:
        FIELD(object, s32 *, 0x2C) = 0;
        FIELD(object, u32 *, 0x18) = 0x15U;
    block_52:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0xF) {
            D_01B0BC68 = 0x96;
            goto block_97;
        }
        break;
    case 0x15:
        goto block_52;
    case 0x16:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x14) {
            *(void **)&frame[0x50] = D_01B090B0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B17790(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B09710;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            FIELD(D_01B090B0, f32 *, 0x28) = 1.0f;
            FIELD(D_01B090B0, f32 *, 0x2C) = 0.03f;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            *(void **)&frame[0x5C] = D_01B08F40;
            *(void **)&frame[0x60] = D_01B09560;
            *(void **)&frame[0x64] = D_01B090B0;
            FIELD(D_01B090B0, f32 *, 0x20) = 1.0f;
            FIELD(D_01B090B0, f32 *, 0x24) = 1.0f;
            func_01B18FB0(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B0ABC0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            *(u32 *)&frame[0x5C] = (u32)D_01B1E36C;
            *(void **)&frame[0x58] = D_01B09710;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1E340;
            FIELD(&frame[0x50], s32 *, 0x14) = 7;
            func_01B1BF88(&frame[0x50]);
            var_4 = 0;
            FIELD(object, s32 *, 0x2C) = 0;
            goto block_98;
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
    block_61:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 5) {
            D_01B0B9F0 = 0x1E;
            var_4 = 0;
            FIELD(object, s32 *, 0x2C) = 0;
            goto block_98;
        }
        break;
    case 0x1F:
        goto block_61;
    case 0x20:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 9) {
            *(void **)&frame[0x50] = D_01B08D40;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            func_01B126B0(&frame[0x50]);
            FIELD(D_01B08D40, f32 *, 0x30) = 255.0f;
            FIELD(D_01B08D40, s32 *, 0x2C) = 0x43000000;
            *(void **)&frame[0x50] = D_01B08D40;
            FIELD(&frame[0x50], u8 **, 4) = (u8 *)0x3D2AAAAB;
            FIELD(D_01B08D40, f32 *, 0x28) = 255.0f;
            FIELD(D_01B08D40, f32 *, 0x24) = 255.0f;
            FIELD(D_01B08D40, f32 *, 0x20) = 255.0f;
            FIELD(D_01B08D40, f32 *, 0x38) = 255.0f;
            FIELD(D_01B08D40, f32 *, 0x34) = 255.0f;
            FIELD(D_01B08D40, s32 *, 0x3C) = 0;
            FIELD(&frame[0x50], u8 **, 8) = (u8 *)1;
            func_01B128A8(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B090E0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B17790(&frame[0x50]);
            func_002DD0B0(D_01B090E0 + 0x20, D_01B08F40 + 0x20);
            *(void **)&frame[0x50] = D_01B09110;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            func_01B17790(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B09860;
            FIELD(D_01B09110, f32 *, 0x2C) = 0.048f;
            *(void **)&frame[0x60] = D_01B09560;
            *(void **)&frame[0x64] = D_01B09110;
            FIELD(D_01B09110, f32 *, 0x20) = 1.0f;
            FIELD(D_01B09110, f32 *, 0x24) = 1.0f;
            FIELD(D_01B09110, f32 *, 0x28) = 1.0f;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            *(void **)&frame[0x5C] = D_01B08F40;
            func_01B18FB0(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B0ACC0;
            *(void **)&frame[0x58] = D_01B09860;
            *(u32 *)&frame[0x5C] = (u32)D_01B1E36C;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1E340;
            FIELD(&frame[0x50], s32 *, 0x14) = 2;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            func_01B1BF88(&frame[0x50]);
            FIELD(temp_30, f32 *, 0x28) = 1.0f;
            FIELD(temp_30, f32 *, 0x2C) = 0.4f;
            FIELD(temp_30, f32 *, 0x20) = 1.0f;
            FIELD(temp_30, f32 *, 0x24) = 1.0f;
            FIELD(D_01B099B0, u8 **, 0x140) = D_01B08F40;
            *(void **)&frame[0x70] = D_01B0ADC0;
            func_01B1BFD8(&frame[0x70]);
            *(void **)&frame[0x50] = D_01B0ADC0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            *(void **)&frame[0x58] = D_01B099B0;
            *(u32 *)&frame[0x5C] = (u32)D_01B1E36C;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1E340;
            FIELD(&frame[0x50], s32 *, 0x14) = 9;
            func_01B1BF88(&frame[0x50]);
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            *(void **)&frame[0x5C] = D_01B08F40;
            *(u32 *)&frame[0x60] = (u32)D_01B00848;
            FIELD(&frame[0x50], s32 *, 0x14) = 1;
            *(void **)&frame[0x50] = D_01B0B8F8;
            func_01B1B718(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B0B8F8;
            *(u32 *)&frame[0x54] = 0;
            func_01B1B6E0(&frame[0x50]);
            D_01B0BC20 = 0xA;
            var_4 = 0;
            FIELD(object, s32 *, 0x2C) = 0;
            goto block_98;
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
        *(void **)&frame[0x50] = D_01B09200;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        func_01B17790(&frame[0x50]);
        *(void **)&frame[0x50] = D_01B09C50;
        FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
        FIELD(D_01B09200, f32 *, 0x28) = 1.0f;
        FIELD(D_01B09200, f32 *, 0x2C) = 0.12f;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        *(void **)&frame[0x5C] = D_01B08C00;
        *(void **)&frame[0x60] = D_01B09560;
        *(void **)&frame[0x64] = D_01B09200;
        FIELD(D_01B09200, f32 *, 0x20) = 1.0f;
        FIELD(D_01B09200, f32 *, 0x24) = 1.0f;
        func_01B18FB0(&frame[0x50]);
        *(void **)&frame[0x50] = D_01B0AFC0;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(u32 *)&frame[0x5C] = (u32)D_01B1E36C;
        *(void **)&frame[0x58] = D_01B09C50;
        FIELD(&frame[0x50], u8 **, 0x10) = D_01B1E340;
        FIELD(&frame[0x50], s32 *, 0x14) = 3;
        func_01B1BF88(&frame[0x50]);
        D_01B0BA28 = 0x1E;
        var_4 = 0;
        FIELD(object, s32 *, 0x2C) = 0;
        goto block_98;
    case 0x29:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x1E) {
            D_01B0BC68 = 0xC8;
            goto block_97;
        }
        break;
    case 0x2A:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x32) {
            D_01B0B9F0 = 0x32;
            goto block_97;
        }
        break;
    case 0x2B:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x46) {
            D_01B0BA28 = 0xA;
            D_01B0BC68 = 0xB4;
            var_4 = 0;
            FIELD(object, s32 *, 0x2C) = 0;
            goto block_98;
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
    block_76:
        func_0014D3F0(7, 1, func_002B49A0(D_01B00848, 5, 0));
        D_01B0BC68 = 0x19A;
        FIELD(D_01B09080, f32 *, 0x28) = 1.0f;
        FIELD(D_01B09080, f32 *, 0x2C) = 0.0385f;
        FIELD(D_01B09080, f32 *, 0x20) = 1.0f;
        FIELD(D_01B09080, f32 *, 0x24) = 1.0f;
        *(void **)&frame[0x74] = D_01B0AAC0;
        func_01B1BFD8(&frame[0x74]);
        *(void **)&frame[0x50] = D_01B0AAC0;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(u32 *)&frame[0x5C] = (u32)D_01B1E36C;
        *(void **)&frame[0x58] = D_01B095C0;
        FIELD(&frame[0x50], u8 **, 0x10) = D_01B1E340;
        FIELD(&frame[0x50], s32 *, 0x14) = 4;
        func_01B1BF88(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
        *(void **)&frame[0x5C] = D_01B08F40;
        *(u32 *)&frame[0x60] = (u32)D_01B00848;
        FIELD(&frame[0x50], s32 *, 0x14) = 2;
        *(void **)&frame[0x50] = D_01B0B930;
        func_01B1B718(&frame[0x50]);
        *(void **)&frame[0x50] = D_01B0B930;
        *(u32 *)&frame[0x54] = 0;
        func_01B1B6E0(&frame[0x50]);
        var_4 = 0;
        FIELD(object, s32 *, 0x2C) = 0;
        goto block_98;
    case 0x33:
        goto block_76;
    case 0x34:
        if (FIELD(D_01B09110, f32 *, 0x2C) > 0.03f) {
            FIELD(D_01B09110, f32 *, 0x2C) = (f32)(FIELD(D_01B09110, f32 *, 0x2C) - 0.001f);
        }
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x43) {
            D_01B0BC20 = 0x1E;
            D_01B0BC68 = 0x190;
            D_01B0B9F0 = 0x3C;
            FIELD(temp_30, f32 *, 0x28) = 1.0f;
            FIELD(temp_30, f32 *, 0x2C) = 0.044999998f;
            FIELD(temp_30, f32 *, 0x20) = 1.0f;
            FIELD(temp_30, f32 *, 0x24) = 1.0f;
            FIELD(D_01B09B00, u8 **, 0x140) = D_01B07080;
            *(void **)&frame[0x78] = D_01B0AEC0;
            func_01B1BFD8(&frame[0x78]);
            *(void **)&frame[0x50] = D_01B0AEC0;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            *(u32 *)&frame[0x5C] = (u32)D_01B1E36C;
            *(void **)&frame[0x58] = D_01B09B00;
            FIELD(&frame[0x50], u8 **, 0x10) = D_01B1E340;
            FIELD(&frame[0x50], s32 *, 0x14) = 6;
            func_01B1BF88(&frame[0x50]);
            FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
            FIELD(&frame[0x50], u8 **, 8) = D_01B00AB0;
            *(void **)&frame[0x5C] = D_01B07080;
            *(u32 *)&frame[0x60] = (u32)D_01B00848;
            FIELD(&frame[0x50], s32 *, 0x14) = 5;
            *(void **)&frame[0x50] = D_01B0B9A0;
            func_01B1B718(&frame[0x50]);
            *(void **)&frame[0x50] = D_01B0B9A0;
            *(u32 *)&frame[0x54] = 0;
            func_01B1B6E0(&frame[0x50]);
            goto block_97;
        }
        break;
    case 0x35:
        if (FIELD(D_01B07080, s32 *, 0x38) & 1) {
            *(void **)&frame[0x7C] = D_01B0AEC0;
            func_01B1C0E0(&frame[0x7C]);
            *(void **)&frame[0x80] = D_01B0AEC0;
            func_01B1BFD8(&frame[0x80]);
            *(void **)&frame[0x84] = D_01B09B00;
            func_01B190A8(&frame[0x84]);
            *(void **)&frame[0x88] = D_01B09B00;
            func_01B19000(&frame[0x88]);
            FIELD(object, u32 *, 0x18) = 0x3CU;
            goto loop_1;
        }
    block_102:
        var_4 = FIELD(object, s32 *, 0x2C);
        break;
    case 0x3C:
        FIELD(object, u32 *, 0x18) = 0x3DU;
    block_83:
        FIELD(temp_30, f32 *, 0x28) = 1.0f;
        FIELD(temp_30, f32 *, 0x2C) = 0.28f;
        FIELD(temp_30, f32 *, 0x20) = 1.0f;
        FIELD(temp_30, f32 *, 0x24) = 1.0f;
        func_002DD0B0(D_01B09170 + 0x20, D_01B07080 + 0x20);
        FIELD(D_01B099B0, u8 **, 0x140) = D_01B09170;
        *(void **)&frame[0x8C] = D_01B0ADC0;
        func_01B1BFD8(&frame[0x8C]);
        *(void **)&frame[0x50] = D_01B0ADC0;
        FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
        *(u32 *)&frame[0x5C] = (u32)D_01B1E36C;
        FIELD(&frame[0x50], u8 **, 0x10) = D_01B1E340;
        *(void **)&frame[0x64] = NULL;
        *(void **)&frame[0x58] = D_01B099B0;
        func_01B1BF88(&frame[0x50]);
        FIELD(&frame[0x50], u8 **, 4) = D_01B00CF0;
        *(void **)&frame[0x58] = D_01B099B0;
        FIELD(&frame[0x50], u8 **, 0xC) = D_01B00A20;
        *(u32 *)&frame[0x60] = (u32)D_01B00848;
        FIELD(&frame[0x50], s32 *, 0x14) = 3;
        *(void **)&frame[0x50] = D_01B0B968;
        func_01B1B718(&frame[0x50]);
        *(void **)&frame[0x50] = D_01B0B968;
        *(u32 *)&frame[0x54] = 0;
        func_01B1B6E0(&frame[0x50]);
        var_4 = 0;
        FIELD(object, s32 *, 0x2C) = 0;
        goto block_98;
    case 0x3D:
        goto block_83;
    case 0x3E:
        var_4 = FIELD(object, s32 *, 0x2C);
        var_2 = var_4 < 0x1E;
        if (var_4 >= 8) {
            *(void **)&frame[0x58] = D_01B09170;
            FIELD(&frame[0x50], u8 **, 4) = D_01B00D30;
            FIELD(&frame[0x50], u8 **, 0xC) = D_01B00AB0;
            *(void **)&frame[0x50] = D_01B08C40;
            func_01B11F68(&frame[0x50]);
            FIELD(D_01B08C40, f32 *, 0x30) = 128.0f;
            FIELD(D_01B08C40, f32 *, 0x3C) = 64.0f;
            FIELD(D_01B08C40, f32 *, 0x60) = 1.0f;
            FIELD(D_01B08C40, f32 *, 0x64) = 0.9f;
            *(void **)&frame[0x50] = D_01B08C40;
            FIELD(&frame[0x50], u8 **, 0xC) = (u8 *)0x3D0D3DCB;
            FIELD(D_01B08C40, f32 *, 0x28) = 64.0f;
            FIELD(D_01B08C40, f32 *, 0x24) = 64.0f;
            FIELD(D_01B08C40, f32 *, 0x20) = 64.0f;
            FIELD(D_01B08C40, s32 *, 0x2C) = 0;
            FIELD(D_01B08C40, f32 *, 0x38) = 128.0f;
            FIELD(D_01B08C40, f32 *, 0x34) = 128.0f;
            *(u32 *)&frame[0x54] = 0;
            FIELD(&frame[0x50], u8 **, 8) = (u8 *)0x3D0D3DCB;
            func_01B12628(&frame[0x50]);
            var_4 = 0;
            FIELD(object, s32 *, 0x2C) = 0;
            FIELD(object, u32 *, 0x18) = (u32)(FIELD(object, u32 *, 0x18) + 1);
        block_87:
            var_2 = var_4 < 0x1E;
        }
        if (var_2 == 0) {
            FIELD(D_01B08D40, f32 *, 0x30) = 255.0f;
            FIELD(D_01B08D40, s32 *, 0x3C) = 0x43000000;
            *(void **)&frame[0x50] = D_01B08D40;
            FIELD(&frame[0x50], u8 **, 4) = (u8 *)0x3D088889;
            FIELD(&frame[0x50], u8 **, 8) = (u8 *)1;
            FIELD(D_01B08D40, f32 *, 0x28) = 255.0f;
            FIELD(D_01B08D40, f32 *, 0x24) = 255.0f;
            FIELD(D_01B08D40, f32 *, 0x20) = 255.0f;
            FIELD(D_01B08D40, s32 *, 0x2C) = 0;
            FIELD(D_01B08D40, f32 *, 0x38) = 255.0f;
            FIELD(D_01B08D40, f32 *, 0x34) = 255.0f;
            func_01B128F8(&frame[0x50]);
            goto block_97;
        }
        break;
    case 0x3F:
        var_4 = FIELD(object, s32 *, 0x2C);
        goto block_87;
    case 0x40:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x3A) {
            func_001B6BB0((void *)(u32)D_01B00910, object + 0x30);
            func_002DD0B0(D_01B07240 + 0x16B0, object + 0x40);
            FIELD(object, u32 *, 0x18) = 0x46U;
            goto loop_1;
        }
        break;
    case 0x46:
        func_001CE2F0(FIELD(D_01B08EA0, s32 *, 0x54), 0);
        D_01B0BA28 = 0x14;
        D_01B0BC68 = 0x2BC;
        var_4 = 0;
        FIELD(object, s32 *, 0x2C) = 0;
        goto block_98;
    case 0x47:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 > 0) {
            *(void **)&frame[0x90] = D_01B08C40;
            func_01B125C0(&frame[0x90]);
            *(void **)&frame[0x94] = D_01B08C40;
            func_01B11FF0(&frame[0x94]);
            *(void **)&frame[0x98] = D_01B0AFC0;
            func_01B1C0E0(&frame[0x98]);
            *(void **)&frame[0x9C] = D_01B0AFC0;
            func_01B1BFD8(&frame[0x9C]);
            *(void **)&frame[0xA0] = D_01B0ADC0;
            func_01B1C0E0(&frame[0xA0]);
            *(void **)&frame[0xA4] = D_01B0ADC0;
            func_01B1BFD8(&frame[0xA4]);
            *(void **)&frame[0xA8] = D_01B07080;
            func_01B0FE70(&frame[0xA8]);
            *(void **)&frame[0xAC] = D_01B07080;
            func_01B0FD48(&frame[0xAC]);
            *(void **)&frame[0xB0] = D_01B070C0;
            func_01B0FE70(&frame[0xB0]);
            *(void **)&frame[0xB4] = D_01B070C0;
            func_01B0FD48(&frame[0xB4]);
            *(void **)&frame[0xB8] = D_01B06F20;
            func_01B11CB8(&frame[0xB8]);
            *(void **)&frame[0xBC] = D_01B06F20;
            func_01B11AD0(&frame[0xBC]);
            *(void **)&frame[0xC0] = D_01B06F80;
            func_01B11CB8(&frame[0xC0]);
            *(void **)&frame[0xC4] = D_01B06F80;
            func_01B11AD0(&frame[0xC4]);
            *(void **)&frame[0xC8] = D_01B06FE0;
            func_01B11EE0(&frame[0xC8]);
            *(void **)&frame[0xCC] = D_01B06FE0;
            func_01B11D90(&frame[0xCC]);
            *(void **)&frame[0xD0] = D_01B07030;
            func_01B11EE0(&frame[0xD0]);
            *(void **)&frame[0xD4] = D_01B07030;
            func_01B11D90(&frame[0xD4]);
            goto block_97;
        }
        break;
    case 0x48:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 2) {
            FIELD(D_01B08D40, f32 *, 0x30) = 255.0f;
            FIELD(D_01B08D40, s32 *, 0x2C) = 0x43000000;
            *(void **)&frame[0x50] = D_01B08D40;
            FIELD(&frame[0x50], u8 **, 4) = (u8 *)0x3DCCCCCD;
            FIELD(&frame[0x50], u8 **, 8) = (u8 *)1;
            FIELD(D_01B08D40, f32 *, 0x28) = 255.0f;
            FIELD(D_01B08D40, f32 *, 0x24) = 255.0f;
            FIELD(D_01B08D40, f32 *, 0x20) = 255.0f;
            FIELD(D_01B08D40, f32 *, 0x38) = 255.0f;
            FIELD(D_01B08D40, f32 *, 0x34) = 255.0f;
            FIELD(D_01B08D40, s32 *, 0x3C) = 0;
            func_01B128F8(&frame[0x50]);
            func_001C5E90((void *)D_01B00904, -5, 0);
            *(void **)&frame[0x50] = D_01B08B40;
            FIELD(&frame[0x50], u8 **, 8) = (u8 *)0x3CA3D70A;
            FIELD(&frame[0x50], u8 **, 0xC) = (u8 *)0x3F800000;
            FIELD(D_01B08B40, f32 *, 0x6C) = 1.0f;
            FIELD(D_01B08B40, f32 *, 0x68) = 1.0f;
            FIELD(D_01B08B40, f32 *, 0x64) = 1.0f;
            FIELD(D_01B08B40, f32 *, 0x60) = 1.0f;
            FIELD(D_01B08B40, f32 *, 0x38) = 1.0f;
            FIELD(D_01B08B40, f32 *, 0x34) = 1.0f;
            FIELD(D_01B08B40, f32 *, 0x30) = 1.0f;
            *(u32 *)&frame[0x54] = 0;
            func_01B16CE8(&frame[0x50]);
            goto block_97;
        }
        break;
    case 0x49:
        var_4 = FIELD(object, s32 *, 0x2C);
        if (var_4 >= 0x32) {
            FIELD(object, u32 *, 0x18) = 0x2710U;
            goto loop_1;
        }
        break;
    case 0x2710:
        D_01B0BA28 = (s32)state;
        D_01B0BC68 = (s32)state;
        D_01B0B9F0 = (s32)state;
        D_01B0BC20 = (s32)state;
        *(void **)&frame[0xD8] = D_01B08E00;
        func_01B13EE0(&frame[0xD8]);
        *(void **)&frame[0xDC] = D_01B08E00;
        func_01B13DD8(&frame[0xDC]);
        *(u32 *)&frame[0xE0] = *(*((s32 **)&frame[0xE4]));
        func_01B1CFE0(&frame[0xE0]);
        goto block_102;
    }
    FIELD(object, s32 *, 0x2C) = (s32)(var_4 + 1);
    FIELD(object, s32 *, 0x28) = (s32)(FIELD(object, s32 *, 0x28) + 1);
}