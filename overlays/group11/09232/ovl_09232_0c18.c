#include "common.h"

extern int D_01B006A8;
extern int D_01B007B8;
extern int D_01B007EC;
extern int D_01B00BD8;
extern int D_01B00BDC;
extern int D_01B00BE0;
extern int D_01B00BE4;

extern int D_00303550;

extern int func_002A7120(int, int, int);
struct Chr;
extern void func_002A7308(void *buffer, struct Chr *chr, s32 mode, s32 work);

void func_01B00C18(void)
{
    func_002A7120(D_01B006A8, 2, 1);
    if (D_01B007B8 == 0) {
        D_01B007B8 = D_01B007EC;
        func_002A7308((void *)D_01B007B8, (struct Chr *)D_01B006A8, 2, D_00303550);
    }
    D_01B00BDC = D_01B00BD8 = 0;
    D_01B00BE4 = D_01B00BE0 = 0x1CCC8;
}
