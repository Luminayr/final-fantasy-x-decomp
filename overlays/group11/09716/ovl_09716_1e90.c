#include "p8_types.h"

typedef struct {
    u8 pad000[0x5C8];
    int w5C8;
} Obj1E90;

extern Obj1E90 *D_01B07ED0;
extern void func_01B01D28(P8Task *);
extern P8Task *func_01B04850(P8TaskFn);
extern void func_01B04A18(P8Task *);

void func_01B01E90(void)
{
    P8Task *t;
    D_01B07ED0->w5C8 = 80;
    t = func_01B04850(func_01B01D28);
    t->group = 1;
    func_01B04A18(t);
}
