#include "common.h"

extern u8 D_01B05170[];
extern int func_001CEA70(s32, s32, s32);
extern float func_001AA038(void);
extern int func_001A9DB8(s32, s32);

typedef struct Node_09621_c270 {
    void *vtable;
    struct Node_09621_c270 *prev;
    struct Node_09621_c270 *next;
    struct Node_09621_c270 *first_child;
    struct Node_09621_c270 *last_child;
    struct Node_09621_c270 *parent;
    u16 child_count;
    u8 flags1A;
    u8 flags1B;
    u8 pad1C[4];
    u8 vec20[0x48];
    float f68;
    float f6C;
    u8 pad70[0x0C];
    u32 u7C;
    u8 pad80[0x0C];
    u32 u8C;
    u8 pad90[0x0C];
    u16 u9C;
    u8 pad9E[0x2E];
    float fCC;
    u8 padD0[0x1C];
    u32 uEC;
    u8 padF0[0x38];
    u32 u128;
    u32 u12C;
    u32 u130;
    s32 s134;
    u8 pad138[3];
    u8 b13B;
} Node_09621_c270;

typedef struct {
    Node_09621_c270 *obj;
    Node_09621_c270 *parent;
    float f8;
} ArgC270;

#define ZERO_VF0(p, off) __asm__ volatile("sqc2 $vf0, " #off "(%0)" : : "r"(p) : "memory")

void func_01B0C270(ArgC270 *arg) {
    Node_09621_c270 *s0 = arg->obj;
    Node_09621_c270 *parent = arg->parent;
    u8 *p;
    float f;

    s0->vtable = D_01B05170;
    s0->flags1A = 0xFF;
    s0->last_child = s0;
    s0->first_child = s0;
    s0->parent = parent;
    s0->flags1B = 0;

    if (parent != 0) {
        s0->prev = parent;
        s0->next = parent->last_child;
        if (parent->last_child == parent) {
            parent->first_child = s0;
        } else {
            parent->last_child->prev = s0;
        }
        parent->last_child = s0;
        parent->child_count++;
    }

    p = s0->vec20;
    ZERO_VF0(p, 0x0);
    ZERO_VF0(p, 0x10);
    ZERO_VF0(p, 0x20);
    ZERO_VF0(p, 0x30);
    ZERO_VF0(p, 0x40);
    ZERO_VF0(p, 0x90);
    ZERO_VF0(p, 0xA0);
    ZERO_VF0(p, 0xC0);

    s0->u12C = 0;
    s0->u128 = 0;
    s0->u130 = 0;
    s0->u8C = 0;
    s0->u7C = 0;
    s0->b13B = 0;
    s0->u9C = 0;

    s0->s134 = func_001CEA70(1, 0, 7);
    s0->f6C = func_001AA038();

    {
        int a1 = 0;
        s32 a0 = s0->s134;
        int r;
        f = arg->f8;
        s0->uEC = 0;
        s0->fCC = f;
        __asm__("" : "+r"(a1), "+r"(a0), "+f"(f) : "m"(s0->uEC), "m"(s0->fCC) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        s0->f68 = f;
        func_001A9DB8(a0, a1);
        r = func_001A9DB8(s0->s134, 1);
        __asm__("" : : "r"(r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    }
}
