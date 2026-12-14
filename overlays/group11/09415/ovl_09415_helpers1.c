/* Overlay 09528: particle scene and timed callback helpers. */

#include "timed_effect.h"
extern char D_01B02A00[];
extern char D_01B02A10[];

void *func_002EF0D0(void *p, int v, int n);

int func_01B01CA8(char *fmt, ...);
void func_01B01CD8(char *fmt, ...);

void func_01B025C8(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B01CA8(D_01B02A00);
    if (n > 32) {
        func_01B01CD8(D_01B02A00);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B02678(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B027D0(TtRing *r)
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
        func_01B01CD8(D_01B02A10);
    }
}
