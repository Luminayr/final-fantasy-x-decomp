/* Unmatched work in progress. ee-gcc2.9-991111-01 -O2. Original 1792 B, compiled 1848 B.
 * Recovered the state machine and argument blocks. Stack layout and scheduling need further comparison.
 */
#include "common.h"
typedef struct {
    char pad00[0x18];
    u32 state;
    char pad1C[0xC];
    int counter28;
    int counter2C;
    int count;
    u8 **nodes;
} State;
typedef struct {
    void *vtable;
    State *state;
} Context;
typedef struct Args Args;
extern int D_01B005D0;
extern unsigned char D_01B00780[];
extern unsigned char D_01B009A8[];
extern unsigned char D_01B009C8[];
extern unsigned char D_01B00FE0[];
extern unsigned char D_01B01140[];
extern unsigned char D_01B01270[];
extern unsigned char D_01B012A0[];
extern unsigned char D_01B012C0[];
extern unsigned char D_01B016C0[];
extern unsigned char D_01B01E00[];
extern unsigned char D_01B0EE70[];
extern void *D_01B0EE9C;
void func_01B047A8(Args *);
void func_01B06508(Args *);
void func_01B065E8(Args *);
void func_01B06738(Args *);
void func_01B06818(Args *);
void func_01B068C0(Args *);
void func_01B068F8(Args *);
void func_01B06968(Args *);
void func_01B069D8(Args *);
void func_01B06A10(Args *);
void func_01B06A48(Args *);
void func_01B06AE8(Args *);
void func_01B06BF0(Args *);
void func_01B097E8(Args *);
void func_01B09CB8(Args *);
void func_01B0A970(Args *);
void func_01B0CAD0(Args *);
void func_01B0DB28(Args *);
void func_01B032E0(Context *context);

extern u8 D_01B00F20[];
extern void func_001C5E90(int, int, int);
extern void func_001C69C8(int, int, int);

