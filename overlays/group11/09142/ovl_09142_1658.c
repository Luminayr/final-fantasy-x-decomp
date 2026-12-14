#include "common.h"

extern int D_01B00658;
extern int D_01B00828;
extern int D_01B00858;
extern u8 D_01B00E90[];
extern int D_01B00F00;
extern int D_01B00F04;
extern int D_01B00F08;
extern int D_01B00F0C;

extern int D_00303550;

extern int func_002A7120(int, int, int);
struct Chr;
extern void func_002A7308(void *buffer, struct Chr *chr, s32 mode, s32 work);
extern void *func_002EF0D0(void *dst, int value, int count);

void func_01B01658(void)
{
    func_002A7120(D_01B00658, 2, 1);
    if (D_01B00828 == 0) {
        D_01B00828 = D_01B00858;
        func_002A7308((void *)D_01B00828, (struct Chr *)D_01B00658, 2, D_00303550);
    }
    func_002EF0D0(D_01B00E90, 0, 0x70);
    D_01B00F04 = D_01B00F00 = 0;
    D_01B00F0C = D_01B00F08 = 0x1CCC8;
}
