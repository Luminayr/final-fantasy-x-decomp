#include "iopsound.h"

#include "types/SepSlot.h"

extern SepSlot *D_01938C;


void func_00B9C4(void) {
    s32 i;
    SepSlot *p;

    func_0093C8(D_01938C, 3088, 0);
    p = D_01938C;
    i = 0;
    do {
        p->idx = i;
        p->id = -1;
        p++;
        i++;
    } while (i < 192);
}
