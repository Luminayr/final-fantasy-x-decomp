#include "model_node.h"

extern u8 D_01B03670[];
extern void func_002DD128(void *);

void func_01B05E38(CharacterInit *arg)
{
    CharacterMessage message;
    CharacterDraw *draw = arg->draw;
    draw->node.vt = (P6NodeVt *)D_01B03670;
    P6LinkChild(&draw->node, arg->parent);
    func_002DD128(draw->matrix);

    {
        volatile CharacterDraw *ordered = draw;
        P6Node30 *light = arg->light;
        u32 col;
        void *resource;
        P6Obj150 *transform;
        u8 baseLevel;
        float f84;
        u16 flags;
        register CharacterNode *source __asm__("$9"); /* DEBT(REG): pin to match ee-gcc allocation */
        u16 delay;
        CharacterMessage *request;
        __asm__("" : : "r"(light)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        col = 0x80808080;
        resource = arg->resource;
        transform = arg->transform;
        baseLevel = 0x80;
        f84 = 20000.0f;
        flags = 2;
        __asm__ volatile("" : : "r"(col), "r"(resource), "r"(transform), "r"(baseLevel), "f"(f84), "r"(flags)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        source = arg->source;
        delay = 1;
        ordered->baseLevel = baseLevel;
        request = &message;
        __asm__ volatile("" : "+r"(request) : "r"(source), "r"(delay)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        ordered->color = col;
        ordered->lightLevel = 0;
        ordered->model = 0;
        ordered->f88 = 0.0f;
        ordered->mode = 0;
        ordered->resource = resource;
        ordered->flags = flags;
        ordered->transform = transform;
        ordered->light = light;
        ordered->delay = delay;
        ordered->f84 = f84;
        message.source = source;
        ordered->source = source;
        message.restore = 0;
        func_01B06FE0(request);
    }

    func_00107BE8(draw->source->character, 1);
}
