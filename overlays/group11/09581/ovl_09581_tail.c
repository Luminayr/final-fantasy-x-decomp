/* Overlay 9581: scalar normalization, debug stubs and timed callbacks. */

#include "timed_effect.h"
extern char D_01B01360[];
extern char D_01B01370[];

void *func_002EF0D0(void *p, int v, int n);
double func_002ED038(float f);
double func_002E9290(double d);
float func_002EC440(double d);

int func_01B00EB8(void)
{
    return 1;
}

int func_01B00EC0(void)
{
    return 1;
}

float func_01B00EC8(float *v)
{
    float len;
    float inv;

    len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    func_002ED038(len);
    len = func_002EC440(func_002E9290(func_002ED038(len)));
    if (len != 0.0f) {
        inv = 1.0f / len;
        v[0] = v[0] * inv;
        v[1] = v[1] * inv;
        v[2] = v[2] * inv;
    }
    return len;
}

int func_01B00F88(char *fmt, ...)
{
    return 0;
}

void func_01B00FB8(char *fmt, ...)
{
}

int func_01B00FE0(char *fmt, ...)
{
    return 0;
}

void func_01B01010(void)
{
}

void func_01B01018(void)
{
}

void func_01B01020(int a, int b)
{
}

void func_01B01028(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B00F88(D_01B01360);
    if (n > 32) {
        func_01B00FB8(D_01B01360);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B010D8(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B01230(TtRing *r)
{
    int i;
    TtEnt *e;
    TtSlot *sl;

    if (r->active == 0) {
        return 0;
    }
    sl = r->slot;
    e = r->entries;
    for (i = 0; i < r->count; i++, sl++, e++) {
        if (sl->enabled != 0) {
            if (e->on_end != 0) {
                e->on_end(e->arg);
            }
            sl->enabled = 0;
            r->active = r->active - 1;
        }
    }
    if (r->active != 0) {
        func_01B00FB8(D_01B01370);
    }
}
