#include "ffx/model_work.h"
#include "triangle_selection.h"

extern s32 func_0010D380(void *, int, int);
extern s32 func_0010D3A8(void *, int, int);
extern void func_002DCEC8(float *, float *);
extern void *func_01B037F0(int);

void func_01B018B8(void)
{
    struct Chr *p = func_01B037F0(0);

    func_0010D380(p, -1, 0x3C00);
    func_0010D3A8(p, -1, 0x2EE0);
    func_002A7308(D_01B0A070, p, 1, 0);
    func_0010D380(p, -1, -1);
    func_0010D3A8(p, -1, -1);
}

#define SHARED_FN func_01B01938
#include "shared/func_01B017B8_09206.inc.c"
#undef SHARED_FN
