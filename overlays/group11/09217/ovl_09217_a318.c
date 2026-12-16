#include "common.h"

typedef struct OvlNodeA OvlNodeA;

struct OvlNodeA {
    void *vtable;
    OvlNodeA *prev;
    OvlNodeA *next;
    OvlNodeA *tail;
    OvlNodeA *head;
    OvlNodeA *parent;
    u16 child_count;
    u8 flag1A;
    u8 flag1B;
    u32 pad1C;
    float f20[4];
    u8 pad30[0x0C];
    void *p3C;
    OvlNodeA *p40;
    OvlNodeA *p44;
};

typedef struct {
    OvlNodeA *node;
    OvlNodeA *parent;
    OvlNodeA *p40;
    OvlNodeA *p44;
} InitArgsA;

extern u8 g_vtable_a318[];

void ovl_09217_a318(InitArgsA *args)
{
    OvlNodeA *node = args->node;
    OvlNodeA *parent = args->parent;
    OvlNodeA *p44;

    node->vtable = g_vtable_a318;
    node->flag1A = 0xFF;
    node->head = node;
    node->tail = node;
    node->parent = parent;
    node->flag1B = 0;

    if (parent != 0) {
        node->prev = parent;
        node->next = parent->head;
        if (parent->head == parent) {
            parent->tail = node;
        } else {
            parent->head->prev = node;
        }
        parent->head = node;
        parent->child_count++;
    }

    {
        OvlNodeA *p40 = args->p40;
        p44 = args->p44;
        node->p44 = p44;
        node->p40 = p40;
        if (p44 != 0) {
            node->p3C = p44->f20;
            return;
        }
        node->p3C = 0;
    }
}
