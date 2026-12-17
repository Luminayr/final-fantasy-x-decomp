#include "blur_node.h"

extern P6NodeVt g_vtable_21d0;

void func_01B121D0(BlurNodeInit *message)
{
    P6Node *node = &message->object->node;
    P6Node *parent = message->parent;

    node->vt = &g_vtable_21d0;
    node->mark = 0xff;
    node->last = node;
    node->first = node;
    node->parent = parent;
    node->b1B = 0;
    if (parent) {
        node->next = parent;
        node->prev = parent->last;
        if (parent->last == parent) {
            parent->first = node;
        } else {
            parent->last->next = node;
        }
        parent->last = node;
        parent->count++;
    }
    message->object->transform = message->transform;
    message->object->position = message->position;
    message->object->bufferOffset = 0;
    message->object->fade.flags = 2;
}
