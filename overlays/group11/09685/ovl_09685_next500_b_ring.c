/* Battle-effect overlay 09685: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
extern char D_01B04560[];
extern char D_01B04570[];
typedef union TtVec
{
    float v[4];
    double d[2];
}
TtVec;

int func_01B02910(char *, ...);
void func_01B02940(char *, ...);
void func_01B03248(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B02910(D_01B04560);
    if (n > 32) {
        func_01B02940(D_01B04560);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B032F8(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B03450(TtRing *r)
{
    int i;
    TtEnt *e;
    TtSlot *sl;

    func_01B02910(D_01B04570);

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
        func_01B02940(D_01B04570);
    }
}
