#include "blur_node.h"
#include "p6_attach.h"

extern P6NodeVt D_01B08C50;

void func_01B0B208(BlurNodeInit *a)
{
    BlurNodeInit *ap = a;
    BlurNode *o;
    int one;
    /* DEBT(REG): Load the transform child in a0 before the position child. */
    register ComponentTransformNode *transform __asm__("$4");
    BlurPositionNode *position;

    P6AttachNode(&ap->object->node, ap->parent, &D_01B08C50);
    o = ap->object;
    one = 1;
    transform = ap->transform;
    position = ap->position;
    o->bufferOffset = 0;
    o->transform = transform;
    {
        /* DEBT(REG): Reload the blur object in v1 for the final flags store. */
        register BlurNode *o2 __asm__("$3") = ap->object;
        /* DEBT(ORDER): Keep the second object pointer live through the position store. */
        __asm__ volatile("" : "+r"(o2));
        o->position = position;
        o2->fade.flags = one;
    }
}
