/* Battle-effect overlay 09420: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
extern char D_01B046F8[];
extern char D_01B04708[];
int func_01B03858(char *, ...);
void func_01B03888(char *, ...);
void func_01B04178(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B03858(D_01B046F8);
    if (n > 32) {
        func_01B03888(D_01B046F8);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B04228(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B04380(TtRing *r)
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
        func_01B03888(D_01B04708);
    }
}
