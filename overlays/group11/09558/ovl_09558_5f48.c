#include "model_node.h"

void func_01B05F48(CharacterDraw **arg)
{
    struct Chr *h = (*arg)->source->character;

    func_0010D380(h, -1, -1);
    func_0010D3A8(h, -1, -1);
    {
        s32 result = func_00107BE8(h, 0);
        /* DEBT(ORDER): Keep a normal call and return instead of a tail jump. */
        __asm__("" : : "r"(result));
    }
}
