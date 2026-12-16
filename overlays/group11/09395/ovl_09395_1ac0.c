#include "common.h"

typedef struct {
    s16 f00;
    s16 f02;
    u8 pad04[0x2C];
} SubEA0;

extern void *D_01B009C0;
extern void *D_01B00E90;
extern u8 D_01B00EA0[];
extern void *D_01B00ED0;
extern u8 D_01B00EE0[];

extern void *func_002B49A0(void *, s32, s32);
extern void *func_002EF0D0(void *dst, int value, int count);
extern void func_01B04238(void *, void *, s32);
extern void func_01B04540(void *, s32, float, float);

void func_01B01AC0(void)
{
    void *s0;
    void *a1;

    D_01B00E90 = func_002B49A0(D_01B009C0, 4, 0);
    func_002EF0D0(D_01B00EA0, 0, 0x30);
    *(s16 *)(D_01B00EA0 + 2) = 0x80;
    s0 = D_01B00EE0;
    a1 = D_01B00ED0;
    __asm__("" : "+r"(a1) : "r"(s0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    func_01B04238(s0, a1, 1000);
    func_01B04540(s0, 0, 0.0f, 0.0f);
}
