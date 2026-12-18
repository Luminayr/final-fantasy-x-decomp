#include "externs.h"
/* Overlay 09487: optional callbacks and particle cleanup. */
void _pppAllFreePObject(void *);
int func_01B03E70(void *p)
{
    D_006A3924 = D_01B007D8;
    _pppAllFreePObject(p);
    return 1;
}
