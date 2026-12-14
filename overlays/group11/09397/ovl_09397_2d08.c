#include "p8_types.h"

typedef struct {
    u8 pad0000[0x1444];
    int w1444;
} Obj9397_C;

extern Obj9397_C *D_01B09E00;
extern void func_01B02C30(P8Task *);
extern P8Task *func_01B05C90(P8TaskFn);
extern void func_01B05E58(P8Task *);

void func_01B02D08(void)
{
    P8Task *v0;

    D_01B09E00->w1444 = 80;
    v0 = func_01B05C90(func_01B02C30);
    v0->group = 1;
    func_01B05E58(v0);
}
