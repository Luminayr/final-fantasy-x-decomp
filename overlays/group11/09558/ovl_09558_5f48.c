#include "model_node.h"

s32 func_01B05F48(CharacterDraw **arg)
{
    struct Chr *h = (*arg)->source->character;

    func_0010D380(h, -1, -1);
    func_0010D3A8(h, -1, -1);
    return func_00107BE8(h, 0);
}
