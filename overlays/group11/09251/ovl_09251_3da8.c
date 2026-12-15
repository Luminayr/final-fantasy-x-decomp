#include "vu0.h"

extern int func_00300280(void);
extern void func_003002C8(void);

void func_01B03DA8(void *dst, void *m1, void *m2)
{
    void *b = m2;
    register void *a __asm__("$17") = m1;
    void *d = dst;
    func_00300280();
    __asm__ volatile("lqc2 $vf31, 0x0(%0)" : : "r"(b) : "memory");
    __asm__ volatile("lqc2 $vf27, 0x0(%0)" : : "r"(a) : "memory");
    __asm__ volatile("lqc2 $vf28, 0x10(%0)" : : "r"(a) : "memory");
    __asm__ volatile("lqc2 $vf29, 0x20(%0)" : : "r"(a) : "memory");
    __asm__ volatile("lqc2 $vf30, 0x30(%0)" : : "r"(a) : "memory");
    __asm__ volatile("vmulax.xyzw ACC, $vf27, $vf31x");
    __asm__ volatile("vmadday.xyzw ACC, $vf28, $vf31y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf29, $vf31z");
    __asm__ volatile("vmaddw.xyzw $vf26, $vf30, $vf31w");
    __asm__ volatile("lqc2 $vf31, 0x10(%0)" : : "r"(b) : "memory");
    __asm__ volatile("sqc2 $vf26, 0x0(%0)" : : "r"(d) : "memory");
    __asm__ volatile("vmulax.xyzw ACC, $vf27, $vf31x");
    __asm__ volatile("vmadday.xyzw ACC, $vf28, $vf31y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf29, $vf31z");
    __asm__ volatile("vmaddw.xyzw $vf26, $vf30, $vf31w");
    __asm__ volatile("lqc2 $vf31, 0x20(%0)" : : "r"(b) : "memory");
    __asm__ volatile("sqc2 $vf26, 0x10(%0)" : : "r"(d) : "memory");
    __asm__ volatile("vmulax.xyzw ACC, $vf27, $vf31x");
    __asm__ volatile("vmadday.xyzw ACC, $vf28, $vf31y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf29, $vf31z");
    __asm__ volatile("vmaddw.xyzw $vf26, $vf30, $vf31w");
    __asm__ volatile("lqc2 $vf31, 0x30(%0)" : : "r"(b) : "memory");
    __asm__ volatile("sqc2 $vf26, 0x20(%0)" : : "r"(d) : "memory");
    __asm__ volatile("vmulax.xyzw ACC, $vf27, $vf31x");
    __asm__ volatile("vmadday.xyzw ACC, $vf28, $vf31y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf29, $vf31z");
    __asm__ volatile("vmaddw.xyzw $vf26, $vf30, $vf31w");
    __asm__ volatile("sqc2 $vf26, 0x30(%0)" : : "r"(d) : "memory");
    func_003002C8();
}
