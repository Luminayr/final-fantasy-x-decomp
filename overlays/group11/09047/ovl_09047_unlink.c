#include "p6_overlay.h"

/* F2 TU rank 117: unlink a P6Link from its ring. Compiled with -O0. */

#include "../../types/P6LinkArg1.h"

void func_01B0B6A8(P6LinkArg1 *a)
{
    P6Link *link = a->link;
    P6Link *next = link->next;

    link->next->prev = link->prev;
    link->prev->next = link->next;
    link->next = link->prev = link;
}
