#include "p8_types.h"
/* Shared 09053-family helpers (TU rank 106, 169 containers): 4 tail-call wrappers. */
#include "p7_overlay.h"

void func_01B02B48(int a, int b);

void func_01B046B8(void)
{
    func_01B02B48(-5, 2);
}

void func_01B046C8(P8PObj *w)
{
    func_01B02B48(w->param.chr, 0);
}

void func_01B046D8(P8PObj *w)
{
    func_01B02B48(w->param.chr, 8);
}

void func_01B046E8(P8PObj *w)
{
    func_01B02B48(w->param.chr, 2);
}
