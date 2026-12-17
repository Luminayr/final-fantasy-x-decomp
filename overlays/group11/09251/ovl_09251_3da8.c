#include "vu0.h"

extern int func_00300280(void);
extern void func_003002C8(void);

void func_01B03DA8(void *dst, void *m1, void *m2)
{
    void *b = m2;
    register void *a __asm__("$17") = m1; /* DEBT(REG): pin to match ee-gcc register allocation */
    void *d = dst;
    func_00300280();
    __asm__ volatile(
        "lqc2 $vf31, 0x0(%2)\n"
        "lqc2 $vf27, 0x0(%1)\n"
        "lqc2 $vf28, 0x10(%1)\n"
        "lqc2 $vf29, 0x20(%1)\n"
        "lqc2 $vf30, 0x30(%1)\n"
        "vmulax.xyzw ACC, $vf27, $vf31x\n"
        "vmadday.xyzw ACC, $vf28, $vf31y\n"
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n"
        "vmaddw.xyzw $vf26, $vf30, $vf31w\n"
        "lqc2 $vf31, 0x10(%2)\n"
        "sqc2 $vf26, 0x0(%0)\n"
        "vmulax.xyzw ACC, $vf27, $vf31x\n"
        "vmadday.xyzw ACC, $vf28, $vf31y\n"
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n"
        "vmaddw.xyzw $vf26, $vf30, $vf31w\n"
        "lqc2 $vf31, 0x20(%2)\n"
        "sqc2 $vf26, 0x10(%0)\n"
        "vmulax.xyzw ACC, $vf27, $vf31x\n"
        "vmadday.xyzw ACC, $vf28, $vf31y\n"
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n"
        "vmaddw.xyzw $vf26, $vf30, $vf31w\n"
        "lqc2 $vf31, 0x30(%2)\n"
        "sqc2 $vf26, 0x20(%0)\n"
        "vmulax.xyzw ACC, $vf27, $vf31x\n"
        "vmadday.xyzw ACC, $vf28, $vf31y\n"
        "vmaddaz.xyzw ACC, $vf29, $vf31z\n"
        "vmaddw.xyzw $vf26, $vf30, $vf31w\n"
        "sqc2 $vf26, 0x30(%0)"
        :
        : "r"(dst), "r"(m1), "r"(m2)
        : "memory");
    func_003002C8();
}
