#include "common.h"

extern void func_001AAC18(float, float);

void func_01B04598(void) {
    func_001AAC18(0.0f, 0.0f);
    __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
}
