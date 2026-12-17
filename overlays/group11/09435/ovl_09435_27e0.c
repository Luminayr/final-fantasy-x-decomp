#include "common.h"

#include "../../types/Work9435.h"

extern Work9435 *D_01B09248;
struct Chr;
extern void func_00297CE8(struct Chr *key);

void func_01B027E0(void)
{
    Work9435 *w = D_01B09248;

    func_00297CE8((struct Chr *)w->wD34);
    w->wD34 = -1;
}
