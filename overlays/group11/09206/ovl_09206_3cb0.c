#include "common.h"

#include "../../types/StateB48.h"

extern StateB48 D_01B00B48;
extern int func_00110648(int, int);
extern void func_01B03688(void);
extern void func_01B06340(int);
extern int func_01B063B0(int);

void func_01B039D8(void)
{
    func_01B06340(0x3011);
    func_01B06340(0x3013);
}

void func_01B039F8(void)
{
    StateB48 *s = &D_01B00B48;
    int h;

    h = func_01B063B0(0x3011);
    s->wC4 = h;
    s->b15 = 0x20;
    func_00110648(h, 0);

    h = func_01B063B0(0x3013);
    s->wC8 = h;
    s->b16 = 0x21;
    func_00110648(h, 0);

    s->w04 = 3;
    func_01B03688();
}
