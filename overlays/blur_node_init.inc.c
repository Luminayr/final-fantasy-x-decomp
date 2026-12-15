#include "blur_node.h"
#include "p6_attach.h"

extern P6NodeVt BLUR_NODE_INIT_VT;

void BLUR_NODE_INIT_FUNC(BlurNodeInit *a)
{
    BlurNodeInit *ap = a;
    BlurNode *o;
    int two;
    /* DEBT(REG): Load the transform child in a0 before the position child. */
    register ComponentTransformNode *transform __asm__("$4");
    BlurPositionNode *position;

    P6AttachNode(&ap->object->node, ap->parent, &BLUR_NODE_INIT_VT);
    o = ap->object;
    two = BLUR_NODE_INIT_FLAG;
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
        o2->fade.flags = two;
    }
}
