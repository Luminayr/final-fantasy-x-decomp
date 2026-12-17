#include "common.h"

#include "../../types/Ovl09317A.h"

extern u8 D_01B00990[];
extern void func_01B03150(void);

extern void func_01B0DA80(void *);
extern void func_01B0DE88(void *);

void func_01B03268(Ovl09317A *a0, void *a1, s32 a2) {
    void *args[3];

    args[0] = a0;
    args[1] = func_01B03150;
    args[2] = a0;
    func_01B0DA80(args);

    args[0] = D_01B00990;
    args[1] = a0;
    func_01B0DE88(args);

    a0->w30 = a2;
    a0->p34 = a1;
    a0->state18 = 0;
}
