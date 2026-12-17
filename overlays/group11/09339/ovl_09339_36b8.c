/* Shared 09339-family -O0 update helper (136 B, 6 containers). */
#include "common.h"

typedef struct {
    u8 pad00[0x20];
    u8 pos20[0x10];
    u32 w30;
    u32 w34;
} OvlObj_09339_36b8;

typedef struct {
    OvlObj_09339_36b8 *obj;
    u8 flag04;
} OvlArgs_09339_36b8;

extern void fn_ovl_3840(OvlArgs_09339_36b8 *);
struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);

void ovl_09339_36b8(register OvlArgs_09339_36b8 *a0)
{
    OvlObj_09339_36b8 *p;
    int dummy;

    fn_ovl_3840(a0);
    if (!(a0->flag04 & 1)) {
        return;
    }
    p = a0->obj;
    Ch_OptposGet((struct Chr *)p->w30, p->w34, p->pos20);
    dummy = 0;
}
