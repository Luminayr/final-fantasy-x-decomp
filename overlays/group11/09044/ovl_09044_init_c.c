#include "v6_runtime.h"

extern HeapCfg *D_01B09BB0[64];
extern HeapCfg *D_01B09CB8[64];
void func_01B00A78(int a0);

/* 0x01B009F8: save the id table to the backup copy, then free all */
void func_01B009F8(void)
{
    HeapCfg **dst = &D_01B09CB8[0];
    HeapCfg **src = &D_01B09BB0[0];
    int i;

    for (i = 0x3F; i >= 0; i--) {
        *dst = *src;
        dst += 1;
        src += 1;
    }
    func_01B00A78(0);
}

/* 0x01B00A38: restore the id table from the backup copy */
void func_01B00A38(void)
{
    HeapCfg **dst = &D_01B09BB0[0];
    HeapCfg **src = &D_01B09CB8[0];
    int i;

    for (i = 0x3F; i >= 0; i--) {
        *dst = *src;
        dst += 1;
        src += 1;
    }
}
