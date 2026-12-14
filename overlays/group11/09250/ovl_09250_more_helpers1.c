/* Overlay 9250: particle and scene helpers. */

#include "timed_effect.h"
extern char D_01B02BE0[];
extern char D_01B02BF0[];

void *func_002EF0D0(void *p, int v, int n);

int func_01B01E48(char *fmt, ...);
void func_01B01E78(char *fmt, ...);

void func_01B02770(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B01E48(D_01B02BE0);
    if (n > 32) {
        func_01B01E78(D_01B02BE0);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B02820(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B02978(TtRing *r)
{
    int i;
    TtEnt *e;
    TtSlot *sl;

    func_01B01E48(D_01B02BF0);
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
        func_01B01E78(D_01B02BF0);
    }
}
