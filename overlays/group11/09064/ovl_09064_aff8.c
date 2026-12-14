#include "common.h"

extern void *D_006A3BCC;
extern float D_01B00348;
extern void *D_01B00454;
extern void *D_01B004EC;
extern u8 D_01B0A7C0[];
extern u8 D_01B0A8D0[];
extern u8 D_01B0A9E0[];
extern u8 D_01B0AAF0[];

extern int func_002DA610(int, int);
extern void func_00118098(int, int);
extern void func_01B0CA58(void *);
extern void func_002B2730(int);
extern int func_002D02E8(void *, unsigned short, unsigned short, int);
extern void func_002D05F0(int);
extern void func_002D0698(int);
extern void func_002D0750(int);

void func_01B0AFF8(void *arg0, void *arg1) {
    D_006A3BCC = D_01B00454;
    func_002DA610(0, 0);
    func_00118098(0, 0);
    func_00118098(1, 0);
    func_01B0CA58(D_01B0A9E0);
    if (D_01B00348 == 1.0f) {
        func_002B2730(0);
        func_002D02E8(D_01B004EC, 0, 1000, 0x2000);
        func_002D05F0(0x2000);
        func_002D0698(0x2000);
        func_002D0750(0x2000);
        func_01B0CA58(D_01B0A8D0);
        func_01B0CA58(D_01B0A7C0);
        func_01B0CA58(D_01B0AAF0);
    }
}
