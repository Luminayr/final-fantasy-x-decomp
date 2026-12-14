/* Overlay 09528: particle scene and timed callback helpers. */

#include "timed_effect.h"
extern char D_01B1B128[];
extern char D_01B1B138[];

void *func_002EF0D0(void *p, int v, int n);

int func_01B1A348(char *fmt, ...);
void func_01B1A378(char *fmt, ...);

void func_01B1AC68(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B1A348(D_01B1B128);
    if (n > 32) {
        func_01B1A378(D_01B1B128);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B1AD18(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B1AE70(TtRing *r)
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
        func_01B1A378(D_01B1B138);
    }
}
