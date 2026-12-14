#include "p8_motion.h"
#include "task_transition.h"

extern void D_01B00BC0(P8Task *);
extern P8Motion D_01B06598;
extern u8 D_01B066D0[];
extern u8 D_01B06728[];
extern void *D_01B069D4;

extern void func_01B02770(int, void *, int);
extern int func_01B04210(P8Motion *);
extern void func_01B04870(void *);
extern void func_01B04A10(void *, void *);
extern int func_01B05170(void *, void *);

void ovl_09311_1d28(P8Task *task)
{
    float pos[4];
    int a;
    int b;

    func_01B02770(-1, pos, 0);
    func_01B04A10(D_01B066D0, pos);
    func_01B04870(D_01B066D0);
    a = func_01B04210(&D_01B06598);
    b = func_01B05170(D_01B06728, D_01B069D4);
    if (b == 1 && a == 1) {
        SetTaskCountdown(task, 3, D_01B00BC0);
    }
}
