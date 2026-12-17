#include "common.h"

#include "../../types/Ovl09474Work_31e8.h"

extern Ovl09474Work_31e8 *D_01B08A90;

extern void func_01B05558(void *, void *, void *);

void ovl_09644_1898(void)
{
    float sp00[4];
    float sp10[4];
    Ovl09474Work_31e8 *w = D_01B08A90;

    sp00[0] = 0.0f;
    sp00[1] = w->fEC8;
    sp10[0] = -20.0f;
    sp10[2] = -10.0f;
    sp10[3] = 1.0f;
    sp00[2] = 0.0f;
    sp00[3] = 0.0f;
    sp10[1] = 0.0f;
    func_01B05558(sp00, w->fC80, sp10);
}
