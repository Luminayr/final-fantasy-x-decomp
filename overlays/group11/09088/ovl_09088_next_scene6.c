#include "scene.h"

extern u8 D_01B02DC0[], D_01B02DD0[];
void Ch_SetMotionSpeed(struct Chr *, int);
void func_001CE2F0(int, int);
void func_00173730(void *);
void func_001737A8(void *);
void func_00173720(void *);
void func_00173740(void *);

void func_01B01A08(MotionSequence *t, int speed)
{
    Ch_SetMotionSpeed(func_01B01BF0(t->chr), speed);
}

void func_01B01A38(MotionSequence *t, int mode)
{
    func_001CE2F0(t->chr, mode);
    t->finished = 1;
}

void func_01B01A68(void)
{
    func_00173730(D_01B02DC0);
    func_001737A8(D_01B02DD0);
}

void func_01B01A90(void)
{
    func_00173720(D_01B02DC0);
    func_00173740(D_01B02DD0);
}
