#include "common.h"

extern void func_01B0E408(void *);

typedef struct {
    void *f0;
    u8 *f4;
} Arg2698;

void func_01B02698(Arg2698 *arg) {
    u8 *s = arg->f4;
    s32 st;

loop:
    st = *(s32 *)(s + 0x18);
    if (st == 1) {
        goto case_1; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    if (st == 0) {
        goto case_0; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    if (st == 10000) {
        goto case_10000; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
case_0:
    __asm__("" : "+r"(st)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    st += 1;
    __asm__ volatile("" : "+r"(st)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    *(s32 *)(s + 0x40) = 90;
    __asm__ volatile("" : "+r"(st)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    *(s32 *)(s + 0x18) = st;
    goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
case_1:
    if (*(s32 *)(s + 0x40) > 0) {
        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    *(s32 *)(s + 0x18) = 10000;
    goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
case_10000: {
    void *p = arg->f0;
    func_01B0E408(&p);
}
done:
    *(s32 *)(s + 0x40) -= 1;
}
