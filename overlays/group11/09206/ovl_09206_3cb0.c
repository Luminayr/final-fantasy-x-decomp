#include "common.h"

typedef struct {
    u8 pad00[0x04];
    int w04;
    u8 pad08[0x0D];
    u8 b15;
    u8 b16;
    u8 pad17[0xAD];
    int wC4;
    int wC8;
} StateB48_09206_3cb0;

extern StateB48_09206_3cb0 D_01B00B48;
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
    StateB48_09206_3cb0 *s = &D_01B00B48;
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
