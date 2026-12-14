/* Overlay 09549: vector, matrix, and timed callback helpers. */
#include "timed_effect.h"

extern char D_01B070E0[];
extern char D_01B070F0[];

void *func_002EF0D0(void *p, int v, int n);
double func_002ED038(float f);
double func_002E9290(double d);
float func_002EC440(double d);

int func_01B063F0(char *fmt, ...);
void func_01B06420(char *fmt, ...);

typedef union TtVec { float v[4]; double d[2]; } TtVec;
double func_002ED038(float);
double func_002E9290(double);
float func_002EC440(double);

void func_01B06D28(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B063F0(D_01B070E0);
    if (n > 32) {
        func_01B06420(D_01B070E0);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B06DD8(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B06F30(TtRing *r)
{
    int i;
    TtEnt *e;
    TtSlot *sl;

    func_01B063F0(D_01B070F0);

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
        func_01B06420(D_01B070F0);
    }
}
