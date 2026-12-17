/* Overlay 09142: ring helpers; ee-gcc 2.96 with period assembler. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
#include "../../types/TtVec.h"

int func_01B031E8(char *fmt, ...)
{
    return 0;
}

void func_01B03238(char *fmt, ...)
{
}

int func_01B03280(char *fmt, ...)
{
    return 0;
}

void func_01B032D0(void)
{
}

void func_01B032D8(void)
{
}

void func_01B032E0(int a, int b)
{
}

void func_01B032E8(void)
{
}

void func_01B032F0(void) {}
void func_01B032F8(void) {}

void func_01B03300(TtRing *r, TtEnt *tbl, int n)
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

int func_01B03380(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN func_01B034E0
#include "shared/func_01B034E0_09142.inc.c"
#undef SHARED_FN
