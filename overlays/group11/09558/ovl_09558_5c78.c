#include "ffx/model_work.h"
#include "model_node.h"

extern int func_002A7120(struct Chr *, int, int);

void func_01B05C78(ModelBuild *arg)
{
    CharacterDraw *o = arg->draw;
    struct Chr *character = o->source->character;
    int sz;
    int flag;

    sz = func_002A7120(character, arg->mode, arg->flags);
    if (arg->size < sz) {
        return;
    }
    arg->size = sz;
    o->model = arg->buffer;
    func_0010D380(character, -1, 0x3C00);
    func_0010D3A8(character, -1, 0x2EE0);
    flag = arg->flags;
    if (flag != 0) {
        func_002A7308(arg->buffer, character, arg->mode, arg->work);
    } else {
        func_002A72F8(arg->buffer, character, arg->mode, arg->work);
    }
}
