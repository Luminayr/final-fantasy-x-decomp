/* Overlay 09232: ring helpers; ee-gcc 2.96 with period assembler. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
typedef union TtVec { float v[4]; double d[2]; } TtVec;

int func_01B02968(char *fmt, ...)
{
    return 0;
}

void func_01B029B8(char *fmt, ...)
{
}

int func_01B02A00(char *fmt, ...)
{
    return 0;
}

void func_01B02A50(void)
{
}

void func_01B02A58(void)
{
}

void func_01B02A60(int a, int b)
{
}

void func_01B02A68(void)
{
}

void func_01B02A70(void) {}
void func_01B02A78(void) {}

void func_01B02A80(TtRing *r, TtEnt *tbl, int n)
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

int func_01B02B00(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B02C60(TtRing *r)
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
