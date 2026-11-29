#include "common.h"

extern int D_01B06060;
extern u8 D_01B060A0[];
extern void *D_01B06FC0;
extern int D_01B06FC4;
extern int D_01B06FC8;
extern int D_01B06FCC;
extern int D_01B06FD0;
extern int D_01B06FD4;
extern int D_01B06FD8;
extern int D_01B06FDC;
extern int D_01B06FE0;
extern int D_01B06FE4;
extern int D_01B06FE8;
extern int D_01B07CD4;
extern u8 D_01BE4940[];
extern u8 D_01CAC030[];

extern void func_01B04460(void *);
extern void func_01B04498(void *, int);
extern void func_01B00CB8(void *);
extern void func_002B4980(void *);
extern void func_01B01A08(int);
extern void func_01B01D10(int);
extern void func_001CE9A8(int);

int func_01B04878(int a0) {
    u8 *p = D_01B060A0;
    D_01B06060 = a0;
    func_01B04460(p);
    func_01B04460(p + 0x790);
    func_01B04498(p, 0x20EE);
    func_01B00CB8(D_01CAC030);
    D_01B06FC0 = D_01BE4940;
    func_002B4980(D_01BE4940);
    func_01B01A08(0);
    func_01B01D10(0);
    func_001CE9A8(0);
    D_01B07CD4 = 0;
    D_01B06FC4 = D_01B06FC8 = 0;
    D_01B06FCC = D_01B06FD0 = D_01B06FD4 = D_01B06FD8 = D_01B06FDC = D_01B06FE0 = D_01B06FE4 = D_01B06FE8 = -1;
    return 0;
}
