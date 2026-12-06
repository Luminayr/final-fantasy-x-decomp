#include "vu0.h"

extern void func_01B0B138(void *);
extern void func_00173650(void *);
extern void func_00173720(void *);
extern void yiRenderDisable(int);
extern void yiRenderEnable(int);
extern void func_00173A38(void *);

void ovl_09621_01b0acb0(char **a0)
{
    int vec0[4];
    int vec1[4];
    void *arg[4];
    char *p;
    char *src;
    int *v1;

    arg[0] = *a0;
    func_01B0B138(arg);
    p = *a0;
    v1 = vec1;
    __asm__("" : "+r"(v1));
    src = p + 0x80;
    VU0_OP("vaddw.xyz $vf31, $vf0, $vf0w");
    VU0_OP("vmove.w $vf31, $vf0");
    VU0_SQC2(31, 0, vec0);
    VU0_LQC2(31, 0, src);
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_SQC2(31, 0, v1);
    func_00173650(p + 0xC0);
    func_00173720(vec0);
    yiRenderDisable(4);
    yiRenderEnable(1);
    func_00173A38(v1);
}
