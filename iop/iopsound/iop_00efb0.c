#include "iopsound.h"

u32 func_00EFB0(void) {
    u32 sp;

    IOP_GET_SP(sp);
    IOP_NOP();
    return sp;
}
