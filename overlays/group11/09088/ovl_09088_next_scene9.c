#include "scene.h"

void func_01B013E8(int, int);

void *func_01B02570(SceneResource *r, int i)
{
    return &r->records[i];
}

int *func_01B02580(SceneResource *r, int i)
{
    return &r->values[i];
}

void func_01B02590(void)
{
    func_01B013E8(-5, 0);
}

void func_01B025A0(void)
{
    func_01B013E8(-5, 2);
}

void func_01B025B0(SceneParticle *p)
{
    func_01B013E8(p->chr, 0);
}

void func_01B025C0(SceneParticle *p)
{
    func_01B013E8(p->chr, 8);
}
