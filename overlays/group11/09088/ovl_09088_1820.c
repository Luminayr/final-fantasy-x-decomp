#include "scene.h"

extern void func_002DD128(float (*m)[4]);

void func_01B01820(float (*m)[4])
{
    func_002DD128(m);
    m[2][2] = 0.01f;
    m[1][1] = 0.01f;
    m[0][0] = 0.01f;
}

void func_01B01860(int a0, MotionSequence *s, MotionCommand *commands)
{
    s->commands = commands;
    s->chr = func_01B00BE0(a0);
    s->index = -1;
    s->wait = 1;
    s->finished = 0;
    s->elapsed = 0;
}
