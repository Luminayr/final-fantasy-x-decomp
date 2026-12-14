/* Battle-effect overlay 09574: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
typedef union TtVec { float v[4]; double d[2]; } TtVec;

int func_01B01B18(char *fmt, ...)
{
    return 0;
}

void func_01B01B68(char *fmt, ...)
{
}

int func_01B01BB0(char *fmt, ...)
{
    return 0;
}

void func_01B01C00(void)
{
}

void func_01B01C08(void)
{
}

void func_01B01C10(int a, int b)
{
}

void func_01B01C18(void)
{
}

void func_01B01C20(void)
{
}
void func_01B01C28(void)
{
}

void func_01B01C30(TtRing *r, TtEnt *tbl, int n)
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

int func_01B01CB0(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B01E10(TtRing *r)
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
