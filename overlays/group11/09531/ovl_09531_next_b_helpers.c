/* Battle-effect overlay 09531: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
double func_002ED038(float);
double func_002E9290(double);
float func_002EC440(double);
extern char D_01B015C0[];
extern char D_01B015D0[];
float func_01B010D0(float *v)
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

int func_01B01190(char *fmt, ...)
{
    return 0;
}

void func_01B011C0(char *fmt, ...)
{
}

int func_01B011E8(char *fmt, ...)
{
    return 0;
}

void func_01B01218(void)
{
}

void func_01B01220(void)
{
}

void func_01B01228(int a, int b)
{
}

void func_01B01230(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B01190(D_01B015C0);
    if (n > 32) {
        func_01B011C0(D_01B015C0);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B012E0(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B01438(TtRing *r)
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
        func_01B011C0(D_01B015D0);
    }
}
