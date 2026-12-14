#include "model_node.h"

extern u8 D_01B03670[];
extern void func_002DD128(void *);

void func_01B05E38(CharacterInit *arg)
{
    CharacterMessage message;
    CharacterDraw *draw = arg->draw;
    /* DEBT(ORDER): Preserve the interleaved integer and floating-point stores. */
    volatile CharacterDraw *ordered = draw;
    draw->node.vt = (P6NodeVt *)D_01B03670;
    attachDrawNode(&draw->node, arg->parent);
    func_002DD128(draw->matrix);
    {
        P6Node30 *light = arg->light;
        u32 col;
        /* DEBT(REG): Carry the resource in a3 until the node stores. */
        register void *resource __asm__("$7");
        P6Obj150 *transform;
        u8 baseLevel;
        float f84;
        u16 flags;
        /* DEBT(REG): Keep the source in t1 for both the message and node. */
        register CharacterNode *source __asm__("$9");
        /* DEBT(REG): Reserve a2 for the one-frame draw delay. */
        register u16 delay __asm__("$6");
        CharacterMessage *request;
        /* DEBT(ORDER): Load the light before assembling the default color. */
        __asm__("" : "+r"(light));
        col = 0x80808080;
        resource = arg->resource;
        /* DEBT(ORDER): Preserve light and resource until the color is ready. */
        __asm__("" : "+r"(col) : "r"(light), "r"(resource));
        transform = arg->transform;
        /* DEBT(ORDER): Schedule the transform load after the color. */
        __asm__("" : "+r"(transform) : "r"(col));
        baseLevel = 0x80;
        /* DEBT(ORDER): Keep all three pointers live while setting the base level. */
        __asm__("" : "+r"(baseLevel) : "r"(light), "r"(resource), "r"(transform), "r"(col));
        f84 = 20000.0f;
        /* DEBT(ORDER): Load the distance limit after the base level. */
        __asm__("" : "+f"(f84) : "r"(baseLevel));
        flags = 2;
        /* DEBT(ORDER): Set the initial flags after the floating-point limit. */
        __asm__("" : "+r"(flags) : "f"(f84));
        source = arg->source;
        /* DEBT(ORDER): Delay the source load until the flags are live. */
        __asm__("" : "+r"(source) : "r"(flags));
        delay = 1;
        draw->baseLevel = baseLevel;
        request = &message;
        /* DEBT(ORDER): Form the message address before writing the draw fields. */
        __asm__ volatile("" : "+r"(request));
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
        ((volatile CharacterMessage *)&message)->source = source;
        ordered->source = source;
        message.restore = 0;
        func_01B06FE0(request);
    }
    func_00107BE8(draw->source->character, 1);
}
