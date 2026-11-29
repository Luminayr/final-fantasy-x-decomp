#include "common.h"

extern void func_002DD128(void *);
extern void func_002DD0C0(void *, void *);
extern void func_002DD0B0(void *, void *);

extern u8 D_01B05110[];
extern u8 D_01B008E0[];
extern u8 D_01B00930[];

typedef struct Node {
    void *unk00;
    struct Node *unk04;
    struct Node *unk08;
    struct Node *unk0C;
    struct Node *unk10;
    struct Node *unk14;
    u16 unk18;
    u8 unk1A;
    u8 unk1B;
} Node;

typedef struct {
    u8 *unk00;
    Node *unk04;
    void *unk08;
    void *unk0C;
    void *unk10;
    void *unk14;
} ArgB280;

void func_01B0B280(ArgB280 *a0) {
    u8 *s1 = a0->unk00;
    Node *parent = a0->unk04;
    Node *node = (Node *)s1;

    node->unk00 = D_01B05110;
    node->unk1A = 0xFF;
    node->unk10 = node;
    node->unk0C = node;
    node->unk14 = parent;
    node->unk1B = 0;

    if (parent != 0) {
        node->unk04 = parent;
        node->unk08 = parent->unk10;
        if (parent->unk10 == parent) {
            parent->unk0C = node;
        } else {
            parent->unk10->unk04 = node;
        }
        parent->unk10 = node;
        parent->unk18++;
    }

    {
        register void *a3 __asm__("$7") = a0->unk0C;
        register void *a2 __asm__("$6") = a0->unk10;
        register void *a1 __asm__("$5") = a0->unk08;
        register void *v1 __asm__("$3");
        u8 *s0 = s1 + 0x60;
        *(volatile u8 *)(s1 + 0x14C) = 0;
        *(volatile u8 *)(s1 + 0x14D) = 0;
        v1 = a0->unk14;
        *(s32 *)(s1 + 0xB0) = 0;
        *(s32 *)(s1 + 0xB8) = 0;
        *(s32 *)(s1 + 0xBC) = 0;
        *(s32 *)(s1 + 0x128) = 0;
        *(s32 *)(s1 + 0x124) = 0;
        *(s32 *)(s1 + 0x120) = 0;
        *(void **)(s1 + 0x140) = D_01B008E0;
        *(void **)(s1 + 0x148) = a3;
        *(void **)(s1 + 0x144) = a2;
        *(void **)(s1 + 0x12C) = a1;
        *(void **)(s1 + 0x1BC) = v1;
        *(float *)(s1 + 0x1B0) = 1.0f;
        *(float *)(s1 + 0x1B8) = 1.0f;
        *(float *)(s1 + 0x1B4) = 1.0f;
        *(float *)(s1 + 0xB4) = 1.0f;
        func_002DD128(s1 + 0x160);
        func_002DD128(s0);
        func_002DD0C0(s1 + 0xE0, s0);
        func_002DD0C0(s1 + 0x20, s0);
        func_002DD0B0(s1 + 0x130, D_01B00930);
        __asm__ volatile("");
    }
}
