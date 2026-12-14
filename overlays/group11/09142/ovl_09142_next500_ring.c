/* Overlay 09142: ring helpers; ee-gcc 2.96 with period assembler. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
typedef union TtVec { float v[4]; double d[2]; } TtVec;

int func_01B031E8(char *fmt, ...)
{
    return 0;
}

void func_01B03238(char *fmt, ...)
{
}

int func_01B03280(char *fmt, ...)
{
    return 0;
}

void func_01B032D0(void)
{
}

void func_01B032D8(void)
{
}

void func_01B032E0(int a, int b)
{
}

void func_01B032E8(void)
{
}

void func_01B032F0(void) {}
void func_01B032F8(void) {}

void func_01B03300(TtRing *r, TtEnt *tbl, int n)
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

int func_01B03380(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B034E0(TtRing *r)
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
