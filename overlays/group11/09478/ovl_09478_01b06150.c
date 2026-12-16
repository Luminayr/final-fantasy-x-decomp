#include "../../ribbon.h"

void func_01B06150(DelayedRibbon *trail)
{
    trail->ribbon.colors[0].packed = 0x80;
    trail->ribbon.colors[1].packed = 0x80800040;
    trail->ribbon.next = 0;
    trail->ribbon.count = 0;
    trail->fadeDelay = 0x96;
}
