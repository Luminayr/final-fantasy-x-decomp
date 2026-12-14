#include "scene.h"

void *op_oef2_a_get(void *, int, int);
struct PtrHolder8;
int func_002943B8(struct PtrHolder8 *h);
void func_002D7980(int);

void func_01B01AD8(void *res, int index)
{
    func_002D7980(func_002943B8(op_oef2_a_get(res, 6, index)));
}

void func_01B01B08(SoundSequence *p, void *resource, SoundCommand *commands)
{
    p->resource = resource;
    p->commands = commands;
    p->index = 0;
    p->wait = 0;
    p->flags = 0;
}
