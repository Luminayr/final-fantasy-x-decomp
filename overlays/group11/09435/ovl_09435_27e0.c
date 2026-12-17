#include "common.h"

typedef struct {
    u8 pad0[0xD34];
    int wD34;
} Work9435_09435_27e0;

extern Work9435_09435_27e0 *D_01B09248;
struct Chr;
extern void func_00297CE8(struct Chr *key);

void func_01B027E0(void)
{
    Work9435_09435_27e0 *w = D_01B09248;

    func_00297CE8((struct Chr *)w->wD34);
    w->wD34 = -1;
}
