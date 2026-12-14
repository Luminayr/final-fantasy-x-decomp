/* Overlay 09702: ring; byte-exact C. */
#include "timed_effect.h"

extern char D_01B01520[];
extern char D_01B01530[];

void *func_002EF0D0(void *p, int v, int n);

int func_01B01110(char *fmt, ...);
void func_01B01140(char *fmt, ...);

void func_01B01198(void)
{
}

void func_01B011A0(void)
{
}

void func_01B011A8(int a, int b)
{
}

void func_01B011B0(void)
{
}

void func_01B011B8(void) {}
void func_01B011C0(void) {}

void func_01B011C8(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B01110(D_01B01520);
    if (n > 32) {
        func_01B01140(D_01B01520);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B01278(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B013D0(TtRing *r)
{
    int i;
    TtEnt *e;
    TtSlot *sl;

    func_01B01110(D_01B01530);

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
        func_01B01140(D_01B01530);
    }
}
