/* Battle-effect overlay 09730: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
typedef union TtVec { float v[4]; double d[2]; } TtVec;

int func_01B05088(char *fmt, ...)
{
    return 0;
}

void func_01B050D8(char *fmt, ...)
{
}

int func_01B05120(char *fmt, ...)
{
    return 0;
}

void func_01B05170(void)
{
}

void func_01B05178(void)
{
}

void func_01B05180(int a, int b)
{
}

void func_01B05188(void)
{
}

void func_01B05190(void)
{
}
void func_01B05198(void)
{
}

void func_01B051A0(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B05220(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B05380(TtRing *r)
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
}
