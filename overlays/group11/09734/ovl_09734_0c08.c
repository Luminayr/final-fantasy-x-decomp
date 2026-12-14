#include "common.h"

extern void *D_01B006A8;
extern void *D_01B007B8;
extern void *D_01B007EC;
extern s32 D_01B00BC8;
extern s32 D_01B00BCC;
extern s32 D_01B00BD0;
extern s32 D_01B00BD4;
extern void *D_00303550;

extern int func_002A7120(int a, int b, int c);
struct Chr;
extern void func_002A7308(void *buffer, struct Chr *chr, s32 mode, s32 work);

void func_01B00C08(void) {
    func_002A7120((int)D_01B006A8, 2, 1);
    if (D_01B007B8 == 0) {
        D_01B007B8 = D_01B007EC;
        func_002A7308(D_01B007EC, D_01B006A8, 2, (s32)D_00303550);
    }
    {
        s32 v0 = 0x1CCC8;
        D_01B00BCC = D_01B00BC8 = 0;
        D_01B00BD4 = D_01B00BD0 = v0;
    }
}
