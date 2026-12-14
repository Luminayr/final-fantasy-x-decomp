/* Battle-effect overlay 09713: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
extern char D_01B04B80[];
extern char D_01B04B90[];
typedef union TtVec
{
    float v[4];
    double d[2];
}
TtVec;

int func_01B027D8(char *, ...);
void func_01B02808(char *, ...);
void func_01B03110(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B027D8(D_01B04B80);
    if (n > 32) {
        func_01B02808(D_01B04B80);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B031C0(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B03318(TtRing *r)
{
    int i;
    TtEnt *e;
    TtSlot *sl;

    func_01B027D8(D_01B04B90);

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
        func_01B02808(D_01B04B90);
    }
}