void func_01B032E0(Context *context) {
    union { void *p; int i; float f; u8 byte[4]; } frame[0x74 / 4];
    State *state;
    s32 node_offset;
    s32 elapsed;
    s32 index;
    s32 node_index;
    s32 next_counter;
    s32 counter;
    u32 phase;
    u8 *scale;
    u8 *effect;
    u8 *effect_scale;
    u8 *position;
    u8 *rotation;
    void **node_slot;
    void *node;

    state = context->state;
loop_1:
    phase = state->state;
    switch (phase) {
    case 0x0:
        frame[0].p = D_01B01140;
        frame[1].p = D_01B009A8;
        frame[2].p = (void *)0x14;
        frame[3].byte[0] = 0;
        func_01B06A48((Args *)&frame[0]);
        state->counter2C = 0;
        state->state = 0x3C;
        counter = 0;
block_57:
        next_counter = counter + 1;
        break;
    case 0x3C:
        counter = state->counter2C;
        next_counter = counter + 1;
        if (counter >= 0x1E) {
            state->state = 0x3D;
            goto block_57;
        }
        break;
    case 0x3D:
        frame[1].p = (void *)0x68;
        frame[0].p = D_01B01140;
        func_01B065E8((Args *)&frame[0]);
        frame[0].p = D_01B01140;
        frame[1].p = D_01B01270 + 0x20;
        func_01B06968((Args *)&frame[0]);
block_51:
        counter = state->counter2C;
block_52:
        state->state += 1;
        goto block_57;
    case 0x3E:
        frame[0].p = D_01B01140;
        func_01B06508((Args *)&frame[0]);
        if (frame[1].p != 0) {
            state->state = 0xA;
            goto loop_1;
        }
    default:
block_56:
        counter = state->counter2C;
        goto block_57;
    case 0xA:
        frame[4].p = D_01B01140;
        frame[5].i = 0xB0;
        frame[6].p = D_01B01270 + 0x20;
        frame[7].f = 50.0f;
        func_01B068F8((Args *)&frame[4]);
        goto block_51;
    case 0xB:
        frame[4].p = D_01B01140;
        func_01B06508((Args *)&frame[4]);
        if (frame[5].p != 0) {
            state->state = 0x14;
            goto loop_1;
        }
        goto block_56;
    case 0x14:
        frame[8].p = D_01B01140;
        frame[9].p = (u8 *)0xB1;
        func_01B065E8((Args *)&frame[8]);
        counter = 0;
        state->counter2C = 0;
        goto block_52;
    case 0x15:
        elapsed = state->counter2C;
        next_counter = elapsed + 1;
        if (elapsed >= 5) {
            frame[28].p = D_01B01E00;
            frame[8].p = D_01B012A0;
            frame[9].p = D_01B009A8;
            func_01B097E8((Args *)&frame[8]);
            scale = D_01B012A0 + 0x30;
            frame[8].p = D_01B01140;
            frame[9].p = D_01B012A0 + 0x20;
            func_01B068C0((Args *)&frame[8]);
            index = 0;
            *(float *)((u8 *)D_01B012A0 + 0x2C) = 1.0f;
            frame[8].p = D_01B00FE0;
            frame[9].p = D_01B009A8;
            *(float *)((u8 *)D_01B012A0 + 0x24) = (float) (*(float *)((u8 *)D_01B012A0 + 0x24) - 0.1f);
            func_01B09CB8((Args *)&frame[8]);
            frame[8].p = D_01B01140;
            frame[9].p = D_01B00FE0 + 0x20;
            func_01B069D8((Args *)&frame[8]);
            frame[8].p = scale;
            frame[9].p = D_01B009A8;
            *(int *)((u8 *)D_01B00FE0 + 0x24) = (s32) (*(int *)((u8 *)D_01B00FE0 + 0x24) + 0x8000);
            func_01B097E8((Args *)&frame[8]);
            *(float *)((u8 *)scale + 0x28) = 1.0f;
            frame[12].p = D_01B016C0;
            *(float *)((u8 *)scale + 0x20) = 1.0f;
            *(float *)((u8 *)scale + 0x24) = 1.0f;
            *(float *)((u8 *)scale + 0x2C) = 2.0f;
            frame[17].p = scale;
            frame[13].p = D_01B009A8;
            effect_scale = D_01B012A0 + 0xF0;
            frame[14].p = D_01B00780;
            frame[15].p = D_01B012A0;
            frame[16].p = D_01B00FE0;
            position = D_01B012A0 + 0x60;
            func_01B0A970((Args *)&frame[12]);
            rotation = D_01B00FE0 + 0x30;
            *(u8 *)((u8 *)D_01B016C0 + 0x14C) = 1;
            frame[9].p = D_01B009C8;
            frame[11].p = D_01B0EE9C;
            frame[13].i = 3;
            frame[12].p = D_01B0EE70;
            frame[10].p = D_01B016C0;
            frame[8].p = (void *) frame[28].p;
            effect = D_01B016C0 + 0x150;
            frame[28].p = (u8 *)frame[28].p + 0x100;
            func_01B0CAD0((Args *)&frame[8]);
            if (state->count > 0) {
                do {
                    frame[8].p = rotation;
                    frame[9].p = D_01B009A8;
                    node_offset = index * 4;
                    func_01B09CB8((Args *)&frame[8]);
                    index += 1;
                    frame[9].p = rotation + 0x20;
                    frame[10].p = D_01B012C0;
                    frame[8].p = state->nodes[node_offset / 4];
                    func_01B06A10((Args *)&frame[8]);
                    frame[8].p = position;
                    frame[9].p = D_01B009A8;
                    func_01B097E8((Args *)&frame[8]);
                    frame[9].p = position + 0x20;
                    frame[8].p = state->nodes[node_offset / 4];
                    func_01B06738((Args *)&frame[8]);
                    frame[8].p = effect_scale;
                    frame[9].p = D_01B009A8;
                    *(float *)((u8 *)position + 0x24) = (float) (*(float *)((u8 *)position + 0x24) + 10.0f);
                    func_01B097E8((Args *)&frame[8]);
                    frame[8].p = effect;
                    *(float *)((u8 *)effect_scale + 0x28) = 1.0f;
                    *(float *)((u8 *)effect_scale + 0x2C) = 1.5f;
                    *(float *)((u8 *)effect_scale + 0x20) = 1.0f;
                    *(float *)((u8 *)effect_scale + 0x24) = 1.0f;
                    frame[9].p = D_01B009A8;
                    frame[10].p = D_01B00780;
                    frame[11].p = position;
                    frame[12].p = rotation;
                    position += 0x30;
                    frame[13].p = effect_scale;
                    rotation += 0x30;
                    func_01B0A970((Args *)&frame[8]);
                    effect_scale += 0x30;
                    *(u8 *)((u8 *)effect + 0x14C) = 1;
                    frame[9].p = D_01B009C8;
                    frame[11].p = D_01B0EE9C;
                    frame[13].i = 2;
                    frame[12].p = D_01B0EE70;
                    frame[10].p = effect;
                    frame[8].p = frame[28].p;
                    effect += 0x150;
                    frame[28].p = (u8 *)frame[28].p + 0x100;
                    func_01B0CAD0((Args *)&frame[8]);
                } while (index < state->count);
            }
            node_index = 0;
            func_001C5E90(D_01B005D0, -5, 2);
            if (state->count > 0) {
loop_42:
                node_slot = (void **)&state->nodes[node_index];
                node_index += 1;
                node = *node_slot;
                *(u16 *)((u8 *)node + 0x94) = (u16) (*(u16 *)((u8 *)node + 0x94) & 0xFEFF);
                func_001C69C8(*(int *)((u8 *)node + 0x54), 0xF, 1);
                if (node_index < state->count) {
                    goto loop_42;
                }
            }
            goto block_51;
        }
        break;
    case 0x16:
        frame[8].p = D_01B01140;
        func_01B06508((Args *)&frame[8]);
        if (frame[9].p != 0) {
            state->state = 0x1E;
            goto loop_1;
        }
        goto block_56;
    case 0x1E:
        frame[16].p = D_01B01140;
        frame[17].p = &frame[12];
        func_01B06818((Args *)&frame[16]);
        frame[16].p = D_01B01140;
        frame[17].p = (u8 **)0xB2;
        frame[18].p = &frame[12];
        frame[19].i = 0;
        func_01B068F8((Args *)&frame[16]);
        goto block_51;
    case 0x1F:
        frame[16].p = D_01B01140;
        func_01B06508((Args *)&frame[16]);
        if ((s32) frame[17].p != 0) {
            frame[20].p = D_01B01140;
            frame[21].i = 0xB3;
            func_01B065E8((Args *)&frame[20]);
            goto block_51;
        }
        goto block_56;
    case 0x20:
        frame[20].p = D_01B01140;
        func_01B06508((Args *)&frame[20]);
        if ((s32) frame[21].p != 0) {
            state->state = 0x2710;
            goto loop_1;
        }
        goto block_56;
    case 0x2710:
        frame[24].p = D_01B00F20;
        func_01B047A8((Args *)&frame[24]);
        frame[25].p = D_01B01140;
        func_01B06BF0((Args *)&frame[25]);
        frame[26].p = D_01B01140;
        func_01B06AE8((Args *)&frame[26]);
        frame[27].p = context->vtable;
        func_01B0DB28((Args *)&frame[27]);
        goto block_56;
    }
    state->counter2C = next_counter;
}
