#include "common.h"

typedef struct {
    int w00;
    int w04;
    int w08;
    u8 pad0C[0x14];
    u8 s20[0x40];
    u8 s60[0x40];
} Elem3AF0;

extern void *D_01B007C0;
extern void *D_01B007CC;
extern int D_01B00AC4;
extern int D_01B032F0;
extern int D_01B032F4;

extern void func_00294968(void *, void *, int);
extern void func_01B03908(void *);
extern int func_001C5E90(int a, int v, int z);
extern void func_01B039B8(void *);

int func_01B03AF0(Elem3AF0 *a0)
{
    Elem3AF0 *p = a0;
    int i;

    for (i = 0; i < D_01B032F4; i++, p++) {
        if (p->w08 != 0) {
            if (p->w08 == 35) {
                func_00294968(D_01B007CC, p->s60, 256);
            }
            func_01B03908(p->s20);
            {
                register int z0 __asm__("$6") = 0;
                __asm__("" : : "r"(z0));
                if (--p->w08 == 20) {
                    void *a;
                    if (++D_01B032F4 > D_01B032F0) {
                        D_01B032F4 = D_01B032F0;
                    }
                    a = D_01B007C0;
                    __asm__("" : : "r"(a), "r"(z0));
                    func_001C5E90((int)a, p->w00, z0);
                }
            }
            if (p->w08 == 0) {
                int dummy = D_01B032F4;
                __asm__("" : : "r"(dummy));
                func_01B039B8(p->s20);
            }
        }
    }
    p = a0;
    for (i = 0; i < D_01B032F0; i++, p++) {
        if (p->w08 != 0) {
            return 1;
        }
    }
    D_01B00AC4 = 1;
    return 0;
}
