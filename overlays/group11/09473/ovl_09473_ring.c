/* EE battle-effect overlay 09473: byte-exact C.
 * .text 0x01B012B8..0x01B01654.
 * Compiled with ee-gcc 2.96 and the period delay-slot assembler.
 */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
typedef union TtVec { float v[4]; double d[2]; } TtVec;

int func_01B012B8(char *fmt, ...)
{
    return 0;
}

void func_01B01308(char *fmt, ...)
{
}

int func_01B01350(char *fmt, ...)
{
    return 0;
}

void func_01B013A0(void)
{
}

void func_01B013A8(void)
{
}

void func_01B013B0(int a, int b)
{
}

void func_01B013B8(void)
{
}

void func_01B013C0(void) {}
void func_01B013C8(void) {}

void func_01B013D0(TtRing *r, TtEnt *tbl, int n)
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

int func_01B01450(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B015B0(TtRing *r)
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
